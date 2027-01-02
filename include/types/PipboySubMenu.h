// PipboySubMenu: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "enums/BSEventNotifyControl.h"

class BSFixedString;
class BSFixedStringCS;
class PipboyObject;
struct PipboyValueChangedEvent;
namespace Scaleform { namespace GFx { class Value; }}

class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent>
{
public:
    // virtual functions of this class in vftable order
#if defined(BSTEVENTSINK_SPECIAL_MEMBERS)
    virtual ~PipboySubMenu() {}   // opt-in with that of its base; the compiler's in the original
#else
    virtual ~PipboySubMenu();
#endif
    virtual BSEventNotifyControl ProcessEvent(const PipboyValueChangedEvent &, BSTEventSource<PipboyValueChangedEvent> *);
    virtual void UpdateData() = 0;
    PipboySubMenu(const PipboySubMenu &);
    PipboySubMenu(Scaleform::GFx::Value &, Scaleform::GFx::Value &);
    static void UpdateStringDataEntryIfPresent(const PipboyObject *, const BSFixedString &, const BSFixedStringCS &, Scaleform::GFx::Value &);
    static void UpdateCSStringDataEntryIfPresent(const PipboyObject *, const BSFixedString &, const BSFixedStringCS &, Scaleform::GFx::Value &);
    static void UpdateStringDataEntry(const PipboyObject *, const BSFixedString &, const BSFixedStringCS &, Scaleform::GFx::Value &);
    static void UpdateCSStringDataEntry(const PipboyObject *, const BSFixedString &, const BSFixedStringCS &, Scaleform::GFx::Value &);
    template <class ScaleformType, class PipboyType> static void UpdateSimpleDataEntry(const PipboyObject *, const BSFixedString &, const BSFixedStringCS &, Scaleform::GFx::Value &);   // PipboySubMenu.inl
protected:
    void InvalidateData();
public:
    PipboySubMenu & operator=(const PipboySubMenu &);
    Scaleform::GFx::Value & rDataObj;   // 0x8
    Scaleform::GFx::Value & rMenuObj;   // 0x10
};   // size 0x18

static_assert(sizeof(PipboySubMenu) == 0x18, "sizeof(PipboySubMenu)");
