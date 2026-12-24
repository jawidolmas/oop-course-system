/*
 * File    : User.cpp
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 21.12.2026
 * Purpose : Implementation of the User class.
 */

#include "User.h"
using namespace std;
User::User(int id, string n, string u, string p)
    : userID(id), name(n), username(u), password(p) {}
User::~User() = default;
int User::getUserID() const { return userID; }
string User::getName() const { return name; }
// Both fields must match the same account.
bool User::checkAccount(string user, string pass) const {
    return username == user && password == pass;
}
