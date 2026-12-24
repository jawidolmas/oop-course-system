/*
 * File   : PassFailGrading.cpp
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Implementation of PassFailGrading.
 * Source : Claude-assisted implementation.
 */
#include "PassFailGrading.h"

std::string PassFailGrading::letterFor(double average, bool passed) const {
    return (passed && average >= 60) ? "YT" : "YZ";
}
