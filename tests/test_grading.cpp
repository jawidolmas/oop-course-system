/*
 * File   : test_grading.cpp
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Test of the grading policies.
 * Source : Claude-assisted implementation.
 */
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <cassert>
#include <iostream>

int main() {
    LetterGrading l;
    PassFailGrading p;

    assert(l.letterFor(90, true) == "AA");
    assert(l.letterFor(89.99, true) == "BA");
    assert(l.letterFor(67, true) == "DC");
    assert(l.letterFor(49.99, true) == "FF");
    assert(l.letterFor(95, false) == "FF");
    assert(p.letterFor(60, true) == "YT");
    assert(p.letterFor(59.99, true) == "YZ");
    assert(p.letterFor(95, false) == "YZ");

    std::cout << "All grading tests passed.\n";
}
