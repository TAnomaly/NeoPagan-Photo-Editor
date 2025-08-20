#include "gui_editor.h"
#include <QApplication>
#include <QMouseEvent>
#include <QPainter>
#include <QMessageBox>
#include <QColorDialog>
#include <QMenuBar>
#include <QStatusBar>
#include <QToolBar>
#include <QAction>
#include <QFileDialog>
#include <QInputDialog>
#include <iostream>

// Convert cv::Mat to QImage
QImage matToQImage(const cv::Mat &mat) {
    if (mat.empty()) return QImage();
    
    if (mat.type() == CV_8UC3) {
        cv::Mat rgb;
        cv::cvtColor(mat, rgb, cv::COLOR_BGR2RGB);
        return QImage(rgb.data, rgb.cols, rgb.rows, rgb.step, QImage::Format_RGB888).copy();
    } else if (mat.type() == CV_8UC1) {
        return QImage(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_Grayscale8).copy();
    } else if (mat.type() == CV_8UC4) {
        cv::Mat rgb;
        cv::cvtColor(mat, rgb, cv::COLOR_BGRA2RGB);
        return QImage(rgb.data, rgb.cols, rgb.rows, rgb.step, QImage::Format_RGB888).copy();
    }
    return QImage();
}

// Convert QImage to cv::Mat
cv::Mat qImageToMat(const QImage &image) {
    QImage rgb = image.convertToFormat(QImage::Format_RGB888);
    cv::Mat mat(rgb.height(), rgb.width(), CV_8UC3, (void*)rgb.bits(), rgb.bytesPerLine());
    cv::Mat bgr;
    cv::cvtColor(mat, bgr, cv::COLOR_RGB2BGR);
    return bgr;
}

// GUIEditor Implementation
GUIEditor::GUIEditor(QWidget *parent) : QMainWindow(parent), brushSize(5), brushColor(0, 0, 255), isDrawing(false) {
    setWindowTitle("PhotoShop Editor - GUI Version");
    setMinimumSize(1000, 700);
    resize(1200, 800);
    setupUI();
}

GUIEditor::~GUIEditor() {
}

void GUIEditor::setupUI() {
    // Create central widget
    QWidget *centralWidget = new QWidget;
    setCentralWidget(centralWidget);
    
    // Create main layout
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    
    // Create image widget
    imageWidget = new ImageWidget;
    mainLayout->addWidget(imageWidget, 1);
    
    // Create control panel
    QVBoxLayout *controlLayout = new QVBoxLayout;
    mainLayout->addLayout(controlLayout);
    
    // Create control groups
    // createImageControls();
    // createFilterControls();
    // createColorControls();
    // createTransformControls();
    // createDrawingControls();
    
    // Add control groups to layout
    QGroupBox *imageGroup = new QGroupBox("Image Operations");
    QVBoxLayout *imageGroupLayout = new QVBoxLayout;
    QPushButton *loadBtn = new QPushButton("Load Image");
    QPushButton *saveBtn = new QPushButton("Save Image");
    QPushButton *resetBtn = new QPushButton("Reset");
    imageGroupLayout->addWidget(loadBtn);
    imageGroupLayout->addWidget(saveBtn);
    imageGroupLayout->addWidget(resetBtn);
    imageGroup->setLayout(imageGroupLayout);
    controlLayout->addWidget(imageGroup);
    
    // Connect buttons
    connect(loadBtn, &QPushButton::clicked, this, &GUIEditor::loadImage);
    connect(saveBtn, &QPushButton::clicked, this, &GUIEditor::saveImage);
    connect(resetBtn, &QPushButton::clicked, this, &GUIEditor::resetImage);
    
    // Create Filters group
    QGroupBox *filterGroup = new QGroupBox("Filters");
    QVBoxLayout *filterLayout = new QVBoxLayout;
    QPushButton *grayscaleBtn = new QPushButton("Grayscale");
    QPushButton *blurBtn = new QPushButton("Blur");
    QPushButton *sharpenBtn = new QPushButton("Sharpen");
    QPushButton *edgeBtn = new QPushButton("Edge Detection");
    QPushButton *invertBtn = new QPushButton("Invert Colors");
    
    filterLayout->addWidget(grayscaleBtn);
    filterLayout->addWidget(blurBtn);
    filterLayout->addWidget(sharpenBtn);
    filterLayout->addWidget(edgeBtn);
    filterLayout->addWidget(invertBtn);
    filterGroup->setLayout(filterLayout);
    controlLayout->addWidget(filterGroup);
    
    connect(grayscaleBtn, &QPushButton::clicked, this, &GUIEditor::applyGrayscale);
    connect(blurBtn, &QPushButton::clicked, this, &GUIEditor::applyBlur);
    connect(sharpenBtn, &QPushButton::clicked, this, &GUIEditor::applySharpen);
    connect(edgeBtn, &QPushButton::clicked, this, &GUIEditor::applyEdgeDetection);
    connect(invertBtn, &QPushButton::clicked, this, &GUIEditor::applyInvert);
    
    // Create menu bar
    QMenuBar *menuBar = this->menuBar();
    QMenu *fileMenu = menuBar->addMenu("File");
    QAction *loadAction = fileMenu->addAction("Load Image");
    QAction *saveAction = fileMenu->addAction("Save Image");
    QAction *exitAction = fileMenu->addAction("Exit");
    
    connect(loadAction, &QAction::triggered, this, &GUIEditor::loadImage);
    connect(saveAction, &QAction::triggered, this, &GUIEditor::saveImage);
    connect(exitAction, &QAction::triggered, this, &QApplication::quit);
    
    // Status bar
    statusBar()->showMessage("Ready");
}

