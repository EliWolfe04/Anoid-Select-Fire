//Made By drift_Loki/Eugene with code heavily barrowed from Will(BEEF)'s Manatee remix of the Gnk-200, Modified by Ellie Wolfe for a selector switch
//Code to make the Riot! by Chance and other similar blasters select fire
//please refer to modified BOM and wiring diagram first 

//WHATS ADDED-------------
/**
 - Semi-Auto
 - Binary (Stolen from Eugene's other repository :3)
 - Adjustable round burst
 - Safety
*/

//Use at your own risk

#include <debounce.h>

#define trigger 10
#define mosfet 8
#define select1 6
#define select2 5

//Keep these the same
int dartQueue = 0;
long timeInPushState = 0; //for tracking delay
int shotDelay; 
String pushState = "idle";
int firedDarts = 0;

//Adjustable variables
const int solenoidOn = 40; //time it takes solenoid to extend then retract
const int solenoidOff = 32;
const int solenoidCold = 15; //extra time for first shot
int dpsSetting = 10; //how many darts fire in a second. On a 3s battery you probably won't get much more than like 10 reliably, ymmv. Your battery going below 12V will make the solenoid start to go slower too.

// Selector switch modes
/**
 - 0 = Safety
 - 1 = Semi
 - 2 = Binary
 - 3 = Burst
 - 4 = Auto
*/
int modeState = 0; // This variable gets changed depending on what position the select switch is in
const int pos1State = 1; // What mode the blaster is in when the switch is on the left.
const int pos2State = 3; // What mode the blaster is in when the switch is in the center.
const int pos3State = 4; // What mode the blaster is in when the switch is on the right.

const int burstCount = 3;

// noid growl code taken from the Phantasm by Gifd, not sure if they took it from someone else
void noidGrowl(unsigned int duration) { //vibrates noid for tactile feedback, play with the on/offtime for better feedback
  const unsigned int ontime = 6;
  const unsigned int offtime = 6;
  unsigned int repeats = duration / (ontime + offtime);
  for (int n = 0; n < repeats; n++) {
    digitalWrite(mosfet, HIGH);
    delay(ontime); // delay is ok to use here because no other function is being done with the solenoid on safety
    digitalWrite(mosfet, LOW);
    delay(offtime);
  }
}

static void triggerHandler(uint8_t btnId, uint8_t btnState) { //debounces trigger and outputs clean on/off
  if(millis() < 500){  //ensures that arduino has time to fully boot
    dartQueue = 0;
    return;
  }

  // if (btnState == BTN_PRESSED) { //inverted
  //   Serial.println(F("Button pressed"));
  // } else {
  //   Serial.println(F("Button not pressed"));
  // }

  switch(modeState) {
    case 0:
      // Safety
      noidGrowl(80); // Gives tactile feedback that the blaster is in safety
      return;
    case 1:
      // Semi
      if(btnState == BTN_PRESSED) {
        if(dartQueue < dpsSetting) dartQueue += 1; // queues 1 dart, but no more than the dps setting, I think this is for the best
      }
      return;
    case 2:
      // Binary
      if(dartQueue < 3) dartQueue++; // taken from Eugene's binary repo <3
      return;
    case 3:
      // Burst
      if(btnState == BTN_PRESSED) {
        if(dartQueue <= burstCount + 1) dartQueue += burstCount; // Allows you to queue up 2 bursts
      }
      return;
    case 4:
      // Remember, no full auto in the building :)
      // Again, taken from Eugene <3
      if (btnState == BTN_PRESSED) {
        dartQueue = 40; //adds 40 if you really want to mag dump, but will eventually stop actuating if there is a wiring or trigger issue
      } else {
        dartQueue = 0; //not pressed, drop queue to 0
      }
      return;
    case default:
      noidGrowl(80);
      return;
  }

}
static Button triggerButton(0, triggerHandler); //declaring button for debouncing

