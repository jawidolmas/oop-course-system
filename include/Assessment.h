/*
 * File   : Assessment.h
 * Author : Jawid Olmas
 * Date   : 24.12.2026
 * Purpose: Abstract base class of graded components.
 * Source : Claude-assisted implementation.
 */
#pragma once
#include <string>

class Assessment {
    std::string name;
    double weight;   // percentage in the average

public:
    // Throws std::invalid_argument if weight is not in (0, 100].
    Assessment(const std::string& name, double weight);
    virtual ~Assessment();

    const std::string& getName() const;
    double getWeight() const;

    // False if score is outside 0..getMaxScore().
    bool validateScore(double score) const;

    virtual double getMaxScore() const = 0;
    virtual double contribution(double score) const = 0;
    virtual bool isPassing(double score) const;   // true by default
};
