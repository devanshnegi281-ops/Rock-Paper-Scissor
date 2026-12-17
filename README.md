# 🎮 Rock Paper Scissors Game in C

A simple Rock Paper Scissors game developed using C programming.

This project allows users to register, log in, and play against the computer. It demonstrates core C programming concepts such as functions, pointers, file handling, conditional statements, and modular programming.

## 🚀 Features

- User registration and login system
- Password hashing using Argon2id (libsodium)
- Rock Paper Scissors gameplay against the computer
- Random computer move generation
- Automatic winner detection
- Score tracking for player and computer
- Option to play multiple rounds
- File handling for storing user information
- Input validation and error handling

## 🛠️ Technologies Used

- **Language:** C
- **Compiler:** GCC (MinGW)
- **IDE:** Visual Studio Code
- **Library:** libsodium (Password Hashing)
- **Concepts:** Functions, Pointers, File Handling, Modular Programming

## 📂 Project Structure

Rock-Paper-Scissor/
│
├── Main.c
├── userauthentication.c
├── winner.c
├── points.c
└── README.md

### File Description

| File | Description |
|------|-------------|
| Main.c | Controls the game flow and user interaction |
| userauthentication.c | Handles registration, login, and password verification |
| winner.c | Determines the winner of each round |
| points.c | Updates player and computer scores |
| README.md | Project documentation |

The program also creates a `users.txt` file to store registered users.

## 🎯 How the Game Works

1. The user registers or logs into an existing account.
2. After successful authentication, the game starts.
3. The player chooses one of three options:
   - 1 - Rock
   - 2 - Paper
   - 3 - Scissors
4. The computer randomly selects its move.
5. The program compares both choices and determines the winner.
6. Scores are updated automatically.
7. The player can continue playing or exit.

### Game Rules

- Rock beats Scissors
- Scissors beats Paper
- Paper beats Rock
- Matching choices result in a draw

## 🔐 User Authentication

The project includes a basic authentication system.

Users can:
- Create a new account
- Log in using existing credentials
- Access the game after successful authentication

Password hashing is implemented using the libsodium library and the Argon2id algorithm.

Instead of storing passwords directly, the program stores password hashes in `users.txt`.

**Note:** This is an educational project and is not intended to be used as a production authentication system.

## 💻 Installation and Execution

### Prerequisites

Make sure you have:

- GCC compiler
- Visual Studio Code or another C editor
- libsodium library installed

### Step 1: Clone the Repository

```bash
git clone https://github.com/devanshnegi281-ops/Rock-Paper-Scissor.git
```

### Step 2: Open the Project Directory

```bash
cd Rock-Paper-Scissor
```

### Step 3: Compile the Program

```bash
gcc Main.c -o game.exe -lsodium
```

### Step 4: Run the Game

On Windows PowerShell:

```powershell
.\game.exe
```

On Linux:

```bash
./game
```

For Linux, compile using:

```bash
gcc Main.c -o game -lsodium
```

## 📚 Concepts Implemented

### 1. Modular Programming
The program is divided into multiple source files, each responsible for specific functionality.

### 2. Pointers
Pointers are used to update player and computer scores.

### 3. File Handling
User account information is stored and retrieved using file operations.

### 4. Functions
Separate functions handle authentication, score calculation, and winner detection.

### 5. Random Number Generation
The computer's move is generated using the `rand()` function.

### 6. Conditional Statements
Conditional logic determines the winner based on the choices made.

### 7. Password Hashing
The libsodium library is used to hash and verify passwords.

## 🔮 Future Improvements

- Graphical user interface
- Leaderboard system
- Online multiplayer support
- Match history
- Improved user account management
- Web-based version of the game

## 👨‍💻 Author

**Devansh Negi**

GitHub: [devanshnegi281-ops](https://github.com/devanshnegi281-ops)

## 📜 License

This project is developed for educational and learning purposes.
