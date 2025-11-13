
#include <LiquidCrystal.h>

LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

//vars

String signMessage = "OPEN TO CARS, CLOSED TO BOATS";

const int ledRedRamp = A0;
const int ledGreenRamp = A1;
const int ledRedBridge = A2;
const int ledGreenBridge = A3;

const int senseTrigOne = 13;
const int senseEchoOne = 12;
const int senseTrigTwo = 11;
const int senseEchoTwo = 10;
const int senseTrigThree = 9;
const int senseEchoThree = 8;

const int buzzer = A5;

float senseOutputOne = 0;
float senseOutputTwo = 0;
float senseOutputThree = 0;

int bridgeState = 0;
int bridgePos;

//functions
float getDistance(int trigPin, int echoPin)
{
  float echoTime;
  float calculatedDistance;         

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  echoTime = pulseIn(echoPin, HIGH);

  calculatedDistance = echoTime / 148.0; // inches

  return calculatedDistance;             
}

void alarm()
{
  tone(buzzer, 131);
}

void testLeds() {
  digitalWrite(ledRedRamp, HIGH);
  digitalWrite(ledGreenRamp, LOW);
  digitalWrite(ledRedBridge, HIGH);
  digitalWrite(ledGreenBridge, LOW);
  delay(2000);

  digitalWrite(ledRedRamp, LOW);
  digitalWrite(ledGreenRamp, HIGH);
  digitalWrite(ledRedBridge, LOW);
  digitalWrite(ledGreenBridge, HIGH);
  delay(2000);
}


void setup() {
  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.clear();

  pinMode(ledRedRamp, OUTPUT);
  pinMode(ledGreenRamp, OUTPUT);
  pinMode(ledRedBridge, OUTPUT);
  pinMode(ledGreenBridge, OUTPUT);

  pinMode(senseTrigOne, OUTPUT);
  pinMode(senseEchoOne, INPUT);
  pinMode(senseTrigTwo, OUTPUT);
  pinMode(senseEchoTwo, INPUT);
  pinMode(senseTrigThree, OUTPUT);
  pinMode(senseEchoThree, INPUT);

  pinMode(buzzer, OUTPUT);
}

void loop() {

  senseOutputOne = getDistance(senseTrigOne, senseEchoOne);
  // small delay function between firing other sensors. 

  if (senseOutputOne <= 12){
    bridgeState = 1;
  } else if (senseOutputOne > 12){
    bridgeState = 2;
  } else {
    bridgeState = 3;
  }

  Serial.println(senseOutputOne);
  Serial.println(bridgeState);

  switch (bridgeState) {
    case 1: //overpass (clear for cars)
      digitalWrite(ledRedRamp, LOW);
      digitalWrite(ledGreenRamp, HIGH);

      digitalWrite(ledRedBridge, HIGH);
      digitalWrite(ledGreenBridge, LOW);
      break;

    case 2: //underpass (clear for boats)
      digitalWrite(ledRedRamp, HIGH);
      digitalWrite(ledGreenRamp, LOW);

      digitalWrite(ledRedBridge, LOW);
      digitalWrite(ledGreenBridge, HIGH);
      break;
  
    case 3: //bridge is moving
      digitalWrite(ledRedRamp, HIGH);
      digitalWrite(ledGreenRamp, LOW);

      digitalWrite(ledRedBridge, HIGH);
      digitalWrite(ledGreenBridge, LOW);
      break;
}
  delay(50);
}


