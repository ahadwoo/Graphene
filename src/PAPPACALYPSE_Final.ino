// PAPPACALYPSE Final 4.0 (Arduino-ESP32 3.x). Classic ESP32-WROOM-32 DevKit V1.
// Install Keypad (Mark Stanley/Alexander Brevig) and LiquidCrystal I2C
// (Frank de Brabander). GPIO numbers below are ESP32 numbers.
// LCD SDA 21, SCL 22. Level shift any LCD backpack with 5 V I2C pull-ups.
// Leads, in red/yellow/blue/green order: each input to GND through a
// removable jumper. Start with all four connected. Inputs are 3.3 V only.
// GPIO4: logic input of an active-HIGH, 3.3 V compatible relay module
// for a low-voltage indicator. Provide a hardware pull-down for reset.
// Never connect a bare relay coil directly to a GPIO. No mechanical load.
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <esp_random.h>

// GPIO2: active-HIGH 3.3 V buzzer module logic input; keep LOW at boot.
// GPIO27: hobby servo signal. Separate rated supply, shared ground.
// Set endpoints to the tested travel of the unloaded servo before fitting a horn.
const uint8_t BUZZER = 2, SERVO = 27;
const unsigned HOME_US = 1500, EXTENDED_US = 1720; // conservative initial travel
bool pwmReady = false, returning = false;
bool servoPulse(unsigned us) { return ledcWrite(SERVO,(us*65535UL+10000)/20000); }
const uint8_t RELAY = 4, LCD_ADDR = 0x27;
const uint8_t leads[] = {25, 26, 32, 33};
const uint8_t winners[] = {2, 3, 0, 2, 1, 3, 0, 1};
const uint32_t penaltyMs = 2000;
byte rows[] = {13, 14, 16, 17}, cols[] = {18, 19, 23};
char keys[4][3] = {{'1','2','3'},{'4','5','6'},{'7','8','9'},{'*','0','#'}};
Keypad pad(makeKeymap(keys), rows, cols, 4, 3);
LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);
WebServer web(80);
enum Phase { Idle, Pin, PinPenalty, ConnectLeads, Wires, WirePenalty, RelayReady, ServoReady, ServoRun, Won };
Phase phase = Idle;
const char* names[] = {"idle","pin","pinPenalty","connect","wires","wirePenalty","relayReady","servoReady","servoRun","won"};
String roundId;
char pin[5], entered[5];
uint8_t count = 0, clue = 0, used = 0;
bool overflowed = false, lcdPresent = false;
uint32_t mistakes = 0, phaseTime = 0, stableSince = 0;
uint8_t lastRaw = 0;

