/****************************************************************************
** Meta object code from reading C++ file 'igQtStreamTracerWidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../../../Qt/include/IQWidgets/igQtStreamTracerWidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'igQtStreamTracerWidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_igQtStreamTracerWidget_t {
    QByteArrayData data[15];
    char stringdata0[234];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_igQtStreamTracerWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_igQtStreamTracerWidget_t qt_meta_stringdata_igQtStreamTracerWidget = {
    {
QT_MOC_LITERAL(0, 0, 22), // "igQtStreamTracerWidget"
QT_MOC_LITERAL(1, 23, 11), // "sendstreams"
QT_MOC_LITERAL(2, 35, 0), // ""
QT_MOC_LITERAL(3, 36, 13), // "updatestreams"
QT_MOC_LITERAL(4, 50, 18), // "generateStreamline"
QT_MOC_LITERAL(5, 69, 13), // "changeControl"
QT_MOC_LITERAL(6, 83, 16), // "changeProportion"
QT_MOC_LITERAL(7, 100, 16), // "reduceProportion"
QT_MOC_LITERAL(8, 117, 18), // "increaseProportion"
QT_MOC_LITERAL(9, 136, 16), // "changenumOfSeeds"
QT_MOC_LITERAL(10, 153, 24), // "changelengthOfStreamLine"
QT_MOC_LITERAL(11, 178, 18), // "changelengthOfStep"
QT_MOC_LITERAL(12, 197, 19), // "changeterminalSpeed"
QT_MOC_LITERAL(13, 217, 7), // "Pressed"
QT_MOC_LITERAL(14, 225, 8) // "Released"

    },
    "igQtStreamTracerWidget\0sendstreams\0\0"
    "updatestreams\0generateStreamline\0"
    "changeControl\0changeProportion\0"
    "reduceProportion\0increaseProportion\0"
    "changenumOfSeeds\0changelengthOfStreamLine\0"
    "changelengthOfStep\0changeterminalSpeed\0"
    "Pressed\0Released"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_igQtStreamTracerWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      13,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   79,    2, 0x06 /* Public */,
       3,    0,   80,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       4,    0,   81,    2, 0x0a /* Public */,
       5,    0,   82,    2, 0x0a /* Public */,
       6,    0,   83,    2, 0x0a /* Public */,
       7,    0,   84,    2, 0x0a /* Public */,
       8,    0,   85,    2, 0x0a /* Public */,
       9,    0,   86,    2, 0x0a /* Public */,
      10,    0,   87,    2, 0x0a /* Public */,
      11,    0,   88,    2, 0x0a /* Public */,
      12,    0,   89,    2, 0x0a /* Public */,
      13,    0,   90,    2, 0x0a /* Public */,
      14,    0,   91,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,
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

       0        // eod
};

void igQtStreamTracerWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<igQtStreamTracerWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->sendstreams(); break;
        case 1: _t->updatestreams(); break;
        case 2: _t->generateStreamline(); break;
        case 3: _t->changeControl(); break;
        case 4: _t->changeProportion(); break;
        case 5: _t->reduceProportion(); break;
        case 6: _t->increaseProportion(); break;
        case 7: _t->changenumOfSeeds(); break;
        case 8: _t->changelengthOfStreamLine(); break;
        case 9: _t->changelengthOfStep(); break;
        case 10: _t->changeterminalSpeed(); break;
        case 11: _t->Pressed(); break;
        case 12: _t->Released(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (igQtStreamTracerWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtStreamTracerWidget::sendstreams)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (igQtStreamTracerWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtStreamTracerWidget::updatestreams)) {
                *result = 1;
                return;
            }
        }
    }
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject igQtStreamTracerWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_igQtStreamTracerWidget.data,
    qt_meta_data_igQtStreamTracerWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *igQtStreamTracerWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *igQtStreamTracerWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_igQtStreamTracerWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int igQtStreamTracerWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 13)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 13;
    }
    return _id;
}

// SIGNAL 0
void igQtStreamTracerWidget::sendstreams()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void igQtStreamTracerWidget::updatestreams()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
