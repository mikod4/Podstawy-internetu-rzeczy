#include <RgbDiode.h>

#define LED_RED 6
#define LED_GREEN 5
#define LED_BLUE 3

#define COLOR_PERIOD 1000UL

RgbDiode led;

uint8_t rgbColors[][3] =
    {
        {255, 80, 0},
        {128, 0, 255},
        {255, 20, 100},
        {0, 128, 64},
};
const int RGB_COLORS_SIZE = sizeof(rgbColors) / sizeof(rgbColors[0]);

int colorIndex = 0;
unsigned long lastChangeTimestamp = 0UL;

void showColor(int index)
{
    led.setRgb(rgbColors[index][0], rgbColors[index][1], rgbColors[index][2]);
}

void setup()
{
    led.init(LED_RED, LED_GREEN, LED_BLUE);
    showColor(colorIndex);
}

void loop()
{
    unsigned long timestamp = millis();

    if (timestamp - lastChangeTimestamp >= COLOR_PERIOD)
    {
        lastChangeTimestamp = timestamp;

        colorIndex = (colorIndex + 1) % RGB_COLORS_SIZE;
        showColor(colorIndex);
    }
}
