/*
 * File    : User.h
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 21.12.2026
 * Purpose : Abstract base class for system users.
 */
#pragma once
#include <string>
class Department;
class User {
    int userID;
    std::string name, username, password;
public:
    User(int id, std::string name, std::string username, std::string password);
    virtual ~User();
    int getID() const;
int getUserID() const {
    return getID();
}
    std::string getName() const;
    bool checkAccount(std::string user, std::string pass) const;
    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;
};
