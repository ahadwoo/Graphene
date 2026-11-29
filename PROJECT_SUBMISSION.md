# Project Submission

## 1. Team details

- **Team name: Graphene**
- **Team leader: Mohammed Hazil**
- **Team members: Hazil, Daniel, Ahad**
- **College / institution: Model Engineering College**
- **Contact email or phone (team leader): 9567824370**

## 2. Project overview

- **Project title: Pappacalypse**
- **Problem statement: Crush the Pappadam**
- **Proposed solution: Solve the puzzle**
- **Who benefits from this project?: Hands from getting oily**

## 3. Technical details

- **Hardware / components used: ESP32, keypad, battery, dc motors, lcd display, servo**
- **Software / programming languages / frameworks used:**
- **Sensors, boards, or modules used:esp32**
- **Communication protocols / connectivity (if any): An app is made to solve the puzzles**

## 4. Implementation

1. Hardware Architecture
The system is controlled by an ESP32 mounted on the upper platform, with the pappadam placed on the lower platform directly beneath the weighted drop mechanism. The ESP32 interfaces with:

A matrix keypad for PIN entry and # confirmation.

An LCD screen for live machine status and feedback.

Four cuttable wires wired as digital inputs (reading intact vs. cut states) for the bomb-defusal stage.

A servo/actuator to push the suspended weight onto the pappadam upon puzzle completion.

A drive mechanism triggered on failure so the machine physically runs away from the user.

2. Mobile App & Wi-Fi Integration
The ESP32 hosts a local Wi-Fi network (pappacalypse). Users connect their phone and open PAPPACALYPSE.apk, which guides them through two software stages—a number-scrolling CAPTCHA and an accelerometer-based tilt maze—before revealing the keypad PIN and the tricky wire-cutting hints.

3. Execution Flow

The user completes the CAPTCHA and tilt maze in the app to unlock the PIN.

Entering the correct PIN followed by # on the physical keypad unlocks the 4-wire stage.

Cutting the correct wire triggers the drop mechanism to wreck the pappadam below.

Failing the puzzles triggers the escape routine, causing the machine to run away.

## 5. Setup and usage


1. puzzle app is installed from the shared google drive folder link - https://drive.google.com/drive/folders/1u4pvamh5VH0w8HJGXq6iVjhEsxSTzz_d?usp=drive_link

2. the device is turned on ,pappadam is kept in the lower platform
   
3.connect the APPOCALYPSE wifi network. run the app

4. Solve the puzzles in the app

5. enter the correct pin using the physical keypad

6. use the hints in the app to cut the coloured wires

7. enjoy the crushed pappadam

8. if failed , the machine runs away

note: The enter button in the keypad is #

A Detailed Readme file is added in the repo named REAMDE_Project.md

## 6. Demo

- **Demo video link (if available): https://drive.google.com/drive/folders/1gvvH0jJsW74LTsrxhYF6oQSEsYl9KM99?usp=drive_link**
- **Photos / screenshots:** Add them to the `media/` folder.
- **Circuit diagram / CAD / block diagram:** Add files to the `hardware/` folder.

## 7. Challenges and future improvements

- **Challenges faced: The fall Mechanism**
- **How you addressed them: Cut a hole in the top platform so the servo can push it through**
- **What would you improve next? a good falling mechanism and will try to powderify the pappadam, adding more dramatic methods to traumatize the pappadam**

## 8. Credits and references
chatgpt helped in the code and the app

## 9. Declaration

**This absolute useless work is done by the team Graphene**
- **Team leader name: Hazil**
- **Date: 29/11/2026**
