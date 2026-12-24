/*
 * File   : Course.cpp
 * Author : Jawid Olmas
 * Date   : 21.12.2026
 * Purpose: Implementation of Course (data, enroll, drop, assessments,
 *          policy, grading flow and grade list).
 */
#include "Course.h"
#include "Student.h"        // needs getUserID()
#include "Assessment.h"     // needs getWeight()
#include "GradingPolicy.h"  // abstract class, virtual destructor
#include <stdexcept>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include "Input.h"         // needs padRight()

Course::Course(int courseID, const std::string& name, int credits,
               int capacity, Instructor* instructor)
    : courseID(courseID), name(name), credits(credits),
      capacity(capacity), instructor(instructor),
      policy(nullptr), status(CourseStatus::Open) {
    if (credits <= 0)
        throw std::invalid_argument("Kredi pozitif olmalı.");
    if (capacity <= 0)
        throw std::invalid_argument("Kontenjan pozitif olmalı.");
}

// Course owns enrollments, assessments and policy.
Course::~Course() {
    for (Enrollment* e : enrollments)
        delete e;
    for (Assessment* a : assessments)
        delete a;
    delete policy;
}

int Course::getCourseID() const { return courseID; }
const std::string& Course::getName() const { return name; }
int Course::getCredits() const { return credits; }
int Course::getCapacity() const { return capacity; }
Instructor* Course::getInstructor() const { return instructor; }
CourseStatus Course::getStatus() const { return status; }

std::string Course::getStatusName() const {
    switch (status) {
        case CourseStatus::Open:      return "Açık";
        case CourseStatus::Grading:   return "Not girişi";
        case CourseStatus::Finalized: return "Kesinleşti";
    }
    return "Bilinmiyor";
}

std::size_t Course::getEnrollmentCount() const { return enrollments.size(); }

const std::vector<Enrollment*>& Course::getEnrollments() const {
    return enrollments;
}

const std::vector<Assessment*>& Course::getAssessments() const {
    return assessments;
}

GradingPolicy* Course::getPolicy() const { return policy; }

double Course::getTotalWeight() const {
    double total = 0.0;
    for (const Assessment* a : assessments)
        total += a->getWeight();
    return total;
}

bool Course::isFull() const {
    return static_cast<int>(enrollments.size()) >= capacity;
}

Enrollment* Course::findEnrollment(int studentID) const {
    for (Enrollment* e : enrollments)
        if (e->getStudent()->getUserID() == studentID)
            return e;
    return nullptr;
}

void Course::enroll(Student* s) {
    if (s == nullptr)
        throw std::invalid_argument("Öğrenci bulunamadı.");
    if (status != CourseStatus::Open)
        throw std::runtime_error("Ders kayda açık değil.");
    if (findEnrollment(s->getUserID()) != nullptr)
        throw std::runtime_error("Öğrenci bu derse zaten kayıtlı.");
    if (isFull())
        throw std::runtime_error("Ders kontenjanı dolu.");

    // No assessments exist yet, so the score list starts empty.
    enrollments.push_back(new Enrollment(s, 0));
}

void Course::drop(int studentID) {
    if (status != CourseStatus::Open)
        throw std::runtime_error("Ders açık değil, ders bırakılamaz.");
    for (std::size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i]->getStudent()->getUserID() == studentID) {
            delete enrollments[i];
            enrollments.erase(enrollments.begin() + i);
            return;
        }
    }
    throw std::runtime_error("Öğrenci bu derse kayıtlı değil.");
}

void Course::addAssessment(Assessment* a) {
    if (a == nullptr)
        throw std::invalid_argument("Değerlendirme bulunamadı.");
    if (status != CourseStatus::Open)
        throw std::runtime_error("Ders açık değil, değerlendirme eklenemez.");
    if (getTotalWeight() + a->getWeight() > 100.0 + 1e-9)
        throw std::runtime_error("Toplam ağırlık 100'ü aşamaz.");
    assessments.push_back(a);
}

void Course::setPolicy(GradingPolicy* p) {
    if (p == nullptr)
        throw std::invalid_argument("Notlandırma politikası bulunamadı.");
    if (status != CourseStatus::Open)
        throw std::runtime_error("Ders açık değil, politika değiştirilemez.");
    delete policy;      // old policy (if any)
    policy = p;
}

void Course::startGrading() {
    if (status != CourseStatus::Open)
        throw std::runtime_error("Not girişi yalnızca açık derste başlatılabilir.");
    if (policy == nullptr)
        throw std::runtime_error("Dersin notlandırma politikası yok.");
    if (std::fabs(getTotalWeight() - 100.0) > 1e-9)
        throw std::runtime_error("Toplam ağırlık tam 100 olmalı.");

    // Each student gets one score slot per assessment.
    for (Enrollment* e : enrollments)
        e->initScores(assessments.size());
    status = CourseStatus::Grading;
}

void Course::enterScore(int studentID, std::size_t index, double score) {
    if (status != CourseStatus::Grading)
        throw std::runtime_error("Not yalnızca not girişi aşamasında girilebilir.");
    Enrollment* e = findEnrollment(studentID);
    if (e == nullptr)
        throw std::runtime_error("Öğrenci bu derse kayıtlı değil.");
    if (index >= assessments.size())
        throw std::out_of_range("Geçersiz değerlendirme sırası.");
    if (!assessments[index]->validateScore(score))
        throw std::invalid_argument("Bu değerlendirme için geçersiz not.");
    e->setScore(index, score);
}

void Course::finalizeGrades() {
    if (status != CourseStatus::Grading)
        throw std::runtime_error("Notlar yalnızca not girişi aşamasında kesinleştirilebilir.");

    // Step 1: calculate everything. Nothing is changed yet.
    std::vector<double> averages;
    std::vector<std::string> letters;
    for (Enrollment* e : enrollments) {
        double avg = e->calculateAverage(assessments);
        bool passed = e->allPassing(assessments);
        averages.push_back(avg);
        letters.push_back(policy->letterFor(avg, passed));
    }

    // Step 2: save results and close the course.
    for (std::size_t i = 0; i < enrollments.size(); ++i) {
        enrollments[i]->setAverage(averages[i]);
        enrollments[i]->setLetterGrade(letters[i]);
    }
    status = CourseStatus::Finalized;
}

void Course::printGradeList(std::ostream& os) const {
    os << courseID << " " << name << " (" << getStatusName() << ")\n";
    os << std::left << std::setw(8) << "No" << padRight("Ad Soyad", 22);
    for (const Assessment* a : assessments)
        os << padRight(a->getName(), std::max<std::size_t>(12, a->getName().size() + 2));
    os << std::setw(10) << "Ortalama" << "Harf\n";

    os << std::fixed << std::setprecision(2);
    for (const Enrollment* e : enrollments) {
        os << std::setw(8) << e->getStudent()->getUserID()
           << padRight(e->getStudent()->getName(), 22);
        // Scores exist only after grading starts.
        bool hasScores = e->getScores().size() == assessments.size();
        for (std::size_t i = 0; i < assessments.size(); ++i) {
            const int width = static_cast<int>(
                std::max<std::size_t>(12, assessments[i]->getName().size() + 2));
            if (hasScores) os << std::setw(width) << e->getScore(i);
            else           os << std::setw(width) << "-";
        }
        if (status == CourseStatus::Finalized)
            os << std::setw(10) << e->getAverage() << e->getLetterGrade() << "\n";
        else
            os << std::setw(10) << "-" << "-\n";
    }
}