/*
 * File   : Project.h
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Project graded out of 100 with optional bonus.
 * Source : Claude-assisted implementation.
 */
#pragma once
#include "Assessment.h"

class Project : public Assessment {
    double bonusLimit;

public:
    Project(const std::string& name, double weight, double bonusLimit);

    double getMaxScore() const override;
    double contribution(double score) const override;
};
