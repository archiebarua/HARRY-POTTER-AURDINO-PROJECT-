#include <RGBColor.h>
#include <RGBLED.h>
#include <RGBMath.h>
#include <RGBReact.h>
#include <Transition.h>

#include <Servo.h>
#include <RGBLed.h>

#include <Ultrasonic.h>

Servo myservo; //GAVEL
Servo myservo2; //BUCKBEAK
Servo myServo3; //HARRY & DRACO
Servo myservo4;  //LAST BUCKBEAK BODY
Servo myservo5; //LAST BUCKBEAK HEAD
Servo myservo6; //EXECUTIONER
int storyProgress = 0;
const int wandButton = A4;
const int gavelButton = A3;
const int pumpkinButton = A2;
//const int vibrationPin = A1; (REMOVED & REPLACED)
const int redLED = 6;
const int greenLED = 3;
const int wandLED = A5;
const int gavelLED = A1;
const int pumpkinLED = A0;

bool isSaved = false;
int i = 0;

int piezoPin = 8;

const int ledPin = 7;
Ultrasonic ultrasonic(12, 13,400000);
int distance;
int affordanceLED;


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  
  myservo.attach(5);
  myservo2.attach(10);
  myServo3.attach(11);
  myservo4.attach(2);
  myservo5.attach(9);
  myservo6.attach(4);
  pinMode(wandButton, INPUT);
  pinMode(gavelButton, INPUT_PULLUP);
  pinMode(pumpkinButton, INPUT);
  
  //RESET SERVO POSITIONING
  myservo.write(180); //GAVEL
  myservo2.write(90); //BUCKBEAK
  myServo3.write(0); //HARRY & DRACO
  myservo4.write(0); //LAST BUCKBEAK BODY
  myservo5.write(0); //LAST BUCKBEAK HEAD
  myservo6.write(90); //EXECUTIONER

  pinMode(piezoPin, OUTPUT);
  //pinMode(vibrationPin, INPUT_PULLUP);
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(wandLED, OUTPUT);
  pinMode(gavelLED, OUTPUT);
  pinMode(pumpkinLED, OUTPUT);
  pinMode(ledPin, OUTPUT);
  
  //RESET LED/pin POSITIONING
  digitalWrite(ledPin, LOW);
  digitalWrite(piezoPin, 0);
  digitalWrite(wandLED, LOW);
  digitalWrite(gavelLED, LOW);
  digitalWrite(pumpkinLED, LOW);

}

//FUCTION FOR USING RGB LEDs (removed blue func)
void setColor(int redValue, int greenValue) {
  analogWrite(redLED, redValue);
  analogWrite(greenLED, greenValue);
}

//FIRST INTERACTION (BUCKBEAK AND HARRY MEET) (ARCHIEs)
void approach() {
  distance = ultrasonic.read();
  Serial.println(distance);
  //when someones hand is close enough i want it to start caring
    affordanceLED = (255 +  (distance * -17) );
    // dont turn on if hand is far!
  
  if ((distance <= 15) && (distance != 0))  {
    affordanceLED = 0;
    myservo2.write(0);
    storyProgress += 50;
      // if hand is near turn on (numbers were my attempt at dimming but u cant rlly tell with regular LED)
  } else {
    myservo2.write(90);
  }
  digitalWrite(ledPin, affordanceLED);
  //Serial.println(affordanceLED);

}

// SECOND INTERACTION (DRACO AND BUCKBEAK)
void wand() {
  delay(700);
  myServo3.write(180);
  //Turn on the golden snitch affordance for wand time!
  digitalWrite(wandLED, HIGH);
  //if the wand interaction is done correctly, buckbeak will squawk and hit draco!
  if (digitalRead(wandButton) == HIGH) {
    Serial.print("WAND: ");
    //Serial.println();
    myservo2.write(90);
    tone(piezoPin, 500);
    delay(100);
    noTone(8);
    digitalWrite(wandLED, LOW);
    //gavel(); not needed
  } else {
    myservo2.write(0);
  }
}

