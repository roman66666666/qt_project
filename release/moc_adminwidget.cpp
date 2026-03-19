/****************************************************************************
** Meta object code from reading C++ file 'adminwidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../src/ui/adminwidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'adminwidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_AdminWidget_t {
    QByteArrayData data[18];
    char stringdata0[333];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_AdminWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_AdminWidget_t qt_meta_stringdata_AdminWidget = {
    {
QT_MOC_LITERAL(0, 0, 11), // "AdminWidget"
QT_MOC_LITERAL(1, 12, 15), // "logoutRequested"
QT_MOC_LITERAL(2, 28, 0), // ""
QT_MOC_LITERAL(3, 29, 19), // "onAddStudentClicked"
QT_MOC_LITERAL(4, 49, 22), // "onDeleteStudentClicked"
QT_MOC_LITERAL(5, 72, 23), // "onImportStudentsClicked"
QT_MOC_LITERAL(6, 96, 23), // "onExportStudentsClicked"
QT_MOC_LITERAL(7, 120, 16), // "onAddExamClicked"
QT_MOC_LITERAL(8, 137, 19), // "onDeleteExamClicked"
QT_MOC_LITERAL(9, 157, 18), // "onStartExamClicked"
QT_MOC_LITERAL(10, 176, 16), // "onEndExamClicked"
QT_MOC_LITERAL(11, 193, 23), // "onExportWarningsClicked"
QT_MOC_LITERAL(12, 217, 22), // "onClearWarningsClicked"
QT_MOC_LITERAL(13, 240, 19), // "onExportDataClicked"
QT_MOC_LITERAL(14, 260, 15), // "onLogoutClicked"
QT_MOC_LITERAL(15, 276, 19), // "refreshStudentTable"
QT_MOC_LITERAL(16, 296, 16), // "refreshExamTable"
QT_MOC_LITERAL(17, 313, 19) // "refreshWarningTable"

    },
    "AdminWidget\0logoutRequested\0\0"
    "onAddStudentClicked\0onDeleteStudentClicked\0"
    "onImportStudentsClicked\0onExportStudentsClicked\0"
    "onAddExamClicked\0onDeleteExamClicked\0"
    "onStartExamClicked\0onEndExamClicked\0"
    "onExportWarningsClicked\0onClearWarningsClicked\0"
    "onExportDataClicked\0onLogoutClicked\0"
    "refreshStudentTable\0refreshExamTable\0"
    "refreshWarningTable"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_AdminWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      16,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   94,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    0,   95,    2, 0x08 /* Private */,
       4,    0,   96,    2, 0x08 /* Private */,
       5,    0,   97,    2, 0x08 /* Private */,
       6,    0,   98,    2, 0x08 /* Private */,
       7,    0,   99,    2, 0x08 /* Private */,
       8,    0,  100,    2, 0x08 /* Private */,
       9,    0,  101,    2, 0x08 /* Private */,
      10,    0,  102,    2, 0x08 /* Private */,
      11,    0,  103,    2, 0x08 /* Private */,
      12,    0,  104,    2, 0x08 /* Private */,
      13,    0,  105,    2, 0x08 /* Private */,
      14,    0,  106,    2, 0x08 /* Private */,
      15,    0,  107,    2, 0x08 /* Private */,
      16,    0,  108,    2, 0x08 /* Private */,
      17,    0,  109,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void AdminWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<AdminWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->logoutRequested(); break;
        case 1: _t->onAddStudentClicked(); break;
        case 2: _t->onDeleteStudentClicked(); break;
        case 3: _t->onImportStudentsClicked(); break;
        case 4: _t->onExportStudentsClicked(); break;
        case 5: _t->onAddExamClicked(); break;
        case 6: _t->onDeleteExamClicked(); break;
        case 7: _t->onStartExamClicked(); break;
        case 8: _t->onEndExamClicked(); break;
        case 9: _t->onExportWarningsClicked(); break;
        case 10: _t->onClearWarningsClicked(); break;
        case 11: _t->onExportDataClicked(); break;
        case 12: _t->onLogoutClicked(); break;
        case 13: _t->refreshStudentTable(); break;
        case 14: _t->refreshExamTable(); break;
        case 15: _t->refreshWarningTable(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (AdminWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&AdminWidget::logoutRequested)) {
                *result = 0;
                return;
            }
        }
    }
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject AdminWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_AdminWidget.data,
    qt_meta_data_AdminWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *AdminWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AdminWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_AdminWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int AdminWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 16)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 16;
    }
    return _id;
}

// SIGNAL 0
void AdminWidget::logoutRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
