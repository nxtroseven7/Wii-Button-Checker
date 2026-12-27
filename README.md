# Wii Button Checker

A simple homebrew application for testing the buttons on a Wii Remote (Wiimote). The program starts automatically and asks the player to press one button at a time. If the button is not pressed within five seconds, it is marked as **NOT WORKING**.

Built with libogc, devkitPro, and WiiUse.

## Features

- Automatic 3-second startup countdown
- Checks 10 Wii Remote buttons:
  - A
  - B
  - 1
  - 2
  - +
  - -
  - D-pad Up
  - D-pad Down
  - D-pad Left
  - D-pad Right
- Five-second timeout for every button
- Working / not working status display
- Exit with the Wii Remote `HOME` button
- Shared button names and values in `source/buttons.h`

## Build

1. Connect a Wii Remote.
2. Launch the application.
3. Wait for the 3-second startup countdown.
4. Press each button shown on the screen.
5. The tester continues automatically after a successful press or timeout.
6. Press `HOME` at any time to exit.

## Source Files

- `source/template.c` — Wii initialization, button test flow, countdown, and console output
- `source/buttons.h` — Wii Remote button names and bitmask values
