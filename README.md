# Parking Management System

**Project By:** Tanu Swami  
**Language:** C++  
**Subject:** Object-Oriented Programming (OOPS)

## 1. Introduction

The Parking Management System is a simple C++ project developed using Object-Oriented Programming concepts. It helps manage vehicle entry, vehicle exit, parking slots, parking fees, and daily collection.

The system automatically allocates a free parking slot to vehicles and generates a parking ticket.

## 2. Features

- Vehicle Entry
- Automatic Parking Slot Allocation
- Vehicle Exit
- Ticket Generation
- Parking Fee Calculation
- Free Slot Management
- Occupancy Report
- Daily Collection Record
- File Handling

## 3. OOPS Concepts Used

1. **Class and Object:** Used to create Slot, Ticket, and ParkingLot classes.
2. **Encapsulation:** Data members are kept private and accessed using public functions.
3. **Constructor:** Used to initialize objects.
4. **Destructor:** Used to release dynamically allocated memory.
5. **Static Data Member:** Used to maintain the total number of free slots.
6. **Static Function:** Used to calculate occupancy percentage.
7. **Constant Data Member:** Hourly parking rate is declared constant.
8. **File Handling:** Used to save daily collection in a text file.

## 4. Technologies Used

- Programming Language: C++
- Concepts: Object-Oriented Programming
- Header Files: iostream, fstream, ctime, iomanip, string

## 5. How to Run the Project

1. Install a C++ compiler such as GCC or MinGW.
2. Open the project in VS Code or any C++ IDE.
3. Save the source code as `main.cpp`.
4. Compile and run the program.

**Compile Command:**
```bash
g++ main.cpp -o parking
```

**Run Command:**
```bash
./parking
```

For Windows:
```bash
parking.exe
```

## 6. Main Menu

1. Vehicle Entry
2. Vehicle Exit
3. Occupancy Report
4. Save Collection
0. Exit

## 7. Output

The program displays:
- Allocated parking slot number.
- Generated ticket ID.
- Vehicle number.
- Parking fee during exit.
- Available parking slots.
- Parking occupancy percentage.

## 8. Conclusion

This project demonstrates the practical implementation of OOPS concepts in C++. It provides a simple way to manage parking slots, vehicle records, tickets, and parking fees. It also helps beginners understand how classes, objects, constructors, destructors, static members, and file handling work in C++.

**Developed By: Tanu Swami**
MY NEW PROJECT
