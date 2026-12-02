#include <LiquidCrystal_I2C.h>

#define POTENTIOMETER A0
const float V_REF = 5.0;
const int ADC_LEVELS = 1024;
const unsigned long REFRESH_MS = 100;

LiquidCrystal_I2C lcd(0x27, 16, 2);
unsigned long lastRefresh = 0;

void setup()
{
    lcd.init();
    lcd.backlight();
    lcd.clear();

    Serial.begin(9600);
    while (!Serial)
    { /* just wait */
    }
}

void updateLCD(int adc, float voltage)
{
    lcd.setCursor(0, 0);
    lcd.print("ADC: ");
    lcd.print(adc);
    lcd.print("    ");

    lcd.setCursor(0, 1);
    lcd.print("U: ");
    lcd.print(voltage, 3);
    lcd.print(" V   ");
}

void loop()
{
    unsigned long now = millis();
    if (now - lastRefresh >= REFRESH_MS)
    {
        lastRefresh = now;

        // zadanie 4
        int adc = analogRead(POTENTIOMETER);
        Serial.println(adc);

        float voltage = V_REF / ADC_LEVELS * adc;
        updateLCD(adc, voltage);
    }
}