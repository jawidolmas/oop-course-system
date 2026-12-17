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

| Member | Classes | Branch |
|---|---|---|
| Jawid Olmas (leader) | Department, menus, exceptions, main | `ja/core` |
| Member 2 | User, Student, Instructor, Course, Enrollment | `m2/users-courses` |
| Member 3 | Assessment, Exam, Homework, Project, GradingPolicy, LetterGrading, PassFailGrading | `m3/grading` |

## Workflow

1. Update main: `git switch main && git pull`
2. Switch to your branch and merge main: `git merge main`
3. Commit small changes, then push your branch.
4. Open a pull request into `main`.
5. Both other members review and approve.
6. Leader merges. Never push code directly to `main`.

## Code rules

- Class, attribute and method names follow the given UML diagram.
- Every code file starts with author and date:

      // Author: Name Surname
      // Date: YYYY-MM-DD

- Comment each code section.
- Abstract base classes have virtual destructors.
