/*
 * File    : main.cpp
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 24.12.2026
 * Purpose : Creating sample data and managing the main menu.
 * Source  : ChatGPT-assisted implementation.
 */

#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Input.h"

#include <iostream>
#include <string>
#include <exception>

using namespace std;

// Create sample users and courses
void seed(Department& dept) {

    // Create instructors
    Instructor* a = new Instructor(
        1, "Ayse Demir", "h1", "1234", "Dr."
    );

    dept.addUser(a);

    Instructor* b = new Instructor(
        2, "Can Kaya", "h2", "1234", "Prof."
    );

    dept.addUser(b);

    // Create students
    string names[] = {
        "Ali Kaya",
        "Ece Can",
        "Deniz Ak",
        "Arda Oz",
        "Elif Yil"
    };

    for (int i = 0; i < 5; i++) {
        int maxCredits = 30;

        // Lower credit limit for testing
        if (i == 4)
            maxCredits = 5;

        dept.addUser(new Student(
            1001 + i,
            names[i],
            "s" + to_string(i + 1),
            "1234",
            maxCredits
        ));
    }

    // Create courses
    string courses[] = {
        "OOP",
        "Veri Yapilari",
        "Matematik",
        "Fizik"
    };

    for (int i = 0; i < 4; i++) {
        int capacity = 5;

        // Smaller capacity for testing
        if (i == 1)
            capacity = 1;

        Instructor* instructor;

        if (i < 2)
            instructor = a;
        else
            instructor = b;

        Course* c = new Course(
            101 + i,
            courses[i],
            4,
            capacity,
            instructor
        );

        dept.addCourse(c);

        // Set grading policy
        if (i == 2)
            c->setPolicy(new PassFailGrading());
        else
            c->setPolicy(new LetterGrading());

        // Add assessments
        c->addAssessment(new Exam("Vize", 30, 0));

        if (i == 2)
            c->addAssessment(new Project("Proje", 20, 10));
        else
            c->addAssessment(new Homework("Odev", 20, 10));

        c->addAssessment(new Exam("Final", 50, 40));
    }
}

int main() {

    Department dept("Bilgisayar Muhendisligi");

    seed(dept);

    // Main menu
    while (true) {
        try {
            cout << "\n===== ANA MENU =====\n";
            cout << "1. Giris yap\n";
            cout << "2. Dersleri listele\n";
            cout << "3. Cikis\n";

            int op = number<int>("Seciminiz: ");

            if (op == 1) {
                // User login
                string user = readText("Kullanici adi: ");
                string pass = readText("Sifre: ");

                User* u = dept.login(user, pass);

                cout << "Hos geldiniz, "
                     << u->getName()
                     << " (" << u->getRole() << ")\n";

                // Display the appropriate user menu
                u->showMenu(dept);
            }

            else if (op == 2) {
                dept.listCourses();
            }

            else if (op == 3) {
                cout << "Program kapatiliyor.\n";
                return 0;
            }

            else {
                cout << "Gecersiz secim.\n";
            }
        }
        catch (const ios_base::failure&) {
            return 0;
        }
        catch (const exception& e) {
            cout << e.what() << '\n';
        }
    }
}