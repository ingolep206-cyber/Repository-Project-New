# Student Grade Manager

A lightweight command-line application written in C for recording and reviewing student scores. It is suitable as a beginner project for practicing structs, functions, input validation, file handling, and menu-driven programs.

## Technologies used

- C (C11)
- Standard C library
- CSV file storage

## Features

- Add student names and scores from 0 to 100.
- Automatically assign letter grades: A (90+), B (80+), C (70+), D (60+), and F (below 60).
- List all saved student records.
- Search for a student by name, ignoring letter case.
- Save records to `grades.csv` and reload them the next time the program starts.
- Validate names and scores, and report invalid saved records.

## Requirements

- A C compiler, such as GCC or Clang.

## Build and run

Run these commands from the project directory.

### Windows (GCC / MinGW)

```powershell
gcc -std=c11 -Wall -Wextra -pedantic student_grade_manager.c -o student_grade_manager.exe
.\student_grade_manager.exe
```

### macOS or Linux

```sh
gcc -std=c11 -Wall -Wextra -pedantic student_grade_manager.c -o student_grade_manager
./student_grade_manager
```

The program creates `grades.csv` in its current working directory when the first record is saved. The CSV file is local application data and is not included in the repository.
