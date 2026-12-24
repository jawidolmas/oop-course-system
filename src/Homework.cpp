/*
 * File   : Homework.cpp
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Implementation of Homework.
 * Source : Claude-assisted implementation.
 */
#include "Homework.h"
#include <stdexcept>

Homework::Homework(const std::string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
    if (!(maxScore > 0))
        throw std::invalid_argument("En yuksek puan pozitif olmali.");
}

double Homework::getMaxScore() const { return maxScore; }

double Homework::contribution(double score) const {
    return getWeight() * score / maxScore;
}
