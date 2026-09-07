#include "Light.h"

Light::Light(const string& deviceName) : Device(deviceName), brightness(0) {}

void Light::turnOn() {
    isOn = true;
    brightness = 0;
    cout << " 电灯 [" << name << "] 已开启，亮度设为 " << brightness << endl;
}

void Light::turnOff() {
    isOn = false;
    cout << " 电灯 [" << name << "] 已关闭" << endl;
}

void Light::showStatus() const {
    cout << " 电灯 [" << name << "] 状态：" << (isOn ? "开启" : "关闭");
    if (isOn) cout << "，亮度等级：" << brightness;
    cout << endl;
}

void Light::setBrightness(int level) {
    if (level < 1) level = 1;
    if (level > 10) level = 10;
    brightness = level;
    if (isOn) {
        cout << " 电灯 [" << name << "] 亮度已调整为 " << brightness << endl;
    }
}

int Light::getBrightness() const {
    return brightness;
}