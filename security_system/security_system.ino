#include <LiquidCrystal.h>
LiquidCrystal lcd(2,12,11,10,9,8);
#include <ArduinoSTL.h>

#include "IRremote.hpp"
#define IR_RECEIVE_PIN 7
std::vector<int> pins;
std::vector<int> passcode = {1,1,1,1};
int buzzer = 6;
int cases = 0;
//RGB
int redPin = 3;
int greenPin = 4;
int bluePin = 5;
int wrongCounter = 0;
int buttons = 13;
unsigned long previousSeconds = 0;
unsigned long currentSeconds;
int buzzerState = LOW;




void setup() {
  pinMode(buzzer,OUTPUT);
  Serial.begin(9600);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
  lcd.begin(16,2);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buttons, INPUT_PULLUP);

}
void setColor(int red, int green,int blue){
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}

void addPins(int i){
  pins.push_back(i);
  printPins(pins.size());
}
void buzzerSpeed(int interval){



    Serial.println( String(currentSeconds));
    Serial.println("previous Seconds: " + String(previousSeconds));

  if(currentSeconds - previousSeconds >= interval){
    previousSeconds = currentSeconds;
   buzzerState = (buzzerState == LOW) ? HIGH : LOW;

      digitalWrite(buzzer, buzzerState);

  }




}

bool checkPins(){
  for (int i = 0; i < passcode.size(); i++){
    if(passcode[i] != pins[i]){
      return false;
    }
  }
  return true;
}

String PintoStr(){
  String displayed = "";
  for(int i = 0; i < pins.size(); i++){
    displayed += String(pins[i]);
  }
  return displayed;
}

void printPins(int size){
  Serial.print("Printing the list: ");
  for (int i = 0; i < size; i++){
    Serial.print(pins[i]);
  }
  Serial.println();
}

void soundAlarm(){
  digitalWrite(buzzer,HIGH);

}


void irRecieverloop() {

  if (IrReceiver.decode()) {
    uint16_t command = IrReceiver.decodedIRData.command;
    if (command == 12) addPins(1);
    else if (command == 24) addPins(2);
    else if (command == 94) addPins(3);
    else if (command == 8) addPins(4);
    else if (command == 28) addPins(5);
    else if (command == 90) addPins(6);
    else if (command == 66) addPins(7);
    else if (command == 82) addPins(8);
    else if (command == 74) addPins(9);
    else if (command == 22) addPins(0);

   delay(50);
    IrReceiver.resume();
  }


  if (pins.size() > 3){
    lcd.clear();
    lcd.setCursor(0, 0);
    bool success = checkPins();


    if (success == false ){
      Serial.println("Wrong");
      lcd.print("Wrong Passcode");
      wrongCounter +=1;
      if(wrongCounter > 1){
        cases = 3;
      }
      else{
        cases = 1;
      }

    } else {
      Serial.println("You guessed it!");
      cases = 2;
      lcd.print("Access Granted!");
    }


    lcd.setCursor(0, 1);
    lcd.print("PIN: ");
    lcd.print(PintoStr());

    delay(2000);
    pins.clear();
    lcd.clear();
  }

}
void loop() {
    currentSeconds = millis();


  if (cases != 0){



    irRecieverloop();




  if (pins.size() < 4 && cases != 0) {
    lcd.setCursor(0, 0);
    lcd.print("Enter Pin:");

    lcd.setCursor(0, 1);

    lcd.print(PintoStr());
  }
}
   if(digitalRead(buttons) == LOW){
    lcd.clear();
      cases = 4;
    }
  switch(cases){
   //Startup Screen
    case 0:

    lcd.setCursor(0,0);
    lcd.print("  SECURITY  ");
    lcd.setCursor(0,1);
    lcd.print(" ARMED  ");
    setColor(0,0,0);




  break;

   //Wrong Screen
   case 1:
   setColor(255,100,0);

   buzzerSpeed(250);
  break;

  //Correct Screen
  case 2:
  wrongCounter = 0;
  setColor(0,255,0);
  digitalWrite(buzzer,LOW);
  delay(2000);
  cases = 0;
  break;


  //Wrong again Screen
  case 3:
  Serial.print("I should be in case 3");
  setColor(255,0,0);
  digitalWrite(buzzer, HIGH);
  break;

case 4://"Enter Pin Screen

setColor(0,0,0);
buzzerSpeed(500);
  }


}
