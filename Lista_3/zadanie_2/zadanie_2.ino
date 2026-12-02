#include <LiquidCrystal_I2C.h>
#define LED_RED 6
#define LED_GREEN 5
#define LED_BLUE 3

#define RED_BUTTON 2
#define GREEN_BUTTON 4

LiquidCrystal_I2C lcd(0x27, 16, 2);

int leds[] = {LED_RED, LED_GREEN, LED_BLUE};

void initRGB()
{
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  pinMode(LED_RED, OUTPUT);
  digitalWrite(LED_RED, LOW);

  pinMode(LED_GREEN, OUTPUT);
  digitalWrite(LED_GREEN, LOW);

  pinMode(LED_BLUE, OUTPUT);
  digitalWrite(LED_BLUE, LOW);
}

void initButtons()
{
  pinMode(RED_BUTTON, INPUT_PULLUP);
  pinMode(GREEN_BUTTON, INPUT_PULLUP);
}

void blinkLed(int led_index)
{
  const unsigned long blinkChangePeriods[] = {900UL, 1000UL, 1100UL};
  static int ledStates[] = {LOW, LOW, LOW};
  static unsigned long lastBlinkChanges[] = {0UL, 0UL, 0UL};

  if (millis() - lastBlinkChanges[led_index] >= blinkChangePeriods[led_index]) //sprawdzamy czy minął czas migania diody
  {
    if (ledStates[led_index] == HIGH)
    {
      ledStates[led_index] = LOW;
    }
    else
    {
      ledStates[led_index] = HIGH;
    }

    digitalWrite(leds[led_index], ledStates[led_index]);
    lastBlinkChanges[led_index] += blinkChangePeriods[led_index]; //dodajemy czas migania diody, aby rozpocząć następny cykl
  }
}

void setup()
{
  lcd.init();
  lcd.clear();
  lcd.noBacklight();
  initRGB();
  initButtons();

}

void loop()
{
  blinkLed(0); //czerwona
  blinkLed(1); //zielona
  blinkLed(2); //niebieska
}