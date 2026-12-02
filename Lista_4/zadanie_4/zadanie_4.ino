#define POTENTIOMETER A0

const unsigned long SAMPLE_MS = 10;
unsigned long lastSample = 0;

void setup()
{
    Serial.begin(115200);
    while (!Serial)
    { /* just wait */
    }
}

void loop()
{
    unsigned long now = millis();
    if (now - lastSample >= SAMPLE_MS)
    {
        lastSample = now;

        int adc = analogRead(POTENTIOMETER);
        Serial.println(adc);
    }
}