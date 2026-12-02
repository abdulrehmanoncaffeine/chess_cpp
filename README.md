# Chess in C++

A console-based, two-player chess game built in C++.

The idea was simple: take a game we already enjoyed playing and try to build it ourselves using arrays, functions, conditional logic and file handling.

Turns out, chess is considerably more complicated when you're the one writing the rules. 

### What it does

- Displays an 8×8 chessboard in the console.
- Supports two players taking alternate turns.
- Implements movement rules for all six chess pieces.
- Validates moves and prevents players from moving their own pieces or selecting empty squares.
- Detects blocked paths and invalid piece movements.
- Handles captures and detects when a king is captured.
- Allows players to save a game and load it later.
- Handles invalid input and gives players another chance.

### How it works

The project uses a modular structure to separate the different responsibilities:

- `chess.cpp` — Main game loop, turn management and game flow.
- `abdul.cpp / abdul.h` — Board display and user-facing functionality.
- `taha.cpp / taha.h` — Move validation, piece movement rules and path checking.

The board itself is represented using a 2D array, with functions handling initialization, display, validation and updates.

### Built With

- C++
- 2D Arrays
- Functions and Modular Programming
- Conditional Statements
- File Handling

### Running the Project

You'll need a C++ compiler such as GCC or MinGW.

Compile the source files together:

```bash
g++ chess.cpp abdul.cpp taha.cpp -o chess
```

Run the executable:

**Windows**
```bash
chess.exe
```

**Linux / macOS**
```bash
./chess
```

### A Note on the Rules

This is a coursework-level chess implementation, not a complete tournament chess engine.

The game validates piece movements and ends when a king is captured. Full checkmate detection and some advanced chess rules are not implemented.

### Contributors

Built collaboratively at GIKI by:

- [Abdul Rehman](https://github.com/abdulrehmanoncaffeine)
- [Taha Ahmed](https://github.com/tahacodes-py)
- [Fahad Rahman](https://github.com/FahadRahman5)

---

*Chess seemed easier on the board.*
