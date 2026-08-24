 This is a chess project in c++ language:
 
 It is a complete implementation of a chess game in C++ language using object-oriented programming principles.
 The project has a modular design with separate classes for game logic, board management, and move recording.

Project structure:

Chess-Game
+-- main.cpp -- Entry point of the program
+-- Game.h / Game.cpp -- Main game controller (turn, loop, save/load, history)
+-- Board.h / Board.cpp -- 8x8 board and piece management
+-- Display.h / Display.cpp -- Console display
+-- Piece.h / Piece.cpp -- Abstract base class for all pieces
+-- King.h / King.cpp -- King class
+-- Queen.h / Queen.cpp -- Queen class
+-- Rook.h / Rook.cpp -- Rook class
+-- Bishop.h / Bishop.cpp -- Bishop class
+-- Knight.h / Knight.cpp -- Knight class
+-- Pawn.h / Pawn.cpp -- Pawn class
+-- Position.h -- Coordinate struct (row and column)
+-- Utils.h / Utils.cpp -- Helper functions (notation conversion)
+-- README.md

Design principles and architecture:
The project is built on the **four main principles of object-oriented programming**:

- **Abstraction**: The base class `Piece` abstracts the common features of all pieces.
- **Inheritance**: Different piece classes (King, Queen, Rook, etc.) inherit from the `Piece` class.
- **Polymorphism**: Virtual functions like `isValidMove` implement each piece's specific movement logic polymorphically.
- **Encapsulation**: Internal data of classes like `Board` and `Game` are kept private, and only necessary interfaces are accessible.

Memory Management:
The project uses **automatic memory management** with modern C++ smart pointers to prevent memory leaks:
 Smart Pointers Usage
std::unique_ptr is used exclusively for managing all chess pieces in the `Board` class:
  std::unique_ptr<Piece> squares[8][8];

Key features:
[1] - Full movement of all pieces based on standard chess rules
[2] - Check detection and prevention of illegal moves
[3] - Checkmate and stalemate detection
[4] - Castling on both sides (short and long)
[5] - En passant
[6] - Pawn promotion with choice of desired piece
[7] - Save and load game state to/from a text file
[8] - Move history and display
[9] - Undo move capability
[10] - Automatic memory management using `std::unique_ptr`

How to run in Dev-C++:
1. Open Dev-C++.
2. From the menu, select `File -> Open Project or File`, then select the project `.dev` file.
3. Make sure all `.h` and `.cpp` files are shown in the Project Explorer window on the left side.
4. Press F11 (Compile & Run) to build and run the program.

How to run in VSCode:
1. File -> Open Folder -> select the project folder.
2. Go to the main.cpp file (it won't run at this stage).
3. Open a new terminal and type: `g++ -std=c++17 *.cpp -o chessgame.exe` -> Enter.
4. Then type: `.\chessgame.exe` -> Enter.
5. The program runs.

How to play:
- The game is played via the console.
- Enter moves using standard notation, e.g., `e2 e4`.
- White always starts.

Special moves:
- Castling: King moves two squares toward the rook.
- En passant: Special pawn capture.
- Pawn promotion: When a pawn reaches the end of the board, choose the desired piece (Queen, Rook, Bishop, Knight).

Available commands in the game:

 Command   Description                              
-------------------------------------------------
 e2 e4     : Move a piece from source to destination 
 undo      : Undo the last move                      
 history   : Show move history                       
 save      : Save current game state to file         
 load      : Load game from saved file               
 exit      : Exit the game                           

File save format:
The saved file is a simple text file with the following structure:
    - Turn (1 = White, 0 = Black)
    - Game status (0 = in progress,  1 =finished)
    - En passant target (row and column,  if none -1 -1)
    - 8x8 board including piece symbols and their move statuses

Example:
1
0
-1 -1
r n b q k b n r
p p p p p p p p
. . . . . . . .
. . . . . . . .
. . . . . . . .
. . . . . . . .
P P P P P P P P
R N B Q K B N R

Sample console output:

  a b c d e f g h
8 r n b q k b n r 8
7 p p p p p p p p 7
6 . . . . . . . . 6
5 . . . . . . . . 5
4 . . . . . . . . 4
3 . . . . . . . . 3
2 P P P P P P P P 2
1 R N B Q K B N R 1
  a b c d e f g h

White pieces: Uppercase letters (B,Q,K,N,...)
Black pieces: Lowercase letters (b,q,k,n,...)

Additional info:
- Programmer: Ghazal Taheri Nozad
- Student ID: 4031226042
- IDE: Dev-C++ 6.3
- Standard: C++17 / Modern C++
- The project is completely standalone with no dependency on external libraries.