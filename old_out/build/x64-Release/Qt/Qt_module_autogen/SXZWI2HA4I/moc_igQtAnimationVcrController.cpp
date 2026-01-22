/****************************************************************************
** Meta object code from reading C++ file 'igQtAnimationVcrController.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../../../Qt/include/IQCore/igQtAnimationVcrController.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'igQtAnimationVcrController.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_igQtAnimationVcrController_t {
    QByteArrayData data[17];
    char stringdata0[284];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_igQtAnimationVcrController_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_igQtAnimationVcrController_t qt_meta_stringdata_igQtAnimationVcrController = {
    {
QT_MOC_LITERAL(0, 0, 26), // "igQtAnimationVcrController"
QT_MOC_LITERAL(1, 27, 33), // "updateAnimationComponentsTime..."
QT_MOC_LITERAL(2, 61, 0), // ""
QT_MOC_LITERAL(3, 62, 12), // "keyframe_idx"
QT_MOC_LITERAL(4, 75, 20), // "timeStepChanged_snap"
QT_MOC_LITERAL(5, 96, 27), // "timeStepChanged_interpolate"
QT_MOC_LITERAL(6, 124, 10), // "keyframe_0"
QT_MOC_LITERAL(7, 135, 1), // "t"
QT_MOC_LITERAL(8, 137, 13), // "finishPlaying"
QT_MOC_LITERAL(9, 151, 21), // "updateCurrentKeyframe"
QT_MOC_LITERAL(10, 173, 12), // "onFirstFrame"
QT_MOC_LITERAL(11, 186, 11), // "onLastFrame"
QT_MOC_LITERAL(12, 198, 15), // "onPreviousFrame"
QT_MOC_LITERAL(13, 214, 11), // "onNextFrame"
QT_MOC_LITERAL(14, 226, 17), // "updateInterpolate"
QT_MOC_LITERAL(15, 244, 35), // "std::vector<std::pair<int,flo..."
QT_MOC_LITERAL(16, 280, 3) // "seq"

    },
    "igQtAnimationVcrController\0"
    "updateAnimationComponentsTimeStap\0\0"
    "keyframe_idx\0timeStepChanged_snap\0"
    "timeStepChanged_interpolate\0keyframe_0\0"
    "t\0finishPlaying\0updateCurrentKeyframe\0"
    "onFirstFrame\0onLastFrame\0onPreviousFrame\0"
    "onNextFrame\0updateInterpolate\0"
    "std::vector<std::pair<int,float> >&\0"
    "seq"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_igQtAnimationVcrController[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   64,    2, 0x06 /* Public */,
       4,    1,   67,    2, 0x06 /* Public */,
       5,    2,   70,    2, 0x06 /* Public */,
       8,    0,   75,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       9,    1,   76,    2, 0x0a /* Public */,
      10,    0,   79,    2, 0x0a /* Public */,
      11,    0,   80,    2, 0x0a /* Public */,
      12,    0,   81,    2, 0x0a /* Public */,
      13,    0,   82,    2, 0x0a /* Public */,
      14,    1,   83,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int, QMetaType::Float,    6,    7,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 15,   16,

       0        // eod
};

void igQtAnimationVcrController::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<igQtAnimationVcrController *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->updateAnimationComponentsTimeStap((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->timeStepChanged_snap((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 2: _t->timeStepChanged_interpolate((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< float(*)>(_a[2]))); break;
        case 3: _t->finishPlaying(); break;
        case 4: _t->updateCurrentKeyframe((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 5: _t->onFirstFrame(); break;
        case 6: _t->onLastFrame(); break;
        case 7: _t->onPreviousFrame(); break;
        case 8: _t->onNextFrame(); break;
        case 9: _t->updateInterpolate((*reinterpret_cast< std::vector<std::pair<int,float> >(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (igQtAnimationVcrController::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtAnimationVcrController::updateAnimationComponentsTimeStap)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (igQtAnimationVcrController::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtAnimationVcrController::timeStepChanged_snap)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (igQtAnimationVcrController::*)(int , float );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtAnimationVcrController::timeStepChanged_interpolate)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (igQtAnimationVcrController::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtAnimationVcrController::finishPlaying)) {
                *result = 3;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject igQtAnimationVcrController::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_igQtAnimationVcrController.data,
    qt_meta_data_igQtAnimationVcrController,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *igQtAnimationVcrController::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *igQtAnimationVcrController::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_igQtAnimationVcrController.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int igQtAnimationVcrController::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 10;
    }
    return _id;
}

// SIGNAL 0
void igQtAnimationVcrController::updateAnimationComponentsTimeStap(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void igQtAnimationVcrController::timeStepChanged_snap(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void igQtAnimationVcrController::timeStepChanged_interpolate(int _t1, float _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void igQtAnimationVcrController::finishPlaying()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
