cmake_minimum_required(VERSION 3.10)
project(PhotoShopEditor)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenCV
find_package(OpenCV REQUIRED)

# Include directories
include_directories(${OpenCV_INCLUDE_DIRS})

# Add executable
add_executable(photoshop_editor 
    main.cpp
    image_editor.cpp
)

# Link libraries
target_link_libraries(photoshop_editor ${OpenCV_LIBS})

# Print OpenCV version for verification
message(STATUS "OpenCV version: ${OpenCV_VERSION}")
message(STATUS "OpenCV libraries: ${OpenCV_LIBS}")
message(STATUS "OpenCV include path: ${OpenCV_INCLUDE_DIRS}")
