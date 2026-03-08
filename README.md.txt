# Quiz Battle Game (C++)
### Semester 1 - Programming Fundamentals Project

A competitive, console-based quiz application developed in C++ that tests general knowledge across 30 different topics, including science, history, and geography.

## 🚀 Features
* **Dual Game Modes:** Supports both Single Player and a competitive Double Player "Battle" mode.
* **Randomized Questions:** Uses `srand` to pick 10 unique questions from a pool of 30 for every game session.
* **Persistent Hall of Fame:** Saves player names and high scores to a local `leaderboard.txt` file using file handling (ofstream).
* **Robust Logic:** Includes duplicate question tracking to ensure no player sees the same question twice in one round.

## 🎮 How to Play
1. **Single Player:** Answer 10 random questions to set your high score.
2. **Double Player:** Compete head-to-head. Each player answers 10 questions (20 total per round).
3. **Hall of Fame:** View past scores stored on your local machine.

## 🛠️ Technical Implementation
* **Data Structures:** Utilized `struct` to manage `Question` data (text, options, correct index) and `Player` information.
* **File I/O:** Implemented `ifstream` and `ofstream` for reading and appending to the leaderboard.
* **Memory Management:** Used `cin.ignore()` to handle input buffers between name entries and menu selections.

## 📋 How to Run
1. Ensure you have a C++ compiler installed (like MinGW or GCC).
2. Open your terminal/CMD and navigate to the project folder.
3. Compile the code:
   ```cmd
   g++ "Quiz Battle Game.cpp" -o QuizBattle