# Face Enhancement Tool

A C++ application that enhances blurred or low-quality face images using advanced image processing techniques.

## Features
- Multiple Enhancement Methods:
  - Full Enhancement Pipeline (denoising + contrast + sharpening)
  - Sharpening Focused Enhancement
  - Denoising Focused Enhancement
  - Contrast Focused Enhancement
- Techniques Used:
  - Unsharp Masking for sharpening
  - CLAHE (Contrast Limited Adaptive Histogram Equalization)
  - Non-local Means Denoising
  - Bilateral Filtering
  - Brightness/Contrast Adjustment

## Requirements
- Software: C++ Compiler (GCC 7+ or MSVC 2017+), CMake 3.10+, OpenCV 4.x
- OS: Windows 10/11, Linux (Ubuntu 18.04+, Debian, Fedora), macOS 10.14+

## Installation & Usage (All Commands in One Bash Block)
```bash
# Download and extract OpenCV (Windows)
# From https://opencv.org/releases/ and extract to C:\opencv
# Add to PATH and set environment variable
setx OpenCV_DIR "C:\opencv\build"

# Navigate to project and create build directory
cd FaceEnhancer
mkdir build
cd build

# Generate build files with CMake
cmake ..

# Compile the project
cmake --build .

# Optional: Run with Visual Studio (Windows)
cmake -G "Visual Studio 16 2019" -A x64 ..
cmake --build . --config Release

# Run the enhancer (Basic Usage)
./face_enhancer input_image.jpg

# Run with output file
./face_enhancer input_image.jpg output_image.jpg

# Run with specific enhancement method (1=Full, 2=Sharpen, 3=Denoise, 4=Contrast)
./face_enhancer input_image.jpg output_image.jpg 1


