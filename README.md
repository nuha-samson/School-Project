# Bank Management System

A console-based Bank Management System built using C++ as a university group project. The application simulates basic banking operations while demonstrating object-oriented programming, file handling, and data management concepts.

## Features

* Create new bank accounts
* Deposit money into accounts
* Withdraw money from accounts
* Check account balance
* Display all registered accounts
* Store account information permanently using file handling
* Load existing accounts when the program starts
* Validate user input to prevent invalid transactions

## Technologies Used

* C++
* Object-Oriented Programming (OOP)
* File Handling
* Standard Template Library (STL)

## Concepts Demonstrated

* Classes and Objects
* Encapsulation using private data members
* Constructors and member functions
* Arrays and data management
* Input validation
* Reading and writing data using files

## How It Works

The system uses a `BankAccount` class to represent individual customer accounts. Each account contains:

* Account number
* Account holder name
* Account balance

Users interact with the program through a menu-driven interface where they can perform different banking operations.

Account information is saved in `accounts.txt`, allowing data to remain available after closing and reopening the program.

## Project Structure

```
Bank-Management-System/
│
├── main.cpp
├── accounts.txt
└── README.md
```

## How to Run

1. Clone the repository:

```bash
git clone https://github.com/yourusername/bank-management-system.git
```

2. Navigate to the project folder:

```bash
cd bank-management-system
```

3. Compile the program:

```bash
g++ main.cpp -o bank
```

4. Run the application:

```bash
./bank
```

## Future Improvements

Possible improvements include:

* Adding a graphical user interface
* Connecting the application to a database
* Adding user authentication
* Implementing transaction history
* Improving data storage format
