#ifndef AIRCONDITIONER_H
#define AIRCONDITIONER_H

#include "Device.h"

class AirConditioner : public Device {
private:
    int temperature;   // 16~30 °C

public:
    AirConditioner(const string& deviceName);

    void turnOn() override;
    void turnOff() override;
    void showStatus() const override;

    void setTemperature(int temp);
    int getTemperature() const;
};

#endif