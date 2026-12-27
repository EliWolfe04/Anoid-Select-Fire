# Anoid-Select-Fire

Addition of an Arduino Nano to any blaster with a solenoid to enable select fire.

This project adapts any blaster with a solenoid by introducing an Arduino Nano to manage the firing cycle, utilizing a custom state-machine, switch debouncing, a 3 position switch, and basic solenoid logic.

*Code borrowed and adapted from Will(BEEF)'s Manatee remix of the Gnk-200 and the Phantasm by Gifd, modified by drift_Loki/Eugene and Eli.*

---

##  Features

*   **Safety:** Doesn't fire the blaster at all. Produces a "Noid Growl" for tactile feedback. Borrowed from the code for the Phantasm by Gifd.
*   **Semi Auto:** Fires once on trigger pull.
*   **Binary Trigger:** Fires once on trigger pull, and once on trigger release.
*   **Adjustable burst:** Fires an adjustable amount of times on trigger pull.
*   **Full Auto:** Keeps firing on trigger pull until the trigger is released.
*   **Select Fire:** Switches between 3 different modes depending on the position of the switch.
*   **Spam Protection:** A built-in queue cap that prevents "runaway" firing if the trigger is feathered faster than the solenoid can physically cycle. This is modified for specifically for each different mode.
*   **Adjustable DPS:** Easily tune your Darts Per Second (DPS) in the code to match your hopper or magazine feeding rate.
*   **Cold Start Compensation:** Adds a customizable delay to the very first shot to overcome static friction when the solenoid has been resting.
*   **Non-Blocking State Machine:** Uses `millis()` instead of `delay()`, ensuring the microcontroller is always reading the trigger state even while the solenoid is moving.

---

##  Bill of Materials (BOM)

To complete this modification, you will need:
*   **1x** Arduino Nano
*   **1x** 8-30V to 5V buc converter
*   **1x** Infineon IRLB3034PBF-ND MOSFET or equivalent
*   **1x** Microswitch (for the trigger)
*   **1x** Solenoid (Standard or Neutron high-rate-of-fire)
*   **1x** 6 Pin 3 Position DPDT Panel Slide Switch
*   Standard blaster wiring components (wire, resistors, flyback diode for the solenoid, XT60 connector, etc.)

---

##  Assembly & Component Placement

**Below is an example of my Riot! by Chance, but assuming you can fit all of the components in a blaster of your choosing, you can place the components wherever convenient**

**Nano & Buc Converter Placement**  
Below is the grip view showing where the buc converter and Arduino Nano are placed inside.

<img width="2880" height="2160" alt="Back Arduino placment" src="https://media.printables.com/media/prints/80eed7f7-eb12-432a-9146-77cac211ee91/images/15109522_b88e0980-3975-408d-8300-6678e52d56f5_22f35d7f-fab5-44d5-ace1-753d019d1df2/thumbs/inside/1280x960/jpg/pxl_20261227_170124262.webp" />

**MOSFET and Diode placement**  
Here is a picture of where I placed my MOSFET and diode. I placed them underneath the flywheel cage as there was plenty of room. I apologize for the bad picture, but they are in there.

<img width="2880" height="2160" alt="side complete" src="https://media.printables.com/media/prints/c7d4b926-5101-43c8-b183-38fe65c995bb/images/15109521_1613948a-6726-4107-8f73-622b80dd4bcc_2085354b-acc1-4499-8471-737c88c7792a/thumbs/inside/1280x960/jpg/pxl_20261227_170138721.webp" />

---

##  Wiring Diagram

Please refer to the wiring diagram below before soldering. Ensure your flyback diode is oriented correctly across the solenoid terminals to protect the MOSFET from voltage spikes.

<img width="1920" height="1080" alt="wiringDiagramV2" src="https://github.com/EliWolfe04/Anoid-Select-Fire/blob/main/wiringDiagramV2.png" />

---

##  Repository Files

This repository contains the following files:
*   **`selector_riot.ino`**: The Arduino sketch containing the new code for select switch and solenoid logic. Originally meant for the Riot! by Chance, but can be adapted to most blasters.
*   **`wiringDiagramV2.png`**: The added wiring diagram for connecting the components.
*   **`README.md`**: This documentation file outlining the project.

---

##  Software Installation for chuds

1. Download and install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Install the **Debounce** library:
   * Go to `Sketch` -> `Include Library` -> `Manage Libraries...`
   * Search for `debounce` by Aaron Kimball and install it.
3. Open the `selector_riot.ino` sketch.
4. (Optional) Adjust the timing variables at the top of the sketch to match your specific solenoid's retraction and extension times:
```cpp
   const int solenoidOn = 40;   // Time it takes solenoid to extend 
   const int solenoidOff = 32;  // Time it takes solenoid to retract
   const int solenoidCold = 15; // Extra time for first shot friction
   int dpsSetting = 9;          // Desired darts per second
```
5. (Also Optional) Adjust what mode each position of the selector switch is in or what the burst count is.
```cpp
    /**
     - 0 = Safety
     - 1 = Semi
     - 2 = Binary
     - 3 = Burst
     - 4 = Auto
    */
    int modeState = 0; // This variable gets changed depending on what position the select switch is in.
    const int pos1State = 1; // What mode the blaster is in when the switch is on the left.
    const int pos2State = 3; // What mode the blaster is in when the switch is in the center.
    const int pos3State = 4; // What mode the blaster is in when the switch is on the right.
    
    const int burstCount = 3;
```
