#include <Arduino.h>

#define POT_PIN 34
#define RED_PIN 25
#define GREEN_PIN 26
#define BLUE_PIN 27

void setup() {
    Serial.begin(115200);
    pinMode(RED_PIN, OUTPUT);
    pinMode(GREEN_PIN, OUTPUT);
    pinMode(BLUE_PIN, OUTPUT);
    analogReadResolution(12); // ESP32 имеет 12-битный АЦП (0–4095)
}

void loop() {
    int potValue = analogRead(POT_PIN); // 0-4095
    potValue = 4095 - potValue;
    int r, g, b;
    const int halfValue = 2048;

    if (potValue < halfValue) {
        // 0-2047: от красного к зеленому
        r = map(potValue, 0, halfValue - 1, 255, 0);
        g = map(potValue, 0, halfValue - 1, 0, 255);
        b = 0;
    } else {
        // 2048-4095: от зеленого к синему
        r = 0;
        g = map(potValue, halfValue, 4095, 255, 0);
        b = map(potValue, halfValue, 4095, 0, 255);
    }
    Serial.print("Pot: ");
    Serial.print(potValue);
    Serial.print("  R: ");
    Serial.print(r);
    Serial.print(" G: ");
    Serial.print(g);
    Serial.print(" B: ");
    Serial.println(b);
    
    analogWrite(RED_PIN, r);
    analogWrite(GREEN_PIN, g);
    analogWrite(BLUE_PIN, b);
    delay(100);
}