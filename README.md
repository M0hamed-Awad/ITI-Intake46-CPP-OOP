# 🚀 C++ Programming & OOP | ITI Intake 46

This repository contains my comprehensive journey through the **C++ Fundamentals and Object-Oriented Programming** track at the **Information Technology Institute (ITI)**, Mobile App Cross-Platform Track (9-Month Program).  
It covers everything from basic syntax to advanced memory management.

---

## 📖 Table of Contents
- [About the Repository](#about-the-repository)  
- [Core Technologies](#core-technologies)  
- [Roadmap & Topics](#roadmap--topics)  
- [Highlighted Lab Project](#highlighted-lab-project)  
- [Advanced OOP Mastery (Day 11)](#advanced-oop-mastery-day-11)  
- [Repository Structure](#repository-structure)  
- [How to Run](#how-to-run)  

---

## 📑 About the Repository
The goal of this track was to build a solid foundation in low-level programming.  
Throughout the program, I transitioned from simple procedural scripts to building **modular, resource-safe applications** using modern C++ standards.

---

## 🛠 Core Technologies
- **C++ Standards:** C++11, C++14, C++17, C++20  
- **Concepts:** Move Semantics, The Rule of Five, Smart Pointers, Templates  
- **Memory:** Manual Heap Management, Pointer Arithmetic, Dynamic Allocation  
- **UI/UX:** ANSI Escape Codes, `conio.h` for Interactive Console UI  

---

## 🗺 Roadmap & Topics

| Day  | Topic            | Key Projects / Tasks                                                                 |
|------|-----------------|-------------------------------------------------------------------------------------|
| 01   | C++ Fundamentals | User I/O, ASCII Mapping, Base Conversions (Hex/Oct)                                 |
| 02   | Control Flow     | Magic Box Algorithm, Menu-driven Logic, Nested Patterns                             |
| 03   | Data Structures  | Interactive Forms, Multi-dimensional Arrays, Structs                                |
| 04   | Modularity       | Recursive Functions, `std::span` (C++20), Function Refactoring                       |
| 05   | Pointers I       | Interactive Line Editor, Pointer Arithmetic, Buffer Shifting                         |
| 07   | OOP Intro        | Constructors/Destructors, Static Members, Method Chaining                           |
| 08   | Adv. OOP         | The Rule of Five, Operator Overloading, Move Semantics                               |
| 09   | Relationships    | Composition, Aggregation, Association (Library System)                               |
| 10   | Reusability      | Generic Template Stack, Inheritance Hierarchies                                     |

---

## 🌟 Highlighted Lab Project

### **Modular Employee Management System** (Evolutionary Lab)  

This project served as a core exercise that evolved through multiple stages—from basic logic to a **fully dynamic, memory-safe system** using OOP principles.

- **Architecture:** Separation of UI, Navigation, and Data layers.
- **Smart Memory:** Implementation of `std::unique_ptr` and dynamic heap allocation.
- **Interactive UI:** Smooth arrow-key navigation and real-time form validation.
- **OOP Integration:** Applied inheritance and method overriding to manage different employee roles.

---

## 💡 Advanced OOP Mastery (Day 11 Concepts)

I have successfully implemented and mastered the following advanced topics. While the specific lab code for Day 11 is omitted from this repository, these concepts are integrated into my architectural thinking:

- **Polymorphism:** Runtime dynamic binding using **Virtual Functions**.
- **Memory Safety:** Implementation of **Virtual Destructors** to prevent memory leaks in class hierarchies.
- **Interfaces:** Designing **Abstract Base Classes (ABC)** using Pure Virtual Functions.
- **Access Control:** Mastery of Public, Protected, and Private inheritance logic.

---

## 📁 Repository Structure

```text
📂 C-Plus-Plus-OOP
 ┣ 📂 Day 01 - C++ Fundamentals
 ┣ 📂 Day 02 - Control Flow and Loops
 ┣ 📂 Day 03 - Structs and Interactive Console UI
 ┣ 📂 Day 04 - Functions, Recursion, and Modular UI
 ┣ 📂 Day 05 - Pointers and Dynamic Memory Management
 ┣ 📂 Day 07 - Introduction to Object-Oriented Programming
 ┣ 📂 Day 08 - Resource Management and the Rule of Five
 ┣ 📂 Day 09 - Class Relationships and Object Composition
 ┣ 📂 Day 10 - Inheritance and Generic Programming
 ┗ 📂 assets (GIFs)
```

---

## 🚀 How to Run

1. **Clone the repository**:

```bash
git clone https://github.com/M0hamed-Awad/ITI-Intake46-CPP-OOP.git
```

2. **Compile (Using MinGW/GCC recommended):**
```bash
g++ -std=c++20 main.cpp -o app
```

3. **Run**: Execute the generated file in a terminal that supports ANSI codes for the best UI experience.