/****************************************************************************
** Meta object code from reading C++ file 'igQtTensorWidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../../../Qt/include/IQWidgets/igQtTensorWidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'igQtTensorWidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_igQtTensorWidget_t {
    QByteArrayData data[15];
    char stringdata0[271];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_igQtTensorWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_igQtTensorWidget_t qt_meta_stringdata_igQtTensorWidget = {
    {
QT_MOC_LITERAL(0, 0, 16), // "igQtTensorWidget"
QT_MOC_LITERAL(1, 17, 18), // "DrawEllipsoidGlyph"
QT_MOC_LITERAL(2, 36, 0), // ""
QT_MOC_LITERAL(3, 37, 20), // "UpdateEllipsoidGlyph"
QT_MOC_LITERAL(4, 58, 20), // "InitTensorAttributes"
QT_MOC_LITERAL(5, 79, 15), // "ShowTensorField"
QT_MOC_LITERAL(6, 95, 24), // "UpdateEllipsoidGlyphData"
QT_MOC_LITERAL(7, 120, 25), // "UpdateEllipsoidGlyphColor"
QT_MOC_LITERAL(8, 146, 16), // "UpdateGlyphScale"
QT_MOC_LITERAL(9, 163, 1), // "s"
QT_MOC_LITERAL(10, 165, 21), // "UpdateTensorsNameList"
QT_MOC_LITERAL(11, 187, 21), // "UpdateScalarsNameList"
QT_MOC_LITERAL(12, 209, 20), // "InitPointGlyphColors"
QT_MOC_LITERAL(13, 230, 20), // "UpdateComponentsShow"
QT_MOC_LITERAL(14, 251, 19) // "GenerateVectorField"

    },
    "igQtTensorWidget\0DrawEllipsoidGlyph\0"
    "\0UpdateEllipsoidGlyph\0InitTensorAttributes\0"
    "ShowTensorField\0UpdateEllipsoidGlyphData\0"
    "UpdateEllipsoidGlyphColor\0UpdateGlyphScale\0"
    "s\0UpdateTensorsNameList\0UpdateScalarsNameList\0"
    "InitPointGlyphColors\0UpdateComponentsShow\0"
    "GenerateVectorField"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_igQtTensorWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      12,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   74,    2, 0x06 /* Public */,
       3,    0,   75,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       4,    0,   76,    2, 0x0a /* Public */,
       5,    0,   77,    2, 0x0a /* Public */,
       6,    0,   78,    2, 0x0a /* Public */,
       7,    0,   79,    2, 0x0a /* Public */,
       8,    1,   80,    2, 0x0a /* Public */,
      10,    0,   83,    2, 0x0a /* Public */,
      11,    0,   84,    2, 0x0a /* Public */,
      12,    0,   85,    2, 0x0a /* Public */,
      13,    1,   86,    2, 0x0a /* Public */,
      14,    0,   89,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Double,    9,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void,

       0        // eod
};

void igQtTensorWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<igQtTensorWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->DrawEllipsoidGlyph(); break;
        case 1: _t->UpdateEllipsoidGlyph(); break;
        case 2: _t->InitTensorAttributes(); break;
        case 3: _t->ShowTensorField(); break;
        case 4: _t->UpdateEllipsoidGlyphData(); break;
        case 5: _t->UpdateEllipsoidGlyphColor(); break;
        case 6: _t->UpdateGlyphScale((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 7: _t->UpdateTensorsNameList(); break;
        case 8: _t->UpdateScalarsNameList(); break;
        case 9: _t->InitPointGlyphColors(); break;
        case 10: _t->UpdateComponentsShow((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 11: _t->GenerateVectorField(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (igQtTensorWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtTensorWidget::DrawEllipsoidGlyph)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (igQtTensorWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtTensorWidget::UpdateEllipsoidGlyph)) {
                *result = 1;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject igQtTensorWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_igQtTensorWidget.data,
    qt_meta_data_igQtTensorWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *igQtTensorWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *igQtTensorWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_igQtTensorWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int igQtTensorWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 12)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 12;
    }
    return _id;
}

// SIGNAL 0
void igQtTensorWidget::DrawEllipsoidGlyph()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void igQtTensorWidget::UpdateEllipsoidGlyph()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
