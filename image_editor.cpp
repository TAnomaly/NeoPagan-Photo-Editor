#include "image_editor.h"
#include <iostream>

ImageEditor::ImageEditor() : windowName("PhotoShop Editor"), isDrawing(false), brushSize(5), brushColor(0, 0, 255) {
    cv::namedWindow(windowName, cv::WINDOW_AUTOSIZE);
    cv::setMouseCallback(windowName, onMouse, this);
}

ImageEditor::~ImageEditor() {
    closeWindows();
}

void ImageEditor::onMouse(int event, int x, int y, int flags, void* userdata) {
    (void)flags; // Suppress unused parameter warning
    ImageEditor* editor = static_cast<ImageEditor*>(userdata);
    
    if (event == cv::EVENT_LBUTTONDOWN) {
        editor->lastPoint = cv::Point(x, y);
        editor->isDrawing = true;
    }
    else if (event == cv::EVENT_MOUSEMOVE && editor->isDrawing) {
        cv::line(editor->currentImage, editor->lastPoint, cv::Point(x, y), editor->brushColor, editor->brushSize);
        editor->lastPoint = cv::Point(x, y);
        editor->updateDisplay();
    }
    else if (event == cv::EVENT_LBUTTONUP) {
        editor->isDrawing = false;
    }
}

bool ImageEditor::loadImage(const std::string& filename) {
    originalImage = cv::imread(filename);
    if (originalImage.empty()) {
        std::cerr << "Error: Could not load image " << filename << std::endl;
        return false;
    }
    currentImage = originalImage.clone();
    displayImage = currentImage.clone();
    updateDisplay();
    return true;
}

bool ImageEditor::saveImage(const std::string& filename) {
    if (currentImage.empty()) {
        std::cerr << "Error: No image to save!" << std::endl;
        return false;
    }
    return cv::imwrite(filename, currentImage);
}

void ImageEditor::resetToOriginal() {
    if (!originalImage.empty()) {
        currentImage = originalImage.clone();
        updateDisplay();
    }
}

// Basic filters
void ImageEditor::convertToGrayscale() {
    if (currentImage.empty()) return;
    cv::cvtColor(currentImage, currentImage, cv::COLOR_BGR2GRAY);
    cv::cvtColor(currentImage, currentImage, cv::COLOR_GRAY2BGR);
    updateDisplay();
}

void ImageEditor::applyBlur(int kernelSize) {
    if (currentImage.empty()) return;
    cv::GaussianBlur(currentImage, currentImage, cv::Size(kernelSize, kernelSize), 0);
    updateDisplay();
}

void ImageEditor::applySharpen() {
    if (currentImage.empty()) return;
    cv::Mat kernel = (cv::Mat_<float>(3, 3) << 
        0, -1, 0,
        -1, 5, -1,
        0, -1, 0);
    cv::filter2D(currentImage, currentImage, -1, kernel);
    updateDisplay();
}

void ImageEditor::applyEdgeDetection() {
    if (currentImage.empty()) return;
    cv::Mat gray, edges;
    cv::cvtColor(currentImage, gray, cv::COLOR_BGR2GRAY);
    cv::Canny(gray, edges, 50, 150);
    cv::cvtColor(edges, currentImage, cv::COLOR_GRAY2BGR);
    updateDisplay();
}

void ImageEditor::applyInvert() {
    if (currentImage.empty()) return;
    cv::bitwise_not(currentImage, currentImage);
    updateDisplay();
}

// Color adjustments
void ImageEditor::adjustBrightness(double factor) {
    if (currentImage.empty()) return;
    currentImage.convertTo(currentImage, -1, 1, factor);
    updateDisplay();
}

void ImageEditor::adjustContrast(double factor) {
    if (currentImage.empty()) return;
    currentImage.convertTo(currentImage, -1, factor, 0);
    updateDisplay();
}

void ImageEditor::adjustGamma(double gamma) {
    if (currentImage.empty()) return;
    cv::Mat lookUpTable(1, 256, CV_8U);
    for (int i = 0; i < 256; i++) {
        lookUpTable.at<uchar>(i) = cv::saturate_cast<uchar>(pow(i / 255.0, gamma) * 255.0);
    }
    cv::LUT(currentImage, lookUpTable, currentImage);
    updateDisplay();
}

void ImageEditor::adjustHue(double hue) {
    if (currentImage.empty()) return;
    cv::Mat hsv;
    cv::cvtColor(currentImage, hsv, cv::COLOR_BGR2HSV);
    std::vector<cv::Mat> channels;
    cv::split(hsv, channels);
    channels[0] += hue;
    cv::merge(channels, hsv);
    cv::cvtColor(hsv, currentImage, cv::COLOR_HSV2BGR);
    updateDisplay();
}

void ImageEditor::adjustSaturation(double saturation) {
    if (currentImage.empty()) return;
    cv::Mat hsv;
    cv::cvtColor(currentImage, hsv, cv::COLOR_BGR2HSV);
    std::vector<cv::Mat> channels;
    cv::split(hsv, channels);
    channels[1] *= saturation;
    cv::merge(channels, hsv);
    cv::cvtColor(hsv, currentImage, cv::COLOR_HSV2BGR);
    updateDisplay();
}

// Geometric transformations
void ImageEditor::rotateImage(double angle) {
    if (currentImage.empty()) return;
    cv::Point2f center(currentImage.cols / 2.0, currentImage.rows / 2.0);
    cv::Mat rotationMatrix = cv::getRotationMatrix2D(center, angle, 1.0);
    cv::warpAffine(currentImage, currentImage, rotationMatrix, currentImage.size());
    updateDisplay();
}

void ImageEditor::flipImage(int flipCode) {
    if (currentImage.empty()) return;
    cv::flip(currentImage, currentImage, flipCode);
    updateDisplay();
}

void ImageEditor::resizeImage(double scaleX, double scaleY) {
    if (currentImage.empty()) return;
    cv::resize(currentImage, currentImage, cv::Size(), scaleX, scaleY);
    updateDisplay();
}

// Drawing tools
void ImageEditor::setBrushSize(int size) {
    brushSize = size;
}

void ImageEditor::setBrushColor(cv::Scalar color) {
    brushColor = color;
}

void ImageEditor::startDrawing() {
    isDrawing = true;
}

void ImageEditor::stopDrawing() {
    isDrawing = false;
}

// Display
void ImageEditor::showImage() {
    if (!currentImage.empty()) {
        cv::imshow(windowName, currentImage);
    }
}

void ImageEditor::updateDisplay() {
    displayImage = currentImage.clone();
    cv::imshow(windowName, displayImage);
    
    // Auto-save for WSL2 users who can't see GUI
    if (!currentImage.empty()) {
        cv::imwrite("current_edit.jpg", currentImage);
    }
}

void ImageEditor::waitForKey() {
    cv::waitKey(0);
}

void ImageEditor::closeWindows() {
    cv::destroyAllWindows();
}
