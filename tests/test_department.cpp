/*
 * File    : test_department.cpp
 * Author  : Reihaneh Khakpour Samartouei
 * Date    : 24.12.2026
 * Purpose : Testing login, course enrollment and credit limits.
 * Source  : ChatGPT-assisted implementation.
 */

#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"

#include <cassert>
#include <iostream>
#include <type_traits>
#include <stdexcept>

using namespace std;

// Check if an invalid operation throws an exception
template<class F>
void rejected(F action) {
    try {
        action();
    }
    catch (const runtime_error&) {
        return;
    }

    assert(false);
}

int main() {

    // Check that User is an abstract class
    static_assert(is_abstract<User>::value);

    Department d("Test Department");

    // Create instructor
    Instructor* t = new Instructor(
        1, "Teacher", "t", "p", "Dr."
    );

    d.addUser(t);

    // Create students
    Student* s = new Student(
        2, "Student", "s", "p", 6
    );

    Student* other = new Student(
        3, "Other", "o", "p"
    );

    d.addUser(s);
    d.addUser(other);

    // Create courses
    d.addCourse(new Course(101, "A", 3, 1, t));
    d.addCourse(new Course(102, "B", 4, 5, t));

    // Test 1: Successful login
    assert(d.login("s", "p") == s);
    assert(d.login("t", "p") == t);

    cout << "Test 1: Login passed." << endl;

    // Test 2: Check user roles
    assert(d.login("s", "p")->getRole() == "Student");
    assert(d.login("t", "p")->getRole() == "Instructor");

    cout << "Test 2: User roles passed." << endl;

    // Test 3: Incorrect password
    rejected([&] {
        d.login("s", "wrong");
    });

    cout << "Test 3: Invalid login passed." << endl;

    // Test 4: Invalid course ID
    rejected([&] {
        d.findCourse(999);
    });

    cout << "Test 4: Invalid course ID passed." << endl;

    // Test 5: Successful enrollment
    d.enroll(s, 101);

    assert(d.totalCredits(2) == 3);
    assert(d.findCourse(101)->getEnrollmentCount() == 1);

    cout << "Test 5: Enrollment passed." << endl;

    // Test 6: Duplicate enrollment
    rejected([&] {
        d.enroll(s, 101);
    });

    assert(d.findCourse(101)->getEnrollmentCount() == 1);

    cout << "Test 6: Duplicate enrollment passed." << endl;

    // Test 7: Course capacity limit
    rejected([&] {
        d.enroll(other, 101);
    });

    assert(d.totalCredits(3) == 0);

    cout << "Test 7: Capacity limit passed." << endl;

    // Test 8: Maximum credit limit
    rejected([&] {
        d.enroll(s, 102);
    });

    assert(d.totalCredits(2) == 3);
    assert(d.findCourse(102)->getEnrollmentCount() == 0);

    cout << "Test 8: Credit limit passed." << endl;

    // Test 9: Drop a course
    d.findCourse(101)->drop(2);

    assert(d.totalCredits(2) == 0);
    assert(d.findCourse(101)->getEnrollmentCount() == 0);

    cout << "Test 9: Drop course passed." << endl;

    // Test 10: Enrollment after dropping a course
    d.enroll(s, 102);

    assert(d.totalCredits(2) == 4);

    cout << "Test 10: Re-enrollment passed." << endl;

    cout << "\nAll tests passed." << endl;

    return 0;
}