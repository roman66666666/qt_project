/****************************************************************************
** Meta object code from reading C++ file 'examwidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../src/ui/examwidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'examwidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ExamWidget_t {
    QByteArrayData data[16];
    char stringdata0[188];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_ExamWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_ExamWidget_t qt_meta_stringdata_ExamWidget = {
    {
QT_MOC_LITERAL(0, 0, 10), // "ExamWidget"
QT_MOC_LITERAL(1, 11, 12), // "examFinished"
QT_MOC_LITERAL(2, 24, 0), // ""
QT_MOC_LITERAL(3, 25, 12), // "onFrameReady"
QT_MOC_LITERAL(4, 38, 5), // "image"
QT_MOC_LITERAL(5, 44, 14), // "onFaceDetected"
QT_MOC_LITERAL(6, 59, 4), // "rect"
QT_MOC_LITERAL(7, 64, 4), // "face"
QT_MOC_LITERAL(8, 69, 16), // "onFaceRecognized"
QT_MOC_LITERAL(9, 86, 5), // "label"
QT_MOC_LITERAL(10, 92, 10), // "confidence"
QT_MOC_LITERAL(11, 103, 16), // "onNoFaceDetected"
QT_MOC_LITERAL(12, 120, 11), // "onTimerTick"
QT_MOC_LITERAL(13, 132, 18), // "onStartExamClicked"
QT_MOC_LITERAL(14, 151, 15), // "onSubmitClicked"
QT_MOC_LITERAL(15, 167, 20) // "onCaptureFaceClicked"

    },
    "ExamWidget\0examFinished\0\0onFrameReady\0"
    "image\0onFaceDetected\0rect\0face\0"
    "onFaceRecognized\0label\0confidence\0"
    "onNoFaceDetected\0onTimerTick\0"
    "onStartExamClicked\0onSubmitClicked\0"
    "onCaptureFaceClicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ExamWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   59,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    1,   60,    2, 0x08 /* Private */,
       5,    2,   63,    2, 0x08 /* Private */,
       8,    2,   68,    2, 0x08 /* Private */,
      11,    0,   73,    2, 0x08 /* Private */,
      12,    0,   74,    2, 0x08 /* Private */,
      13,    0,   75,    2, 0x08 /* Private */,
      14,    0,   76,    2, 0x08 /* Private */,
      15,    0,   77,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::QImage,    4,
    QMetaType::Void, QMetaType::QRect, QMetaType::QImage,    6,    7,
    QMetaType::Void, QMetaType::Int, QMetaType::Double,    9,   10,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void ExamWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ExamWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->examFinished(); break;
        case 1: _t->onFrameReady((*reinterpret_cast< const QImage(*)>(_a[1]))); break;
        case 2: _t->onFaceDetected((*reinterpret_cast< const QRect(*)>(_a[1])),(*reinterpret_cast< const QImage(*)>(_a[2]))); break;
        case 3: _t->onFaceRecognized((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2]))); break;
        case 4: _t->onNoFaceDetected(); break;
        case 5: _t->onTimerTick(); break;
        case 6: _t->onStartExamClicked(); break;
        case 7: _t->onSubmitClicked(); break;
        case 8: _t->onCaptureFaceClicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ExamWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ExamWidget::examFinished)) {
                *result = 0;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject ExamWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_ExamWidget.data,
    qt_meta_data_ExamWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *ExamWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ExamWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ExamWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int ExamWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void ExamWidget::examFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
