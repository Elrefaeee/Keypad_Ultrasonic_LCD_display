#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#define trig 10
#define echo 11
const byte ROWS = 4; //four rows
const byte COLS = 4; //four columns
//define the cymbols on the buttons of the keypads
char hexaKeys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {2, 3, 4, 5}; //connect to the row pinouts of the keypad
byte colPins[COLS] = {6, 7, 8, 9}; //connect to the column pinouts of the keypad
long duration;
int distance,sum;
int i;
float average;
//initialize an instance of class NewKeypad
Keypad Key = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);
LiquidCrystal_I2C lcd(0x27,16,2);
void setup(){
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);
  lcd.setCursor(0,0);
  lcd.print("Distance = ");
}
void Ultrasonic(){
  digitalWrite(trig,0);
  delayMicroseconds(2);
  digitalWrite(trig,1);
  delayMicroseconds(10);
  digitalWrite(trig,0);
  duration = pulseIn(echo,1);
  distance = (duration/2)* 0.0343;
}
void loop(){
  char x = Key.getKey();
  if (x =='1'){
    lcd.setCursor(0,1);
    lcd.print("               ");
    lcd.setCursor(11,0);
    lcd.print("               ");
    Ultrasonic();
    lcd.setCursor(11,0);
    lcd.print(distance);
  }
  if(x == '5'){
    sum = 0;
    lcd.setCursor(0,1);
    lcd.print("               ");
    for(i = 0;i < 5;i++){
      Ultrasonic();
      delay(1000);
      sum += distance;
      lcd.setCursor(11,0);
    lcd.print("               ");
      lcd.setCursor(11,0);
      lcd.print(distance);
      Serial.println(distance);
    }
    average = sum/5.0;
    lcd.setCursor(0,1);
    lcd.print(average);
  }
}
