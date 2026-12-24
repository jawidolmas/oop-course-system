/*
 * File   : Enrollment.cpp
 * Author : Jawid Olmas
 * Date   : 20.12.2026
 * Purpose: Implementation of Enrollment.
 */
#include "Enrollment.h"
#include "Assessment.h"   // needs getWeight(), contribution(), isPassing()
#include <stdexcept>
#include <cmath>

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
        throw std::out_of_range("Geçersiz değerlendirme sırası.");
    return scores[index];
}

double Enrollment::getAverage() const { return average; }

const std::string& Enrollment::getLetterGrade() const { return letterGrade; }

void Enrollment::setScore(std::size_t index, double score) {
    if (index >= scores.size())
        throw std::out_of_range("Geçersiz değerlendirme sırası.");
    scores[index] = score;
}

void Enrollment::initScores(std::size_t count) {
    scores.assign(count, 0.0);
}

double Enrollment::calculateAverage(const std::vector<Assessment*>& assessments) const {
    if (assessments.size() != scores.size())
        throw std::logic_error("Notlar ile değerlendirmeler uyuşmuyor.");
    double sum = 0.0;
    for (std::size_t i = 0; i < assessments.size(); ++i)
        sum += assessments[i]->contribution(scores[i]);
    if (sum > 100.0) sum = 100.0;
    return std::round(sum * 100.0) / 100.0;   // 2 decimals
}

bool Enrollment::allPassing(const std::vector<Assessment*>& assessments) const {
    if (assessments.size() != scores.size())
        throw std::logic_error("Notlar ile değerlendirmeler uyuşmuyor.");
    for (std::size_t i = 0; i < assessments.size(); ++i)
        if (!assessments[i]->isPassing(scores[i]))
            return false;
    return true;
}

void Enrollment::setAverage(double avg) { average = avg; }

void Enrollment::setLetterGrade(const std::string& grade) { letterGrade = grade; }