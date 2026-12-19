# Hangman: A GUI-Based Word-Guessing Game with User Authentication, Difficulty Levels and Theme Persistence


## Overview

**Hangman** is a desktop game built with **C** and **raylib** where players can *register*, *log in* or *play* as *guests*, *guess* hidden words, choose a *difficulty*, *customize* backgrounds, and view their *statistics*.


## Features

| Feature | Description |
| --- | --- |
| **Registration** | Create an account with a username and password |
| **Login** | Sign in with an existing username and password |
| **Guest Mode** | Play the game without registering or logging in |
| **Hangman Gameplay** | Guess letters to reveal the hidden word before running out of attempts |
| **Guess Validation** | Repeated guesses do not cost a strike, and non-letter input is ignored |
| **Progressive Drawing** | A new part of the hangman is drawn after each incorrect guess |
| **Theme Customization** | Choose and save one of eight background themes to your account for future sessions |
| **Player Statistics**  | View matches played, wins, losses, win rate, and streaks |
| **Difficulty** | Difficulty is based on distinct letters: Easy ≤ 5, Medium 6–7, Hard ≥ 8 |
| **Cross-Platform Support** | The game has been tested on Windows and macOS; Linux compatibility has not been tested |


## Repository Structure

```bash
/cse115-group03
├── /.vscode                    # VS Code settings
│   ├── c_cpp_properties.json   # C/C++ IntelliSense
│   ├── launch.json             # Debug launch settings
│   ├── settings.json           # Editor preferences
│   └── tasks.json              # Build task definitions
├── /Assets                     # Fonts used by the program
│   ├── AtkinsonHyperlegibleNext-Regular.ttf    
│   └── AtkinsonHyperlegibleNext-SemiBold.ttf
├── /data                       # Local game data
│   ├── player_records.bin      # Player statistics
│   ├── settings.txt            # Saved theme choices
│   └── users.txt               # Account records
├── /obj                        # Compiled object files
├── /Others                     # Project deliverables
│   ├── HANGMAN_Demo_Video.mp4  # Gameplay demonstration video
│   ├── Hangman_Presentation.pptx # Project presentation slides
│   └── Hang_Report.pdf         # Final project report
├── /src                        # Program source files
│   ├── auth.c                  # Registration and login logic
│   ├── auth.h                  # Registration and login declarations
│   ├── game_menu.c             # Home screen graphics
│   ├── game.c                  # Letter case conversion helper
│   ├── game.h                  # Game function declarations
│   ├── interface.c             # GUI and gameplay logic
│   ├── interface.h             # GUI declarations
│   ├── main.c                  # Application entry point
│   ├── player_stats.c          # Statistics tracking and display
│   ├── player_stats.h          # Statistics types and declarations
│   ├── theme.c                 # Theme loading and saving
│   ├── theme.h                 # Theme function declarations
│   ├── word.c                  # Word list and selection
│   └── word.h                  # Word types and declarations
├── Hangman.exe                 # Prebuilt Windows executable
├── Makefile                    # Build configuration
├── README.md                   # Project documentation
└── requirements.txt            # Required tools and libraries 
```


## Run on Windows without compiling

The repository includes a prebuilt Windows executable. Clone or download the repository,<br>
keep `Hangman.exe`, `Assets/`, and `data/` together, then run `Hangman.exe` from the project folder.


## Download the Windows release

[Download the Windows release](https://github.com/rens-07/cse115-group03/releases/tag/v1.0.1), extract the ZIP, and run `Hangman.exe`.


## Installation

**Clone the repository**
```bash
git clone https://github.com/rens-07/cse115-group03.git
```


## Prerequisites

- Visual Studio Code
- GCC Compiler
- GNU Make
- Raylib
- GDB debugger
- C/C++ extension for VS Code 


## Quick Start

- Open the project in VS Code.
- Press `F5` to run the program.


## Group Members

| Name | Student ID |
| --- | --- |
| Md. Shahadat Hossain | 2632475042 |
| Golam Morshed Abir | 2632598042 |
| Md. Nabidul Islam Nafi | 2631008042 |
| Iftekhar Hossen | 2631654042 |