void GUIEditor::createImageControls() {
    QGroupBox *group = new QGroupBox("Image Operations");
    QVBoxLayout *layout = new QVBoxLayout;
    
    QPushButton *loadBtn = new QPushButton("Load Image");
    QPushButton *saveBtn = new QPushButton("Save Image");
    QPushButton *resetBtn = new QPushButton("Reset to Original");
    
    layout->addWidget(loadBtn);
    layout->addWidget(saveBtn);
    layout->addWidget(resetBtn);
    
    connect(loadBtn, &QPushButton::clicked, this, &GUIEditor::loadImage);
    connect(saveBtn, &QPushButton::clicked, this, &GUIEditor::saveImage);
    connect(resetBtn, &QPushButton::clicked, this, &GUIEditor::resetImage);
    
    group->setLayout(layout);
}

void GUIEditor::createFilterControls() {
    QGroupBox *group = new QGroupBox("Filters");
    QVBoxLayout *layout = new QVBoxLayout;
    
    QPushButton *grayscaleBtn = new QPushButton("Grayscale");
    QPushButton *blurBtn = new QPushButton("Blur");
    QPushButton *sharpenBtn = new QPushButton("Sharpen");
    QPushButton *edgeBtn = new QPushButton("Edge Detection");
    QPushButton *invertBtn = new QPushButton("Invert Colors");
    
    layout->addWidget(grayscaleBtn);
    layout->addWidget(blurBtn);
    layout->addWidget(sharpenBtn);
    layout->addWidget(edgeBtn);
    layout->addWidget(invertBtn);
    
    connect(grayscaleBtn, &QPushButton::clicked, this, &GUIEditor::applyGrayscale);
    connect(blurBtn, &QPushButton::clicked, this, &GUIEditor::applyBlur);
    connect(sharpenBtn, &QPushButton::clicked, this, &GUIEditor::applySharpen);
    connect(edgeBtn, &QPushButton::clicked, this, &GUIEditor::applyEdgeDetection);
    connect(invertBtn, &QPushButton::clicked, this, &GUIEditor::applyInvert);
    
    group->setLayout(layout);
}

