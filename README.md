# 🧮 GTK Calculator (C + GTK4)

A simple GUI-based calculator built using C and GTK4.  
This project was developed as part of an internship task to demonstrate GUI programming, event-driven callbacks, and shared state management in C.

---

## 🚀 Features

- Multi-digit number input
- Basic arithmetic operations:
  - Addition (+)
  - Subtraction (-)
  - Multiplication (*)
  - Division (/)
- Divide-by-zero error handling
- Clear (C) button to reset calculations
- Clean and styled GTK4 user interface
- Responsive button layout

---

## 🛠 Technologies Used

- C Programming Language
- GTK4 (GIMP Toolkit)
- MSYS2 (for Windows build environment)

---

## 🧠 Concepts Implemented

- Event-driven programming using GTK callbacks
- Shared state management for calculations
- Signal handling with `g_signal_connect`
- Basic UI styling using GTK CSS
- Dynamic text updates using `GtkLabel`

---

## 📂 Project Structure

---

## ▶️ How to Compile and Run

Make sure GTK4 is installed.

```bash
gcc hello.c -o hello `pkg-config --cflags --libs gtk4`
./hello
---

## ▶️ How to Compile and Run

Make sure GTK4 is installed.

```bash
gcc hello.c -o hello `pkg-config --cflags --libs gtk4`
./hello
