#include "Device.h"

Device::Device(const string& deviceName) : name(deviceName), isOn(false) {}

void Device::showStatus() const {
    cout << "设备 [" << name << "] 状态：" << (isOn ? "开启" : "关闭") << endl;
}

string Device::getName() const {
    return name;
}

bool Device::getStatus() const {
    return isOn;
}