/*
 * File   : test_course.cpp
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Test of the Course class rules.
 * Source : Claude-assisted implementation.
 */
#include "Course.h"
#include "Student.h"
#include "Exam.h"
#include "Homework.h"
#include "LetterGrading.h"
#include <cassert>
#include <iostream>
#include <stdexcept>

template <class F>
bool rejected(F action) {
    try { action(); }
    catch (const std::exception&) { return true; }
    return false;
}

int main() {
    Student s(1, "A", "a", "p"), other(2, "B", "b", "p");
    Course c(101, "OOP", 4, 1, nullptr);

    c.enroll(&s);
    assert(rejected([&] { c.enroll(&s); }));
    assert(rejected([&] { c.enroll(&other); }));

    c.setPolicy(new LetterGrading());
    c.addAssessment(new Exam("Vize", 30, 0));
    assert(rejected([&] { c.startGrading(); }));
    c.addAssessment(new Homework("Odev", 20, 10));
    c.addAssessment(new Exam("Final", 50, 40));

    c.startGrading();
    assert(rejected([&] { c.drop(1); }));
    assert(rejected([&] { c.enterScore(1, 1, 11); }));
    c.enterScore(1, 0, 70);
    c.enterScore(1, 1, 8);
    c.enterScore(1, 2, 60);
    c.finalizeGrades();

    assert(c.findEnrollment(1)->getAverage() == 67);
    assert(c.findEnrollment(1)->getLetterGrade() == "DC");
    assert(rejected([&] { c.enterScore(1, 0, 50); }));

    std::cout << "All course tests passed.\n";
}
