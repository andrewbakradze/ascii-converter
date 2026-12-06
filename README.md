# ascii-converter

A command-line tool written in C++ that turns images and videos into colorful ASCII art. It saves the result as an image or a video. The saved video has no sound.

![Example of colorful ASCII art](examples/ascii.png)

## Build

You need a compiler that supports C++23, CMake 4.2 or newer, and OpenCV.

Run these commands from the main project folder.

```sh
cmake -S . -B build
cmake --build build
```

## Usage

```sh
./build/ascii_converter image examples/example.jpg ascii.png
./build/ascii_converter video examples/video_example.mp4 ascii.mp4
```

After `image` or `video`, enter the path to the input file, then the path where you want to save the result.

Add `--columns 120` to use 120 characters per line. Run `./build/ascii_converter --help` to see all options.
