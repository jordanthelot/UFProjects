Minesweeper (Spring 2024)
-------------------------
Author: Jordan Thelot
UFID: [Your UFID Here]
Course: COP [Your Course Number] Section [Your Section Here]
Instructor: [Your Instructor Here]
Date: [Submission Date Here]

Description:
------------
This project implements a fully functional Minesweeper game in C++ using the SFML graphics library. The game supports variable board sizes and mine counts, user leaderboards, pause/resume, debug mode, and a polished graphical user interface.

The Minesweeper game reads board configuration from `config.cfg` (columns, rows, mines) and displays a welcome window, game window, and leaderboard window according to the project specification. The game tracks best times per user and supports a leaderboard saved to `leaderboard.txt`.

How to Compile:
---------------
1. Make sure SFML is installed on your machine.
   - SFML download: https://www.sfml-dev.org/
   - For Mac: `brew install sfml`
   - For Windows: See SFML website for instructions.

2. Compile with g++ (or clang++), linking the SFML libraries:
3. Make sure all asset files (`digits.png`, `font.ttf`, all `face_*.png`, etc.) and `config.cfg` are in the same directory as the executable.

How to Run:
-----------
Run the game from the terminal or your IDE:

Made on Clion

-Only big error is the leaderboard, which is not dynamic and not formatted properly. Otherwise, all things like the text not being centered, are formatting issues and such.