# 💥 PAPPACALYPSE 💥

### *Why crush a pappadam in 2 seconds when you can risk your sanity first?*

**PAPPACALYPSE** is an absurdly over-engineered pappadam-crushing (*podikkal*) machine built for an overnight Useless Project buildathon. Instead of simply pressing a pappadam with your hand, this machine forces you through a digital CAPTCHA, a phone-tilting maze, a physical keypad lock, and a high-stakes 4-wire bomb defusal—just to earn the right to drop a weight on a single pappadam.

And if you mess up? **The machine literally runs away from you.**

## 🎮 How to Use PAPPACALYPSE (Step-by-Step)

### Step 1: Set the Stage

* Place a crisp pappadam on the **lower platform** of the machine, directly underneath the weight-drop zone.

* Turn on the **PAPPACALYPSE** device.

### Step 2: Get the Companion App

** Go to the drive link and install the app -** https://drive.google.com/drive/folders/1u4pvamh5VH0w8HJGXq6iVjhEsxSTzz_d?usp=drive_link

* Download **`PAPPACALYPSE.apk`** onto your Android phone and install it. *(Enable "Install from unknown sources" if prompted.)*

### Step 3: Connect to the Machine

* Open your phone’s Wi-Fi settings and connect to the **`pappacalypse`** Wi-Fi network.

* Launch the **PAPPACALYPSE** app.

### Step 4: Beat the Digital Gauntlet

1. **CAPTCHA Verification:** Prove you are worthy (and human) by scrolling through the random numbers displayed on the screen to verify the CAPTCHA.

2. **The Tilt Maze:** Tilt your phone to roll the ball through the maze until it reaches the destination.

3. **Unlock the PIN:** Finishing the maze reveals a secret **PIN code** on your screen.

### Step 5: Face the Physical Machine

1. **Keypad Authorization:** Walk up to the machine, type the revealed PIN code on the physical **keypad**, and press **`#`** to submit and unlock the final stage.

2. **Bomb-Squad Wire Cut:** You will face **4 wires**. Check the **PAPPACALYPSE** app for a tricky hint, figure out which wire is the right one, and cut it.

## ⚖️ The Two Endings

| Outcome | What Happens | 
| ----- | ----- | 
| ✅ **You Pass** | The release mechanism triggers and **pushes the weight straight onto the pappadam** sitting on the lower platform. Dramatic *podikkal* achieved. | 
| ❌ **You Fail** | Wrong move! Security protocol kicks in, the pappadam remains mockingly intact, and **the entire machine runs away from you**. | 

## 🛠️ What’s Inside This Repo

* **`puzzle app/`** – Contains the installable `PAPPACALYPSE.apk` Android app.

* **`src/`** – ESP32 source code powering the Wi-Fi hotspot, keypad, wire sensors, weight pusher, and escape drive.

* **`media/`** – Photos and clips of the machine in action.

* **`hardware/`** – Wiring and circuit details.

## ⚡ Quick Setup for Makers

Want to build your own unnecessarily stressful pappadam crusher?

1. Wire up the ESP32, keypad, 4 cuttable wires, servo/drop mechanism, and drive wheels using the diagrams in `hardware/`.

2. Flash the firmware from `src/` onto the ESP32 using the Arduino IDE (with the ESP32 board package installed).

3. Install `puzzle app/PAPPACALYPSE.apk` on an Android phone, connect to `pappacalypse`, load a pappadam, and let the chaos begin.

*Built overnight with questionable priorities, too much caffeine, and zero regard for pappadam safety.*