void GUIEditor::createColorControls() {
    QGroupBox *group = new QGroupBox("Color Adjustments");
    QVBoxLayout *layout = new QVBoxLayout;
    
    // Brightness
    brightnessLabel = new QLabel("Brightness: 1.0");
    brightnessSlider = new QSlider(Qt::Horizontal);
    brightnessSlider->setRange(10, 300);
    brightnessSlider->setValue(100);
    brightnessSlider->setTickPosition(QSlider::TicksBelow);
    brightnessSlider->setTickInterval(50);
    
    // Contrast
    contrastLabel = new QLabel("Contrast: 1.0");
    contrastSlider = new QSlider(Qt::Horizontal);
    contrastSlider->setRange(10, 300);
    contrastSlider->setValue(100);
    contrastSlider->setTickPosition(QSlider::TicksBelow);
    contrastSlider->setTickInterval(50);
    
    // Gamma
    gammaLabel = new QLabel("Gamma: 1.0");
    gammaSlider = new QSlider(Qt::Horizontal);
    gammaSlider->setRange(10, 300);
    gammaSlider->setValue(100);
    gammaSlider->setTickPosition(QSlider::TicksBelow);
    gammaSlider->setTickInterval(50);
    
    // Hue
    hueLabel = new QLabel("Hue: 0");
    hueSlider = new QSlider(Qt::Horizontal);
    hueSlider->setRange(-180, 180);
    hueSlider->setValue(0);
    hueSlider->setTickPosition(QSlider::TicksBelow);
    hueSlider->setTickInterval(60);
    
    // Saturation
    saturationLabel = new QLabel("Saturation: 1.0");
    saturationSlider = new QSlider(Qt::Horizontal);
    saturationSlider->setRange(10, 300);
    saturationSlider->setValue(100);
    saturationSlider->setTickPosition(QSlider::TicksBelow);
    saturationSlider->setTickInterval(50);
    
    layout->addWidget(brightnessLabel);
    layout->addWidget(brightnessSlider);
    layout->addWidget(contrastLabel);
    layout->addWidget(contrastSlider);
    layout->addWidget(gammaLabel);
    layout->addWidget(gammaSlider);
    layout->addWidget(hueLabel);
    layout->addWidget(hueSlider);
    layout->addWidget(saturationLabel);
    layout->addWidget(saturationSlider);
    
    connect(brightnessSlider, &QSlider::valueChanged, this, &GUIEditor::adjustBrightness);
    connect(contrastSlider, &QSlider::valueChanged, this, &GUIEditor::adjustContrast);
    connect(gammaSlider, &QSlider::valueChanged, this, &GUIEditor::adjustGamma);
    connect(hueSlider, &QSlider::valueChanged, this, &GUIEditor::adjustHue);
    connect(saturationSlider, &QSlider::valueChanged, this, &GUIEditor::adjustSaturation);
    
    group->setLayout(layout);
}

void GUIEditor::createTransformControls() {
    QGroupBox *group = new QGroupBox("Transformations");
    QVBoxLayout *layout = new QVBoxLayout;
    
    QPushButton *flipHBtn = new QPushButton("Flip Horizontal");
    QPushButton *flipVBtn = new QPushButton("Flip Vertical");
    QPushButton *resizeBtn = new QPushButton("Resize");
    
    rotationSpinBox = new QSpinBox;
    rotationSpinBox->setRange(-180, 180);
    rotationSpinBox->setValue(0);
    rotationSpinBox->setSuffix("°");
    
    layout->addWidget(new QLabel("Rotation:"));
    layout->addWidget(rotationSpinBox);
    layout->addWidget(flipHBtn);
    layout->addWidget(flipVBtn);
    layout->addWidget(resizeBtn);
    
    connect(rotationSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &GUIEditor::rotateImage);
    connect(flipHBtn, &QPushButton::clicked, this, &GUIEditor::flipHorizontal);
    connect(flipVBtn, &QPushButton::clicked, this, &GUIEditor::flipVertical);
    connect(resizeBtn, &QPushButton::clicked, this, &GUIEditor::resizeImage);
    
    group->setLayout(layout);
}

void GUIEditor::createDrawingControls() {
    QGroupBox *group = new QGroupBox("Drawing Tools");
    QVBoxLayout *layout = new QVBoxLayout;
    
    QPushButton *colorBtn = new QPushButton("Set Brush Color");
    QPushButton *clearBtn = new QPushButton("Clear Drawing");
    
    brushSizeLabel = new QLabel("Brush Size: 5");
    brushSizeSlider = new QSlider(Qt::Horizontal);
    brushSizeSlider->setRange(1, 50);
    brushSizeSlider->setValue(5);
    brushSizeSlider->setTickPosition(QSlider::TicksBelow);
    brushSizeSlider->setTickInterval(10);
    
    layout->addWidget(brushSizeLabel);
    layout->addWidget(brushSizeSlider);
    layout->addWidget(colorBtn);
    layout->addWidget(clearBtn);
    
    connect(brushSizeSlider, &QSlider::valueChanged, this, &GUIEditor::setBrushSize);
    connect(colorBtn, &QPushButton::clicked, this, &GUIEditor::setBrushColor);
    connect(clearBtn, &QPushButton::clicked, this, &GUIEditor::clearDrawing);
    
    group->setLayout(layout);
}

