#include <Arduino.h>

#define servoPin 13 
const int TRIG_PIN = 25;
const int ECHO_PIN = 26;
const int buzzerPin = 17;
const int ledPin = 15;
const int potPin = 34;

const int servoChannel = 0;
const int buzzerChannel = 8;

int i = 0;

unsigned long previousLedMillis = 0;
const long ledInterval = 100;
bool ledState = LOW;

unsigned long previousbuzzerMillis = 0;
const long buzzerInterval = 100;
bool buzzerState = LOW;

void writeServoAngle(int angle) {
    int pulseUs = map(angle, 0, 180, 500, 2400);
    uint32_t duty = (pulseUs * 65535) / 20000;
    ledcWrite(servoChannel, duty);
}

void setup() 
{ 
    Serial.begin(115200);

    ledcSetup(servoChannel, 50, 16);
    ledcAttachPin(servoPin, servoChannel);

    ledcSetup(buzzerChannel, 1000, 8);
    ledcAttachPin(buzzerPin, buzzerChannel);
    ledcWriteTone(buzzerChannel, 0);

    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    pinMode(ledPin, OUTPUT);

    analogReadResolution(12);
}

void blinkLED() 
{
    unsigned long currentMillis = millis();
    if (currentMillis - previousLedMillis >= ledInterval)
    {
        previousLedMillis = currentMillis;
        ledState = !ledState;
        digitalWrite(ledPin, ledState);
    }
}

void buzzer() 
{
    unsigned long currentMillis = millis();
    if (currentMillis - previousbuzzerMillis >= buzzerInterval)
    {
        previousbuzzerMillis = currentMillis;
        buzzerState = !buzzerState;
        if (buzzerState == HIGH)
        {
            ledcWriteTone(buzzerChannel, 1000); 
        }
        else
        {
            ledcWriteTone(buzzerChannel, 0); 
        }   
    }
}

void ultrasound()
{
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    long duration_us = pulseIn(ECHO_PIN, HIGH, 30000);
    float distance_cm = (duration_us * 0.0343f) / 2.0f;

    if (duration_us == 0) {
        Serial.println("Out of range / no echo");
    } else {
        Serial.print("Distance: ");
        Serial.print(distance_cm);
        Serial.println(" cm");
    }

    int dangerDistance = analogRead(potPin) / 40.95;
    if (dangerDistance < 10) {
        dangerDistance = 10;
    } else if (dangerDistance > 100) {
        dangerDistance = 100;
    } 
    Serial.println("Danger Distance: " + String(dangerDistance) + " cm");
    if (duration_us > 0 && distance_cm < dangerDistance) {
        Serial.println("Object detected within danger distance!");
        blinkLED();
        buzzer();
    } else {
        digitalWrite(ledPin, LOW);
        ledcWriteTone(buzzerChannel, 0); 
        ledState = LOW;
        buzzerState = LOW;
    }
}

void loop() 
{ 
    for (i = 0; i <= 180; i += 6)
    {
        writeServoAngle(i);
        ultrasound();
        delay(30);
    }
    for (i = 180; i >= 0; i -= 6)
    {
        writeServoAngle(i);
        ultrasound();
        delay(30); 
    }
}


