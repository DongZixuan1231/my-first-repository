#ifndef DEVICE_H
#define DEVICE_H

#include <iostream>
#include <string>
using namespace std;

// 基类：所有设备的抽象
class Device {
protected:
    string name;   // 设备名称
    bool isOn;     // 开关状态

public:
    Device(const string& deviceName);
    virtual ~Device() = default;

    // 纯虚函数，强迫派生类实现
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;

    // 普通虚函数，派生类可重写
    virtual void showStatus() const;

    string getName() const;
    bool getStatus() const;
};

#endif