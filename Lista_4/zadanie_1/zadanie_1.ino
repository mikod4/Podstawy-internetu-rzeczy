#include <LiquidCrystal_I2C.h>

#define RED_BUTTON 2
#define GREEN_BUTTON 4

LiquidCrystal_I2C lcd(0x27, 16, 2);

int buttons[] = {RED_BUTTON, GREEN_BUTTON};

void initButtons()
{
  pinMode(RED_BUTTON, INPUT_PULLUP);
  pinMode(GREEN_BUTTON, INPUT_PULLUP);
}

void initSerial()
{
  Serial.begin(2000000); // tutaj i na wykresie zmieniamy wartość szybkości transmisji (max powinien być około 2 000 000)
  while (!Serial)
  { /* just wait */
  }
}

int readButtonState(int button_index)
{
  if (digitalRead(buttons[button_index]) == LOW)
  {
    return 1;
  }
  return 0;
}

void setup()
{
  initButtons();
  initSerial();
  lcd.init();
  lcd.noBacklight();
  lcd.clear();
}

void loop()
{
  int redState = readButtonState(0);
  int greenState = readButtonState(1);
  
  String str = String("Czerwony:") + redState + String(" Zielony:") + greenState;
  Serial.println(str);
  
  delay(50);
}