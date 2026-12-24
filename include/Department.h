/*
 * File    : Department.h
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 24.12.2026
 * Purpose : Declaration of the Department class for managing
 *           users, courses and student enrollments.
 * Source  : ChatGPT-assisted implementation.
 */

#pragma once

#include <vector>
#include <string>

// Forward declarations
class User;
class Course;
class Student;
class Instructor;

class Department {
private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;

public:
    // Constructor and destructor
    explicit Department(std::string name);
    ~Department();

    // Prevent copying to avoid double deletion
    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    // Add users and courses
    void addUser(User* u);
    void addCourse(Course* c);

    // Login and course search
    User* login(std::string user, std::string pass) const;
    Course* findCourse(int courseID) const;

    // Student enrollment and credit calculation
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;

    // Display courses and student results
    void listCourses(const Instructor* owner = nullptr) const;
    void showResults(int id) const;
};