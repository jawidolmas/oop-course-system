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
#include <cstdlib>
#include <string>
#include <exception>

using namespace std;

// Create sample users and courses
void seed(Department& dept) {

    // Create instructors
    Instructor* a = new Instructor(
        1, "Mehmet Yılmaz", "myilmaz", "12345", "Dr."
    );

    dept.addUser(a);

    Instructor* b = new Instructor(
        2, "Can Kaya", "ckaya", "12345", "Prof."
    );

    dept.addUser(b);

    // Create students (name, username)
    const string students[][2] = {
        {"Ali Kaya", "akaya"},
        {"Ayşe Demir", "ademir"},
        {"Ece Can", "ecan"},
        {"Deniz Ak", "dak"},
        {"Elif Yıl", "eyil"}
    };

    for (int i = 0; i < 5; i++) {
        // Lower credit limit for testing
        int maxCredits = (i == 4) ? 5 : 30;

        dept.addUser(new Student(
            1001 + i, students[i][0], students[i][1], "12345", maxCredits
        ));
    }

    // Create courses
    string courses[] = {
        "Nesne Tabanlı Programlama I",
        "Veri Yapıları",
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
            c->addAssessment(new Homework("Ödev", 20, 10));

        c->addAssessment(new Exam("Final", 50, 40));
    }
}

int main() {

#ifdef _WIN32
    // UTF-8 console, so Turkish letters show correctly
    system("chcp 65001 > nul");
#endif

    Department dept("Bilgisayar Mühendisliği");

    seed(dept);

    // Main menu
    while (true) {
        try {
            cout << "\nAna Menü\n";
            cout << "1. Giriş yap\n";
            cout << "2. Dersleri listele\n";
            cout << "3. Çıkış\n";

            int op = number<int>("Seçiminiz: ");

            if (op == 1) {
                // User login
                string user = readText("Kullanıcı adını giriniz: ");
                string pass = readText("Şifreyi giriniz: ");

                User* u = dept.login(user, pass);

                cout << "Hoş geldiniz, "
                     << u->getName()
                     << " (" << (u->getRole() == "Student" ? "Öğrenci" : "Öğretim Elemanı")
                     << ")\n";

                u->printProperties();

                // Display the appropriate user menu
                u->showMenu(dept);
            }

            else if (op == 2) {
                dept.listCourses();
            }

            else if (op == 3) {
                cout << "Program kapatılıyor.\n";
                return 0;
            }

            else {
                cout << "Geçersiz seçim.\n";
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