// THIRD INTERACTION (HAGRID & THE GAVEL)
void gavel() {
  //Turn on the golden snitch affordance for gavel time!
  digitalWrite(gavelLED, HIGH);
  // if harry and hermione are placed in the correct spot, a gavel will fall over hagrids head, sealing his fate!
  if (digitalRead(gavelButton) == HIGH) {
    myservo.write(0);
    digitalWrite(gavelLED, LOW);
    //pumpkinPatch();
  } else {
    myservo.write(180);
  }
}

//FOURTH INTERACTION (EXECUTIONER GETS READY)
void pumpkinPatch() {
  //Turn on the golden snitch affordance for pumpkin patch time!
  digitalWrite(pumpkinLED, HIGH);
  if (digitalRead(pumpkinButton) == HIGH) {
    myservo6.write(70);
    storyProgress += 50;
    digitalWrite(pumpkinLED, LOW);
    timeTurner(); // this fuction is not in the main code because if it were, it would start the final countdown immediately rather than once the user gets to that point in the playthrough
  } else {
    myservo6.write(90);
  }
}

// FIFTH INTERACTION (SAVING BUCKBEAK!!!) (TIMED INTERACTION)
void timeTurner() {

  // starts up a ticking sound to signal time is running out!
  tone(piezoPin, 1);
  // Blinks the RGB LED so that the user knows what to pay attention to
  for (int i = 0; i < 4; i++) {
    setColor(i, 255 - i);
    delay(250);
    setColor(0, 0);
    delay(250);
  }
  
  // Loop for saving buckbeak
  while (isSaved == false) {
    i += 1;
    Serial.println(i);
    int redValue = i;
    int greenValue = 255 - i;
    
    // Every loop, the RGB LED will gradually turn from green to red, lasting the amount of time the user has to save buckbeak
    setColor(i, 255 - i);
    delay(50); // Adjust speed of the timed interaction (REMEMBER ITS HAPPENING IN A LOOP SO IS LONGER THAN EXPECTED)
    int distance2;
    distance2 = ultrasonic.read();
    // If the user spins the enclosure correctly, their hand or body will pass by the initial ultrasonic sensor and thus trigger the save buckbeak sequence!
    if ((distance2 <= 15) && (distance2 != 0)) {
      myservo5.write(180);
      myservo4.write(120);
      myservo6.write(90);
      Serial.println("I'm SAVED!");
      setColor(0, 255);
      i = 0;
      isSaved = true;
      // If the user saves buckbeak, we play a fun little song to celebrate!
      while (isSaved) {
        tone(piezoPin, 500);
        delay(100);
        tone(piezoPin, 1000);
        delay(100);
        tone(piezoPin, 60);
        delay(100);
        tone(piezoPin, 1000);
        delay(100);
        tone(piezoPin, 500);
        delay(100);
        tone(piezoPin, 60);
        noTone(8);
        delay(500);

      }
    }
    if (i == 255) {
      // if the timer runs out and the LED turns red, the executioner beheads buckbeak, his head turns into a pumpkin, and a piezo will play a sad droning noise.
      myservo6.write(0);
      delay(100);
      myservo5.write(170);
      Serial.println("BLAM!");
      
      Serial.println("I'm DOOOMED!!");
      tone(piezoPin, 200);
      setColor(255, 0);
      isSaved = true; //to stop the while loop lol
    } 

  }
  
}



void loop() {
  // put your main code here, to run repeatedly:
  Serial.println(storyProgress);
  if (storyProgress == 0) {
    digitalWrite(ledPin, HIGH);
    delay(200);
    digitalWrite(ledPin, LOW);
    delay(200);
    approach();
  }

  else if (storyProgress == 50) {
    // Stage 1: Wait for Wand button
    wand();     // Inside wand(), set storyProgress = 100 when pressed
  } 
  else if (storyProgress == 100) {
    // Stage 2: Wait for Gavel button
    gavel();    // Inside gavel(), set storyProgress = 150 when pressed
  } 
  else if (storyProgress == 150) {
    // Stage 3: Wait for Pumpkin button
    pumpkinPatch(); // Inside pumpkinPatch(), set storyProgress = 200 & call timeTurner()
  }
  else if (storyProgress == 200) {
    timeTurner();
  }

}


