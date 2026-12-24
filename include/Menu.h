/*
 * File    : Menu.h
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 24.12.2026
 * Purpose : Declaration of a reusable console menu.
 * Source  : ChatGPT-assisted implementation.
 */

#pragma once

#include <string>
#include <vector>

class Menu {
private:
    std::string title;
    std::vector<std::string> options;

public:
    explicit Menu(const std::string& title);
    void addOption(const std::string& option);
    void display() const;
    int getChoice() const;
};
