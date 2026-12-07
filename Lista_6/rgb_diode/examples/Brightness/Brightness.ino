#include <RgbDiode.h>

#define LED_RED 6
#define LED_GREEN 5
#define LED_BLUE 3

#define FADE_PERIOD 30UL
#define BRIGHTNESS_STEP 5

RgbDiode led;

int brightness = 255;
int direction = -1;
unsigned long lastChangeTimestamp = 0UL;

void setup()
{
    led.init(LED_RED, LED_GREEN, LED_BLUE);
    led.setColor(WHITE);
    led.setBrightness(brightness);
}

void loop()
{
    unsigned long timestamp = millis();

    if (timestamp - lastChangeTimestamp >= FADE_PERIOD)
    {
        lastChangeTimestamp = timestamp;

        brightness += direction * BRIGHTNESS_STEP;
        if (brightness <= 0 || brightness >= 255)
        {
            brightness = constrain(brightness, 0, 255);
            direction = -direction;
        }

        led.setBrightness(brightness);
    }
}
