# Bank Management System (C++ Console)
A console-based bank management system written in C++ with object-oriented programming. Data is stored in text files.

## Origin
I built this while studying C++ and OOP on the ProgrammingAdvices roadmap by Dr. Mohammed Abu-Hadhoud. It follows the course project and is a learning project.

## Features
- Client management: list, add, delete, update, find
- Transactions: deposit, withdraw, total balances, transfer with a transfer log
- Login screen and user management with permissions
- Login register log
- Currency exchange: list, find, update rate, currency calculator
- File-based storage (`Clients.txt`, `Users.txt`, `Currencies.txt`, `LogInRegister.txt`, `TransferLog.txt`)

## Design
Each screen is a class (`clsMainScreen`, `clsDepositScreen`, and so on) built on a shared `clsScreen` base. Core entities are `clsBankClient`, `clsUser`, `clsCurrency`, `clsPerson` and helper classes for dates, strings and input validation.

## Getting started
1. Clone the repo.
2. Open `Class - Opjects.sln` in Visual Studio.
3. Build in x64 and run. Keep the `.txt` data files next to the executable.

## What I practiced
Classes and inheritance, header-only class design, file I/O, input validation and permission checks with bit flags.

## Author
Ahmad AbdulRahim
