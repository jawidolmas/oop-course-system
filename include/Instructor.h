/*
 * File    : Instructor.h
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 22.12.2026
 * Purpose : Declaration of the Instructor class derived from User.
 */

#pragma once
#include "User.h"

class Instructor : public User {
private:
    std::string title;

public:
    Instructor(int id, std::string name, std::string user,
               std::string pass, std::string title);

    std::string getTitle() const { return title; }

    std::string getRole() const override;
    void printProperties() const override;
    void showMenu(Department& dept) override;
};
