#include "layered_editor.h"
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
#include <QListWidgetItem>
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

// LayeredEditor Implementation
LayeredEditor::LayeredEditor(QWidget *parent) : QMainWindow(parent), currentLayerIndex(-1), brushSize(5), brushColor(0, 0, 255), isDrawing(false) {
    setWindowTitle("Layered PhotoShop Editor");
    setMinimumSize(1200, 800);
    resize(1400, 900);
    setupUI();
}

LayeredEditor::~LayeredEditor() {
}

void LayeredEditor::setupUI() {
    // Create central widget
    QWidget *centralWidget = new QWidget;
    setCentralWidget(centralWidget);
    
    // Create main layout
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    
    // Create image widget
    imageWidget = new ImageWidget;
    mainLayout->addWidget(imageWidget, 2);
    
    // Create control panel
    QVBoxLayout *controlLayout = new QVBoxLayout;
    mainLayout->addLayout(controlLayout);
    
    // Create control groups
    createLayerPanel();
    createEffectsPanel();
    createTransformPanel();
    createDrawingPanel();
    createCompositionPanel();
    
    // Create menu bar
    QMenuBar *menuBar = this->menuBar();
    QMenu *fileMenu = menuBar->addMenu("File");
    QAction *addBgAction = fileMenu->addAction("Add Background Layer");
    QAction *addFgAction = fileMenu->addAction("Add Foreground Layer");
    QAction *saveAction = fileMenu->addAction("Save Composition");
    QAction *exportAction = fileMenu->addAction("Export Layers");
    QAction *exitAction = fileMenu->addAction("Exit");
    
    connect(addBgAction, &QAction::triggered, this, &LayeredEditor::addBackgroundLayer);
    connect(addFgAction, &QAction::triggered, this, &LayeredEditor::addForegroundLayer);
    connect(saveAction, &QAction::triggered, this, &LayeredEditor::saveComposition);
    connect(exportAction, &QAction::triggered, this, &LayeredEditor::exportLayers);
    connect(exitAction, &QAction::triggered, this, &QApplication::quit);
    
    // Status bar
    statusBar()->showMessage("Ready - Add layers to start editing");
}

void LayeredEditor::createLayerPanel() {
    QGroupBox *group = new QGroupBox("Layers");
    QVBoxLayout *layout = new QVBoxLayout;
    
    // Layer list
    layerList = new QListWidget;
    layout->addWidget(layerList);
    
    // Layer buttons
    QPushButton *addBgBtn = new QPushButton("Add Background");
    QPushButton *addFgBtn = new QPushButton("Add Foreground");
    QPushButton *deleteBtn = new QPushButton("Delete Layer");
    QPushButton *duplicateBtn = new QPushButton("Duplicate");
    QPushButton *moveUpBtn = new QPushButton("Move Up");
    QPushButton *moveDownBtn = new QPushButton("Move Down");
    
    layout->addWidget(addBgBtn);
    layout->addWidget(addFgBtn);
    layout->addWidget(deleteBtn);
    layout->addWidget(duplicateBtn);
    layout->addWidget(moveUpBtn);
    layout->addWidget(moveDownBtn);
    
    // Opacity control
    opacityLabel = new QLabel("Opacity: 100%");
    opacitySlider = new QSlider(Qt::Horizontal);
    opacitySlider->setRange(0, 100);
    opacitySlider->setValue(100);
    
    layout->addWidget(opacityLabel);
    layout->addWidget(opacitySlider);
    
    // Blend mode
    blendModeCombo = new QComboBox;
    blendModeCombo->addItem("Normal");
    blendModeCombo->addItem("Multiply");
    blendModeCombo->addItem("Screen");
    blendModeCombo->addItem("Overlay");
    
    layout->addWidget(new QLabel("Blend Mode:"));
    layout->addWidget(blendModeCombo);
    
    connect(addBgBtn, &QPushButton::clicked, this, &LayeredEditor::addBackgroundLayer);
    connect(addFgBtn, &QPushButton::clicked, this, &LayeredEditor::addForegroundLayer);
    connect(deleteBtn, &QPushButton::clicked, this, &LayeredEditor::deleteLayer);
    connect(duplicateBtn, &QPushButton::clicked, this, &LayeredEditor::duplicateLayer);
    connect(moveUpBtn, &QPushButton::clicked, this, &LayeredEditor::moveLayerUp);
    connect(moveDownBtn, &QPushButton::clicked, this, &LayeredEditor::moveLayerDown);
    connect(opacitySlider, &QSlider::valueChanged, this, &LayeredEditor::changeLayerOpacity);
    connect(blendModeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LayeredEditor::changeBlendMode);
    connect(layerList, &QListWidget::currentRowChanged, [this](int row) {
        currentLayerIndex = row;
        if (row >= 0 && row < layers.size()) {
            opacitySlider->setValue(layers[row].opacity * 100);
            blendModeCombo->setCurrentIndex(layers[row].blendMode);
        }
    });
    
    group->setLayout(layout);
    centralWidget()->layout()->addWidget(group);
}

