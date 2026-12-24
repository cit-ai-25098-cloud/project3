Smart University Management System (C++ OOP)

## Introduction

The **Smart University Management System** is a C++ application built using **Object-Oriented Programming (OOP)** principles to organize and manage core university operations in a clean, modular, and maintainable structure.

The system models the main academic entities—`Course`, `Person`, `Student`, `Professor`, and `Department`—and demonstrates how key OOP concepts work together in practice:

- **Encapsulation:** Protects sensitive data (such as GPA, salary, and course details) using `private` and `protected` access specifiers with controlled getter and setter methods.
- **Abstraction & Inheritance:** Uses an abstract base class `Person` with a pure virtual function (`displayInfo()`) to share common attributes (`id`, `name`, `email`) across `Student` and `Professor`.
- **Polymorphism:** Stores department members as `Person*` pointers, allowing `showDepartmentReport()` to invoke the appropriate `displayInfo()` implementation dynamically at runtime.
- **Function Overloading:** Provides two versions of `updateGpa()` in the `Student` class to update the GPA either directly or by calculating it from total points and credits.
- **Composition & Association:** Manages the lifecycle of `Course` objects within `Department` (composition), while linking `Student` and `Professor` objects to existing courses via pointers (association).

## Project Structure

- `Course`: Manages course code, title, and credit hours.
- `Person`: Abstract base class containing common member attributes (`id`, `name`, `email`) and pure virtual `displayInfo()`.
- `Student`: Inherits from `Person`, manages GPA and enrolled courses (`Association`), and overloads `updateGpa()`.
- `Professor`: Inherits from `Person`, manages specialization, salary, and assigned course.
- `Department`: Creates and owns `Course` objects (`Composition`), stores `Person*` members, and generates the department report (`Polymorphism`).
- `main.cpp`: Initializes the department, courses, professor, and student, displays the report, and frees dynamic memory.

## How to Compile and Run

1. Save the source code in a file named `main.cpp`.
2. Open a terminal in the project folder and run:

```bash
g++ -std=c++17 main.cpp -o university_app
./university_app