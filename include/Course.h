/*
 * File   : Course.h
 * Author : Jawid Olmas
 * Date   : 21.12.2026
 * Purpose: A course opened in the semester.
 *          This version: basic data, status, enroll and drop.
 *          Assessments, policy and grading come in the next PR.
 */
#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>
#include "Enrollment.h"

class Student;     // forward declarations (teammates' classes)
class Instructor;

enum class CourseStatus { Open, Grading, Finalized };

class Course {
private:
    int courseID;
    std::string name;
    int credits;
    int capacity;                          // max number of students
    Instructor* instructor;                // not owned
    std::vector<Enrollment*> enrollments;  // owned by Course
    CourseStatus status;

public:
    // Throws std::invalid_argument if credits or capacity <= 0.
    Course(int courseID, const std::string& name, int credits,
           int capacity, Instructor* instructor);
    ~Course();

    // Course owns Enrollment objects, so copying is disabled.
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    int getCourseID() const;
    const std::string& getName() const;
    int getCredits() const;
    int getCapacity() const;
    Instructor* getInstructor() const;
    CourseStatus getStatus() const;
    std::string getStatusName() const;
    std::size_t getEnrollmentCount() const;
    const std::vector<Enrollment*>& getEnrollments() const;
    bool isFull() const;

    // Returns Enrollment of student, or nullptr if not enrolled.
    Enrollment* findEnrollment(int studentID) const;

    // Adds student. Throws std::runtime_error if: course not Open,
    // course full, or student already enrolled. Data unchanged on error.
    // Throws std::invalid_argument if s is null.
    void enroll(Student* s);

    // Removes student. Throws std::runtime_error if: course not Open
    // or student not enrolled.
    void drop(int studentID);
};

#endif
