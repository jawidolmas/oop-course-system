/*
 * File    : Department.cpp
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 24.12.2026
 * Purpose : Implementation of the Department class.
 * Source  : ChatGPT-assisted implementation.
 */

#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Course.h"
#include "Enrollment.h"

#include <iostream>
#include <stdexcept>
#include <memory>
#include <iomanip>

using namespace std;

// Constructor
Department::Department(string n) : name(n) {}

// Delete courses before users
Department::~Department() {
    for (auto c : courses)
        delete c;

    for (auto u : users)
        delete u;
}

// Add a new user
void Department::addUser(User* u) {
    if (!u)
        throw invalid_argument("Bos kullanici");

    for (auto old : users) {
        if (old == u)
            throw invalid_argument("Kayitli kullanici");
    }

    unique_ptr<User> guard(u);

    // Check for duplicate user IDs
    for (auto old : users) {
        if (old->getID() == u->getID())
            throw invalid_argument("Ayni kullanici ID");
    }

    users.push_back(u);
    guard.release();
}

// Add a new course
void Department::addCourse(Course* c) {
    if (!c)
        throw invalid_argument("Bos ders");

    for (auto old : courses) {
        if (old == c)
            throw invalid_argument("Kayitli ders");
    }

    unique_ptr<Course> guard(c);

    // Check for duplicate course IDs
    for (auto old : courses) {
        if (old->getCourseID() == c->getCourseID())
            throw invalid_argument("Ayni ders ID");
    }

    courses.push_back(c);
    guard.release();
}

// Check username and password
User* Department::login(string user, string pass) const {
    for (auto u : users) {
        if (u->checkAccount(user, pass))
            return u;
    }

    throw runtime_error("Kullanici adi veya sifre hatali");
}

// Find a course by its ID
Course* Department::findCourse(int id) const {
    for (auto c : courses) {
        if (c->getCourseID() == id)
            return c;
    }

    throw runtime_error("Ders bulunamadi");
}

// Calculate total credits of a student
int Department::totalCredits(int id) const {
    int sum = 0;

    for (auto c : courses) {
        if (c->findEnrollment(id) != nullptr)
            sum += c->getCredits();
    }

    return sum;
}

// Enroll a student in a course
void Department::enroll(Student* s, int id) {
    if (!s)
        throw invalid_argument("Ogrenci yok");

    Course* c = findCourse(id);

    // Check the student's credit limit
    int currentCredits = totalCredits(s->getID());

    if (c->getCredits() > s->getMaxCredits() - currentCredits)
        throw runtime_error("Kredi siniri asildi");

    c->enroll(s);
}

// Display all courses or instructor's own courses
void Department::listCourses(const Instructor* owner) const {
    cout << name << '\n';

    for (auto c : courses) {
        if (!owner || c->getInstructor() == owner) {
            cout << c->getCourseID() << " "
                 << c->getName() << " ("
                 << c->getCredits() << " kredi) "
                 << c->getStatusName() << '\n';
        }
    }
}

// Display enrolled courses and grades
void Department::showResults(int id) const {
    bool found = false;

    for (auto c : courses) {
        Enrollment* e = c->findEnrollment(id);

        if (e != nullptr) {
            found = true;

            cout << "\nDers: " << c->getName() << '\n';
            cout << "Kredi: " << c->getCredits() << '\n';
            cout << "Durum: " << c->getStatusName() << '\n';

            cout << fixed << setprecision(2);

            // Display assessment scores
            const vector<double>& scores = e->getScores();

            for (size_t i = 0; i < scores.size(); i++) {
                cout << "Not " << i + 1
                     << ": " << scores[i] << '\n';
            }

            // Display final results
            if (c->getStatus() == CourseStatus::Finalized) {
                cout << "Ortalama: "
                     << e->getAverage() << '\n';

                cout << "Harf notu: "
                     << e->getLetterGrade() << '\n';
            }
            else {
                cout << "Notlar henuz kesinlesmedi.\n";
            }
        }
    }

    if (!found)
        cout << "Kayitli ders bulunamadi.\n";

    cout << "Toplam kredi: " << totalCredits(id) << '\n';
}