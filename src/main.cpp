#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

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


enum RadarState
{
    SCANNING,
    TRACKING,
    WAITING
};

RadarState currentState = SCANNING;


int currentAngle = 0;
int trackingCenterAngle = 0;
int servoDirection = 1;

const int trackingRange = 20;
const int servoStep = 3;

unsigned long previousServoMillis = 0;
const unsigned long servoInterval = 20;



int distance = 400;
int dangerDistance = 10;
bool objectDetected = false;

unsigned long previousSensorMillis = 0;
const unsigned long sensorInterval = 60;


unsigned long lostObjectMillis = 0;
const unsigned long lostObjectDelay = 1000;


unsigned long previousLedMillis = 0;
const long ledInterval = 100;
bool ledState = LOW;


unsigned long previousbuzzerMillis = 0;
const long buzzerInterval = 100;
bool buzzerState = LOW;


void writeServoAngle(int angle)
{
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

    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
    {
        Serial.println(F("SSD1306 allocation failed"));
        for (;;) {}
    }

    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);

    writeServoAngle(currentAngle);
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


void displayNumber(int distance, int dangerDistance,
                   bool danger, bool outOfRange)
{
    display.clearDisplay();

    display.setTextSize(2);
    display.setCursor(5, 8);

    if (outOfRange)
    {
        display.print("D: >400cm");
    }
    else
    {
        display.print("D: ");
        display.print(distance);
        display.print("cm");

        if (danger)
        {
            display.print("!");
        }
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

    dangerDistance = analogRead(potPin) / 40.95;
    dangerDistance = round(dangerDistance / 5.0) * 5.0;

    if (dangerDistance < 10)
    {
        dangerDistance = 10;
    }
    else if (dangerDistance > 100)
    {
        dangerDistance = 100;
    }

    unsigned long duration_us = pulseIn(ECHO_PIN, HIGH, 30000);

    if (duration_us == 0)
    {
        distance = 400;
        objectDetected = false;

        Serial.println("Out of range / no echo");

        displayNumber(distance, dangerDistance, false, true);
    }
    else
    {
        float distance_cm = (duration_us * 0.0343f) / 2.0f;

        distance = round(distance_cm);

        objectDetected = distance_cm < dangerDistance;

        Serial.print("Distance: ");
        Serial.print(distance_cm);
        Serial.println(" cm");

        displayNumber(distance, dangerDistance,
                      objectDetected, false);
    }

    Serial.print("Danger Distance: ");
    Serial.print(dangerDistance);
    Serial.println(" cm");
}


void updateRadarState()
{
    switch (currentState)
    {
        case SCANNING:

            if (objectDetected)
            {
                trackingCenterAngle = currentAngle;
                currentState = TRACKING;

                Serial.println("TRACKING MODE");
                Serial.print("Tracking center: ");
                Serial.println(trackingCenterAngle);
            }

            break;


        case TRACKING:

            if (!objectDetected)
            {
                lostObjectMillis = millis();
                currentState = WAITING;

                Serial.println("Object lost - WAITING");
            }

            break;


        case WAITING:

            if (objectDetected)
            {
                currentState = TRACKING;

                Serial.println("Object detected again - TRACKING");
            }
            else if (millis() - lostObjectMillis >= lostObjectDelay)
            {
                currentState = SCANNING;

                Serial.println("Returning to normal scanning");
            }

            break;
    }
}


void updateServo()
{
    unsigned long currentMillis = millis();

    if (currentMillis - previousServoMillis >= servoInterval)
    {
        previousServoMillis = currentMillis;

        int minAngle = 0;
        int maxAngle = 180;

        if (currentState != SCANNING)
        {
            minAngle = trackingCenterAngle - trackingRange;
            maxAngle = trackingCenterAngle + trackingRange;


            if (minAngle < 0)
            {
                maxAngle -= minAngle;
                minAngle = 0;
            }

            if (maxAngle > 180)
            {
                minAngle -= (maxAngle - 180);
                maxAngle = 180;
            }
        }

        if (currentAngle >= maxAngle)
        {
            servoDirection = -1;
        }
        else if (currentAngle <= minAngle)
        {
            servoDirection = 1;
        }

        currentAngle += servoDirection * servoStep;

        if (currentAngle > maxAngle)
        {
            currentAngle = maxAngle;
        }
        else if (currentAngle < minAngle)
        {
            currentAngle = minAngle;
        }

        writeServoAngle(currentAngle);
    }
}


void updateAlarm()
{
    if (objectDetected)
    {
        blinkLED();
        buzzer();
    }
    else
    {
        ledState = LOW;
        buzzerState = LOW;

        digitalWrite(ledPin, LOW);
        ledcWriteTone(buzzerChannel, 0);

        previousLedMillis = millis();
        previousbuzzerMillis = millis();
    }
}


void loop()
{
    unsigned long currentMillis = millis();

    if (currentMillis - previousSensorMillis >= sensorInterval)
    {
        previousSensorMillis = currentMillis;

        ultrasound();
        updateRadarState();
    }

    updateServo();

    updateAlarm();
}
