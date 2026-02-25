# X11 Click Indicator

Minimal X11-based click indicator written in C++.

Designed for screen recording and usability testing on Linux
without intercepting input or introducing UI lag.

## Requirements

- X11 session
- libX11
- libXfixes
- libXext
- libXrender
- A compositor (e.g., picom) for transparency

## Build

g++ click.cpp -o click -lX11 -lXfixes -lXext -lXrender -pthread

## Run

./click

## Notes

A running compositor (e.g., picom) is required for transparency.
Without it, the screen may appear black.
