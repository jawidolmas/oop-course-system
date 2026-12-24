/*
 * File   : test_assessment.cpp
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Test of Assessment, Exam, Homework, Project.
 * Source : Claude-assisted implementation.
 */
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include <cassert>
#include <iostream>
#include <stdexcept>

int main() {
    Exam e("Final", 50, 40);
    Homework h("Odev", 20, 10);
    Project p("Proje", 20, 10);

    assert(e.contribution(60) == 30);
    assert(h.contribution(8) == 16);
    assert(p.contribution(110) == 22);
    assert(!e.isPassing(35) && e.isPassing(40));
    assert(h.isPassing(0));
    assert(!h.validateScore(11) && !h.validateScore(-1));
    assert(p.validateScore(110) && !p.validateScore(111));

    bool thrown = false;
    try { Exam bad("X", 0, 0); }
    catch (const std::invalid_argument&) { thrown = true; }
    assert(thrown);

    std::cout << "All assessment tests passed.\n";
}
