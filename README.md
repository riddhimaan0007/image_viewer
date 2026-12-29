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

## Credits
Based on a YouTube tutorial: <video link>. I added command-line loading,
fit-to-screen and grayscale.