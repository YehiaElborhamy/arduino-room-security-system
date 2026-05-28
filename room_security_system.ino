#include <Servo.h>
#include <DHT.h>
#define DHTPIN 3
#define DHTTYPE DHT11
int pirPin = 2;
int ledPin = 8;
int buzzerPin = 7;
int servoPin = 9;
Servo doorServo;
DHT dht(DHTPIN, DHTTYPE);
void setup(){
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  doorServo.attach(servoPin);
  doorServo.write(0);
  dht.begin();
}
void loop() {
  int motion = digitalRead(pirPin);
  float temperature = dht.readTemperature();
  if (isnan(temperature)) {
    return;
  }
  if (motion == HIGH) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
    doorServo.write(270);
  }
  else if (temperature > 30) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
    doorServo.write(0);
  }
  else {
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
    doorServo.write(0);
  }
  delay(500);}
