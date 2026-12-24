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
#include "Menu.h"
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
    cout << getUserID() << " " << getName() << " "
         << title << '\n';
}

// Adds an assessment to the selected course
static void promptAssessment(Course* course) {
    int type = number<int>("1. Sınav  2. Ödev  3. Proje: ");
    string name = readText("Ad: ");
    double weight = number<double>("Ağırlık (%): ");
    unique_ptr<Assessment> assessment;

    if (type == 1) {
        double minimum = number<double>("Alt sınır: ");
        assessment = make_unique<Exam>(name, weight, minimum);
    }
    else if (type == 2) {
        double maximum = number<double>("En yüksek puan: ");
        assessment = make_unique<Homework>(name, weight, maximum);
    }
    else if (type == 3) {
        double bonusLimit = number<double>("Bonus limiti: ");
        assessment = make_unique<Project>(name, weight, bonusLimit);
    }
    else
        throw invalid_argument("Geçersiz tür.");

    // Transfer ownership only after the course accepts the assessment.
    course->addAssessment(assessment.get());
    assessment.release();
}

// Sets the grading policy for the selected course
static void promptPolicy(Course* course) {
    int type = number<int>("1. Harf notu  2. YT/YZ: ");
    unique_ptr<GradingPolicy> policy;

    if (type == 1)
        policy = make_unique<LetterGrading>();
    else if (type == 2)
        policy = make_unique<PassFailGrading>();
    else
        throw invalid_argument("Geçersiz politika.");

    course->setPolicy(policy.get());
    policy.release();
}

// Displays the instructor menu
void Instructor::showMenu(Department& dept) {
    Menu instructorMenu("Öğretim Elemanı Menüsü");
    instructorMenu.addOption("Derslerimi göster");
    instructorMenu.addOption("Değerlendirme ekle");
    instructorMenu.addOption("Notlandırma politikasını değiştir");
    instructorMenu.addOption("Not girişini başlat");
    instructorMenu.addOption("Not gir");
    instructorMenu.addOption("Notları kesinleştir");
    instructorMenu.addOption("Not listesini göster");
    instructorMenu.addOption("Oturumu kapat");

    while (true) {
        instructorMenu.display();
        int op = instructorMenu.getChoice();

        try {
            if (op == 8)
                return;

            if (op == 1) {
                dept.listCourses(this);
                continue;
            }

            int courseID = number<int>("Ders kimliği: ");
            Course* course = dept.findCourse(courseID);

            // Only the assigned instructor can access the course.
            if (course->getInstructor() != this)
                throw runtime_error("Bu ders size ait değil.");

            if (op == 2)
                promptAssessment(course);
            else if (op == 3)
                promptPolicy(course);
            else if (op == 4)
                course->startGrading();
            else if (op == 5) {
                int studentID = number<int>("Öğrenci numarası: ");
                // Show the order of the assessments
                const auto& items = course->getAssessments();
                for (size_t i = 0; i < items.size(); i++)
                    cout << i + 1 << ". " << items[i]->getName() << '\n';

                int index = number<int>("Değerlendirme sırası: ");

                if (index < 1)
                    throw invalid_argument("Geçersiz sıra.");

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

            cout << "İşlem tamamlandı.\n";
        }
        catch (const ios_base::failure&) {
            throw;
        }
        catch (const exception& e) {
            cout << e.what() << '\n';
        }
    }
}
