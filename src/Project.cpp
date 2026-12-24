/*
 * File   : Project.cpp
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Implementation of Project.
 * Source : Claude-assisted implementation.
 */
#include "Project.h"
#include <stdexcept>

Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (!(bonusLimit >= 0))
        throw std::invalid_argument("Bonus limiti negatif olamaz.");
}

double Project::getMaxScore() const { return 100 + bonusLimit; }

double Project::contribution(double score) const {
    return getWeight() * score / 100;
}
