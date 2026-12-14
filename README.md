# Finance Tracker

A desktop-based personal finance management application developed using **C++ and Qt 6 Widgets**. Finance Tracker provides a graphical interface to manage income, expenses, budgets, and financial records in one place.

## Features

- **Income Management:** Add, view, and manage income records.
- **Expense Management:** Record and organize daily expenses by category.
- **Budget Management:** Set budgets and monitor spending.
- **Dashboard:** View financial summaries, including total income, expenses, and savings.
- **Transaction History:** Access income and expense records in one place.
- **Search and Filtering:** Search transactions using amount, category, date, or description.
- **Edit and Delete:** Modify or remove existing transactions.
- **Financial Reports:** View financial summaries and graphical reports.

## Application Screenshots

### 1. Welcome Screen
![Welcome Screen](Screen%20Shots/Screenshot%202026-12-14%20212507.png)

### 2. Login Interface
![Login Interface](Screen%20Shots/Screenshot%202026-12-14%20212526.png)

### 3. Main Dashboard
![Main Dashboard](Screen%20Shots/Screenshot%202026-12-14%20212541.png)

### 4. Income Management
![Income Management](Screen%20Shots/Screenshot%202026-12-14%20212603.png)

### 5. Expense Management
![Expense Management](Screen%20Shots/Screenshot%202026-12-14%20212624.png)

### 6. Budget Management
![Budget Management](Screen%20Shots/Screenshot%202026-12-14%20212652.png)

### 7. Transaction History
![Transaction History](Screen%20Shots/Screenshot%202026-12-14%20212710.png)

### 8. Financial Reports & Charts
![Financial Reports](Screen%20Shots/Screenshot%202026-12-14%20212733.png)

## Technologies Used

- C++
- Qt 6 Widgets
- CMake
- Ninja Build System
- Visual Studio Code
- Git and GitHub

## Object-Oriented Programming Concepts

The project demonstrates the following OOP concepts:

- Classes and Objects
- Encapsulation
- Constructors
- Dynamic Memory Allocation (DMA)
- File Handling
- Object-Oriented Design

## Project Structure

```text
Finance-Tracker/
│
├── main.cpp
├── CMakeLists.txt
├── README.md
├── .gitignore
└── Screen Shots/
    ├── Dashboard.png
    ├── Income.png
    ├── Expenses.png
    ├── Budget.png
    ├── Transaction-History.png
    └── Financial-Reports.png
```

## Requirements

- C++17 compatible compiler
- CMake
- Qt 6 Widgets
- Ninja Build System

## Installation and Setup

### 1. Clone the repository

```bash
git clone https://github.com/manahalamjad/Finance-Tracker.git
```

### 2. Navigate to the project directory

```bash
cd Finance-Tracker
```

### 3. Configure the project

```bash
cmake -S . -B build -G Ninja
```

### 4. Build the application

```bash
cmake --build build
```

### 5. Run the application

Run the generated `FinanceTracker.exe` from the build directory.

## Data Storage

The application uses file handling to store income, expense, and budget records locally.

Personal financial records and build-related files are excluded from version control through `.gitignore`.

## Developer

**Manahal Amjad**  
Computer Science Student

---

Developed as an Object-Oriented Programming project.