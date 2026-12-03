# Blood Donor Registry System (C++)

A beginner-friendly console application for maintaining a small blood donor directory.

## Features
- Add a donor record
- View all saved donor records
- Search donors by blood group
- Search donors by city
- Delete a donor record
- Save records in a local text file (`donors.txt`) so they remain available after closing the program

## Concepts used
- C++ structures (`struct`)
- Vectors
- Functions
- Loops and conditional statements
- File handling
- Searching and deletion with STL algorithms

## Requirements
- A C++ compiler (such as g++ or MinGW)
- C++11 or later

## How to compile and run

### Windows (MinGW)
```bash
g++ main.cpp -o donor_registry
donor_registry.exe
```

### macOS / Linux
```bash
g++ main.cpp -o donor_registry
./donor_registry
```

## Data file
The program creates `donors.txt` in the same folder when donor records are saved.

## Important note
This is an educational demonstration, not a real medical or emergency service. Use fictional sample records while testing. Do not upload real people's phone numbers or personal information to a public repository.

## Before publishing
1. Compile and run the program yourself.
2. Test adding, viewing, searching, and deleting records.
3. Make a few improvements you understand (for example, validate age or support editing a record).
4. Add your own screenshots to the repository.
5. Update this README with your own test results and what you learned.
