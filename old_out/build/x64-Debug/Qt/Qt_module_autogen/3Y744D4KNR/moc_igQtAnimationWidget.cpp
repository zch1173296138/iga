/****************************************************************************
** Meta object code from reading C++ file 'igQtAnimationWidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../../../Qt/include/IQWidgets/igQtAnimationWidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'igQtAnimationWidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_igQtAnimationWidget_t {
    QByteArrayData data[16];
    char stringdata0[280];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_igQtAnimationWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_igQtAnimationWidget_t qt_meta_stringdata_igQtAnimationWidget = {
    {
QT_MOC_LITERAL(0, 0, 19), // "igQtAnimationWidget"
QT_MOC_LITERAL(1, 20, 18), // "PlayAnimation_snap"
QT_MOC_LITERAL(2, 39, 0), // ""
QT_MOC_LITERAL(3, 40, 12), // "keyframe_idx"
QT_MOC_LITERAL(4, 53, 25), // "PlayAnimation_interpolate"
QT_MOC_LITERAL(5, 79, 10), // "keyframe_0"
QT_MOC_LITERAL(6, 90, 1), // "t"
QT_MOC_LITERAL(7, 92, 23), // "initAnimationComponents"
QT_MOC_LITERAL(8, 116, 19), // "std::vector<float>&"
QT_MOC_LITERAL(9, 136, 10), // "timeValues"
QT_MOC_LITERAL(10, 147, 18), // "playAnimation_snap"
QT_MOC_LITERAL(11, 166, 25), // "playAnimation_interpolate"
QT_MOC_LITERAL(12, 192, 18), // "btnPlay_finishLoop"
QT_MOC_LITERAL(13, 211, 36), // "updateAnimationComponentsKeyf..."
QT_MOC_LITERAL(14, 248, 11), // "keyframeSum"
QT_MOC_LITERAL(15, 260, 19) // "changeAnimationMode"

    },
    "igQtAnimationWidget\0PlayAnimation_snap\0"
    "\0keyframe_idx\0PlayAnimation_interpolate\0"
    "keyframe_0\0t\0initAnimationComponents\0"
    "std::vector<float>&\0timeValues\0"
    "playAnimation_snap\0playAnimation_interpolate\0"
    "btnPlay_finishLoop\0"
    "updateAnimationComponentsKeyframeSum\0"
    "keyframeSum\0changeAnimationMode"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_igQtAnimationWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   54,    2, 0x06 /* Public */,
       4,    2,   57,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       7,    1,   62,    2, 0x0a /* Public */,
      10,    1,   65,    2, 0x08 /* Private */,
      11,    2,   68,    2, 0x08 /* Private */,
      12,    0,   73,    2, 0x08 /* Private */,
      13,    1,   74,    2, 0x08 /* Private */,
      15,    0,   77,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int, QMetaType::Float,    5,    6,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 8,    9,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int, QMetaType::Float,    5,    6,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   14,
    QMetaType::Void,

       0        // eod
};

void igQtAnimationWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<igQtAnimationWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->PlayAnimation_snap((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->PlayAnimation_interpolate((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< float(*)>(_a[2]))); break;
        case 2: _t->initAnimationComponents((*reinterpret_cast< std::vector<float>(*)>(_a[1]))); break;
        case 3: _t->playAnimation_snap((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 4: _t->playAnimation_interpolate((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< float(*)>(_a[2]))); break;
        case 5: _t->btnPlay_finishLoop(); break;
        case 6: _t->updateAnimationComponentsKeyframeSum((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 7: _t->changeAnimationMode(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (igQtAnimationWidget::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtAnimationWidget::PlayAnimation_snap)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (igQtAnimationWidget::*)(int , float );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtAnimationWidget::PlayAnimation_interpolate)) {
                *result = 1;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject igQtAnimationWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_igQtAnimationWidget.data,
    qt_meta_data_igQtAnimationWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *igQtAnimationWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *igQtAnimationWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_igQtAnimationWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int igQtAnimationWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void igQtAnimationWidget::PlayAnimation_snap(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void igQtAnimationWidget::PlayAnimation_interpolate(int _t1, float _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