void setPhase(Phase next);
void displayLines(const char* first, const char* second) {
  if (!lcdPresent) return;
  lcd.clear(); lcd.setCursor(0,0); lcd.print(first);
  lcd.setCursor(0,1); lcd.print(second);
}
void setPhase(Phase next) {
  phase = next;
  phaseTime = millis();
  digitalWrite(RELAY, next == WirePenalty ? HIGH : LOW);
}
void resetEntry() { count = 0; entered[0] = 0; overflowed = false; }
void snapshot() {
  String json = "{\"round\":\"" + roundId + "\",\"stage\":\"" + names[phase] + "\"";
  if (phase == Pin || phase == PinPenalty) json += ",\"pin\":\"" + String(pin) + "\"";
  if (phase >= ConnectLeads) json += ",\"clue\":" + String(clue);
  json += ",\"mistakes\":" + String(mistakes) + "}";
  json.remove(json.length()-1);
  json += ",\"protocol\":4,\"lcd\":" + String(lcdPresent?1:0) + ",\"relay\":" + String(phase==WirePenalty?1:0)
        + ",\"buzz\":" + String(digitalRead(BUZZER)) + ",\"pwm\":" + String(pwmReady?1:0) + ",\"openMask\":" + String(lastRaw) + "}";
  web.sendHeader("Cache-Control","no-store");
  web.send(200,"application/json",json);
}
void startRound() {
  String id = web.arg("round");
  if (id.length() != 16 || strspn(id.c_str(),"0123456789abcdef") != 16) {
    web.send(400,"text/plain","Invalid round"); return;
  }
  if (id != roundId && (phase==ServoRun || phase==WirePenalty)) {web.send(409,"text/plain","Effect running");return;}
  if (id != roundId) {
    digitalWrite(BUZZER,LOW);
    roundId = id;
    snprintf(pin, sizeof(pin), "%04u", unsigned(esp_random() % 10000));
    clue = esp_random() % 8;
    mistakes = used = 0;
    resetEntry(); setPhase(Pin);
    displayLines("1/100 levels","cleared");
  }
  snapshot();
}
void readKey(char key) {
  if (key=='#' && phase==RelayReady) {
    setPhase(WirePenalty); displayLines("POLYADI MONEE",""); return;
  }
  if (key=='#' && phase==ServoReady) {
    if (!pwmReady || !servoPulse(EXTENDED_US)) {displayLines("Servo PWM error","Check setup");return;}
    returning=false; setPhase(ServoRun); displayLines("Servo cycle",""); return;
  }
  if (phase != Pin || !key) return;
  if (key == '*') { resetEntry(); displayLines("Enter PIN","# to submit"); return; }
  if (key == '#') {
    if (!overflowed && count == 4 && strcmp(entered,pin) == 0) {
      setPhase(ConnectLeads); stableSince = millis();
      displayLines("PIN accepted","Connect 4 leads");
    } else {
      mistakes++; setPhase(PinPenalty); digitalWrite(BUZZER,HIGH);
    }
    resetEntry(); return;
  }
  if (count == 4) { overflowed = true; displayLines("Too many digits","* to clear"); return; }
  entered[count++] = key; entered[count] = 0;
  char masked[5] = "****"; masked[count] = 0;
  displayLines("Enter PIN", masked);
}
void readLeads() {
  uint8_t raw = 0;
  for (int i=0;i<4;i++) if (digitalRead(leads[i])) raw |= 1 << i;
  if (raw != lastRaw) { lastRaw = raw; stableSince = millis(); return; }
  if (millis() - stableSince < 60) return;
  if (phase == ConnectLeads && raw == 0) {
    setPhase(Wires); displayLines("Wire test","See phone clue");
  } else if (phase == Wires) {
    uint8_t fresh = raw & ~used;
    if (!fresh) return;
    if (fresh & (fresh-1)) { used = 0; setPhase(ConnectLeads); displayLines("One at a time","Reconnect leads"); return; }
    used |= fresh;
    if (fresh == (1 << winners[clue])) {
      setPhase(ServoReady); displayLines("Winning wire","# for servo");
    } else {
      setPhase(RelayReady); displayLines("Wrong wire","# for relay cue");
    }
  }
}
void setup() {
  digitalWrite(RELAY,LOW); pinMode(RELAY,OUTPUT);
  pinMode(BUZZER,OUTPUT); digitalWrite(BUZZER,LOW);
  pwmReady=ledcAttach(SERVO,50,16) && servoPulse(HOME_US);
  for (uint8_t p : leads) pinMode(p,INPUT_PULLUP);
  Wire.begin(21,22); Wire.setClock(100000);
  Wire.beginTransmission(LCD_ADDR); lcdPresent = Wire.endTransmission() == 0;
  if (lcdPresent) { lcd.init(); lcd.backlight(); displayLines("PAPPACALYPSE","Play phone maze"); }
  WiFi.mode(WIFI_AP); WiFi.softAP("PAPPACALYPSE","12345678");
  web.on("/game/begin",HTTP_POST,startRound);
  web.on("/game/state",HTTP_GET,snapshot);
  web.begin();
}
void loop() {
  unsigned long elapsed=millis()-phaseTime;
  if (phase==PinPenalty && elapsed>=180) digitalWrite(BUZZER,LOW);
  if (phase==ServoRun && !returning && elapsed>=500) {
    if (servoPulse(HOME_US)) returning=true;
    else {pwmReady=false;setPhase(ServoReady);displayLines("Servo PWM error","Check setup");}
  }
  if (phase==ServoRun && returning && elapsed>=1000) {setPhase(Won);displayLines("PAPADAM PODI","AAYI");}
  if (millis() - phaseTime >= penaltyMs) {
    if (phase == PinPenalty) { setPhase(Pin); displayLines("Enter PIN","# to submit"); }
    if (phase == WirePenalty) { setPhase(Wires); displayLines("Wire test","See phone clue"); }
  }
  readKey(pad.getKey()); readLeads(); web.handleClient(); delay(1);
}