void LayeredEditor::createEffectsPanel() {
    QGroupBox *group = new QGroupBox("Effects");
    QVBoxLayout *layout = new QVBoxLayout;
    
    QPushButton *blurBtn = new QPushButton("Blur");
    QPushButton *sharpenBtn = new QPushButton("Sharpen");
    QPushButton *grayscaleBtn = new QPushButton("Grayscale");
    QPushButton *invertBtn = new QPushButton("Invert");
    
    brightnessLabel = new QLabel("Brightness: 1.0");
    brightnessSlider = new QSlider(Qt::Horizontal);
    brightnessSlider->setRange(10, 300);
    brightnessSlider->setValue(100);
    
    contrastLabel = new QLabel("Contrast: 1.0");
    contrastSlider = new QSlider(Qt::Horizontal);
    contrastSlider->setRange(10, 300);
    contrastSlider->setValue(100);
    
    layout->addWidget(blurBtn);
    layout->addWidget(sharpenBtn);
    layout->addWidget(grayscaleBtn);
    layout->addWidget(invertBtn);
    layout->addWidget(brightnessLabel);
    layout->addWidget(brightnessSlider);
    layout->addWidget(contrastLabel);
    layout->addWidget(contrastSlider);
    
    connect(blurBtn, &QPushButton::clicked, this, &LayeredEditor::applyBlurToLayer);
    connect(sharpenBtn, &QPushButton::clicked, this, &LayeredEditor::applySharpenToLayer);
    connect(grayscaleBtn, &QPushButton::clicked, this, &LayeredEditor::applyGrayscaleToLayer);
    connect(invertBtn, &QPushButton::clicked, this, &LayeredEditor::applyInvertToLayer);
    connect(brightnessSlider, &QSlider::valueChanged, this, &LayeredEditor::applyBrightnessToLayer);
    connect(contrastSlider, &QSlider::valueChanged, this, &LayeredEditor::applyContrastToLayer);
    
    group->setLayout(layout);
    centralWidget()->layout()->addWidget(group);
}

void LayeredEditor::createTransformPanel() {
    QGroupBox *group = new QGroupBox("Transform");
    QVBoxLayout *layout = new QVBoxLayout;
    
    QPushButton *resizeBtn = new QPushButton("Resize");
    QPushButton *rotateBtn = new QPushButton("Rotate");
    QPushButton *flipHBtn = new QPushButton("Flip H");
    QPushButton *flipVBtn = new QPushButton("Flip V");
    
    layout->addWidget(resizeBtn);
    layout->addWidget(rotateBtn);
    layout->addWidget(flipHBtn);
    layout->addWidget(flipVBtn);
    
    connect(resizeBtn, &QPushButton::clicked, this, &LayeredEditor::resizeLayer);
    connect(rotateBtn, &QPushButton::clicked, this, &LayeredEditor::rotateLayer);
    connect(flipHBtn, &QPushButton::clicked, this, &LayeredEditor::flipLayerHorizontal);
    connect(flipVBtn, &QPushButton::clicked, this, &LayeredEditor::flipLayerVertical);
    
    group->setLayout(layout);
    centralWidget()->layout()->addWidget(group);
}

void LayeredEditor::createDrawingPanel() {
    QGroupBox *group = new QGroupBox("Drawing");
    QVBoxLayout *layout = new QVBoxLayout;
    
    QPushButton *colorBtn = new QPushButton("Set Brush Color");
    QPushButton *clearBtn = new QPushButton("Clear Drawing");
    
    brushSizeLabel = new QLabel("Brush Size: 5");
    brushSizeSlider = new QSlider(Qt::Horizontal);
    brushSizeSlider->setRange(1, 50);
    brushSizeSlider->setValue(5);
    
    layout->addWidget(brushSizeLabel);
    layout->addWidget(brushSizeSlider);
    layout->addWidget(colorBtn);
    layout->addWidget(clearBtn);
    
    connect(brushSizeSlider, &QSlider::valueChanged, this, &LayeredEditor::setBrushSize);
    connect(colorBtn, &QPushButton::clicked, this, &LayeredEditor::setBrushColor);
    connect(clearBtn, &QPushButton::clicked, this, &LayeredEditor::clearDrawing);
    
    group->setLayout(layout);
    centralWidget()->layout()->addWidget(group);
}

