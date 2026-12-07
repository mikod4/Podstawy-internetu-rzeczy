#include "RgbDiode.h"

void RgbDiode::init(byte redPin, byte greenPin, byte bluePin)
{
    redPin_ = redPin;
    greenPin_ = greenPin;
    bluePin_ = bluePin;

    red_ = 0;
    green_ = 0;
    blue_ = 0;
    brightness_ = 255;

    pinMode(redPin_, OUTPUT);
    pinMode(greenPin_, OUTPUT);
    pinMode(bluePin_, OUTPUT);

    apply();
}

void RgbDiode::setRgb(byte red, byte green, byte blue)
{
    red_ = red;
    green_ = green;
    blue_ = blue;
    apply();
}

void RgbDiode::setColor(RgbColor color)
{
    switch (color)
    {
    case RED:
        setRgb(255, 0, 0);
        break;
    case GREEN:
        setRgb(0, 255, 0);
        break;
    case BLUE:
        setRgb(0, 0, 255);
        break;
    case YELLOW:
        setRgb(255, 255, 0);
        break;
    case CYAN:
        setRgb(0, 255, 255);
        break;
    case MAGENTA:
        setRgb(255, 0, 255);
        break;
    case WHITE:
        setRgb(255, 255, 255);
        break;
    case BLACK:
    default:
        setRgb(0, 0, 0);
        break;
    }
}

void RgbDiode::setBrightness(byte brightness)
{
    brightness_ = brightness;
    apply();
}

void RgbDiode::off()
{
    setColor(BLACK);
}

byte RgbDiode::getRed() const { return red_; }
byte RgbDiode::getGreen() const { return green_; }
byte RgbDiode::getBlue() const { return blue_; }
byte RgbDiode::getBrightness() const { return brightness_; }

void RgbDiode::apply()
{
    writePin(redPin_, (unsigned int)red_ * brightness_ / 255);
    writePin(greenPin_, (unsigned int)green_ * brightness_ / 255);
    writePin(bluePin_, (unsigned int)blue_ * brightness_ / 255);
}

void RgbDiode::writePin(byte pin, byte value)
{
    analogWrite(pin, value);
}
