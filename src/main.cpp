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

    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) 
    {
        Serial.println(F("SSD1306 allocation failed"));
        for (;;) {}
    }
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
}


void writeServoAngle(int angle) {
    int pulseUs = map(angle, 0, 180, 500, 2400);
    uint32_t duty = (pulseUs * 65535) / 20000;
    ledcWrite(servoChannel, duty);
}


unsigned long previousLedMillis = 0;
const unsigned long ledInterval = 100;
bool ledState = LOW;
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


unsigned long previousbuzzerMillis = 0;
const unsigned long buzzerInterval = 100;
bool buzzerState = LOW;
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


void displayNumber(int distance, bool danger) 
{
    display.clearDisplay(); 

    String text = String(distance) + " cm";
    if (danger) 
    {
       text = "Object Detected!";
    }

    int16_t x1, y1;
    uint16_t w, h;

        
    display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  
    int x = (SCREEN_WIDTH - w) / 2 - x1;
    int y = (SCREEN_HEIGHT - h) / 2 - y1;

    display.setCursor(x, y);
    display.print(text);
    display.display();
}


unsigned long previousDisplayMillis = 0;
const unsigned long displayInterval = 250;
void updateDisplay(int distance, bool danger) 
{
    unsigned long currentMillis = millis();
    if (currentMillis - previousDisplayMillis >= displayInterval)
    {
        previousDisplayMillis = currentMillis;
        displayNumber(distance, danger);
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

    if (duration_us == 0) 
    {
        Serial.println("Out of range / no echo");
    } 
    else 
    {
        Serial.print("Distance: ");
        Serial.print(distance_cm);
        Serial.println(" cm");
    }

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

    Serial.println("Danger Distance: " + String(dangerDistance) + " cm");
    updateDisplay(dangerDistance, false);

    if (duration_us > 0 && distance_cm < dangerDistance)
    {
        Serial.println("Object detected within danger distance!");
        updateDisplay(dangerDistance, true);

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