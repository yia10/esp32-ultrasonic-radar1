#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define servoPin 13 

const int TRIG_PIN = 25;
const int ECHO_PIN = 26;
const int buzzerPin = 17;
const int ledPin = 15;
const int potPin = 34;
const int servoChannel = 0;
const int buzzerChannel = 8;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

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

    Serial.begin(115200);
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) 
    {
        Serial.println(F("SSD1306 allocation failed"));
        for (;;) {}
    }
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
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

void displayNumber(int distance, int dangerDistance, bool danger, bool outOfRange) 
{
    display.clearDisplay();

    display.setTextSize(2);
    display.setCursor(5, 8);

    if (outOfRange)
    {
        display.print("D: >400cm");
    }
    else if (danger)
    {
        display.print("D: ");
        display.print(distance);
        display.print("cm!");
    }
    else
    {
        display.print("D: ");
        display.print(distance);
        display.print("cm");
    }

    display.drawLine(0, 32, 128, 32, SSD1306_WHITE);

    display.setCursor(5, 42);
    display.print("L: ");
    display.print(dangerDistance);
    display.print("cm");

    display.display();
}


void ultrasound()
{
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    int dangerDistance = analogRead(potPin) / 40.95;
    dangerDistance = round(dangerDistance / 5.0) * 5.0;
    if (dangerDistance < 10) 
    {
        dangerDistance = 10;
    } 
    else if (dangerDistance > 100) 
    {
        dangerDistance = 100;
    } 

    long duration_us = pulseIn(ECHO_PIN, HIGH, 30000);
    float distance_cm = (duration_us * 0.0343f) / 2.0f;

    if (duration_us == 0) 
    {
        Serial.println("Out of range / no echo");
        distance_cm = 400;
        displayNumber(distance_cm, dangerDistance, false, true);
    } 
    else 
    {
        Serial.print("Distance: ");
        Serial.print(distance_cm);
        Serial.println(" cm");
        displayNumber(distance_cm, dangerDistance, false, false);
    }

    Serial.println("Danger Distance: " + String(dangerDistance) + " cm");  

    if (duration_us > 0 && distance_cm < dangerDistance)
    {
        Serial.println("Object detected within danger distance!");
        displayNumber(distance_cm, dangerDistance, true, false);  

        blinkLED();
        buzzer();
    }
    else
    {
        ledState = LOW;
        buzzerState = LOW;

        digitalWrite(ledPin, ledState);
        ledcWriteTone(buzzerChannel, 0);

        previousbuzzerMillis = millis();
        previousLedMillis = millis();
    }
}

void loop() 
{ 
    for (i = 0; i <= 180; i += 3)
    {
        writeServoAngle(i);
        ultrasound();
        delay(1);
    }
    for (i = 180; i >= 0; i -= 3)
    {
        writeServoAngle(i);
        ultrasound();
        delay(1); 
    }
}