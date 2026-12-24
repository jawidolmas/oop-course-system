# Course Registration and Grading System

OOP I term project, 2026-2027 Fall, ESOGU Computer Engineering.
C++ console application. Standard library only.

## Structure

| Folder | Content |
|---|---|
| `include/` | Headers (`.h`), one per class |
| `src/` | Sources (`.cpp`), one per class, `main.cpp` |
| `tests/` | Test programs, `test_<class>.cpp` |
| `docs/` | Report, UML diagrams |

## Build

    make                        # build the application
    make test NAME=test_user    # build and run one test
    make clean                  # remove binaries (Linux, macOS, Git Bash)

On Windows with MinGW, use `mingw32-make`.

## Team

| Member | Classes |
|---|---|
| Jawid Olmas (leader) | Course, Enrollment, Assessment, Exam, Homework, Project, GradingPolicy, LetterGrading, PassFailGrading |
| Reihaneh Khakpour Samartouei | User, Student, Instructor, Department, main |

## Design pattern

Strategy: `Course` uses a `GradingPolicy` (`LetterGrading` or `PassFailGrading`).

## Code rules

- Class, attribute and method names follow the given UML diagram.
- Every code file starts with author and date:

      // Author: Name Surname
      // Date: YYYY-MM-DD

- Comment each code section.
- Abstract base classes have virtual destructors.
