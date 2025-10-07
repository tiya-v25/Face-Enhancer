# Face Enhancement Tool

A C++ application that enhances blurred or low-quality face images using advanced image processing techniques.

## Features

- *Multiple Enhancement Methods:*
  - Full Enhancement Pipeline (denoising + contrast + sharpening)
  - Sharpening Focused Enhancement
  - Denoising Focused Enhancement
  - Contrast Focused Enhancement

- *Techniques Used:*
  - Unsharp Masking for sharpening
  - CLAHE (Contrast Limited Adaptive Histogram Equalization)
  - Non-local Means Denoising
  - Bilateral Filtering
  - Brightness/Contrast Adjustment

## Requirements

### Software Dependencies
- C++ Compiler (GCC 7+ or MSVC 2017+)
- CMake 3.10 or higher
- OpenCV 4.x (or OpenCV 3.x compatible)

### Operating Systems
- Windows 10/11
- Linux (Ubuntu 18.04+, Debian, Fedora, etc.)
- macOS 10.14+

## Installation

### Step 1: Install OpenCV

#### On Windows:
1. Download OpenCV from: https://opencv.org/releases/
2. Extract to C:\opencv
3. Add to system PATH: C:\opencv\build\x64\vc15\bin
4. Set environment variable: OpenCV_DIR = C:\opencv\build

### Step 2: Build the Project

#### Using CMake (Recommended):

bash
# Navigate to project directory
cd FaceEnhancer

# Create build directory
mkdir build
cd build

# Generate build files
cmake ..

# Compile
cmake --build .


#### On Windows with Visual Studio:
bash
mkdir build
cd build
cmake -G "Visual Studio 16 2019" -A x64 ..
cmake --build . --config Release


## Usage
### Basic Usage:
bash
./face_enhancer input_image.jpg


### Specify Output File:
bash
./face_enhancer input_image.jpg output_image.jpg


### Choose Enhancement Method:
bash
./face_enhancer input_image.jpg output_image.jpg 1


Methods:
- 1 - Full Enhancement (recommended for most cases)
- 2 - Sharpening Focused (for very blurry images)
- 3 - Denoising Focused (for noisy images)
- 4 - Contrast Focused (for low contrast images)

## Project Structure


FaceEnhancer/
├── main.cpp              # Main source code
├── CMakeLists.txt        # CMake configuration
├── README.md             # This file
├── input_images/         # Place your blurred images here
├── output_images/        # Enhanced images will be saved here
└── build/                # Build directory (created during compilation)


## Example Workflow

1. Place your blurred face image in the project folder (e.g., blurred_face.jpg)

2. Run the enhancer:
   bash
   ./face_enhancer blurred_face.jpg enhanced_face.jpg 1
   

3. View the result - a window will display before/after comparison

4. Find your enhanced image saved as enhanced_face.jpg

## Troubleshooting

### "OpenCV not found" Error:
- Make sure OpenCV is properly installed
- Set the OpenCV_DIR environment variable to your OpenCV installation path
- Try: export OpenCV_DIR=/usr/local/lib/cmake/opencv4 (Linux/Mac)

### Compilation Errors:
- Ensure C++11 or higher is enabled
- Check OpenCV version compatibility (code works with OpenCV 3.x and 4.x)
- Update CMake to version 3.10+

### Runtime Errors:
- Verify image file exists and path is correct
- Ensure image format is supported (JPG, PNG, BMP, TIFF)
- Check read/write permissions for input/output directories

## Creating Video Demo

To create a video demo showing your results:

## Algorithm Details

### Unsharp Masking
Sharpens images by subtracting a blurred version from the original and adding the difference back.

### CLAHE
Improves contrast by applying histogram equalization to small regions, preventing over-amplification.

### Non-Local Means Denoising
Removes noise by averaging similar patches throughout the image, preserving details.

### Bilateral Filter
Smooths images while preserving edges using spatial and intensity differences.

## Performance

- Average processing time: 1-3 seconds per image (depending on size and method)
- Recommended image size: 512x512 to 2048x2048 pixels
- Supports color and grayscale images


