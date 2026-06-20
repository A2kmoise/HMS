# Hospital Management System (HMS)

## Overview
A console‑based **Hospital Management System** written in C++ that demonstrates basic data structures (linked lists) to manage patients, doctors, and appointments.  The project is designed for educational purposes, focusing on clean code, modular design, and safe handling of user input.

## Features
- **Patient Management**: Add, view, search, and delete patients.
- **Doctor Management**: Add, view, search, and delete doctors.
- **Appointment Scheduling**: Create, list, and cancel appointments linking patients and doctors.
- **Robust Input Validation**: Prevents invalid data entry and protects against buffer overflow.
- **Memory‑Safe Linked Lists**: Properly allocated and freed resources to avoid leaks.

## Prerequisites
- A C++ compiler with C++11 support (e.g., `g++`, `clang++`).
- GNU Make (optional, for the provided Makefile).
- Linux/macOS terminal (the code is portable to Windows with minor adjustments).

## Build Instructions
```bash
# Clone the repository (if applicable)
# git clone <repo-url>
# cd <repo-dir>

# Compile with g++
# Using Make (recommended)
make
# Or directly with g++
# g++ -std=c++11 -Wall -Wextra -O2 Hospital_mngmt.cpp -o hms
```
The executable will be generated as `hms`.

## Usage
```bash
./hms
```
The program presents a menu‑driven interface:
1. Manage Patients
2. Manage Doctors
3. Manage Appointments
4. Exit

Follow the prompts to add records, list them, or delete entries. All data is kept in‑memory for the session; persistence can be added by extending the linked‑list storage to file I/O.

## Code Structure
- `struct Patient` – stores patient ID, name, date of birth, gender, and a `next` pointer.
- `struct Doctor` – stores doctor ID, name, specialization, and a `next` pointer.
- `struct Appointment` – stores appointment ID, linked patient/doctor IDs, date, and a `next` pointer.
- Global head pointers (`patient_head`, `doctor_head`, `appointment_head`) manage the start of each linked list.
- Helper functions encapsulate CRUD operations for each entity, keeping `main()` clean.

## Security & Safety Considerations
- **Input sanitisation**: All numeric inputs are validated using `std::cin` checks and cleared on failure.
- **Memory management**: Each `new` allocation is paired with a corresponding `delete` in the removal functions and at program termination.
- **Boundary checks**: IDs are verified for uniqueness before insertion.

## Extending the Project
- **Persistence**: Serialize linked‑list data to files (CSV/JSON) and load on start‑up.
- **User authentication**: Add a simple login system for staff members.
- **GUI**: Port the console UI to Qt or another GUI framework.
- **Testing**: Write unit tests using Google Test to verify list operations.

## License
This code is provided under the MIT License. Feel free to modify and redistribute.

---