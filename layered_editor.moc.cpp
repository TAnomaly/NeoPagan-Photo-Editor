/****************************************************************************
** Meta object code from reading C++ file 'layered_editor.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.2.4)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "layered_editor.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'layered_editor.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.2.4. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_LayeredEditor_t {
    const uint offsetsAndSize[62];
    char stringdata0[467];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_LayeredEditor_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_LayeredEditor_t qt_meta_stringdata_LayeredEditor = {
    {
QT_MOC_LITERAL(0, 13), // "LayeredEditor"
QT_MOC_LITERAL(14, 18), // "addBackgroundLayer"
QT_MOC_LITERAL(33, 0), // ""
QT_MOC_LITERAL(34, 18), // "addForegroundLayer"
QT_MOC_LITERAL(53, 11), // "deleteLayer"
QT_MOC_LITERAL(65, 14), // "duplicateLayer"
QT_MOC_LITERAL(80, 11), // "moveLayerUp"
QT_MOC_LITERAL(92, 13), // "moveLayerDown"
QT_MOC_LITERAL(106, 21), // "toggleLayerVisibility"
QT_MOC_LITERAL(128, 18), // "changeLayerOpacity"
QT_MOC_LITERAL(147, 5), // "value"
QT_MOC_LITERAL(153, 15), // "changeBlendMode"
QT_MOC_LITERAL(169, 4), // "mode"
QT_MOC_LITERAL(174, 15), // "saveComposition"
QT_MOC_LITERAL(190, 12), // "exportLayers"
QT_MOC_LITERAL(203, 16), // "resetComposition"
QT_MOC_LITERAL(220, 16), // "applyBlurToLayer"
QT_MOC_LITERAL(237, 19), // "applySharpenToLayer"
QT_MOC_LITERAL(257, 21), // "applyGrayscaleToLayer"
QT_MOC_LITERAL(279, 18), // "applyInvertToLayer"
QT_MOC_LITERAL(298, 22), // "applyBrightnessToLayer"
QT_MOC_LITERAL(321, 20), // "applyContrastToLayer"
QT_MOC_LITERAL(342, 11), // "resizeLayer"
QT_MOC_LITERAL(354, 11), // "rotateLayer"
QT_MOC_LITERAL(366, 19), // "flipLayerHorizontal"
QT_MOC_LITERAL(386, 17), // "flipLayerVertical"
QT_MOC_LITERAL(404, 12), // "setBrushSize"
QT_MOC_LITERAL(417, 4), // "size"
QT_MOC_LITERAL(422, 13), // "setBrushColor"
QT_MOC_LITERAL(436, 12), // "clearDrawing"
QT_MOC_LITERAL(449, 17) // "updateComposition"

    },
    "LayeredEditor\0addBackgroundLayer\0\0"
    "addForegroundLayer\0deleteLayer\0"
    "duplicateLayer\0moveLayerUp\0moveLayerDown\0"
    "toggleLayerVisibility\0changeLayerOpacity\0"
    "value\0changeBlendMode\0mode\0saveComposition\0"
    "exportLayers\0resetComposition\0"
    "applyBlurToLayer\0applySharpenToLayer\0"
    "applyGrayscaleToLayer\0applyInvertToLayer\0"
    "applyBrightnessToLayer\0applyContrastToLayer\0"
    "resizeLayer\0rotateLayer\0flipLayerHorizontal\0"
    "flipLayerVertical\0setBrushSize\0size\0"
    "setBrushColor\0clearDrawing\0updateComposition"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_LayeredEditor[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      26,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  170,    2, 0x08,    1 /* Private */,
       3,    0,  171,    2, 0x08,    2 /* Private */,
       4,    0,  172,    2, 0x08,    3 /* Private */,
       5,    0,  173,    2, 0x08,    4 /* Private */,
       6,    0,  174,    2, 0x08,    5 /* Private */,
       7,    0,  175,    2, 0x08,    6 /* Private */,
       8,    0,  176,    2, 0x08,    7 /* Private */,
       9,    1,  177,    2, 0x08,    8 /* Private */,
      11,    1,  180,    2, 0x08,   10 /* Private */,
      13,    0,  183,    2, 0x08,   12 /* Private */,
      14,    0,  184,    2, 0x08,   13 /* Private */,
      15,    0,  185,    2, 0x08,   14 /* Private */,
      16,    0,  186,    2, 0x08,   15 /* Private */,
      17,    0,  187,    2, 0x08,   16 /* Private */,
      18,    0,  188,    2, 0x08,   17 /* Private */,
      19,    0,  189,    2, 0x08,   18 /* Private */,
      20,    1,  190,    2, 0x08,   19 /* Private */,
      21,    1,  193,    2, 0x08,   21 /* Private */,
      22,    0,  196,    2, 0x08,   23 /* Private */,
      23,    0,  197,    2, 0x08,   24 /* Private */,
      24,    0,  198,    2, 0x08,   25 /* Private */,
      25,    0,  199,    2, 0x08,   26 /* Private */,
      26,    1,  200,    2, 0x08,   27 /* Private */,
      28,    0,  203,    2, 0x08,   29 /* Private */,
      29,    0,  204,    2, 0x08,   30 /* Private */,
      30,    0,  205,    2, 0x08,   31 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Int,   12,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void, QMetaType::Int,   10,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   27,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void LayeredEditor::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<LayeredEditor *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->addBackgroundLayer(); break;
        case 1: _t->addForegroundLayer(); break;
        case 2: _t->deleteLayer(); break;
        case 3: _t->duplicateLayer(); break;
        case 4: _t->moveLayerUp(); break;
        case 5: _t->moveLayerDown(); break;
        case 6: _t->toggleLayerVisibility(); break;
        case 7: _t->changeLayerOpacity((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 8: _t->changeBlendMode((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 9: _t->saveComposition(); break;
        case 10: _t->exportLayers(); break;
        case 11: _t->resetComposition(); break;
        case 12: _t->applyBlurToLayer(); break;
        case 13: _t->applySharpenToLayer(); break;
        case 14: _t->applyGrayscaleToLayer(); break;
        case 15: _t->applyInvertToLayer(); break;
        case 16: _t->applyBrightnessToLayer((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 17: _t->applyContrastToLayer((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 18: _t->resizeLayer(); break;
        case 19: _t->rotateLayer(); break;
        case 20: _t->flipLayerHorizontal(); break;
        case 21: _t->flipLayerVertical(); break;
        case 22: _t->setBrushSize((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 23: _t->setBrushColor(); break;
        case 24: _t->clearDrawing(); break;
        case 25: _t->updateComposition(); break;
        default: ;
        }
    }
}

const QMetaObject LayeredEditor::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_LayeredEditor.offsetsAndSize,
    qt_meta_data_LayeredEditor,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_LayeredEditor_t
, QtPrivate::TypeAndForceComplete<LayeredEditor, std::true_type>
, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<int, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>, QtPrivate::TypeAndForceComplete<void, std::false_type>


>,
    nullptr
} };


const QMetaObject *LayeredEditor::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *LayeredEditor::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_LayeredEditor.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int LayeredEditor::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 26)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 26;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 26)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 26;
    }
    return _id;
}
struct qt_meta_stringdata_ImageWidget_t {
    const uint offsetsAndSize[2];
    char stringdata0[12];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(offsetof(qt_meta_stringdata_ImageWidget_t, stringdata0) + ofs), len 
static const qt_meta_stringdata_ImageWidget_t qt_meta_stringdata_ImageWidget = {
    {
QT_MOC_LITERAL(0, 11) // "ImageWidget"

    },
    "ImageWidget"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ImageWidget[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

       0        // eod
};

void ImageWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    (void)_o;
    (void)_id;
    (void)_c;
    (void)_a;
}

const QMetaObject ImageWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QLabel::staticMetaObject>(),
    qt_meta_stringdata_ImageWidget.offsetsAndSize,
    qt_meta_data_ImageWidget,
    qt_static_metacall,
    nullptr,
qt_incomplete_metaTypeArray<qt_meta_stringdata_ImageWidget_t
, QtPrivate::TypeAndForceComplete<ImageWidget, std::true_type>



>,
    nullptr
} };


const QMetaObject *ImageWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ImageWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ImageWidget.stringdata0))
        return static_cast<void*>(this);
    return QLabel::qt_metacast(_clname);
}

int ImageWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QLabel::qt_metacall(_c, _id, _a);
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
