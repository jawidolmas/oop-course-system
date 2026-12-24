/*
 * File   : Homework.h
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Homework graded out of maxScore.
 * Source : Claude-assisted implementation.
 */
#pragma once
#include "Assessment.h"

class Homework : public Assessment {
    double maxScore;

public:
    Homework(const std::string& name, double weight, double maxScore);

    double getMaxScore() const override;
    double contribution(double score) const override;
};
