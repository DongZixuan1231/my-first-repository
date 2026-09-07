#include "User.h"

User::User(const string& name) : userName(name) {
    cout << " 用户 [" << userName << "] 已创建" << endl;
}

User::~User() {
    for (auto device : devices) {
        delete device;
    }
    devices.clear();
    cout << " 用户 [" << userName << "] 已销毁，所有设备已释放" << endl;
}

void User::addDevice(Device* device) {
    if (device) {
        devices.push_back(device);
        cout << " 已添加设备 [" << device->getName() << "] 到用户 [" << userName << "]" << endl;
    }
}

void User::showAllDevices() const {
    if (devices.empty()) {
        cout << " 当前没有任何设备，请先添加。" << endl;
        return;
    }
    cout << "========== " << userName << " 的设备列表 ==========" << endl;
    for (const auto& device : devices) {
        device->showStatus();   // 多态调用
    }
    cout << "============================================" << endl;
}

void User::turnOnAll() {
    if (devices.empty()) {
        cout << " 没有设备可开启。" << endl;
        return;
    }
    cout << " 正在一键开启所有设备..." << endl;
    for (const auto& device : devices) {
        device->turnOn();
    }
}

void User::turnOffAll() {
    if (devices.empty()) {
        cout << " 没有设备可关闭。" << endl;
        return;
    }
    cout << " 正在一键关闭所有设备..." << endl;
    for (const auto& device : devices) {
        device->turnOff();
    }
}

size_t User::getDeviceCount() const {
    return devices.size();
}

string User::getName() const {
    return userName;
}

Device* User::getDevice(int index) const {
    if (index >= 0 && index < (int)devices.size()) {
        return devices[index];
    }
    return nullptr;
}