#include <RgbDiode.h>

#define LED_RED 6
#define LED_GREEN 5
#define LED_BLUE 3

#define COLOR_PERIOD 1000UL

RgbDiode led;

RgbColor colors[] = {RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA, WHITE, BLACK};
const int COLORS_SIZE = sizeof(colors) / sizeof(colors[0]);

int colorIndex = 0;
unsigned long lastChangeTimestamp = 0UL;

void setup()
{
    led.init(LED_RED, LED_GREEN, LED_BLUE);
    led.setColor(colors[colorIndex]);
}

void loop()
{
    unsigned long timestamp = millis();

    if (timestamp - lastChangeTimestamp >= COLOR_PERIOD)
    {
        lastChangeTimestamp = timestamp;

        colorIndex = (colorIndex + 1) % COLORS_SIZE;
        led.setColor(colors[colorIndex]);
    }
}
