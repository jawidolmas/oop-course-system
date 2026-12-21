/*
 * File   : Enrollment.cpp
 * Author : Jawid Olmas
 * Date   : 20.12.2026
 * Purpose: Implementation of Enrollment.
 */
#include "Enrollment.h"
#include <stdexcept>

// Unentered scores start as 0 (project rule).
Enrollment::Enrollment(Student* student, std::size_t assessmentCount)
    : student(student),
      scores(assessmentCount, 0.0),
      average(0.0),
      letterGrade("-") {}

Enrollment::~Enrollment() {}  // student is not owned

Student* Enrollment::getStudent() const { return student; }

const std::vector<double>& Enrollment::getScores() const { return scores; }

double Enrollment::getScore(std::size_t index) const {
    if (index >= scores.size())
        throw std::out_of_range("Invalid assessment index.");
    return scores[index];
}

double Enrollment::getAverage() const { return average; }

const std::string& Enrollment::getLetterGrade() const { return letterGrade; }

void Enrollment::setScore(std::size_t index, double score) {
    if (index >= scores.size())
        throw std::out_of_range("Invalid assessment index.");
    scores[index] = score;
}

void Enrollment::setAverage(double avg) { average = avg; }

void Enrollment::setLetterGrade(const std::string& grade) { letterGrade = grade; }
