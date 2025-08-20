#ifndef LAYERED_EDITOR_H
#define LAYERED_EDITOR_H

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
#include <QListWidget>
#include <QSlider>
#include <QCheckBox>
#include <opencv2/opencv.hpp>
#include <vector>

class ImageWidget;

struct Layer {
    cv::Mat image;
    std::string name;
    bool visible;
    float opacity;
    int blendMode; // 0: Normal, 1: Multiply, 2: Screen, 3: Overlay
    
    Layer(const cv::Mat& img, const std::string& n) 
        : image(img.clone()), name(n), visible(true), opacity(1.0f), blendMode(0) {}
};

class LayeredEditor : public QMainWindow
{
    Q_OBJECT

public:
    LayeredEditor(QWidget *parent = nullptr);
    ~LayeredEditor();

private slots:
    // Layer operations
    void addBackgroundLayer();
    void addForegroundLayer();
    void deleteLayer();
    void duplicateLayer();
    void moveLayerUp();
    void moveLayerDown();
    void toggleLayerVisibility();
    void changeLayerOpacity(int value);
    void changeBlendMode(int mode);
    
    // Image operations
    void saveComposition();
    void exportLayers();
    void resetComposition();
    
    // Effects
    void applyBlurToLayer();
    void applySharpenToLayer();
    void applyGrayscaleToLayer();
    void applyInvertToLayer();
    void applyBrightnessToLayer(int value);
    void applyContrastToLayer(int value);
    
    // Transformations
    void resizeLayer();
    void rotateLayer();
    void flipLayerHorizontal();
    void flipLayerVertical();
    
    // Drawing
    void setBrushSize(int size);
    void setBrushColor();
    void clearDrawing();
    
    // Composition
    void updateComposition();

private:
    void setupUI();
    void createLayerPanel();
    void createEffectsPanel();
    void createTransformPanel();
    void createDrawingPanel();
    void createCompositionPanel();
    void updateLayerList();
    cv::Mat blendLayers();
    
    std::vector<Layer> layers;
    cv::Mat composition;
    ImageWidget *imageWidget;
    
    // Controls
    QListWidget *layerList;
    QSlider *opacitySlider;
    QComboBox *blendModeCombo;
    QSlider *brightnessSlider;
    QSlider *contrastSlider;
    QSlider *brushSizeSlider;
    
    QLabel *opacityLabel;
    QLabel *brightnessLabel;
    QLabel *contrastLabel;
    QLabel *brushSizeLabel;
    
    int currentLayerIndex;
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

#endif // LAYERED_EDITOR_H
