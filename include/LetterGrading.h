/*
 * File   : LetterGrading.h
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Letter grade table AA-FF.
 */
#pragma once
#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
};
