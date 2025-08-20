#include "image_editor.h"
#include <iostream>
#include <string>

void printMenu() {
    std::cout << "\n=== PhotoShop Editor Menu ===" << std::endl;
    std::cout << "1. Load Image" << std::endl;
    std::cout << "2. Save Image" << std::endl;
    std::cout << "3. Reset to Original" << std::endl;
    std::cout << "\n--- Filters ---" << std::endl;
    std::cout << "4. Convert to Grayscale" << std::endl;
    std::cout << "5. Apply Blur" << std::endl;
    std::cout << "6. Apply Sharpen" << std::endl;
    std::cout << "7. Edge Detection" << std::endl;
    std::cout << "8. Invert Colors" << std::endl;
    std::cout << "\n--- Color Adjustments ---" << std::endl;
    std::cout << "9. Adjust Brightness" << std::endl;
    std::cout << "10. Adjust Contrast" << std::endl;
    std::cout << "11. Adjust Gamma" << std::endl;
    std::cout << "12. Adjust Hue" << std::endl;
    std::cout << "13. Adjust Saturation" << std::endl;
    std::cout << "\n--- Transformations ---" << std::endl;
    std::cout << "14. Rotate Image" << std::endl;
    std::cout << "15. Flip Horizontal" << std::endl;
    std::cout << "16. Flip Vertical" << std::endl;
    std::cout << "17. Resize Image" << std::endl;
    std::cout << "\n--- Drawing Tools ---" << std::endl;
    std::cout << "18. Set Brush Size" << std::endl;
    std::cout << "19. Set Brush Color" << std::endl;
    std::cout << "\n--- Other ---" << std::endl;
    std::cout << "20. Show Image" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "\nEnter your choice: ";
}

int main() {
    ImageEditor editor;
    int choice;
    std::string filename;
    
    std::cout << "Welcome to PhotoShop Editor!" << std::endl;
    std::cout << "First, load an image to get started." << std::endl;
    
    while (true) {
        printMenu();
        std::cin >> choice;
        
        switch (choice) {
            case 0:
                std::cout << "Goodbye!" << std::endl;
                return 0;
                
            case 1: // Load Image
                std::cout << "Enter image filename: ";
                std::cin >> filename;
                if (editor.loadImage(filename)) {
                    std::cout << "Image loaded successfully!" << std::endl;
                }
                break;
                
            case 2: // Save Image
                if (!editor.hasImage()) {
                    std::cout << "No image loaded!" << std::endl;
                    break;
                }
                std::cout << "Enter output filename: ";
                std::cin >> filename;
                if (editor.saveImage(filename)) {
                    std::cout << "Image saved successfully!" << std::endl;
                }
                break;
                
            case 3: // Reset to Original
                editor.resetToOriginal();
                std::cout << "Image reset to original!" << std::endl;
                break;
                
            case 4: // Grayscale
                editor.convertToGrayscale();
                std::cout << "Applied grayscale filter!" << std::endl;
                break;
                
            case 5: // Blur
                int kernelSize;
                std::cout << "Enter kernel size (odd number, default 5): ";
                std::cin >> kernelSize;
                if (kernelSize % 2 == 0) kernelSize++;
                editor.applyBlur(kernelSize);
                std::cout << "Applied blur filter!" << std::endl;
                break;
                
            case 6: // Sharpen
                editor.applySharpen();
                std::cout << "Applied sharpen filter!" << std::endl;
                break;
                
            case 7: // Edge Detection
                editor.applyEdgeDetection();
                std::cout << "Applied edge detection!" << std::endl;
                break;
                
            case 8: // Invert
                editor.applyInvert();
                std::cout << "Applied color inversion!" << std::endl;
                break;
                
            case 9: // Brightness
                double brightness;
                std::cout << "Enter brightness factor (0.1-3.0): ";
                std::cin >> brightness;
                editor.adjustBrightness(brightness);
                std::cout << "Adjusted brightness!" << std::endl;
                break;
                
            case 10: // Contrast
                double contrast;
                std::cout << "Enter contrast factor (0.1-3.0): ";
                std::cin >> contrast;
                editor.adjustContrast(contrast);
                std::cout << "Adjusted contrast!" << std::endl;
                break;
                
            case 11: // Gamma
                double gamma;
                std::cout << "Enter gamma value (0.1-3.0): ";
                std::cin >> gamma;
                editor.adjustGamma(gamma);
                std::cout << "Adjusted gamma!" << std::endl;
                break;
                
            case 12: // Hue
                double hue;
                std::cout << "Enter hue adjustment (-180 to 180): ";
                std::cin >> hue;
                editor.adjustHue(hue);
                std::cout << "Adjusted hue!" << std::endl;
                break;
                
            case 13: // Saturation
                double saturation;
                std::cout << "Enter saturation factor (0.1-3.0): ";
                std::cin >> saturation;
                editor.adjustSaturation(saturation);
                std::cout << "Adjusted saturation!" << std::endl;
                break;
                
            case 14: // Rotate
                double angle;
                std::cout << "Enter rotation angle (degrees): ";
                std::cin >> angle;
                editor.rotateImage(angle);
                std::cout << "Rotated image!" << std::endl;
                break;
                
            case 15: // Flip Horizontal
                editor.flipImage(1);
                std::cout << "Flipped horizontally!" << std::endl;
                break;
                
            case 16: // Flip Vertical
                editor.flipImage(0);
                std::cout << "Flipped vertically!" << std::endl;
                break;
                
            case 17: // Resize
                double scaleX, scaleY;
                std::cout << "Enter scale X (0.1-3.0): ";
                std::cin >> scaleX;
                std::cout << "Enter scale Y (0.1-3.0): ";
                std::cin >> scaleY;
                editor.resizeImage(scaleX, scaleY);
                std::cout << "Resized image!" << std::endl;
                break;
                
            case 18: // Brush Size
                int brushSize;
                std::cout << "Enter brush size (1-50): ";
                std::cin >> brushSize;
                editor.setBrushSize(brushSize);
                std::cout << "Brush size set!" << std::endl;
                break;
                
            case 19: // Brush Color
                int r, g, b;
                std::cout << "Enter RGB values (0-255):" << std::endl;
                std::cout << "Red: ";
                std::cin >> r;
                std::cout << "Green: ";
                std::cin >> g;
                std::cout << "Blue: ";
                std::cin >> b;
                editor.setBrushColor(cv::Scalar(b, g, r)); // OpenCV uses BGR
                std::cout << "Brush color set!" << std::endl;
                break;
                
            case 20: // Show Image
                editor.showImage();
                std::cout << "Press any key to continue..." << std::endl;
                editor.waitForKey();
                break;
                
            default:
                std::cout << "Invalid choice! Please try again." << std::endl;
                break;
        }
    }
    
    return 0;
}
