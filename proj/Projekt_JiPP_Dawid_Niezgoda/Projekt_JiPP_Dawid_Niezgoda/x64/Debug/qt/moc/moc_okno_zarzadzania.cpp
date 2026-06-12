/****************************************************************************
** Meta object code from reading C++ file 'okno_zarzadzania.hpp'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../okno_zarzadzania.hpp"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'okno_zarzadzania.hpp' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.1. It"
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
struct qt_meta_tag_ZN15OknoZarzadzaniaE_t {};
} // unnamed namespace

template <> constexpr inline auto OknoZarzadzania::qt_create_metaobjectdata<qt_meta_tag_ZN15OknoZarzadzaniaE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "OknoZarzadzania",
        "przelacz_tryb_wydarzenia",
        "",
        "dodaj_podwydarzenie_ui",
        "usun_podwydarzenie_ui",
        "dodaj_wydarzenie",
        "usun_wydarzenie",
        "edytuj_wydarzenie",
        "kopiuj_wydarzenie"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'przelacz_tryb_wydarzenia'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'dodaj_podwydarzenie_ui'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'usun_podwydarzenie_ui'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'dodaj_wydarzenie'
        QtMocHelpers::SlotData<void()>(5, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'usun_wydarzenie'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'edytuj_wydarzenie'
        QtMocHelpers::SlotData<void()>(7, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'kopiuj_wydarzenie'
        QtMocHelpers::SlotData<void()>(8, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<OknoZarzadzania, qt_meta_tag_ZN15OknoZarzadzaniaE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject OknoZarzadzania::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15OknoZarzadzaniaE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15OknoZarzadzaniaE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN15OknoZarzadzaniaE_t>.metaTypes,
    nullptr
} };

void OknoZarzadzania::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<OknoZarzadzania *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->przelacz_tryb_wydarzenia(); break;
        case 1: _t->dodaj_podwydarzenie_ui(); break;
        case 2: _t->usun_podwydarzenie_ui(); break;
        case 3: _t->dodaj_wydarzenie(); break;
        case 4: _t->usun_wydarzenie(); break;
        case 5: _t->edytuj_wydarzenie(); break;
        case 6: _t->kopiuj_wydarzenie(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject *OknoZarzadzania::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *OknoZarzadzania::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15OknoZarzadzaniaE_t>.strings))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int OknoZarzadzania::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 7;
    }
    return _id;
}
QT_WARNING_POP
