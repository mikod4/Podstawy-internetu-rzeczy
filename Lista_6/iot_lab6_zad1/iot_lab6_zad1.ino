#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define LED_RED 6
#define LED_GREEN 5
#define LED_BLUE 3

#define COMFORT_MIN 20.0
#define COMFORT_MAX 24.0

LiquidCrystal_I2C lcd(0x27, 16, 2);

OneWire oneWire(A1);
DallasTemperature tempSensors(&oneWire);

float tempMin = 1000.0;
float tempMax = -1000.0;

void setup()
{
    pinMode(LED_RED, OUTPUT);
    pinMode(LED_GREEN, OUTPUT);
    pinMode(LED_BLUE, OUTPUT);

    tempSensors.begin();

    lcd.init();
    lcd.backlight();
    lcd.clear();
}

void loop()
{
    tempSensors.requestTemperatures();
    float tempIn = tempSensors.getTempCByIndex(1);
    float tempOut = tempSensors.getTempCByIndex(0);

     if (tempOut != DEVICE_DISCONNECTED_C)
    {
        if (tempOut < tempMin)
        {
          tempMin = tempOut;
        }

        if (tempOut > tempMax)
        {
          tempMax = tempOut;
        }
    }

    digitalWrite(LED_BLUE, tempOut < COMFORT_MIN);
    digitalWrite(LED_GREEN, tempOut >= COMFORT_MIN && tempOut <= COMFORT_MAX);
    digitalWrite(LED_RED, tempOut > COMFORT_MAX);

    char buffer[40];
    sprintf(buffer, "IN%5s ", String(tempIn, 1).c_str());
    lcd.setCursor(0, 0);
    lcd.print(buffer);
    sprintf(buffer, "OUT%5s", String(tempOut, 1).c_str());
    lcd.setCursor(8, 0);
    lcd.print(buffer);
    sprintf(buffer, "Mn%5s Mx%5s", String(tempMin, 1).c_str(), String(tempMax, 1).c_str());
    lcd.setCursor(0, 1);
    lcd.print(buffer);
}