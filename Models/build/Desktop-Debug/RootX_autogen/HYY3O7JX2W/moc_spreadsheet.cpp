/****************************************************************************
** Meta object code from reading C++ file 'spreadsheet.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.8.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../Models/Lib/Spreadsheet/spreadsheet.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'spreadsheet.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.8.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN11SpreadSheetE_t {};
} // unnamed namespace


#ifdef QT_MOC_HAS_STRINGDATA
static constexpr auto qt_meta_stringdata_ZN11SpreadSheetE = QtMocHelpers::stringData(
    "SpreadSheet",
    "updateStatus",
    "",
    "QTableWidgetItem*",
    "item",
    "updateColor",
    "updateLineEdit",
    "returnPressed",
    "selectColor",
    "selectFont",
    "clear",
    "showAbout",
    "print",
    "actionSum",
    "actionSubtract",
    "actionAdd",
    "actionMultiply",
    "actionDivide"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA

Q_CONSTINIT static const uint qt_meta_data_ZN11SpreadSheetE[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      14,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   98,    2, 0x0a,    1 /* Public */,
       5,    1,  101,    2, 0x0a,    3 /* Public */,
       6,    1,  104,    2, 0x0a,    5 /* Public */,
       7,    0,  107,    2, 0x0a,    7 /* Public */,
       8,    0,  108,    2, 0x0a,    8 /* Public */,
       9,    0,  109,    2, 0x0a,    9 /* Public */,
      10,    0,  110,    2, 0x0a,   10 /* Public */,
      11,    0,  111,    2, 0x0a,   11 /* Public */,
      12,    0,  112,    2, 0x0a,   12 /* Public */,
      13,    0,  113,    2, 0x0a,   13 /* Public */,
      14,    0,  114,    2, 0x0a,   14 /* Public */,
      15,    0,  115,    2, 0x0a,   15 /* Public */,
      16,    0,  116,    2, 0x0a,   16 /* Public */,
      17,    0,  117,    2, 0x0a,   17 /* Public */,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, 0x80000000 | 3,    4,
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

Q_CONSTINIT const QMetaObject SpreadSheet::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_ZN11SpreadSheetE.offsetsAndSizes,
    qt_meta_data_ZN11SpreadSheetE,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_tag_ZN11SpreadSheetE_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<SpreadSheet, std::true_type>,
        // method 'updateStatus'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QTableWidgetItem *, std::false_type>,
        // method 'updateColor'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QTableWidgetItem *, std::false_type>,
        // method 'updateLineEdit'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QTableWidgetItem *, std::false_type>,
        // method 'returnPressed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'selectColor'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'selectFont'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'clear'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'showAbout'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'print'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'actionSum'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'actionSubtract'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'actionAdd'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'actionMultiply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'actionDivide'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void SpreadSheet::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<SpreadSheet *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->updateStatus((*reinterpret_cast< std::add_pointer_t<QTableWidgetItem*>>(_a[1]))); break;
        case 1: _t->updateColor((*reinterpret_cast< std::add_pointer_t<QTableWidgetItem*>>(_a[1]))); break;
        case 2: _t->updateLineEdit((*reinterpret_cast< std::add_pointer_t<QTableWidgetItem*>>(_a[1]))); break;
        case 3: _t->returnPressed(); break;
        case 4: _t->selectColor(); break;
        case 5: _t->selectFont(); break;
        case 6: _t->clear(); break;
        case 7: _t->showAbout(); break;
        case 8: _t->print(); break;
        case 9: _t->actionSum(); break;
        case 10: _t->actionSubtract(); break;
        case 11: _t->actionAdd(); break;
        case 12: _t->actionMultiply(); break;
        case 13: _t->actionDivide(); break;
        default: ;
        }
    }
}

const QMetaObject *SpreadSheet::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *SpreadSheet::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ZN11SpreadSheetE.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int SpreadSheet::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 14)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 14;
    }
    return _id;
}
QT_WARNING_POP
