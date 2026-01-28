# CLI Hangman in C

**ARCHIVE:** This repository contains my very first programming project. I have kept it public to document my learning journey, though I have recently refactored it to run on Linux.

## About
This is a command-line interface (CLI) implementation of the classic Hangman game, written in C. It features dynamic memory allocation, file I/O for random word selection, and multiple difficulty levels.

**Created:** 2023 (Original Windows/Visual Studio Version)  
**Refactored:** 2026 (Ported to Linux/Standard C)

## Features
* **Dynamic Word Selection:** Reads from `words.txt` or `longwords.txt` to pick random words.
* **Difficulty Levels:**
    * Beginner (10 mistakes allowed)
    * Intermediate (8 mistakes)
    * Hard (6 mistakes)
    * Extreme (4 mistakes)

## Technical Retrospective
Looking back at this code, it highlights several concepts I was learning at the time:
* **Pointers & Memory:** Using `malloc` and `free` to handle dynamic strings.
* **File I/O:** parsing text files in C.
* **Input Buffering:** Handling `stdin` and sanitizing user input.

## How to Run (Linux/Mac)

1. **Compile:**
   `gcc hangman.c -o hangman`

2. **Run:** `./hangman`  
(Note: Ensure words.txt and longwords.txt are in the same directory as the executable.)