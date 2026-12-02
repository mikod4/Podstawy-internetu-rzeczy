#define LED_RED 6
#define LED_GREEN 5
#define LED_BLUE 3

#define RED_BUTTON 2
#define GREEN_BUTTON 4

#define DEBOUNCE_PERIOD 10UL //czas potrzebny na ustabilizowanie się stanu przycisku

int leds[] = {LED_RED, LED_GREEN, LED_BLUE};
int led_index = 0;

int buttons[] = {RED_BUTTON, GREEN_BUTTON};

void initRGB()
{
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  pinMode(LED_RED, OUTPUT);
  digitalWrite(LED_RED, HIGH);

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

bool isButtonClicked(int button_index)
{
  static int debounced_button_state[] = {HIGH, HIGH};
  static int previous_reading[] = {HIGH, HIGH};
  static unsigned long last_change_time[] = {0UL, 0UL};
  bool isClicked = false;

  int current_reading = digitalRead(buttons[button_index]);

  if (previous_reading[button_index] != current_reading)
  {
    last_change_time[button_index] = millis(); //zapisujemy czas od włączenia płytki, w którym zmienił się stan przycisku
  }

  if (millis() - last_change_time[button_index] > DEBOUNCE_PERIOD) //sprawdzamy czy stan przycisku się ustabilizował
  {
    if (current_reading != debounced_button_state[button_index])
    {
      if (debounced_button_state[button_index] == LOW && current_reading == HIGH) //reagujemy na zwolnienie przycisku
      {
        isClicked = true;
      }
      debounced_button_state[button_index] = current_reading; //zapisujemy ostatni ustabilizowany stan przycisku
    }
  }

  previous_reading[button_index] = current_reading;

  return isClicked;
}

void setup()
{
  initRGB();
  initButtons();
}

void loop()
{
  bool redClicked = isButtonClicked(0);
  bool greenClicked = isButtonClicked(1);

  if (redClicked || greenClicked)
  {
    digitalWrite(leds[led_index], LOW);
    led_index = (led_index + 1) % 3;
    digitalWrite(leds[led_index], HIGH);
  }
}