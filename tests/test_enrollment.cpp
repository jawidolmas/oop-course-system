/*
 * File   : test_enrollment.cpp
 * Author : Jawid Olmas
 * Date   : 20.12.2026
 * Purpose: Console test for the Enrollment class.
 */
#include <iostream>
#include <stdexcept>
#include "Enrollment.h"

int main() {
    // Enrollment is tested alone, so no Student is needed.
    Enrollment e(nullptr, 3);

    // Test 1: new scores start at 0
    std::cout << "Test 1 - initial scores: ";
    for (double s : e.getScores()) std::cout << s << " ";
    std::cout << "\n";

    // Test 2: valid setScore
    e.setScore(0, 70);
    e.setScore(1, 8);
    e.setScore(2, 60);
    std::cout << "Test 2 - after setScore: ";
    for (double s : e.getScores()) std::cout << s << " ";
    std::cout << "\n";

    // Test 3: invalid index must throw, data unchanged
    std::cout << "Test 3 - invalid index: ";
    try {
        e.setScore(5, 90);
        std::cout << "FAIL (no exception)\n";
    } catch (const std::out_of_range& ex) {
        std::cout << "OK, caught: " << ex.what() << "\n";
    }

    // Test 4: average and letter grade setters
    e.setAverage(67.0);
    e.setLetterGrade("DC");
    std::cout << "Test 4 - average: " << e.getAverage()
              << ", grade: " << e.getLetterGrade() << "\n";

    return 0;
}
