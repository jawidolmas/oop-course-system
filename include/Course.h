/*
 * File   : Course.h
 * Author : Jawid Olmas
 * Date   : 21.12.2026
 * Purpose: A course opened in the semester.
 *          Data, status flow, enroll/drop, assessments, policy,
 *          score entry, finalizing and grade list.
 */
#ifndef COURSE_H
#define COURSE_H

#include <iostream>
#include <string>
#include <vector>
#include "Enrollment.h"

class Student;     // forward declarations (teammates' classes)
class Instructor;
class Assessment;
class GradingPolicy;

enum class CourseStatus { Open, Grading, Finalized };

class Course {
private:
    int courseID;
    std::string name;
    int credits;
    int capacity;                          // max number of students
    Instructor* instructor;                // not owned
    std::vector<Assessment*> assessments;  // owned by Course
    std::vector<Enrollment*> enrollments;  // owned by Course
    GradingPolicy* policy;                 // owned by Course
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
    const std::vector<Assessment*>& getAssessments() const;
    GradingPolicy* getPolicy() const;
    double getTotalWeight() const;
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

    // Adds assessment (Course takes ownership on success).
    // Throws std::runtime_error if: not Open or total weight would
    // exceed 100. Throws std::invalid_argument if a is null.
    // On exception the caller still owns a.
    void addAssessment(Assessment* a);

    // Replaces policy (Course takes ownership on success).
    // Throws std::runtime_error if not Open. Null is invalid.
    void setPolicy(GradingPolicy* p);

    // Open -> Grading. Throws std::runtime_error if: not Open, no policy,
    // or total weight is not exactly 100. Prepares score lists.
    void startGrading();

    // Saves one score (Grading status only). Throws std::runtime_error if:
    // not Grading or student not enrolled. Throws std::out_of_range if
    // index invalid. Throws std::invalid_argument if score is not valid
    // for the assessment. Data unchanged on error.
    void enterScore(int studentID, std::size_t index, double score);

    // Grading -> Finalized. Calculates average and letter grade of every
    // student. Throws std::runtime_error if not Grading.
    void finalizeGrades();

    // Prints scores, averages and letter grades of all students.
    void printGradeList(std::ostream& os = std::cout) const;
};

#endif