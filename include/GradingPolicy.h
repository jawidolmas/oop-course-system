/*
 * File   : GradingPolicy.h
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Abstract rule turning an average into a letter grade.
 *          Design pattern: Strategy.
 * Source : Claude-assisted implementation.
 */
#pragma once
#include <string>

class GradingPolicy {
public:
    virtual ~GradingPolicy();

    // passed is false if any isPassing() check failed.
    virtual std::string letterFor(double average, bool passed) const = 0;
};