// Slots implementation
void GUIEditor::loadImage() {
    QString fileName = QFileDialog::getOpenFileName(this, "Load Image", "", "Images (*.png *.jpg *.jpeg *.bmp)");
    if (!fileName.isEmpty()) {
        originalImage = cv::imread(fileName.toStdString(), cv::IMREAD_COLOR);
        if (!originalImage.empty()) {
            // Ensure image is in BGR format
            if (originalImage.channels() == 1) {
                cv::cvtColor(originalImage, originalImage, cv::COLOR_GRAY2BGR);
            } else if (originalImage.channels() == 4) {
                cv::cvtColor(originalImage, originalImage, cv::COLOR_BGRA2BGR);
            }
            currentImage = originalImage.clone();
            updateImage();
            statusBar()->showMessage("Image loaded: " + fileName);
        } else {
            QMessageBox::warning(this, "Error", "Could not load image!");
        }
    }
}

void GUIEditor::saveImage() {
    if (currentImage.empty()) {
        QMessageBox::warning(this, "Error", "No image to save!");
        return;
    }
    
    QString fileName = QFileDialog::getSaveFileName(this, "Save Image", "image.png", "PNG Files (*.png);;JPEG Files (*.jpg);;BMP Files (*.bmp)");
    if (!fileName.isEmpty()) {
        // Ensure the file has a proper extension
        if (!fileName.endsWith(".png") && !fileName.endsWith(".jpg") && !fileName.endsWith(".jpeg") && !fileName.endsWith(".bmp")) {
            fileName += ".png";
        }
        
        std::vector<int> compression_params;
        if (fileName.endsWith(".png")) {
            compression_params.push_back(cv::IMWRITE_PNG_COMPRESSION);
            compression_params.push_back(9);
        } else if (fileName.endsWith(".jpg") || fileName.endsWith(".jpeg")) {
            compression_params.push_back(cv::IMWRITE_JPEG_QUALITY);
            compression_params.push_back(95);
        }
        
        if (cv::imwrite(fileName.toStdString(), currentImage, compression_params)) {
            statusBar()->showMessage("Image saved: " + fileName);
        } else {
            QMessageBox::warning(this, "Error", "Could not save image! Check file path and permissions.");
        }
    }
}

void GUIEditor::resetImage() {
    if (!originalImage.empty()) {
        currentImage = originalImage.clone();
        updateImage();
        statusBar()->showMessage("Image reset to original");
    }
}

// Filter implementations
void GUIEditor::applyGrayscale() {
    if (currentImage.empty()) return;
    cv::cvtColor(currentImage, currentImage, cv::COLOR_BGR2GRAY);
    cv::cvtColor(currentImage, currentImage, cv::COLOR_GRAY2BGR);
    updateImage();
    statusBar()->showMessage("Applied grayscale filter");
}

void GUIEditor::applyBlur() {
    if (currentImage.empty()) return;
    cv::GaussianBlur(currentImage, currentImage, cv::Size(15, 15), 0);
    updateImage();
    statusBar()->showMessage("Applied blur filter");
}

void GUIEditor::applySharpen() {
    if (currentImage.empty()) return;
    cv::Mat kernel = (cv::Mat_<float>(3, 3) << 0, -1, 0, -1, 5, -1, 0, -1, 0);
    cv::filter2D(currentImage, currentImage, -1, kernel);
    updateImage();
    statusBar()->showMessage("Applied sharpen filter");
}

void GUIEditor::applyEdgeDetection() {
    if (currentImage.empty()) return;
    cv::Mat gray, edges;
    cv::cvtColor(currentImage, gray, cv::COLOR_BGR2GRAY);
    cv::Canny(gray, edges, 50, 150);
    cv::cvtColor(edges, currentImage, cv::COLOR_GRAY2BGR);
    updateImage();
    statusBar()->showMessage("Applied edge detection");
}

