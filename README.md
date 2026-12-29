# Course Registration and Grading System

OOP I term project, 2026-2027 Fall, ESOGU Computer Engineering.
C++ console application. Standard library only.

## Structure

| Folder | Content |
|---|---|
| `include/` | Headers (`.h`), one per class |
| `src/` | Sources (`.cpp`), one per class, `main.cpp` |
| `tests/` | Test programs, `test_<class>.cpp` |
| `docs/` | Project report with UML diagrams |

## Build

    make                        # build the application
    make test NAME=test_course  # build and run one test
    make clean                  # remove binaries (Linux, macOS, Git Bash)

On Windows with MinGW, use `mingw32-make`.

## Team

| Member | Classes |
|---|---|
| Jawid Olmas "152120251125"  (leader) | Course, Enrollment, Assessment, Exam, Homework, Project, GradingPolicy, LetterGrading, PassFailGrading |
| Reihaneh Khakpour Samartouei "152120241120" | User, Student, Instructor, Department, main |

## Design pattern

Strategy: `Course` uses a `GradingPolicy` (`LetterGrading` or `PassFailGrading`).