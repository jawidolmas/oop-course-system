/*
 * File   : Course.cpp
 * Author : Jawid Olmas
 * Date   : 21.12.2026
 * Purpose: Implementation of Course (basic data, enroll, drop).
 */
#include "Course.h"
#include "Student.h"     // needs Student::getUserID()
#include <stdexcept>

Course::Course(int courseID, const std::string& name, int credits,
               int capacity, Instructor* instructor)
    : courseID(courseID), name(name), credits(credits),
      capacity(capacity), instructor(instructor),
      status(CourseStatus::Open) {
    if (credits <= 0)
        throw std::invalid_argument("Credits must be positive.");
    if (capacity <= 0)
        throw std::invalid_argument("Capacity must be positive.");
}

// Course owns its enrollments.
Course::~Course() {
    for (Enrollment* e : enrollments)
        delete e;
}

int Course::getCourseID() const { return courseID; }
const std::string& Course::getName() const { return name; }
int Course::getCredits() const { return credits; }
int Course::getCapacity() const { return capacity; }
Instructor* Course::getInstructor() const { return instructor; }
CourseStatus Course::getStatus() const { return status; }

std::string Course::getStatusName() const {
    switch (status) {
        case CourseStatus::Open:      return "Open";
        case CourseStatus::Grading:   return "Grading";
        case CourseStatus::Finalized: return "Finalized";
    }
    return "Unknown";
}

std::size_t Course::getEnrollmentCount() const { return enrollments.size(); }

const std::vector<Enrollment*>& Course::getEnrollments() const {
    return enrollments;
}

bool Course::isFull() const {
    return static_cast<int>(enrollments.size()) >= capacity;
}

Enrollment* Course::findEnrollment(int studentID) const {
    for (Enrollment* e : enrollments)
        if (e->getStudent()->getUserID() == studentID)
            return e;
    return nullptr;
}

void Course::enroll(Student* s) {
    if (s == nullptr)
        throw std::invalid_argument("Student is null.");
    if (status != CourseStatus::Open)
        throw std::runtime_error("Course is not open for enrollment.");
    if (findEnrollment(s->getUserID()) != nullptr)
        throw std::runtime_error("Student is already enrolled.");
    if (isFull())
        throw std::runtime_error("Course is full.");

    // No assessments exist yet, so the score list starts empty.
    enrollments.push_back(new Enrollment(s, 0));
}

void Course::drop(int studentID) {
    if (status != CourseStatus::Open)
        throw std::runtime_error("Course is not open. Cannot drop.");
    for (std::size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i]->getStudent()->getUserID() == studentID) {
            delete enrollments[i];
            enrollments.erase(enrollments.begin() + i);
            return;
        }
    }
    throw std::runtime_error("Student is not enrolled in this course.");
}
