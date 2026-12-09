#include <iostream>
#include <array>
#include <string>
#include <vector>
#include <functional>
#include <exception>
#include <stdexcept>
#include <cstddef>

// Forward declarations
void CheckHealth(int health);
void FindGold(int gold);
void Village();
void Forest();
void Cave();

int main() {
    int health = 80;
    int gold = 0;
    bool hasSword = false;
    std::cout << "Welcome to the adventure!" << std::endl;
    CheckHealth(health);
    FindGold(gold);
    Village();
    return 0;
}
void CheckHealth(int health){
    std::cout << "Checking your health..." << std::endl;
    if (health > 75) {
        std::cout << "You are in good condition." << std::endl;
    } else if (health > 40) {
        std::cout << "You are getting tired." << std::endl;
    } else {
        std::cout << "You need to find some healing." << std::endl;
    }
}
void FindGold(int gold){
    gold = (gold + 25);
    std::cout << "You found gold!" << std::endl;
    std::cout << gold << std::endl;
}
void Village() {
        int supplies = 10;
        std::cout << "You arrive at a small village." << std::endl;
{
        std::vector<std::string> _labels;
        std::vector<std::function<void()>> _actions;
        bool _transitioned = false;
            _labels.push_back("Visit the forest");
            _actions.push_back([&]() { _transitioned = true; Forest(); });
            _labels.push_back("Enter the cave");
            _actions.push_back([&]() { _transitioned = true; Cave(); });
            _labels.push_back("Rest at the village");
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
        supplies = (supplies + 5);
        std::cout << "Your supplies have increased." << std::endl;
}

void Forest() {
        int wood = 0;
        bool hasSword = false;
        std::cout << "You enter a dark forest." << std::endl;
        wood = (wood + 10);
        if (wood >= 10) {
            std::cout << "You collected enough wood to build a campfire." << std::endl;
        }
{
        std::vector<std::string> _labels;
        std::vector<std::function<void()>> _actions;
        bool _transitioned = false;
            _labels.push_back("Return to the village");
            _actions.push_back([&]() { _transitioned = true; Village(); });
            _labels.push_back("Continue into the cave");
            _actions.push_back([&]() { _transitioned = true; Cave(); });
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

void Cave() {
        int monsterHealth = 50;
        int damage = 20;
        bool hasSword = true;
        std::cout << "You enter a dangerous cave." << std::endl;
        if (hasSword == true) {
            monsterHealth = (monsterHealth - damage);
            std::cout << "You attack the monster!" << std::endl;
            std::cout << monsterHealth << std::endl;
            if (monsterHealth <= 0) {
                std::cout << "You defeated the monster!" << std::endl;
            }
        } else {
            std::cout << "You don't have a weapon. You run away!" << std::endl;
        }
{
        std::vector<std::string> _labels;
        std::vector<std::function<void()>> _actions;
        bool _transitioned = false;
            _labels.push_back("Return to the village");
            _actions.push_back([&]() { _transitioned = true; Village(); });
            _labels.push_back("Return to the forest");
            _actions.push_back([&]() { _transitioned = true; Forest(); });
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

