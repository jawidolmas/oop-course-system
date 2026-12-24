/*
 * File   : Exam.cpp
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Implementation of Exam.
 * Source : Claude-assisted implementation.
 */
#include "Exam.h"
#include <stdexcept>

Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {
    if (!(minScore >= 0 && minScore <= 100))
        throw std::invalid_argument("Alt sınır 0-100 arasında olmalı.");
}

double Exam::getMaxScore() const { return 100; }

double Exam::contribution(double score) const {
    return getWeight() * score / 100;
}

bool Exam::isPassing(double score) const { return score >= minScore; }
