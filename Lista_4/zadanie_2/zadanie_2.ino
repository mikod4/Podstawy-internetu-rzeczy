#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define LED_RED 6
#define LED_GREEN 5
#define LED_BLUE 3

int leds[] = {LED_RED, LED_GREEN, LED_BLUE};

void initRGB()
{
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  pinMode(LED_RED, OUTPUT);
  analogWrite(LED_RED, 0);

  pinMode(LED_GREEN, OUTPUT);
  analogWrite(LED_GREEN, 0);

  pinMode(LED_BLUE, OUTPUT);
  analogWrite(LED_BLUE, 0);
}

void initSerial()
{
  Serial.begin(9600);
  while (!Serial)
  { /* just wait */
  }
}

bool isNumber(String text)
{
  if (text.length() > 3) //wartość jasności może mieć max 3 znaki np. 100
  {
    return false;
  }

  for (int i = 0; i < text.length(); i++)
  {
    if (!isDigit(text.charAt(i)))
    {
      return false;
    }
  }
  
  return true;
}

bool parseArguments(String arguments, int brightness[])
{
  for (int i = 0; i < 3; i++)
  {
    arguments.trim();
    int spaceIndex = arguments.indexOf(' ');
    String value;

    if (i < 2)
    {
      if (spaceIndex == -1) //podano za mało argumentów
      {
        return false;
      }
      value = arguments.substring(0, spaceIndex); //analizujemy pojedynczą wartość jasnośći
      arguments = arguments.substring(spaceIndex + 1); //w argumentach zachowujemy resztę wartośći jasności
    }
    
    else
    {
      if (spaceIndex != -1) //podano za dużo argumentów
      {
        return false;
      }
      value = arguments;
    }

    if (!isNumber(value))
    {
      return false;
    }

    int number = value.toInt();
    
    if (number > 255)
    {
      return false;
    }
    
    brightness[i] = number;
  }
  
  return true;
}

void setLeds(int brightness[])
{
  for (int i = 0; i < 3; i++)
  {
    analogWrite(leds[i], brightness[i]);
  }
}

void setup()
{
  initRGB();
  initSerial();
  lcd.init();
  lcd.noBacklight();
  lcd.clear();

  Serial.println("Użyj komendy np. rgb 100 100 100");
}

void loop() //np. rgb 100 100 100
{
  if (Serial.available() > 0)
  {
    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toLowerCase();

    if (command.startsWith("rgb "))
    {
      int brightness[3];

      if (parseArguments(command.substring(4), brightness))
      {
        setLeds(brightness);
        Serial.println(String("LED R=") + brightness[0] + " G=" + brightness[1] + " B=" + brightness[2]);
      }
      else
      {
        Serial.println("Bad arguments");
      }
    }
    else
    {
      Serial.println(String("Unknown command '") + command + "':" + " Użyj komendy np. rgb 100 100 100");
    }
  }
}