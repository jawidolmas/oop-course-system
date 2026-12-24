/*
 * File    : Student.cpp
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 22.12.2026
 * Purpose : Implementation of the Student class and student menu.
 */

#include "Student.h"
#include "Department.h"
#include "Course.h"
#include "Input.h"
#include "Menu.h"
#include <iostream>
#include <exception>

using namespace std;

// Constructor
Student::Student(int id, string n, string u, string p, int limit)
    : User(id, n, u, p), maxCredits(limit) {}

// Returns the user role
string Student::getRole() const {
    return "Student";
}

// Displays student information
void Student::printProperties() const {
    cout << getUserID() << " " << getName() << " | En fazla kredi: "
         << maxCredits << '\n';
}

// Displays the student menu
void Student::showMenu(Department& dept) {
    Menu studentMenu("Öğrenci Menüsü");
    studentMenu.addOption("Dersleri listele");
    studentMenu.addOption("Derse kaydol");
    studentMenu.addOption("Dersi bırak");
    studentMenu.addOption("Derslerimi ve notlarımı göster");
    studentMenu.addOption("Oturumu kapat");

    while (true) {
        studentMenu.display();
        int op = studentMenu.getChoice();

        try {
            if (op == 5)
                return;

            if (op == 1)
                dept.listCourses();

            else if (op == 4)
                dept.showResults(getUserID());

            else if (op == 2 || op == 3) {
                int id = number<int>("Ders kimliği: ");

                // Enroll in or drop a course
                if (op == 2)
                    dept.enroll(this, id);
                else {
                    dept.findCourse(id)->drop(getUserID());
                    cout << "Ders bırakıldı.\n";
                }

                // Display total credits
                cout << "Toplam kredi: "
                     << dept.totalCredits(getUserID())
                     << "/" << maxCredits << '\n';
            }
        }
        catch (const ios_base::failure&) {
            throw;
        }
        catch (const exception& e) {
            cout << e.what() << '\n';
        }
    }
}
