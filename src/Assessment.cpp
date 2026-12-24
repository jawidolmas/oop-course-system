/*
 * File   : Assessment.cpp
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Implementation of Assessment.
 * Source : Claude-assisted implementation.
 */
#include "Assessment.h"
#include <stdexcept>

Assessment::Assessment(const std::string& name, double weight)
    : name(name), weight(weight) {
    // Written this way so that NaN is rejected too.
    if (!(weight > 0 && weight <= 100))
        throw std::invalid_argument("Ağırlık 0'dan büyük, en fazla 100 olmalı.");
}

Assessment::~Assessment() = default;

const std::string& Assessment::getName() const { return name; }
double Assessment::getWeight() const { return weight; }

bool Assessment::validateScore(double score) const {
    return score >= 0 && score <= getMaxScore();
}

bool Assessment::isPassing(double) const { return true; }
