# Music Playlist Manager

A console-based Music Playlist Manager written in **C**. The project
uses a **doubly linked list** to store songs and provides basic playlist
management and simulated music-player controls.

> **Note:** This is a learning project. It does not play actual
> MP3/audio files. Playback time and the progress bar are simulated.

## Features

-   Add songs dynamically using `malloc()`.
-   Store each song's ID, name, artist, and duration.
-   Display the playlist.
-   Search for a song by ID or exact song name.
-   Navigate between songs using the left and right arrow keys.
-   Play and pause simulated playback.
-   Display the current song, playback timer, progress bar, and player
    status.
-   Automatically move to the next song when the current song finishes.
-   View the playlist separately from the player screen.
-   Free dynamically allocated memory before exiting.

## Technologies Used

-   **Language:** C
-   **Data structure:** Doubly linked list
-   **Compiler/IDE:** GCC (MinGW) / Code::Blocks
-   **Platform-specific libraries:** `windows.h` and `conio.h`

## How It Works

Each song is stored in a dynamically allocated node containing:

-   Song ID
-   Song name
-   Artist name
-   Duration
-   Pointer to the previous song (`prev`)
-   Pointer to the next song (`next`)

The playlist is maintained using three pointers:

-   `head` -- points to the first song.
-   `tail` -- points to the last song.
-   `current` -- points to the currently selected song in the player.

## Controls

  Key   Action
  ----- -----------------------
  `P`   Play / Pause
  `←`   Previous song
  `→`   Next song
  `A`   Add a song
  `S`   Search for a song
  `L`   View the playlist
  `Q`   Exit the music player

## Run the Project

### Using Code::Blocks

1.  Open the project in Code::Blocks, or create a new C project.
2.  Add `main.c` to the project.
3.  Build and run the program.

### Using GCC / MinGW

Open a terminal in the folder containing `main.c` and run:

``` bash
gcc main.c -o music_player
```

Then run the executable:

``` bash
music_player.exe
```

The program uses Windows-specific headers (`windows.h` and `conio.h`),
so it is intended to be compiled and run in a compatible Windows
environment such as MinGW.

## Duration Input

Enter the duration in **decimal minutes**.

For example:

-   `1.00` represents 1 minute.
-   `1.30` represents 1.30 decimal minutes (approximately 1 minute 18
    seconds), not 1 minute 30 seconds.

## Current Limitations

-   No actual audio files are played.
-   Playback time is simulated.
-   The current implementation uses Windows-specific console functions
    and is not directly portable to Linux/macOS.
-   Song search uses an exact name match.

## Planned Improvements

-   Display the playlist in reverse order.
-   Insert a song at the beginning.
-   Insert a song at the end.
-   Insert a song at a selected position.
-   Delete a song by ID or name.

## Learning Objectives

This project is intended to practise:

-   Structures (`struct`)
-   Pointers and pointer-to-pointer parameters
-   Dynamic memory allocation (`malloc()` and `free()`)
-   Doubly linked lists
-   String handling
-   Searching and traversal
-   Keyboard input and basic console interaction

## Developer

Abhijith U Prabhu
