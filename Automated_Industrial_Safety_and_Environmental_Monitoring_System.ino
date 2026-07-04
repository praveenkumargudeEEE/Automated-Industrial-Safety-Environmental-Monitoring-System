#include <Arduino.h>
#include <DHT.h>

#define DHTPIN 4     
#define DHTTYPE DHT22   
DHT dht(DHTPIN, DHTTYPE);

const int LED_PIN = 23;
const int RELAY1_FAN = 22;
const int RELAY2_MOTOR = 21;
const int RELAY3_MAIN = 19;
const int BUZZER_PIN = 18;

void setup() {
  Serial.begin(115200); 
  
  dht.begin();
  

  pinMode(LED_PIN, OUTPUT);
  pinMode(RELAY1_FAN, OUTPUT);
  pinMode(RELAY2_MOTOR, OUTPUT);
  pinMode(RELAY3_MAIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);


  digitalWrite(RELAY3_MAIN, HIGH); 
}

void loop() {

  float temperature = dht.readTemperature();
  
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" *C");


  if (temperature < 30.0) { //below 30 >= led indication
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }


  if (temperature >= 35.0) { //35>= relay 1 on// Fan on
    digitalWrite(RELAY1_FAN, HIGH);
  } else {
    digitalWrite(RELAY1_FAN, LOW);
  }


  if (temperature >= 39.0) { //39>= realy 2 on// Water motor
    digitalWrite(RELAY2_MOTOR, HIGH);
  } else {
    digitalWrite(RELAY2_MOTOR, LOW);
  }


  if (temperature >= 42.0) { //buzzer On // relay 3 off
    digitalWrite(BUZZER_PIN, HIGH);  
    digitalWrite(RELAY3_MAIN, LOW);  
    
  } else {
    
    digitalWrite(RELAY3_MAIN, HIGH);  // relay 3 always on
    digitalWrite(BUZZER_PIN, LOW); 
  }

  delay(2000); 
}



