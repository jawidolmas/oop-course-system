/*
 * File    : Student.h
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 22.12.2026
 * Purpose : Declaration of the Student class derived from User.
 */

#pragma once
#include "User.h"

class Student : public User {
private:
    int maxCredits;

public:
    Student(int id, std::string name, std::string user,
            std::string pass, int maxCredits = 30);

    int getMaxCredits() const { return maxCredits; }

    std::string getRole() const override;
    void printProperties() const override;
    void showMenu(Department& dept) override;
};