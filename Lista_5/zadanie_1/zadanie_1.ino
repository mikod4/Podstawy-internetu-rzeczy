#include <LiquidCrystal_I2C.h>

#define LED_RED 6
#define LED_BLUE 3
#define ENCODER1 A2
#define ENCODER2 A3

int previousE1 = -1;
int previousE2 = -1;

#define DEBOUNCING_PERIOD 2
unsigned long lastChangeTimestamp = 0UL;

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup()
{
    Serial.begin(115200);
    pinMode(LED_RED, OUTPUT);
    pinMode(LED_BLUE, OUTPUT);
    pinMode(ENCODER1, INPUT_PULLUP);
    pinMode(ENCODER2, INPUT_PULLUP);

    lcd.init();
    lcd.noBacklight();
    lcd.clear();
}

void loop()
{
    int E1 = digitalRead(ENCODER1);
    int E2 = digitalRead(ENCODER2);

    unsigned long timestamp = millis();
    if ((E1 != previousE1 || E2 != previousE2) && timestamp > lastChangeTimestamp + DEBOUNCING_PERIOD)
    {
        digitalWrite(LED_RED, E1);
        digitalWrite(LED_BLUE, E2);

        Serial.print("ENCODER1 = ");
        Serial.print(E1);
        Serial.print(" ENCODER2 = ");
        Serial.println(E2);

        previousE1 = E1;
        previousE2 = E2;
        lastChangeTimestamp = timestamp;
    }
}