void GUIEditor::applyInvert() {
    if (currentImage.empty()) return;
    cv::bitwise_not(currentImage, currentImage);
    updateImage();
    statusBar()->showMessage("Applied color inversion");
}

// Color adjustment implementations
void GUIEditor::adjustBrightness(int value) {
    if (currentImage.empty()) return;
    double factor = value / 100.0;
    brightnessLabel->setText(QString("Brightness: %1").arg(factor, 0, 'f', 1));
    
    if (!originalImage.empty()) {
        currentImage = originalImage.clone();
        currentImage.convertTo(currentImage, -1, 1, factor);
        updateImage();
    }
}

void GUIEditor::adjustContrast(int value) {
    if (currentImage.empty()) return;
    double factor = value / 100.0;
    contrastLabel->setText(QString("Contrast: %1").arg(factor, 0, 'f', 1));
    
    if (!originalImage.empty()) {
        currentImage = originalImage.clone();
        currentImage.convertTo(currentImage, -1, factor, 0);
        updateImage();
    }
}

void GUIEditor::adjustGamma(int value) {
    if (currentImage.empty()) return;
    double gamma = value / 100.0;
    gammaLabel->setText(QString("Gamma: %1").arg(gamma, 0, 'f', 1));
    
    if (!originalImage.empty()) {
        currentImage = originalImage.clone();
        cv::Mat lookUpTable(1, 256, CV_8U);
        for (int i = 0; i < 256; i++) {
            lookUpTable.at<uchar>(i) = cv::saturate_cast<uchar>(pow(i / 255.0, gamma) * 255.0);
        }
        cv::LUT(currentImage, lookUpTable, currentImage);
        updateImage();
    }
}

void GUIEditor::adjustHue(int value) {
    if (currentImage.empty()) return;
    hueLabel->setText(QString("Hue: %1").arg(value));
    
    if (!originalImage.empty()) {
        currentImage = originalImage.clone();
        cv::Mat hsv;
        cv::cvtColor(currentImage, hsv, cv::COLOR_BGR2HSV);
        std::vector<cv::Mat> channels;
        cv::split(hsv, channels);
        channels[0] += value;
        cv::merge(channels, hsv);
        cv::cvtColor(hsv, currentImage, cv::COLOR_HSV2BGR);
        updateImage();
    }
}

void GUIEditor::adjustSaturation(int value) {
    if (currentImage.empty()) return;
    double factor = value / 100.0;
    saturationLabel->setText(QString("Saturation: %1").arg(factor, 0, 'f', 1));
    
    if (!originalImage.empty()) {
        currentImage = originalImage.clone();
        cv::Mat hsv;
        cv::cvtColor(currentImage, hsv, cv::COLOR_BGR2HSV);
        std::vector<cv::Mat> channels;
        cv::split(hsv, channels);
        channels[1] *= factor;
        cv::merge(channels, hsv);
        cv::cvtColor(hsv, currentImage, cv::COLOR_HSV2BGR);
        updateImage();
    }
}

// Transformation implementations
void GUIEditor::rotateImage(int angle) {
    if (currentImage.empty()) return;
    cv::Point2f center(currentImage.cols / 2.0, currentImage.rows / 2.0);
    cv::Mat rotationMatrix = cv::getRotationMatrix2D(center, angle, 1.0);
    cv::warpAffine(currentImage, currentImage, rotationMatrix, currentImage.size());
    updateImage();
    statusBar()->showMessage(QString("Rotated by %1 degrees").arg(angle));
}

void GUIEditor::flipHorizontal() {
    if (currentImage.empty()) return;
    cv::flip(currentImage, currentImage, 1);
    updateImage();
    statusBar()->showMessage("Flipped horizontally");
}

void GUIEditor::flipVertical() {
    if (currentImage.empty()) return;
    cv::flip(currentImage, currentImage, 0);
    updateImage();
    statusBar()->showMessage("Flipped vertically");
}

void GUIEditor::resizeImage() {
    if (currentImage.empty()) return;
    
    bool ok;
    double scale = QInputDialog::getDouble(this, "Resize Image", "Scale factor (0.1-3.0):", 1.0, 0.1, 3.0, 1, &ok);
    if (ok) {
        cv::resize(currentImage, currentImage, cv::Size(), scale, scale);
        updateImage();
        statusBar()->showMessage(QString("Resized by factor %1").arg(scale));
    }
}

