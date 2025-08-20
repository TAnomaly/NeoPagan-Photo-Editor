# PhotoShop Editor

A basic Photoshop-like image editor built with C++ and OpenCV, featuring various image processing filters and tools.

## Features

### 🖼️ Image Operations
- **Load Images**: Support for common image formats (JPG, PNG, BMP, etc.)
- **Save Images**: Save edited images in various formats
- **Reset to Original**: Restore the original image

### 🎨 Filters
- **Grayscale**: Convert image to black and white
- **Blur**: Apply Gaussian blur with customizable kernel size
- **Sharpen**: Enhance image details using convolution
- **Edge Detection**: Detect edges using Canny algorithm
- **Color Inversion**: Invert all colors in the image

### 🌈 Color Adjustments
- **Brightness**: Adjust image brightness (0.1-3.0)
- **Contrast**: Modify image contrast (0.1-3.0)
- **Gamma Correction**: Adjust gamma values (0.1-3.0)
- **Hue Adjustment**: Shift colors (-180 to 180 degrees)
- **Saturation**: Control color intensity (0.1-3.0)

### 🔄 Geometric Transformations
- **Rotation**: Rotate image by any angle
- **Flip Horizontal**: Mirror image horizontally
- **Flip Vertical**: Mirror image vertically
- **Resize**: Scale image by X and Y factors

### ✏️ Drawing Tools
- **Brush Size**: Set drawing brush size (1-50 pixels)
- **Brush Color**: Choose RGB color for drawing
- **Mouse Drawing**: Click and drag to draw on the image

## Installation

### Prerequisites
- C++ compiler (GCC, Clang, or MSVC)
- CMake (version 3.10 or higher)
- OpenCV (version 4.x recommended)

### Install OpenCV

#### Ubuntu/Debian:
```bash
sudo apt update
sudo apt install libopencv-dev
```

#### macOS:
```bash
brew install opencv
```

#### Windows:
Download from [OpenCV website](https://opencv.org/releases/) or use vcpkg:
```bash
vcpkg install opencv
```

### Build the Project

1. Clone or download the project files
2. Create a build directory:
```bash
mkdir build
cd build
```

3. Configure with CMake:
```bash
cmake ..
```

4. Build the project:
```bash
make
```

## Usage

1. Run the program:
```bash
./photoshop_editor
```

2. Load an image:
   - Choose option 1 from the menu
   - Enter the image filename (e.g., `image.jpg`)

3. Apply filters and adjustments:
   - Use the menu options to apply various effects
   - Each operation is applied immediately to the current image

4. Drawing:
   - Set brush size and color (options 18-19)
   - Choose option 20 to show the image window
   - Click and drag to draw on the image
   - Press any key to return to the menu

5. Save your work:
   - Choose option 2 to save the edited image
   - Enter the output filename

## Example Workflow

```
1. Load Image → Enter: laura.jpg
2. Apply Blur → Enter kernel size: 7
3. Adjust Brightness → Enter factor: 1.2
4. Show Image → Press any key to continue
5. Save Image → Enter: laura_edited.jpg
```

## File Structure

```
photoshop_editor/
├── main.cpp              # Main program with menu system
├── image_editor.h        # Header file for ImageEditor class
├── image_editor.cpp      # Implementation of ImageEditor class
├── CMakeLists.txt        # CMake build configuration
└── README.md            # This file
```

## Technical Details

- **Language**: C++17
- **Library**: OpenCV 4.x
- **Architecture**: Object-oriented design with separate header and implementation files
- **GUI**: OpenCV HighGUI for image display and mouse interaction
- **Image Processing**: Real-time processing with immediate visual feedback

## Tips

- **Kernel Size**: For blur effects, use odd numbers (3, 5, 7, etc.)
- **Color Values**: RGB values range from 0-255
- **Drawing**: The drawing tool works in the image window, not the console
- **Undo**: Use "Reset to Original" to undo all changes
- **File Formats**: Supports most common image formats

## Troubleshooting

- **"Could not load image"**: Check if the image file exists and is in a supported format
- **"No image loaded"**: Load an image first before applying operations
- **Build errors**: Ensure OpenCV is properly installed and CMake can find it
- **Display issues**: Make sure your system supports OpenCV's GUI features

## Future Enhancements

- Undo/Redo functionality
- Layer system
- More advanced filters (sepia, vintage, etc.)
- Text overlay
- Selection tools
- Batch processing
- Plugin system

## License

This project is open source and available under the MIT License.
