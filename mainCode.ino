#include <RGBColor.h>
#include <RGBLED.h>
#include <RGBMath.h>
#include <RGBReact.h>
#include <Transition.h>

#include <Servo.h>
#include <RGBLed.h>

#include <Ultrasonic.h>

Servo myservo;
Servo myservo2;
Servo myServo3;
Servo myservo4;
Servo myservo5;
Servo myservo6;
int storyProgress = 0;
const int wandButton = 2;
const int gavelButton = 4;
const int pumpkinButton = A2;
const int vibrationPin = A1;
const int redLED = 6;
const int greenLED = 3;
//const int blueLED = 5;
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
  myservo4.attach(A0);
  myservo5.attach(9);
  myservo6.attach(A5);
  pinMode(wandButton, INPUT);
  myservo.write(180); //GAVEL
  myservo2.write(90); //BUCKBEAK
  myServo3.write(0); //HARRY & DRACO
  myservo4.write(0); //LAST BUCKBEAK BODY
  myservo5.write(0); //LAST BUCKBEAK HEAD
  myservo6.write(90); //EXECUTIONER

  pinMode(piezoPin, OUTPUT);
  pinMode(vibrationPin, INPUT_PULLUP);
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  //pinMode(blueLED, OUTPUT);


  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  digitalWrite(piezoPin, 0);


}

void setColor(int redValue, int greenValue, int blueValue) {
  analogWrite(redLED, redValue);
  analogWrite(greenLED, greenValue);
  //analogWrite(blueLED, blueValue);
}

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

void wand() {
  myServo3.write(180);
  if (digitalRead(wandButton) == HIGH) {
    Serial.print("WAND: ");
    //Serial.println();
    myservo2.write(90);
    tone(piezoPin, 500);
    delay(100);
    noTone(8);
    storyProgress += 50;
    
  } else {
    myservo2.write(0);
  }
}

void gavel() {
  if (digitalRead(gavelButton) == HIGH) {
    myservo.write(0);
    storyProgress += 50;
  } else {
    myservo.write(180);
  }
}


void pumpkinPatch() {
  if (digitalRead(pumpkinButton) == HIGH) {
    myservo6.write(0);
    storyProgress += 50;
  } else {
    myservo6.write(90);
  }
}

void timeTurner() {

  while (isSaved == false) {
    i += 1;
    Serial.println(i);
    int redValue = i;
    int greenValue = 255 - i;

    setColor(i, 255 - i, 0);
    delay(10); // Adjust speed of the fade
    if (digitalRead(vibrationPin) == HIGH) {
      myservo5.write(180);
      myservo4.write(90);
      Serial.println("I'm SAVED!");
      setColor(0, 255, 0);
      i = 0;
      isSaved = true;
    }
    if (i == 255) {
      myservo5.write(170);
      Serial.println("BLAM!");
      Serial.println("I'm DOOOMED!!");
      setColor(255, 0, 0);
      isSaved = true;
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
    digitalWrite(ledPin, HIGH);
    delay(200);
    digitalWrite(ledPin, LOW);
  }
  approach();

  if (storyProgress >= 50) {
    wand();
  }
  if (storyProgress >= 100) {
    gavel();
  }
  if (storyProgress >= 150) {
    pumpkinPatch();
  }
  if (storyProgress >= 200) {
    timeTurner();
  }


}

