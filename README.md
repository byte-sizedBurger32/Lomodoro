<div align="center">

<img src="iconLom.png" width="110" alt="Lomodoro icon">

# Lomodoro

A small Pomodoro timer for Windows, written in C++ with [raylib](https://www.raylib.com/).

<img src="screenshots/running.png" width="640" alt="Lomodoro counting down a work session">

</div>

## About

Lomodoro is a personal project: a desktop timer that runs the full Pomodoro cycle in one small window. I wrote the C++ code myself, without AI-generated code.

## Features

- 25-minute work sessions, 5-minute breaks, and a 15-minute long break after every fourth session
- Moves to the next phase automatically and stops after four full rounds
- Different alarm sounds for the end of a work session or short break, the end of a long break, and the end of the last round
- Play/pause, reset and skip buttons with hover and press states
- Keeps counting while minimized

## Controls

| Action | Mouse | Keyboard |
| --- | --- | --- |
| Start or pause | Play/pause button | `Space` |
| Reset everything | **Reset** | `R` |
| Skip to the next phase | **Next** | |
| Quit | Close the window | `Esc` |

<div align="center">
<img src="screenshots/paused.png" width="480" alt="Lomodoro paused at 25:00">
</div>

## How it works

The timer is a small state machine: `Work`, `Break`, `LongBreak` and `Done`. Its state lives in one `Timer` struct, and `nextMode()` decides what comes next. The main loop runs at 60 FPS and handles input, updates the timer, then draws. Frame time is added up, and the clock ticks once for each full second.

The project grew in three steps, all kept here:

1. [`Practice1.cpp`](Practice1.cpp): a console countdown that loops through the sessions
2. [`Practice2.cpp`](Practice2.cpp): the same idea rebuilt as a state machine
3. [`window.cpp`](window.cpp): the finished app, with a window, buttons and sound

## Build it

You need [MSYS2](https://www.msys2.org/). In its **UCRT64** terminal, install the compiler and raylib:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib
```

Then, from the project folder:

```bash
windres app.rc -o app.o
g++ window.cpp app.o -o Lomodoro.exe -lraylib -mwindows
```

The alarms are standard Windows sounds, so they are not included. Copy them from your own system:

```bash
cp /c/Windows/Media/Alarm01.wav alarm.wav
cp /c/Windows/Media/Alarm02.wav alarm2.wav
cp /c/Windows/Media/Alarm03.wav alarm3.wav
```

Run it from the same terminal and folder so it can find raylib, the background and the sounds:

```bash
./Lomodoro.exe
```

The timer also works without the sound files, but silently.
