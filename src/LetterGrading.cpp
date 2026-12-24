/*
 * File   : LetterGrading.cpp
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Implementation of LetterGrading.
 * Source : Claude-assisted implementation.
 */
#include "LetterGrading.h"

std::string LetterGrading::letterFor(double average, bool passed) const {
    if (!passed)
        return "FF";
    if (average >= 90) return "AA";
    if (average >= 85) return "BA";
    if (average >= 80) return "BB";
    if (average >= 75) return "CB";
    if (average >= 70) return "CC";
    if (average >= 65) return "DC";
    if (average >= 60) return "DD";
    if (average >= 50) return "FD";
    return "FF";
}