void LayeredEditor::createCompositionPanel() {
    QGroupBox *group = new QGroupBox("Composition");
    QVBoxLayout *layout = new QVBoxLayout;
    
    QPushButton *saveBtn = new QPushButton("Save Composition");
    QPushButton *exportBtn = new QPushButton("Export Layers");
    QPushButton *resetBtn = new QPushButton("Reset");
    
    layout->addWidget(saveBtn);
    layout->addWidget(exportBtn);
    layout->addWidget(resetBtn);
    
    connect(saveBtn, &QPushButton::clicked, this, &LayeredEditor::saveComposition);
    connect(exportBtn, &QPushButton::clicked, this, &LayeredEditor::exportLayers);
    connect(resetBtn, &QPushButton::clicked, this, &LayeredEditor::resetComposition);
    
    group->setLayout(layout);
    centralWidget()->layout()->addWidget(group);
}

// Layer operations
void LayeredEditor::addBackgroundLayer() {
    QString fileName = QFileDialog::getOpenFileName(this, "Load Background Image", "", "Images (*.png *.jpg *.jpeg *.bmp)");
    if (!fileName.isEmpty()) {
        cv::Mat image = cv::imread(fileName.toStdString(), cv::IMREAD_COLOR);
        if (!image.empty()) {
            // Ensure image is in BGR format
            if (image.channels() == 1) {
                cv::cvtColor(image, image, cv::COLOR_GRAY2BGR);
            } else if (image.channels() == 4) {
                cv::cvtColor(image, image, cv::COLOR_BGRA2BGR);
            }
            layers.insert(layers.begin(), Layer(image, "Background"));
            updateLayerList();
            updateComposition();
            statusBar()->showMessage("Background layer added");
        } else {
            QMessageBox::warning(this, "Error", "Could not load image!");
        }
    }
}

void LayeredEditor::addForegroundLayer() {
    QString fileName = QFileDialog::getOpenFileName(this, "Load Foreground Image", "", "Images (*.png *.jpg *.jpeg *.bmp)");
    if (!fileName.isEmpty()) {
        cv::Mat image = cv::imread(fileName.toStdString(), cv::IMREAD_COLOR);
        if (!image.empty()) {
            // Ensure image is in BGR format
            if (image.channels() == 1) {
                cv::cvtColor(image, image, cv::COLOR_GRAY2BGR);
            } else if (image.channels() == 4) {
                cv::cvtColor(image, image, cv::COLOR_BGRA2BGR);
            }
            layers.push_back(Layer(image, "Foreground " + std::to_string(layers.size())));
            updateLayerList();
            updateComposition();
            statusBar()->showMessage("Foreground layer added");
        } else {
            QMessageBox::warning(this, "Error", "Could not load image!");
        }
    }
}

void LayeredEditor::deleteLayer() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        layers.erase(layers.begin() + currentLayerIndex);
        updateLayerList();
        updateComposition();
        statusBar()->showMessage("Layer deleted");
    }
}

void LayeredEditor::duplicateLayer() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        Layer newLayer = layers[currentLayerIndex];
        newLayer.name += " (Copy)";
        layers.insert(layers.begin() + currentLayerIndex + 1, newLayer);
        updateLayerList();
        updateComposition();
        statusBar()->showMessage("Layer duplicated");
    }
}

void LayeredEditor::moveLayerUp() {
    if (currentLayerIndex > 0 && currentLayerIndex < layers.size()) {
        std::swap(layers[currentLayerIndex], layers[currentLayerIndex - 1]);
        updateLayerList();
        updateComposition();
        layerList->setCurrentRow(currentLayerIndex - 1);
        statusBar()->showMessage("Layer moved up");
    }
}

void LayeredEditor::moveLayerDown() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size() - 1) {
        std::swap(layers[currentLayerIndex], layers[currentLayerIndex + 1]);
        updateLayerList();
        updateComposition();
        layerList->setCurrentRow(currentLayerIndex + 1);
        statusBar()->showMessage("Layer moved down");
    }
}

void LayeredEditor::changeLayerOpacity(int value) {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        layers[currentLayerIndex].opacity = value / 100.0f;
        opacityLabel->setText(QString("Opacity: %1%").arg(value));
        updateComposition();
    }
}

