/****************************************************************************
** Meta object code from reading C++ file 'igQtColorRangeSlider.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../../../Qt/include/IQWidgets/ColorManager/igQtColorRangeSlider.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'igQtColorRangeSlider.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_igQtColorRangeSlider_t {
    QByteArrayData data[7];
    char stringdata0[135];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_igQtColorRangeSlider_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_igQtColorRangeSlider_t qt_meta_stringdata_igQtColorRangeSlider = {
    {
QT_MOC_LITERAL(0, 0, 20), // "igQtColorRangeSlider"
QT_MOC_LITERAL(1, 21, 12), // "rangeChanges"
QT_MOC_LITERAL(2, 34, 0), // ""
QT_MOC_LITERAL(3, 35, 13), // "MouseReleased"
QT_MOC_LITERAL(4, 49, 18), // "updateColorInIndex"
QT_MOC_LITERAL(5, 68, 36), // "updataManagerColorBarWithMyCo..."
QT_MOC_LITERAL(6, 105, 29) // "changeColorBarWithDefaultMode"

    },
    "igQtColorRangeSlider\0rangeChanges\0\0"
    "MouseReleased\0updateColorInIndex\0"
    "updataManagerColorBarWithMyCorlorBar\0"
    "changeColorBarWithDefaultMode"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_igQtColorRangeSlider[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   39,    2, 0x06 /* Public */,
       3,    1,   40,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       4,    1,   43,    2, 0x0a /* Public */,
       5,    0,   46,    2, 0x0a /* Public */,
       6,    1,   47,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QColor,    2,

 // slots: parameters
    QMetaType::Void, QMetaType::QColor,    2,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    2,

       0        // eod
};

void igQtColorRangeSlider::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<igQtColorRangeSlider *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->rangeChanges(); break;
        case 1: _t->MouseReleased((*reinterpret_cast< QColor(*)>(_a[1]))); break;
        case 2: _t->updateColorInIndex((*reinterpret_cast< QColor(*)>(_a[1]))); break;
        case 3: _t->updataManagerColorBarWithMyCorlorBar(); break;
        case 4: _t->changeColorBarWithDefaultMode((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (igQtColorRangeSlider::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtColorRangeSlider::rangeChanges)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (igQtColorRangeSlider::*)(QColor );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtColorRangeSlider::MouseReleased)) {
                *result = 1;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject igQtColorRangeSlider::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_igQtColorRangeSlider.data,
    qt_meta_data_igQtColorRangeSlider,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *igQtColorRangeSlider::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *igQtColorRangeSlider::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_igQtColorRangeSlider.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int igQtColorRangeSlider::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
void igQtColorRangeSlider::rangeChanges()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void igQtColorRangeSlider::MouseReleased(QColor _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
