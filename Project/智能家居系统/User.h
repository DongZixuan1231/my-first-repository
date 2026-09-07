#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
#include <vector>
#include "Device.h"

using namespace std;

// 用户类：组合多态容器
class User {
private:
    string userName;
    vector<Device*> devices;   // 基类指针容器

public:
    User(const string& name);
    ~User();

    void addDevice(Device* device);
    void showAllDevices() const;
    void turnOnAll();
    void turnOffAll();

    size_t getDeviceCount() const;
    string getName() const;
    Device* getDevice(int index) const;
};

#endif