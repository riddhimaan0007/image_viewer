# Image Viewer
A PPM image viewer written in C with SDL2.

## Features
- Opens binary (P6) PPM images of any size
- Shrinks large images to fit the screen
- Press G for grayscale, Esc to close

## Build (Windows, MSYS2)
    gcc viewer.c -o viewer -lmingw32 -lSDL2main -lSDL2

## Run
    viewer image.ppm

Convert other images with: ffmpeg -i photo.jpg image.ppm

## Controls
- G: grayscale
- I: invert colours
- F: flip horizontally
- V: flip vertically
- R: 90 Degree Clockwise rotation
- +/- Centre zoom / zoom out
- 0: reset zoom
- b/n: increase / decrease brightness
- c/x: increase / decrease contrast
- z: reset brightness and contrast
- Arrow keys: Panning during zoom
- Esc: close