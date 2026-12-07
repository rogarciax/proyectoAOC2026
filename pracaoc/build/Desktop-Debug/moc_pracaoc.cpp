/****************************************************************************
** Meta object code from reading C++ file 'pracaoc.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../pracaoc.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'pracaoc.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.10.2. It"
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
struct qt_meta_tag_ZN7pracAOCE_t {};
} // unnamed namespace

template <> constexpr inline auto pracAOC::qt_create_metaobjectdata<qt_meta_tag_ZN7pracAOCE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "pracAOC",
        "paintEvent",
        "",
        "QPaintEvent*",
        "cargar",
        "guardar",
        "borrar",
        "selectModoLibre",
        "checked",
        "selectLinea",
        "selectRectangulo",
        "selectCirculo",
        "selectRellenar",
        "selectPegar",
        "selectPegarEspecial",
        "copiar",
        "cortar",
        "changeZoom",
        "changePenWidth",
        "colorPenSelection",
        "colorBrushSelection"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'paintEvent'
        QtMocHelpers::SlotData<void(QPaintEvent *)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 2 },
        }}),
        // Slot 'cargar'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'guardar'
        QtMocHelpers::SlotData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'borrar'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'selectModoLibre'
        QtMocHelpers::SlotData<void(bool)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 8 },
        }}),
        // Slot 'selectLinea'
        QtMocHelpers::SlotData<void(bool)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 8 },
        }}),
        // Slot 'selectRectangulo'
        QtMocHelpers::SlotData<void(bool)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 8 },
        }}),
        // Slot 'selectCirculo'
        QtMocHelpers::SlotData<void(bool)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 8 },
        }}),
        // Slot 'selectRellenar'
        QtMocHelpers::SlotData<void(bool)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 8 },
        }}),
        // Slot 'selectPegar'
        QtMocHelpers::SlotData<void(bool)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 8 },
        }}),
        // Slot 'selectPegarEspecial'
        QtMocHelpers::SlotData<void(bool)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 8 },
        }}),
        // Slot 'copiar'
        QtMocHelpers::SlotData<void()>(15, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'cortar'
        QtMocHelpers::SlotData<void()>(16, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'changeZoom'
        QtMocHelpers::SlotData<void(int)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 2 },
        }}),
        // Slot 'changePenWidth'
        QtMocHelpers::SlotData<void(int)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 2 },
        }}),
        // Slot 'colorPenSelection'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'colorBrushSelection'
        QtMocHelpers::SlotData<void()>(20, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<pracAOC, qt_meta_tag_ZN7pracAOCE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject pracAOC::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7pracAOCE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7pracAOCE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN7pracAOCE_t>.metaTypes,
    nullptr
} };

void pracAOC::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<pracAOC *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->paintEvent((*reinterpret_cast<std::add_pointer_t<QPaintEvent*>>(_a[1]))); break;
        case 1: _t->cargar(); break;
        case 2: _t->guardar(); break;
        case 3: _t->borrar(); break;
        case 4: _t->selectModoLibre((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 5: _t->selectLinea((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 6: _t->selectRectangulo((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 7: _t->selectCirculo((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 8: _t->selectRellenar((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 9: _t->selectPegar((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 10: _t->selectPegarEspecial((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 11: _t->copiar(); break;
        case 12: _t->cortar(); break;
        case 13: _t->changeZoom((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 14: _t->changePenWidth((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 15: _t->colorPenSelection(); break;
        case 16: _t->colorBrushSelection(); break;
        default: ;
        }
    }
}

const QMetaObject *pracAOC::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *pracAOC::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN7pracAOCE_t>.strings))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int pracAOC::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 17)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 17;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 17)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 17;
    }
    return _id;
}
QT_WARNING_POP
