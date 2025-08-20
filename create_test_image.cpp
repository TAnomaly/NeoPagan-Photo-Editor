#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    // Create a 400x400 test image with gradient
    cv::Mat testImage(400, 400, CV_8UC3);
    
    // Create a colorful gradient
    for(int i = 0; i < testImage.rows; i++) {
        for(int j = 0; j < testImage.cols; j++) {
            int blue = (i * 255) / testImage.rows;
            int green = (j * 255) / testImage.cols;
            int red = ((i + j) * 255) / (testImage.rows + testImage.cols);
            
            testImage.at<cv::Vec3b>(i, j) = cv::Vec3b(blue, green, red);
        }
    }
    
    // Add some shapes
    cv::circle(testImage, cv::Point(200, 200), 50, cv::Scalar(255, 255, 255), -1);
    cv::rectangle(testImage, cv::Point(100, 100), cv::Point(150, 150), cv::Scalar(0, 255, 0), -1);
    
    // Save the test image
    cv::imwrite("test_image.jpg", testImage);
    std::cout << "Test image created: test_image.jpg" << std::endl;
    
    return 0;
}