void LayeredEditor::changeBlendMode(int mode) {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        layers[currentLayerIndex].blendMode = mode;
        updateComposition();
    }
}

void LayeredEditor::toggleLayerVisibility() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        layers[currentLayerIndex].visible = !layers[currentLayerIndex].visible;
        updateLayerList();
        updateComposition();
        statusBar()->showMessage("Layer visibility toggled");
    }
}

void LayeredEditor::updateLayerList() {
    layerList->clear();
    for (const auto& layer : layers) {
        QString text = QString::fromStdString(layer.name);
        if (!layer.visible) text += " (Hidden)";
        QListWidgetItem *item = new QListWidgetItem(text);
        layerList->addItem(item);
    }
}

cv::Mat LayeredEditor::blendLayers() {
    if (layers.empty()) return cv::Mat();
    
    cv::Mat result = layers[0].image.clone();
    
    for (size_t i = 1; i < layers.size(); i++) {
        if (!layers[i].visible) continue;
        
        cv::Mat layer = layers[i].image.clone();
        
        // Resize layer to match result size if needed
        if (layer.size() != result.size()) {
            cv::resize(layer, layer, result.size());
        }
        
        // Apply opacity
        if (layers[i].opacity < 1.0f) {
            layer.convertTo(layer, -1, layers[i].opacity, 0);
        }
        
        // Apply blend mode
        switch (layers[i].blendMode) {
            case 0: // Normal
                cv::addWeighted(result, 1.0 - layers[i].opacity, layer, layers[i].opacity, 0, result);
                break;
            case 1: // Multiply
                cv::multiply(result, layer, result, 1.0/255.0);
                break;
            case 2: { // Screen
                cv::Mat temp1, temp2;
                cv::subtract(cv::Scalar(255, 255, 255), result, temp1);
                cv::subtract(cv::Scalar(255, 255, 255), layer, temp2);
                cv::multiply(temp1, temp2, temp1, 1.0/255.0);
                cv::subtract(cv::Scalar(255, 255, 255), temp1, result);
                break;
            }
            case 3: // Overlay
                // Simplified overlay implementation
                cv::addWeighted(result, 0.7, layer, 0.3, 0, result);
                break;
        }
    }
    
    return result;
}

void LayeredEditor::updateComposition() {
    composition = blendLayers();
    if (!composition.empty()) {
        imageWidget->setImage(composition);
    }
}

// Effects
void LayeredEditor::applyBlurToLayer() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        cv::GaussianBlur(layers[currentLayerIndex].image, layers[currentLayerIndex].image, cv::Size(15, 15), 0);
        updateComposition();
        statusBar()->showMessage("Blur applied to layer");
    }
}

void LayeredEditor::applySharpenToLayer() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        cv::Mat kernel = (cv::Mat_<float>(3, 3) << 0, -1, 0, -1, 5, -1, 0, -1, 0);
        cv::filter2D(layers[currentLayerIndex].image, layers[currentLayerIndex].image, -1, kernel);
        updateComposition();
        statusBar()->showMessage("Sharpen applied to layer");
    }
}

void LayeredEditor::applyGrayscaleToLayer() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        cv::cvtColor(layers[currentLayerIndex].image, layers[currentLayerIndex].image, cv::COLOR_BGR2GRAY);
        cv::cvtColor(layers[currentLayerIndex].image, layers[currentLayerIndex].image, cv::COLOR_GRAY2BGR);
        updateComposition();
        statusBar()->showMessage("Grayscale applied to layer");
    }
}

void LayeredEditor::applyInvertToLayer() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        cv::bitwise_not(layers[currentLayerIndex].image, layers[currentLayerIndex].image);
        updateComposition();
        statusBar()->showMessage("Invert applied to layer");
    }
}

void LayeredEditor::applyBrightnessToLayer(int value) {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        double factor = value / 100.0;
        brightnessLabel->setText(QString("Brightness: %1").arg(factor, 0, 'f', 1));
        layers[currentLayerIndex].image.convertTo(layers[currentLayerIndex].image, -1, 1, factor);
        updateComposition();
    }
}

void LayeredEditor::applyContrastToLayer(int value) {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        double factor = value / 100.0;
        contrastLabel->setText(QString("Contrast: %1").arg(factor, 0, 'f', 1));
        layers[currentLayerIndex].image.convertTo(layers[currentLayerIndex].image, -1, factor, 0);
        updateComposition();
    }
}

