# Student Grade Calculator — v2.0 GUI

A Windows desktop application developed in C++/CLI using Windows Forms.
This version extends the original console-based Student Grade Calculator
with a graphical user interface and a Windows installer.

## Features

- Open and save student data files.
- Generate random student datasets.
- Calculate final grades using average or median.
- Sort students by name or final grade.
- Separate passed and failed students.
- Compare container and splitting strategy performance. (EXTRA to know that buttons are working)
- Export calculation results to a text file.

## Supported containers

- std::vector
- std::list
- std::deque

## Splitting strategies

- Strategy 1 — Copy students into two separate containers.
- Strategy 2 — Remove failed students from the original container,
  keeping passed students in it.

## Grade calculation

Final grade = 0.4 × Homework average (or median) + 0.6 × Exam

- Passed: final grade >= 5.0
- Failed: final grade < 5.0

## Installation

1. Download the installer ZIP from GitHub Releases.
2. Extract the archive.
3. Run setup.exe.
4. Follow the installation instructions.

## Development environment

- Visual Studio 2022
- C++17
- C++/CLI
- Windows Forms
- .NET Framework
- Windows x64

## Previous versions

Previous console versions are available through the repository's branches and releases.

## Author

Aura Špejeraitė
Vilnius Business College (VVK)
System Programming