/****************************************************************************
** Meta object code from reading C++ file 'igQtScalarViewWidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../../../../Qt/include/IQWidgets/igQtScalarViewWidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'igQtScalarViewWidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_igQtScalarViewWidget_t {
    QByteArrayData data[17];
    char stringdata0[307];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_igQtScalarViewWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_igQtScalarViewWidget_t qt_meta_stringdata_igQtScalarViewWidget = {
    {
QT_MOC_LITERAL(0, 0, 20), // "igQtScalarViewWidget"
QT_MOC_LITERAL(1, 21, 23), // "updateCurrentModelColor"
QT_MOC_LITERAL(2, 45, 0), // ""
QT_MOC_LITERAL(3, 46, 18), // "changeColorBarShow"
QT_MOC_LITERAL(4, 65, 22), // "ChangeShowColorManager"
QT_MOC_LITERAL(5, 88, 14), // "getScalarsName"
QT_MOC_LITERAL(6, 103, 14), // "showScalarItem"
QT_MOC_LITERAL(7, 118, 14), // "showScalarView"
QT_MOC_LITERAL(8, 133, 12), // "editColorBar"
QT_MOC_LITERAL(9, 146, 12), // "rescaleRange"
QT_MOC_LITERAL(10, 159, 19), // "setCustomScaleRange"
QT_MOC_LITERAL(11, 179, 26), // "showCustomScaleRangeWidget"
QT_MOC_LITERAL(12, 206, 17), // "isShowColorLegend"
QT_MOC_LITERAL(13, 224, 23), // "drawModelWithScalarData"
QT_MOC_LITERAL(14, 248, 14), // "loadScalarData"
QT_MOC_LITERAL(15, 263, 15), // "initScalarRange"
QT_MOC_LITERAL(16, 279, 27) // "getCurrentSelectedScalarIdx"

    },
    "igQtScalarViewWidget\0updateCurrentModelColor\0"
    "\0changeColorBarShow\0ChangeShowColorManager\0"
    "getScalarsName\0showScalarItem\0"
    "showScalarView\0editColorBar\0rescaleRange\0"
    "setCustomScaleRange\0showCustomScaleRangeWidget\0"
    "isShowColorLegend\0drawModelWithScalarData\0"
    "loadScalarData\0initScalarRange\0"
    "getCurrentSelectedScalarIdx"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_igQtScalarViewWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      15,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   89,    2, 0x06 /* Public */,
       3,    0,   90,    2, 0x06 /* Public */,
       4,    0,   91,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       5,    0,   92,    2, 0x0a /* Public */,
       6,    0,   93,    2, 0x0a /* Public */,
       7,    0,   94,    2, 0x0a /* Public */,
       8,    0,   95,    2, 0x0a /* Public */,
       9,    0,   96,    2, 0x0a /* Public */,
      10,    0,   97,    2, 0x0a /* Public */,
      11,    0,   98,    2, 0x0a /* Public */,
      12,    0,   99,    2, 0x0a /* Public */,
      13,    0,  100,    2, 0x0a /* Public */,
      14,    0,  101,    2, 0x0a /* Public */,
      15,    0,  102,    2, 0x0a /* Public */,
      16,    0,  103,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,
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
    QMetaType::Int,

       0        // eod
};

void igQtScalarViewWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<igQtScalarViewWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->updateCurrentModelColor(); break;
        case 1: _t->changeColorBarShow(); break;
        case 2: _t->ChangeShowColorManager(); break;
        case 3: _t->getScalarsName(); break;
        case 4: _t->showScalarItem(); break;
        case 5: _t->showScalarView(); break;
        case 6: _t->editColorBar(); break;
        case 7: _t->rescaleRange(); break;
        case 8: _t->setCustomScaleRange(); break;
        case 9: _t->showCustomScaleRangeWidget(); break;
        case 10: _t->isShowColorLegend(); break;
        case 11: _t->drawModelWithScalarData(); break;
        case 12: _t->loadScalarData(); break;
        case 13: _t->initScalarRange(); break;
        case 14: { int _r = _t->getCurrentSelectedScalarIdx();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (igQtScalarViewWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtScalarViewWidget::updateCurrentModelColor)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (igQtScalarViewWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtScalarViewWidget::changeColorBarShow)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (igQtScalarViewWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&igQtScalarViewWidget::ChangeShowColorManager)) {
                *result = 2;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject igQtScalarViewWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_igQtScalarViewWidget.data,
    qt_meta_data_igQtScalarViewWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *igQtScalarViewWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *igQtScalarViewWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_igQtScalarViewWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int igQtScalarViewWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 15)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 15;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 15)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 15;
    }
    return _id;
}

// SIGNAL 0
void igQtScalarViewWidget::updateCurrentModelColor()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void igQtScalarViewWidget::changeColorBarShow()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void igQtScalarViewWidget::ChangeShowColorManager()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
