#ifndef RGBDIODE_H_
#define RGBDIODE_H_

#include "Arduino.h"

enum RgbColor
{
    BLACK,
    RED,
    GREEN,
    BLUE,
    YELLOW,
    CYAN,
    MAGENTA,
    WHITE
};

class RgbDiode
{
public:
    void init(byte redPin, byte greenPin, byte bluePin);
    void setRgb(byte red, byte green, byte blue);
    void setColor(RgbColor color);
    void setBrightness(byte brightness);
    void off();

    byte getRed() const;
    byte getGreen() const;
    byte getBlue() const;
    byte getBrightness() const;

private:
    void apply();

    byte redPin_;
    byte greenPin_;
    byte bluePin_;

    byte red_;
    byte green_;
    byte blue_;
    byte brightness_;
};

#endif
