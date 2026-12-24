/*
 * File   : Exam.h
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Exam graded out of 100 with a minimum score.
 * Source : Claude-assisted implementation.
 */
#pragma once
#include "Assessment.h"

class Exam : public Assessment {
    double minScore;

public:
    Exam(const std::string& name, double weight, double minScore);

    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
};
