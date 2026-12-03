# CS212 Project 77 — Streetlight Repair Desk

A menu-driven C++11 program for streetlight inventory, broken-light reports, technician repairs, and Undo.

## Team

**Practical section:** CRN 7182 — **Team:** 77

| Name | University ID | Responsibility |
|---|---:|---|
| Mohamed Ahmed Abdelkhalek Gohary | 200038102 | `BST.h` |
| Yusuf Ahmed Muhammad Sayed | 200067726 | Testing |
| Bilal Mahmoud Fahmy Mahmoud | 200069114 | `Stack.h` |
| Abdelrahman Salah Ibrahim Abdelwahab | 200070046 | `LinkedList.h` |
| Abdul-Azim Ibrahim Abdul-Azim Ibrahim Jabr | 200073612 | `Queue.h` |
| Hamza Abdelfattah Elazab Fayad | 200083256 | `main.cpp` and integration |

## Compile and Run

Requirement: a `g++` compiler with C++11 support. No external libraries are needed.

Run these commands from this project folder.

### Linux / macOS

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic Source_Code/main.cpp -o streetlight_app
./streetlight_app
```

### Windows

```bat
g++ -std=c++11 -Wall -Wextra -Wpedantic Source_Code\main.cpp -o streetlight_app.exe
streetlight_app.exe
```

## Reproduce the Demonstration

### Linux / macOS

```bash
./streetlight_app < Tests/test_inputs.txt
```

### Windows

```bat
streetlight_app.exe < Tests\test_inputs.txt
```

The demo shows inventory, BST traversals, search/update, two reports, FIFO repair, Undo, Bubble Sort, synchronized deletion, system counts, and Exit.

## Project Files

```text
Source_Code/                         Complete C++ source
Report/                              DOCX report with the ten required sections
Screenshots/                         Labeled code and execution evidence
Tests/test_cases.md                  Inputs, expected and actual results
Tests/test_inputs.txt                Reproducible demo input
CS212_StreetlightRepair_<ID>.txt      Six individual eLearning link files
README.md                            Compile, run and submission instructions
```

## Shared Project URL

https://github.com/Hamzafayad-eng/Data-Structures_Project/tree/arena/5c90fb5c-data-structures-project/CS212_Project_77_Streetlight_Repair_Desk

Each student must upload **their own** `CS212_StreetlightRepair_<StudentID>.txt` file through **their own eLearning account**. A submission by one member does not count for the other members.
