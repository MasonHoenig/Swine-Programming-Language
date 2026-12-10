#include <iostream>
#include <array>
#include <string>
#include <vector>
#include <functional>
#include <exception>
#include <stdexcept>
#include <cstddef>

void CheckBattery(int battery);
void LogScan(int scans);
void Airlock();
void ServerBay();
void Locker();

    int pressure = 101;
    bool doorLocked = true;
    int battery = 100;
    bool hasKeycard = false;
int main() {
    int scans = 0;
    std::cout << "Booting Outpost Terminal..." << std::endl;
    CheckBattery(battery);
    LogScan(scans);
    Airlock();
    return 0;
}
void CheckBattery(int battery){
    if (battery > 70) {
        std::cout << "Suit battery is charged." << std::endl;
    } else if (battery > 30) {
        std::cout << "Suit battery is at medium power." << std::endl;
    } else {
        std::cout << "Warning: Low battery." << std::endl;
    }
}
void LogScan(int scans){
    scans = (scans + 1);
    std::cout << "Total scans logged:" << std::endl;
    std::cout << scans << std::endl;
}
void Airlock() {
        std::cout << "You stand inside the main airlock." << std::endl;
        pressure = (pressure - 15);
        std::cout << "Current cabin pressure:" << std::endl;
        std::cout << pressure << std::endl;
        if (pressure == 101) {
            std::cout << "Cabin pressure is nominal." << std::endl;
        } else if (pressure > 70) {
            std::cout << "Minor pressure drop detected." << std::endl;
        } else {
            std::cout << "Warning: Cabin pressure dropping dangerously low." << std::endl;
        }
{
        std::vector<std::string> _labels;
        std::vector<std::function<void()>> _actions;
        bool _transitioned = false;
            _labels.push_back("Enter the server bay");
            _actions.push_back([&]() { _transitioned = true; ServerBay(); });
            _labels.push_back("Check the supply locker");
            _actions.push_back([&]() { _transitioned = true; Locker(); });
            _labels.push_back("Wait by the hatch");
            _actions.push_back([&]() {});
        while (true) {
            for (size_t i = 0; i < _labels.size(); i++) {
                std::cout << (i + 1) << ": " << _labels[i] << "\n";
            }
            std::cout << "Enter your decision: ";
            std::string input;

            if (!std::getline(std::cin, input)) return;
            int choice = 0;
            try {
                choice = std::stoi(input);
            } catch (const std::exception&) {
                std::cout << "Invalid input. Try again.\n";
            continue;
            }
            if (choice < 1 || choice > (int)_actions.size()) {
                std::cout << "Invalid input. Try again.\n";
                continue;
            }
            _actions[choice - 1]();
            break;
        }
        if (_transitioned) return;
}
        doorLocked = false;
        std::cout << "Airlock hatch unsealed." << std::endl;
}

void ServerBay() {
        int alerts = 2;
        bool patched = false;
        std::cout << "Racks of servers hum in the dark bay." << std::endl;
        pressure = (pressure - 10);
        battery = (battery - 15);
        if (alerts > 0) {
            alerts = (alerts - 1);
            patched = true;
            std::cout << "Applied one security patch. Remaining alerts:" << std::endl;
            std::cout << alerts << std::endl;
        } else {
            std::cout << "No active alerts." << std::endl;
        }
        std::cout << "Updated cabin pressure and suit battery:" << std::endl;
        std::cout << pressure << std::endl;
        std::cout << battery << std::endl;
{
        std::vector<std::string> _labels;
        std::vector<std::function<void()>> _actions;
        bool _transitioned = false;
            _labels.push_back("Return to the airlock");
            _actions.push_back([&]() { _transitioned = true; Airlock(); });
            _labels.push_back("Head to the supply locker");
            _actions.push_back([&]() { _transitioned = true; Locker(); });
        while (true) {
            for (size_t i = 0; i < _labels.size(); i++) {
                std::cout << (i + 1) << ": " << _labels[i] << "\n";
            }
            std::cout << "Enter your decision: ";
            std::string input;

            if (!std::getline(std::cin, input)) return;
            int choice = 0;
            try {
                choice = std::stoi(input);
            } catch (const std::exception&) {
                std::cout << "Invalid input. Try again.\n";
            continue;
            }
            if (choice < 1 || choice > (int)_actions.size()) {
                std::cout << "Invalid input. Try again.\n";
                continue;
            }
            _actions[choice - 1]();
            break;
        }
        if (_transitioned) return;
}
}

void Locker() {
        int spareCells = 1;
        std::cout << "You open the maintenance locker." << std::endl;
        if (spareCells >= 1) {
            battery = (battery + 20);
            std::cout << "Installed spare cell. Suit battery:" << std::endl;
            std::cout << battery << std::endl;
        }
        hasKeycard = true;
        std::cout << "You picked up a master keycard." << std::endl;
        std::cout << hasKeycard << std::endl;
{
        std::vector<std::string> _labels;
        std::vector<std::function<void()>> _actions;
        bool _transitioned = false;
            _labels.push_back("Return to the airlock");
            _actions.push_back([&]() { _transitioned = true; Airlock(); });
            _labels.push_back("Inspect the server bay");
            _actions.push_back([&]() { _transitioned = true; ServerBay(); });
        while (true) {
            for (size_t i = 0; i < _labels.size(); i++) {
                std::cout << (i + 1) << ": " << _labels[i] << "\n";
            }
            std::cout << "Enter your decision: ";
            std::string input;

            if (!std::getline(std::cin, input)) return;
            int choice = 0;
            try {
                choice = std::stoi(input);
            } catch (const std::exception&) {
                std::cout << "Invalid input. Try again.\n";
            continue;
            }
            if (choice < 1 || choice > (int)_actions.size()) {
                std::cout << "Invalid input. Try again.\n";
                continue;
            }
            _actions[choice - 1]();
            break;
        }
        if (_transitioned) return;
}
}