int delayCalc(){
  int calc = (1000 / dpsSetting) - solenoidOn - solenoidOff; //what the delay should be per dart - time solenoid needs to actuate
  if(calc < 0){ //if we somehow get a math error, delay forces 0
    return 0;
  }
  return calc;
}

void pollButtons(){ //called to check state of trigger. 
  triggerButton.update(digitalRead(trigger)); //would technically be faster to check with an interrupt, but the cpu speed is pretty fast so its unnoticeable
}

int coldStart(){ //adjusts delay for first shot to account for a cold start
  if(firedDarts > 0){
    return 0;
  } else {
    return solenoidCold;
  }
}

void setup() {
  Serial.begin(9600);
  while(!Serial){}  //for debugging
  pinMode(trigger, INPUT_PULLUP);  //IO configuration
  pinMode(mosfet, OUTPUT);
  pinMode(select1, INPUT_PULLUP);
  pinMode(select2, INPUT_PULLUP);

  triggerButton.setPushDebounceInterval(20); //debounce timing intervals
  triggerButton.setReleaseDebounceInterval(20);
  shotDelay = delayCalc(); //Some math to figure out the shot delay
  delay(50); //give the outputs/inputs aquick 50ms to settle.
  dartQueue = 0; //ensure this doesnt change

  if(digitalRead(select1) == LOW && digitalRead(select2) == HIGH) {
    // Left most position (or right if you're a freak)
    modeState = pos1State;
  } else if(digitalRead(select1) == HIGH && digitalRead(select2) == HIGH) {
    // Middle position (or so help me god)
    modeState = pos2State;
  } else if(digitalRead(select1) == HIGH && digitalRead(select2) == LOW) {
    // Right position (you get the gist)
    modeState = pos3State;
  } else {
    // You fucked up twin
    modeState = 0;
  }
}

void loop() {
  pollButtons(); //check what the trigger is doing
  if(dartQueue > 0){  //darts ready to go???
    //Serial.println(dartQueue);
    if(pushState == "idle"){  //start here, system is ready to go
      digitalWrite(mosfet, HIGH); //solenoid is extending
      pushState = "thrusting"; //change state
      timeInPushState = millis(); //timestamp to track time
    }
    if(pushState == "thrusting"){ //solenoid is now moving foward
      if((timeInPushState + solenoidOn + (shotDelay/2)) + coldStart() < millis()){ //wait until the 1/2 of the delay + time to extend + timestamp + and coldstart has passed to move on
        digitalWrite(mosfet, LOW); //when 1/2 of total calculated delay has passed, solenoid should be fully extended so turn off mosfet to retract solenoid
        pushState = "retracting"; //solenoid is now retracting
        timeInPushState = millis(); //new timestamp for retraction time
      }
    }
    if(pushState == "retracting"){ //if the solenoid is retracting
      if((timeInPushState + solenoidOff + (shotDelay/2)) < millis()){ //wait until 1/2 of delay + time to retract + timestamp has passed to mvoe on
        dartQueue--; //1 cycle complete, subtract from queue
        firedDarts++; //add to fired count so coldStart works properly
        pushState = "idle"; //solenoid has fully retracted so put it in ready state
        timeInPushState = millis(); //extra timestamp to keep it relative incase another one misses
      }
    }
  } 
  else { //no darts in queue ?
    digitalWrite(mosfet, LOW); //turn off solenoid
    firedDarts = 0; //reset to allow coldStart to work
  }

  if(digitalRead(select1) == LOW && digitalRead(select2) == HIGH) {
    // Left most position (or right if you're a freak)
    modeState = pos1State;
  } else if(digitalRead(select1) == HIGH && digitalRead(select2) == HIGH) {
    // Middle position (or so help me god)
    modeState = pos2State;
  } else if(digitalRead(select1) == HIGH && digitalRead(select2) == LOW) {
    // Right position (you get the gist)
    modeState = pos3State;
  } else {
    // You fucked up twin
    modeState = 0;
  }
}
