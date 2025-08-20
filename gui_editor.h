#ifndef GUI_EDITOR_H
#define GUI_EDITOR_H

#include <QMainWindow>
#include <QSlider>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFileDialog>
#include <QSpinBox>
#include <QComboBox>
#include <opencv2/opencv.hpp>

class ImageWidget;

class GUIEditor : public QMainWindow
{
    Q_OBJECT

public:
    GUIEditor(QWidget *parent = nullptr);
    ~GUIEditor();

private slots:
    void loadImage();
    void saveImage();
    void resetImage();
    
    // Filter slots
    void applyGrayscale();
    void applyBlur();
    void applySharpen();
    void applyEdgeDetection();
    void applyInvert();
    
    // Color adjustment slots
    void adjustBrightness(int value);
    void adjustContrast(int value);
    void adjustGamma(int value);
    void adjustHue(int value);
    void adjustSaturation(int value);
    
    // Transformation slots
    void rotateImage(int angle);
    void flipHorizontal();
    void flipVertical();
    void resizeImage();
    
    // Drawing slots
    void setBrushSize(int size);
    void setBrushColor();
    void clearDrawing();

private:
    void setupUI();
    void createImageControls();
    void createFilterControls();
    void createColorControls();
    void createTransformControls();
    void createDrawingControls();
    void updateImage();
    
    cv::Mat originalImage;
    cv::Mat currentImage;
    cv::Mat displayImage;
    
    ImageWidget *imageWidget;
    
    // Controls
    QSlider *brightnessSlider;
    QSlider *contrastSlider;
    QSlider *gammaSlider;
    QSlider *hueSlider;
    QSlider *saturationSlider;
    QSlider *blurSlider;
    QSlider *brushSizeSlider;
    QSpinBox *rotationSpinBox;
    QComboBox *resizeComboBox;
    
    QLabel *brightnessLabel;
    QLabel *contrastLabel;
    QLabel *gammaLabel;
    QLabel *hueLabel;
    QLabel *saturationLabel;
    QLabel *blurLabel;
    QLabel *brushSizeLabel;
    
    int brushSize;
    cv::Scalar brushColor;
    bool isDrawing;
};

class ImageWidget : public QLabel
{
    Q_OBJECT

public:
    ImageWidget(QWidget *parent = nullptr);
    void setImage(const cv::Mat &image);
    void setBrushSize(int size) { brushSize = size; }
    void setBrushColor(const cv::Scalar &color) { brushColor = color; }
    void clearDrawing();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    cv::Mat image;
    cv::Mat originalImage;
    bool isDrawing;
    QPoint lastPoint;
    int brushSize;
    cv::Scalar brushColor;
    
    void drawLine(const QPoint &from, const QPoint &to);
    QPoint widgetToImage(const QPoint &widgetPoint);
};

#endif // GUI_EDITOR_H
