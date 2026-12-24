/*
 * File    : Menu.cpp
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 24.12.2026
 * Purpose : Displaying menu options and reading a valid choice.
 * Source  : ChatGPT-assisted implementation.
 */

#include "Menu.h"
#include "Input.h"
#include <iostream>
#include <stdexcept>

using namespace std;

Menu::Menu(const string& title) : title(title) {}

void Menu::addOption(const string& option) {
    options.push_back(option);
}

// Number the options starting at 1.
void Menu::display() const {
    cout << '\n' << title << '\n';
    for (size_t i = 0; i < options.size(); ++i)
        cout << i + 1 << ". " << options[i] << '\n';
}

// Read a number and check that it matches an option.
int Menu::getChoice() const {
    if (options.empty())
        throw logic_error("Menüde seçenek yok.");

    while (true) {
        int choice = number<int>("Seçiminiz: ");
        if (choice >= 1 && static_cast<size_t>(choice) <= options.size())
            return choice;

        cout << "Geçersiz seçim.\n";
        display();
    }
}
