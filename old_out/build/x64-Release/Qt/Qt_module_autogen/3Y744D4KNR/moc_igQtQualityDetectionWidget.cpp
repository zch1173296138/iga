/****************************************************************************
** Meta object code from reading C++ file 'igQtQualityDetectionWidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../../../Qt/include/IQWidgets/igQtQualityDetectionWidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'igQtQualityDetectionWidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_igQtQualityDetectionWidget_t {
    QByteArrayData data[7];
    char stringdata0[145];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_igQtQualityDetectionWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_igQtQualityDetectionWidget_t qt_meta_stringdata_igQtQualityDetectionWidget = {
    {
QT_MOC_LITERAL(0, 0, 26), // "igQtQualityDetectionWidget"
QT_MOC_LITERAL(1, 27, 23), // "updateCurrentModelColor"
QT_MOC_LITERAL(2, 51, 0), // ""
QT_MOC_LITERAL(3, 52, 22), // "showTriMeshQualityView"
QT_MOC_LITERAL(4, 75, 23), // "showQuadMeshQualityView"
QT_MOC_LITERAL(5, 99, 22), // "showTetMeshQualityView"
QT_MOC_LITERAL(6, 122, 22) // "showHexMeshQualityView"

    },
    "igQtQualityDetectionWidget\0"
    "updateCurrentModelColor\0\0"
    "showTriMeshQualityView\0showQuadMeshQualityView\0"
    "showTetMeshQualityView\0showHexMeshQualityView"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_igQtQualityDetectionWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   39,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    0,   40,    2, 0x0a /* Public */,
       4,    0,   41,    2, 0x0a /* Public */,
       5,    0,   42,    2, 0x0a /* Public */,
       6,    0,   43,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void igQtQualityDetectionWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<igQtQualityDetectionWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->updateCurrentModelColor(); break;
        case 1: _t->showTriMeshQualityView(); break;
        case 2: _t->showQuadMeshQualityView(); break;
        case 3: _t->showTetMeshQualityView(); break;
        case 4: _t->showHexMeshQualityView(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (igQtQualityDetectionWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtQualityDetectionWidget::updateCurrentModelColor)) {
                *result = 0;
                return;
            }
        }
    }
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject igQtQualityDetectionWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_igQtQualityDetectionWidget.data,
    qt_meta_data_igQtQualityDetectionWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *igQtQualityDetectionWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *igQtQualityDetectionWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_igQtQualityDetectionWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int igQtQualityDetectionWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
    return _id;
}

// SIGNAL 0
void igQtQualityDetectionWidget::updateCurrentModelColor()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
