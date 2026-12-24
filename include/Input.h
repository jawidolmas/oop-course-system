/*
 * File    : Input.h
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 24.12.2026
 * Purpose : Helper functions for reading and validating user input.
 * Source  : ChatGPT-assisted implementation.
 */

#pragma once

#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include <stdexcept>

// Reads a line of text from the user
inline std::string readText(const std::string& prompt) {
    std::cout << prompt;
    std::string line;

    if (!std::getline(std::cin, line))
        throw std::ios_base::failure("EOF");

    return line;
}

// Reads and validates numeric input
template<class T>
T number(const std::string& prompt) {
    while (true) {
        std::istringstream in(readText(prompt));
        T value;
        char extra;

        if ((in >> value) && !(in >> extra) && std::isfinite(value))
            return value;

        std::cout << "Gecersiz sayi.\n";
    }
}