// Drawing implementations
void GUIEditor::setBrushSize(int size) {
    brushSize = size;
    brushSizeLabel->setText(QString("Brush Size: %1").arg(size));
    imageWidget->setBrushSize(size);
}

void GUIEditor::setBrushColor() {
    QColor color = QColorDialog::getColor(Qt::red, this, "Choose Brush Color");
    if (color.isValid()) {
        brushColor = cv::Scalar(color.blue(), color.green(), color.red());
        imageWidget->setBrushColor(brushColor);
        statusBar()->showMessage("Brush color set");
    }
}

void GUIEditor::clearDrawing() {
    if (!originalImage.empty()) {
        currentImage = originalImage.clone();
        updateImage();
        statusBar()->showMessage("Drawing cleared");
    }
}

void GUIEditor::updateImage() {
    if (!currentImage.empty()) {
        imageWidget->setImage(currentImage);
    }
}

// ImageWidget Implementation
ImageWidget::ImageWidget(QWidget *parent) : QLabel(parent), isDrawing(false), brushSize(5), brushColor(0, 0, 255) {
    setMinimumSize(400, 300);
    setAlignment(Qt::AlignCenter);
    setText("Load an image to start editing");
    setStyleSheet("QLabel { border: 2px dashed #ccc; }");
}

void ImageWidget::setImage(const cv::Mat &mat) {
    if (mat.empty()) return;
    
    image = mat.clone();
    originalImage = mat.clone();
    
    QImage qimg = matToQImage(image);
    if (!qimg.isNull()) {
        QPixmap pixmap = QPixmap::fromImage(qimg);
        if (!pixmap.isNull()) {
            // Scale image to fit widget while maintaining aspect ratio
            QSize widgetSize = size();
            if (widgetSize.width() <= 0 || widgetSize.height() <= 0) {
                widgetSize = QSize(600, 400); // Default size if widget not initialized
            }
            
            QPixmap scaledPixmap = pixmap.scaled(widgetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            setPixmap(scaledPixmap);
        }
    }
}

void ImageWidget::clearDrawing() {
    if (!originalImage.empty()) {
        image = originalImage.clone();
        setImage(image);
    }
}

void ImageWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && !image.empty()) {
        isDrawing = true;
        lastPoint = event->pos();
    }
}

void ImageWidget::mouseMoveEvent(QMouseEvent *event) {
    if (isDrawing && !image.empty()) {
        drawLine(lastPoint, event->pos());
        lastPoint = event->pos();
    }
}

void ImageWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        isDrawing = false;
    }
}

void ImageWidget::paintEvent(QPaintEvent *event) {
    QLabel::paintEvent(event);
}

void ImageWidget::drawLine(const QPoint &from, const QPoint &to) {
    if (image.empty()) return;
    
    QPoint imgFrom = widgetToImage(from);
    QPoint imgTo = widgetToImage(to);
    
    cv::line(image, cv::Point(imgFrom.x(), imgFrom.y()), cv::Point(imgTo.x(), imgTo.y()), brushColor, brushSize);
    
    QImage qimg = matToQImage(image);
    if (!qimg.isNull()) {
        setPixmap(QPixmap::fromImage(qimg).scaled(size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}

QPoint ImageWidget::widgetToImage(const QPoint &widgetPoint) {
    if (image.empty()) return QPoint();
    
    QPixmap currentPixmap = this->pixmap();
    if (currentPixmap.isNull()) return QPoint();
    
    // Calculate scaling factors
    double scaleX = (double)image.cols / currentPixmap.width();
    double scaleY = (double)image.rows / currentPixmap.height();
    
    // Calculate image position within widget
    int x = (width() - currentPixmap.width()) / 2;
    int y = (height() - currentPixmap.height()) / 2;
    
    // Convert widget coordinates to image coordinates
    int imgX = (widgetPoint.x() - x) * scaleX;
    int imgY = (widgetPoint.y() - y) * scaleY;
    
    // Clamp to image bounds
    imgX = std::max(0, std::min(imgX, image.cols - 1));
    imgY = std::max(0, std::min(imgY, image.rows - 1));
    
    return QPoint(imgX, imgY);
}
