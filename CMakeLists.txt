cmake_minimum_required(VERSION 3.10)
project(FaceEnhancer CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenCV
find_package(OpenCV REQUIRED)

# Add executable (assuming main.cpp is present)
add_executable(face_enhancer main.cpp)

# Link libraries
target_link_libraries(face_enhancer ${OpenCV_LIBS})