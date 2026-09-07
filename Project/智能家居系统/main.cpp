#include <iostream>
#include <string>
#include <limits>
#include <windows.h>
#include "User.h"
#include "Light.h"
#include "AirConditioner.h"

using namespace std;

// 清空输入缓冲区
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// 显示菜单
void showMenu() {
    cout << "     智能家居控制系统 V1.0    " << endl;
    cout << "  1. 添加电灯                    " << endl;
    cout << "  2. 添加空调                   " << endl;
    cout << "  3. 查看所有设备状态            " << endl;
    cout << "  4. 一键开启所有设备            " << endl;
    cout << "  5. 一键关闭所有设备            " << endl;
    cout << "  6. 调节设备参数 (亮度/温度)    " << endl;
    cout << "  0. 退出系统                   " << endl;
    cout << "请选择操作（0-5）：";
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    string userName;
    cout << "请输入您的名字：";
    getline(cin, userName);
    if (userName.empty()) userName = "主人";

    User currentUser(userName);
    cout << "欢迎来到智能家居系统，" << currentUser.getName() << "！" << endl;

    int choice = -1;
    string deviceName;

    while (choice != 0) {
        showMenu();
        cin >> choice;

        if (cin.fail()) {
            cout << " 输入无效，请输入数字 0-6。" << endl;
            clearInput();
            continue;
        }

        switch (choice) {
            case 1: {
                cout << "请输入电灯名称（如：客厅灯）：";
                cin.ignore();
                getline(cin, deviceName);
                if (deviceName.empty()) deviceName = "未命名灯";
                Device* newLight = new Light(deviceName);
                currentUser.addDevice(newLight);
                break;
            }
            case 2: {
                cout << "请输入空调名称（如：卧室空调）：";
                cin.ignore();
                getline(cin, deviceName);
                if (deviceName.empty()) deviceName = "未命名空调";
                Device* newAC = new AirConditioner(deviceName);
                currentUser.addDevice(newAC);
                break;
            }
            case 3:
                currentUser.showAllDevices();
                break;
            case 4:
                currentUser.turnOnAll();
                break;
            case 5:
                currentUser.turnOffAll();
                break;
            case 6: 
            {   // 调节设备参数
                if (currentUser.getDeviceCount() == 0) {
                    cout << " 没有设备可调节，请先添加设备。" << endl;
                    break;
                }

                // 1. 列出所有设备供用户选择
                cout << "请选择要调节的设备：" << endl;
                for (size_t i = 0; i < currentUser.getDeviceCount(); ++i) {
                    Device* d = currentUser.getDevice(i);
                    cout << "  " << (i + 1) << ". " << d->getName() 
                         << " (" << (d->getStatus() ? "开启" : "关闭") << ")" << endl;
                }

                int idx;
                cout << "请输入设备编号 (1-" << currentUser.getDeviceCount() << "): ";
                cin >> idx;

                if (cin.fail() || idx < 1 || idx > (int)currentUser.getDeviceCount()) {
                    cout << " 无效编号。" << endl;
                    clearInput();
                    break;
                }

                Device* selected = currentUser.getDevice(idx - 1);
                if (selected == nullptr) {
                    cout << " 设备不存在。" << endl;
                    break;
                }

                // 2. 尝试转换为电灯类型（dynamic_cast）
                Light* light = dynamic_cast<Light*>(selected);
                if (light != nullptr) {
                    int brightness;
                    cout << "请输入新的亮度等级 (1-10，当前为 " << light->getBrightness() << "): ";
                    cin >> brightness;
                    if (cin.fail()) {
                        cout << " 输入无效，请输入数字。" << endl;
                        clearInput();
                        break;
                    }
                    light->setBrightness(brightness);
                    break;
                }

                // 3. 尝试转换为空调类型（dynamic_cast）
                AirConditioner* ac = dynamic_cast<AirConditioner*>(selected);
                if (ac != nullptr) {
                    int temp;
                    cout << "请输入新的温度 (16-30，当前为 " << ac->getTemperature() << "°C): ";
                    cin >> temp;
                    if (cin.fail()) {
                        cout << " 输入无效，请输入数字。" << endl;
                        clearInput();
                        break;
                    }
                    ac->setTemperature(temp);
                    break;
                }

                cout << " 未知设备类型，无法调节。" << endl;
                break;
            }
            case 0:
                cout << " 正在退出系统，感谢使用！" << endl;
                break;
            default:
                cout << " 无效选项，请重新输入（0-6）。" << endl;
                break;
        }
    }

    return 0;
}