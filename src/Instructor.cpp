/*
 * File    : Instructor.cpp
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 24.12.2026
 * Purpose : Implementation of the Instructor class and instructor menu.
 */

#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "Input.h"
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "GradingPolicy.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <iostream>
#include <exception>
#include <memory>
#include <stdexcept>

using namespace std;

// Constructor
Instructor::Instructor(int id, string n, string u, string p, string t)
    : User(id, n, u, p), title(t) {}

// Returns the user role
string Instructor::getRole() const {
    return "Instructor";
}

// Displays instructor information
void Instructor::printProperties() const {
    cout << getID() << " " << getName() << " "
         << title << '\n';
}

// Adds an assessment to the selected course
static void addAssessment(Course* course) {
    int type = number<int>("1 Sinav  2 Odev  3 Proje: ");
    string name = readText("Ad: ");
    double weight = number<double>("Agirlik (%): ");
    unique_ptr<Assessment> assessment;

    if (type == 1) {
        double minimum = number<double>("Alt sinir: ");
        assessment = make_unique<Exam>(name, weight, minimum);
    }
    else if (type == 2) {
        double maximum = number<double>("En yuksek puan: ");
        assessment = make_unique<Homework>(name, weight, maximum);
    }
    else if (type == 3) {
        double bonusLimit = number<double>("Bonus limiti: ");
        assessment = make_unique<Project>(name, weight, bonusLimit);
    }
    else
        throw invalid_argument("Gecersiz tur");

    // Transfer ownership only after the course accepts the assessment.
    course->addAssessment(assessment.get());
    assessment.release();
}

// Sets the grading policy for the selected course
static void setGradingPolicy(Course* course) {
    int type = number<int>("1 Harf  2 YT/YZ: ");
    unique_ptr<GradingPolicy> policy;

    if (type == 1)
        policy = make_unique<LetterGrading>();
    else if (type == 2)
        policy = make_unique<PassFailGrading>();
    else
        throw invalid_argument("Gecersiz politika");

    course->setPolicy(policy.get());
    policy.release();
}

// Displays the instructor menu
void Instructor::showMenu(Department& dept) {
    while (true) {
        int op = number<int>(
            "\n1 Derslerim  2 Degerlendirme ekle  3 Politika  4 Not girisini baslat"
            "\n5 Not gir  6 Kesinlestir  7 Liste  8 Cikis\n> "
        );

        try {
            if (op == 8)
                return;

            if (op == 1) {
                dept.listCourses(this);
                continue;
            }

            if (op < 2 || op > 7)
                throw invalid_argument("Gecersiz secim");

            int courseID = number<int>("Ders ID: ");
            Course* course = dept.findCourse(courseID);

            // Only the assigned instructor can access the course.
            if (course->getInstructor() != this)
                throw runtime_error("Bu ders size ait degil");

            if (op == 2)
                addAssessment(course);
            else if (op == 3)
                setGradingPolicy(course);
            else if (op == 4)
                course->startGrading();
            else if (op == 5) {
                int studentID = number<int>("Ogrenci ID: ");
                int index = number<int>("Degerlendirme sirasi (1, 2, ...): ");

                if (index < 1)
                    throw invalid_argument("Gecersiz sira");

                // The menu starts at 1, but course indices start at 0.
                double score = number<double>("Not: ");
                course->enterScore(studentID, index - 1, score);
            }
            else if (op == 6)
                course->finalizeGrades();
            else if (op == 7) {
                course->printGradeList();
                continue;
            }

            cout << "Islem tamamlandi\n";
        }
        catch (const ios_base::failure&) {
            throw;
        }
        catch (const exception& e) {
            cout << e.what() << '\n';
        }
    }
}
