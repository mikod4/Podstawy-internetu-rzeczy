#include <LiquidCrystal_I2C.h>
#include <util/atomic.h>

#define LED_RED 6
#define LED_GREEN 5
#define LED_BLUE 3

#define ENCODER1 A2
#define ENCODER2 A3

#define GREEN_BUTTON 4

#define DEBOUNCE 50
#define BRIGHTNESS_STEP 15

LiquidCrystal_I2C lcd(0x27, 16, 2);

enum Screen
{
    SCREEN_MENU,
    SCREEN_BRIGHTNESS
};
Screen screen = SCREEN_MENU;

const uint8_t ledPins[3] = {LED_RED, LED_GREEN, LED_BLUE};
const char *ledNames[3] = {"RED", "GREEN", "BLUE"};
uint8_t brightness[3] = {0, 0, 0};
int selectedLed = 0;

int encoderValue = 0;

void applyLed()
{
    for (int i = 0; i < 3; i++)
        analogWrite(ledPins[i], brightness[i]);
}

void allOff()
{
    for (int i = 0; i < 3; i++)
        brightness[i] = 0;
    applyLed();
}

void printLine(uint8_t row, const char *text)
{
    char buf[17];
    snprintf(buf, sizeof(buf), "%-16s", text);
    lcd.setCursor(0, row);
    lcd.print(buf);
}

void printBrightness()
{
    char line[17];
    snprintf(line, sizeof(line), "%s brightness", ledNames[selectedLed]);
    printLine(0, line);
    snprintf(line, sizeof(line), "%d (%d%%)", brightness[selectedLed], brightness[selectedLed] * 100 / 255);
    printLine(1, line);
}

void openBrightness(int led)
{
    selectedLed = led;
    screen = SCREEN_BRIGHTNESS;
    printBrightness();
}

struct MenuItem
{
    const char *label;
    void (*action)();
};

MenuItem menu[] =
    {
        {"LED RED", []()
         { openBrightness(0); }},
        {"LED GREEN", []()
         { openBrightness(1); }},
        {"LED BLUE", []()
         { openBrightness(2); }},
        {"LED OFF", allOff},
};

const int MENU_SIZE = sizeof(menu) / sizeof(menu[0]);

void printMenu()
{
    char line[17];

    snprintf(line, sizeof(line), ">%s", menu[encoderValue].label);
    printLine(0, line);

    if (encoderValue + 1 < MENU_SIZE)
        snprintf(line, sizeof(line), " %s", menu[encoderValue + 1].label);
    else
        line[0] = '\0';
    printLine(1, line);
}

volatile int encoder1 = HIGH;
volatile int encoder2 = HIGH;
volatile unsigned long encoderTimestamp = 0UL;

volatile int buttonState = HIGH;
volatile unsigned long buttonTimestamp = 0UL;

ISR(PCINT1_vect)
{
    encoder1 = digitalRead(ENCODER1);
    encoder2 = digitalRead(ENCODER2);
    encoderTimestamp = millis();
}

ISR(PCINT2_vect)
{
    buttonState = digitalRead(GREEN_BUTTON);
    buttonTimestamp = millis();
}

unsigned long lastChangeTimestamp = 0UL;
int lastButtonState = HIGH;
unsigned long lastChangeButtonTimestamp = 0UL;

void setup()
{
    pinMode(LED_RED, OUTPUT);
    pinMode(LED_GREEN, OUTPUT);
    pinMode(LED_BLUE, OUTPUT);

    pinMode(ENCODER1, INPUT_PULLUP);
    pinMode(ENCODER2, INPUT_PULLUP);
    pinMode(GREEN_BUTTON, INPUT_PULLUP);

    lcd.init();
    lcd.backlight();
    printMenu();
    applyLed();

    PCICR |= (1 << PCIE1);
    PCMSK1 |= (1 << PCINT10);

    PCICR |= (1 << PCIE2);
    PCMSK2 |= (1 << PCINT20);
}

void loop()
{
    int en1, en2, btn;
    unsigned long timestamp, btnTimestamp;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        en1 = encoder1;
        en2 = encoder2;
        timestamp = encoderTimestamp;
        btn = buttonState;
        btnTimestamp = buttonTimestamp;
    }

    if (en1 == LOW && timestamp - lastChangeTimestamp > DEBOUNCE)
    {
        if (en2 == HIGH)
        {
            if (screen == SCREEN_MENU)
            {
                if (encoderValue < MENU_SIZE - 1)
                    encoderValue++;
                printMenu();
            }
            else
            {
                if (brightness[selectedLed] < 255)
                    brightness[selectedLed] += BRIGHTNESS_STEP;
                applyLed();
                printBrightness();
            }
        }
        else
        {
            if (screen == SCREEN_MENU)
            {
                if (encoderValue > 0)
                    encoderValue--;
                printMenu();
            }
            else
            {
                if (brightness[selectedLed] > 0)
                    brightness[selectedLed] -= BRIGHTNESS_STEP;
                applyLed();
                printBrightness();
            }
        }

        lastChangeTimestamp = timestamp;
    }

    if (btn != lastButtonState && btnTimestamp - lastChangeButtonTimestamp > DEBOUNCE)
    {
        lastChangeButtonTimestamp = btnTimestamp;
        lastButtonState = btn;

        if (btn == LOW)
        {
            if (screen == SCREEN_MENU)
            {
                menu[encoderValue].action();
            }
            else
            {
                screen = SCREEN_MENU;
                printMenu();
            }
        }
    }
}