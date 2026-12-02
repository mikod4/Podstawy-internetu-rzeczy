#include <LiquidCrystal_I2C.h>

#define RED_BUTTON 2
#define GREEN_BUTTON 4
#define DEBOUNCE_PERIOD 10

const int IDX_RED = 0;
const int IDX_GREEN = 1;

LiquidCrystal_I2C lcd(0x27, 16, 2);

int buttons[] = {RED_BUTTON, GREEN_BUTTON};

unsigned long total_elapsed_millis = 0UL;
unsigned long run_start_time = 0UL;
bool isTimerRunning = false;

void printDigits(int digits, bool isMillis = false)
{
    if (digits < 10)
        lcd.print("0");
    if (isMillis && digits < 100)
        lcd.print("0");
    lcd.print(digits);
}

void printTime()
{
    unsigned long current_time = total_elapsed_millis;

    if (isTimerRunning)
    {
        current_time += (millis() - run_start_time);
    }

    int hours = current_time / 3600000UL;
    int minutes = (current_time / 60000UL) % 60;
    int seconds = (current_time / 1000UL) % 60;
    int milliseconds = current_time % 1000UL;

    printDigits(hours);
    lcd.print(":");
    printDigits(minutes);
    lcd.print(":");
    printDigits(seconds);
    lcd.print(":");
    printDigits(milliseconds, true);
}

void initButtons()
{
    pinMode(RED_BUTTON, INPUT_PULLUP);
    pinMode(GREEN_BUTTON, INPUT_PULLUP);
}

void updateLCD()
{
    lcd.setCursor(0, 0);
    printTime();
    lcd.print("   ");
}

void initLCD()
{
    lcd.init();
    lcd.backlight();
    updateLCD();
}

void setup()
{
    initButtons();
    initLCD();
}

bool isButtonClicked(int button_index)
{
    static int debounced_state[] = {HIGH, HIGH};
    static int previous_reading[] = {HIGH, HIGH};
    static unsigned long last_change_time[] = {0UL, 0UL};

    bool isClicked = false;
    int current_reading = digitalRead(buttons[button_index]);

    if (previous_reading[button_index] != current_reading)
    {
        last_change_time[button_index] = millis();
    }

    if (millis() - last_change_time[button_index] > DEBOUNCE_PERIOD)
    {
        if (current_reading != debounced_state[button_index])
        {
            if (debounced_state[button_index] == LOW && current_reading == HIGH)
            {
                isClicked = true;
            }
            debounced_state[button_index] = current_reading;
        }
    }

    previous_reading[button_index] = current_reading;
    return isClicked;
}

void cycleTimer()
{
    updateLCD();
}

void resetTimer()
{
    total_elapsed_millis = 0;
    run_start_time = millis();
    updateLCD();
}

void loop()
{
    if (isButtonClicked(IDX_GREEN))
    {
        isTimerRunning = !isTimerRunning;

        if (isTimerRunning)
        {
            run_start_time = millis();
        }
        else
        {
            total_elapsed_millis += (millis() - run_start_time);
            updateLCD();
        }
    }

    if (isButtonClicked(IDX_RED))
    {
        isTimerRunning = false;
        resetTimer();
    }

    if (isTimerRunning)
    {
        cycleTimer();
    }
}