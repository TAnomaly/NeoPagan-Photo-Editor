#ifndef IMAGE_EDITOR_H
#define IMAGE_EDITOR_H

#include <opencv2/opencv.hpp>
#include <string>

class ImageEditor {
private:
    cv::Mat originalImage;
    cv::Mat currentImage;
    cv::Mat displayImage;
    std::string windowName;
    bool isDrawing;
    cv::Point lastPoint;
    int brushSize;
    cv::Scalar brushColor;
    
    // Mouse callback function
    static void onMouse(int event, int x, int y, int flags, void* userdata);
    
public:
    ImageEditor();
    ~ImageEditor();
    
    // Image operations
    bool loadImage(const std::string& filename);
    bool saveImage(const std::string& filename);
    void resetToOriginal();
    
    // Basic filters
    void convertToGrayscale();
    void applyBlur(int kernelSize = 5);
    void applySharpen();
    void applyEdgeDetection();
    void applyInvert();
    
    // Color adjustments
    void adjustBrightness(double factor);
    void adjustContrast(double factor);
    void adjustGamma(double gamma);
    void adjustHue(double hue);
    void adjustSaturation(double saturation);
    
    // Geometric transformations
    void rotateImage(double angle);
    void flipImage(int flipCode);
    void resizeImage(double scaleX, double scaleY);
    
    // Drawing tools
    void setBrushSize(int size);
    void setBrushColor(cv::Scalar color);
    void startDrawing();
    void stopDrawing();
    
    // Display
    void showImage();
    void updateDisplay();
    void waitForKey();
    void closeWindows();
    
    // Getters
    cv::Mat getCurrentImage() const { return currentImage; }
    bool hasImage() const { return !originalImage.empty(); }
};

#endif // IMAGE_EDITOR_H
