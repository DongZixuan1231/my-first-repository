#ifndef LIGHT_H
#define LIGHT_H

#include "Device.h"

class Light : public Device {
private:
    int brightness;   // 亮度 1~10

public:
    Light(const string& deviceName);

    void turnOn() override;
    void turnOff() override;
    void showStatus() const override;

    void setBrightness(int level);
    int getBrightness() const;
};

#endif