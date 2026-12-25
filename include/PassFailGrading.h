/*
 * File   : PassFailGrading.h
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: YT / YZ grading.
 */
#pragma once
#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
};
