#include <LiquidCrystal.h>
#include <DHT.h>

// time
int seconds = 0;
int minutes = 0;

// bool for if the timer is going
bool stopped;

// declaring the pins im using
LiquidCrystal lcd(12, 11, 5, 4, 3, 2); 
DHT dht(13, DHT11);
const int button = 8;
const int photoresistor = A0;

const int lightThreshold = 40;
const int lightMax = 1023;

int lightRaw;
int lightPercent;
float t;


void waitForRelease(){
  delay(50);
  while (digitalRead(button) == HIGH){
  }
  delay(50);
}

void read_sensors() {
  lightRaw = analogRead(photoresistor);                     
  lightPercent = map(lightRaw, 0, lightMax, 0, 100);  
  lightPercent = constrain(lightPercent, 0, 100); 

  t = dht.readTemperature();                   
}

void sendData(){
  Serial.print("{\"temp\":");
  Serial.print(t);
  Serial.print(",\"light\":");
  Serial.print(lightPercent);
  Serial.print(",\"raw\":");
  Serial.print(lightRaw);
  Serial.println("}");
}

void showLightStatus() {
  lcd.setCursor(6, 1);                   // right after the timer
  if (lightPercent < lightThreshold) {
    lcd.print("Too dark!");
  } else {
    lcd.print("Light OK ");             
  }
}

void waitForPress() {
  bool pressed = false;
  while (pressed == false){
    
    for (int i = 0; i < 200; i++){
      delay(10);
      if (digitalRead(button) == HIGH ){
        pressed = true;
        break;
      }
    }
  }
  waitForRelease();
}

void setup() 
{
  Serial.begin(9600);
  lcd.begin(16, 2);
  dht.begin();
  pinMode(button, INPUT);
  pinMode(photoresistor, INPUT);

  lcd.print("press button to");
  lcd.setCursor(0, 1);
  lcd.print("start session!");

}

void loop() 
{
  waitForPress();

  lcd.clear();

  seconds = 0;
  minutes = 0;

  stopped = false;

  unsigned long lastTick = millis();

  while (stopped == false) {
    lcd.setCursor(0, 0);
    lcd.print("Study time!!!");
    if(millis() - lastTick >= 1000){
      lastTick += 1000;

      seconds++;
      if (seconds == 60){
      seconds = 0;
      minutes++;
      }
      lcd.setCursor(0, 1);

      if (minutes < 10){
      lcd.print("0");
      }

      lcd.print(minutes);
      lcd.print(":");

      if (seconds < 10){
      lcd.print("0");
      }
      lcd.print(seconds);

      if(seconds % 2 == 0){
      read_sensors();
      showLightStatus(); 
      sendData();
      }
    }

    if (digitalRead(button) == HIGH){
      waitForRelease();
      stopped = true;
    }   
  }
}
