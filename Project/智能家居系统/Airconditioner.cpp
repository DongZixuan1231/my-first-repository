#include "AirConditioner.h"

AirConditioner::AirConditioner(const string& deviceName) : Device(deviceName), temperature(26) {}

void AirConditioner::turnOn() {
    isOn = true;
    temperature = 26;
    cout << " 空调 [" << name << "] 已启动，温度设为 " << temperature << "°C" << endl;
}

void AirConditioner::turnOff() {
    isOn = false;
    cout << " 空调 [" << name << "] 已关闭" << endl;
}

void AirConditioner::showStatus() const {
    cout << " 空调 [" << name << "] 状态：" << (isOn ? "开启" : "关闭");
    if (isOn) cout << "，设定温度：" << temperature << "°C";
    cout << endl;
}

void AirConditioner::setTemperature(int temp) {
    if (temp < 16) temp = 16;
    if (temp > 30) temp = 30;
    temperature = temp;
    if (isOn) {
        cout << " 空调 [" << name << "] 温度已调整为 " << temperature << "°C" << endl;
    }
}

int AirConditioner::getTemperature() const {
    return temperature;
}