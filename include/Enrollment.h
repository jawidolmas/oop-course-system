/*
 * File   : Enrollment.h
 * Author : Jawid Olmas
 * Date   : 20.12.2026
 * Purpose: One student's registration in one course.
 *          Holds scores, average and letter grade.
 */
#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <vector>
#include <string>

class Student;  // forward declaration (written by teammate)

class Enrollment {
private:
    Student* student;              // enrolled student (not owned)
    std::vector<double> scores;    // one score per assessment, same order
    double average;                // set when course is finalized
    std::string letterGrade;       // set when course is finalized

public:
    // assessmentCount: number of assessments of the course
    Enrollment(Student* student, std::size_t assessmentCount);
    ~Enrollment();

    Student* getStudent() const;
    const std::vector<double>& getScores() const;
    double getScore(std::size_t index) const;
    double getAverage() const;
    const std::string& getLetterGrade() const;

    // Stores score at index. Throws std::out_of_range if index invalid.
    // Range of score is checked by Assessment::validateScore (in Course).
    void setScore(std::size_t index, double score);

    void setAverage(double avg);
    void setLetterGrade(const std::string& grade);
};

#endif
