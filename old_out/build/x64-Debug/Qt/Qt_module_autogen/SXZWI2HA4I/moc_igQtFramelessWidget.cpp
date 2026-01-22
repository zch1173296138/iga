/****************************************************************************
** Meta object code from reading C++ file 'igQtFramelessWidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../../../Qt/include/IQCore/igQtFramelessWidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'igQtFramelessWidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_igQtFramelessWidget_t {
    QByteArrayData data[13];
    char stringdata0[150];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_igQtFramelessWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_igQtFramelessWidget_t qt_meta_stringdata_igQtFramelessWidget = {
    {
QT_MOC_LITERAL(0, 0, 19), // "igQtFramelessWidget"
QT_MOC_LITERAL(1, 20, 12), // "MoveFinished"
QT_MOC_LITERAL(2, 33, 0), // ""
QT_MOC_LITERAL(3, 34, 10), // "setPadding"
QT_MOC_LITERAL(4, 45, 7), // "padding"
QT_MOC_LITERAL(5, 53, 16), // "setLimitPosition"
QT_MOC_LITERAL(6, 70, 13), // "setMoveEnable"
QT_MOC_LITERAL(7, 84, 10), // "moveEnable"
QT_MOC_LITERAL(8, 95, 15), // "setResizeEnable"
QT_MOC_LITERAL(9, 111, 12), // "resizeEnable"
QT_MOC_LITERAL(10, 124, 9), // "setWidget"
QT_MOC_LITERAL(11, 134, 8), // "QWidget*"
QT_MOC_LITERAL(12, 143, 6) // "widget"

    },
    "igQtFramelessWidget\0MoveFinished\0\0"
    "setPadding\0padding\0setLimitPosition\0"
    "setMoveEnable\0moveEnable\0setResizeEnable\0"
    "resizeEnable\0setWidget\0QWidget*\0widget"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_igQtFramelessWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   44,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    1,   45,    2, 0x0a /* Public */,
       5,    4,   48,    2, 0x0a /* Public */,
       6,    1,   57,    2, 0x0a /* Public */,
       8,    1,   60,    2, 0x0a /* Public */,
      10,    1,   63,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,    4,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::Int, QMetaType::Int,    2,    2,    2,    2,
    QMetaType::Void, QMetaType::Bool,    7,
    QMetaType::Void, QMetaType::Bool,    9,
    QMetaType::Void, 0x80000000 | 11,   12,

       0        // eod
};

void igQtFramelessWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<igQtFramelessWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->MoveFinished(); break;
        case 1: _t->setPadding((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 2: _t->setLimitPosition((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3])),(*reinterpret_cast< int(*)>(_a[4]))); break;
        case 3: _t->setMoveEnable((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 4: _t->setResizeEnable((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 5: _t->setWidget((*reinterpret_cast< QWidget*(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 5:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QWidget* >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (igQtFramelessWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtFramelessWidget::MoveFinished)) {
                *result = 0;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject igQtFramelessWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_igQtFramelessWidget.data,
    qt_meta_data_igQtFramelessWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *igQtFramelessWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *igQtFramelessWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_igQtFramelessWidget.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int igQtFramelessWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    }
    return _id;
}

// SIGNAL 0
void igQtFramelessWidget::MoveFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