// Transformations
void LayeredEditor::resizeLayer() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        bool ok;
        double scale = QInputDialog::getDouble(this, "Resize Layer", "Scale factor (0.1-3.0):", 1.0, 0.1, 3.0, 1, &ok);
        if (ok) {
            cv::resize(layers[currentLayerIndex].image, layers[currentLayerIndex].image, cv::Size(), scale, scale);
            updateComposition();
            statusBar()->showMessage(QString("Layer resized by factor %1").arg(scale));
        }
    }
}

void LayeredEditor::rotateLayer() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        bool ok;
        double angle = QInputDialog::getDouble(this, "Rotate Layer", "Angle (degrees):", 0, -180, 180, 1, &ok);
        if (ok) {
            cv::Point2f center(layers[currentLayerIndex].image.cols / 2.0, layers[currentLayerIndex].image.rows / 2.0);
            cv::Mat rotationMatrix = cv::getRotationMatrix2D(center, angle, 1.0);
            cv::warpAffine(layers[currentLayerIndex].image, layers[currentLayerIndex].image, rotationMatrix, layers[currentLayerIndex].image.size());
            updateComposition();
            statusBar()->showMessage(QString("Layer rotated by %1 degrees").arg(angle));
        }
    }
}

void LayeredEditor::flipLayerHorizontal() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        cv::flip(layers[currentLayerIndex].image, layers[currentLayerIndex].image, 1);
        updateComposition();
        statusBar()->showMessage("Layer flipped horizontally");
    }
}

void LayeredEditor::flipLayerVertical() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        cv::flip(layers[currentLayerIndex].image, layers[currentLayerIndex].image, 0);
        updateComposition();
        statusBar()->showMessage("Layer flipped vertically");
    }
}

// Drawing
void LayeredEditor::setBrushSize(int size) {
    brushSize = size;
    brushSizeLabel->setText(QString("Brush Size: %1").arg(size));
    imageWidget->setBrushSize(size);
}

void LayeredEditor::setBrushColor() {
    QColor color = QColorDialog::getColor(Qt::red, this, "Choose Brush Color");
    if (color.isValid()) {
        brushColor = cv::Scalar(color.blue(), color.green(), color.red());
        imageWidget->setBrushColor(brushColor);
        statusBar()->showMessage("Brush color set");
    }
}

void LayeredEditor::clearDrawing() {
    if (currentLayerIndex >= 0 && currentLayerIndex < layers.size()) {
        layers[currentLayerIndex].image = layers[currentLayerIndex].image.clone();
        updateComposition();
        statusBar()->showMessage("Drawing cleared");
    }
}

// Composition operations
void LayeredEditor::saveComposition() {
    if (composition.empty()) {
        QMessageBox::warning(this, "Error", "No composition to save!");
        return;
    }
    
    QString fileName = QFileDialog::getSaveFileName(this, "Save Composition", "composition.png", "PNG Files (*.png);;JPEG Files (*.jpg);;BMP Files (*.bmp)");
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
        
        if (cv::imwrite(fileName.toStdString(), composition, compression_params)) {
            statusBar()->showMessage("Composition saved: " + fileName);
        } else {
            QMessageBox::warning(this, "Error", "Could not save composition! Check file path and permissions.");
        }
    }
}

void LayeredEditor::exportLayers() {
    if (layers.empty()) {
        QMessageBox::warning(this, "Error", "No layers to export!");
        return;
    }
    
    QString dir = QFileDialog::getExistingDirectory(this, "Select Export Directory");
    if (!dir.isEmpty()) {
        for (size_t i = 0; i < layers.size(); i++) {
            QString fileName = dir + "/layer_" + QString::number(i) + "_" + QString::fromStdString(layers[i].name) + ".png";
            std::vector<int> compression_params;
            compression_params.push_back(cv::IMWRITE_PNG_COMPRESSION);
            compression_params.push_back(9);
            
            if (!cv::imwrite(fileName.toStdString(), layers[i].image, compression_params)) {
                QMessageBox::warning(this, "Error", "Could not save layer: " + fileName);
            }
        }
        statusBar()->showMessage("Layers exported to: " + dir);
    }
}

void LayeredEditor::resetComposition() {
    layers.clear();
    updateLayerList();
    updateComposition();
    statusBar()->showMessage("Composition reset");
}

// ImageWidget Implementation
ImageWidget::ImageWidget(QWidget *parent) : QLabel(parent), isDrawing(false), brushSize(5), brushColor(0, 0, 255) {
    setMinimumSize(600, 400);
    setAlignment(Qt::AlignCenter);
    setText("Add layers to start editing");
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
                widgetSize = QSize(800, 600); // Default size if widget not initialized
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
