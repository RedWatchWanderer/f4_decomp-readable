// Functions of Scaleform/gfx/as3/obj/accessibility/as3_obj_accessibility_accessibilityimplementation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423bc480
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_accessibility_ISimpleTextSelectionCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class ISimpleTextSelection
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ISimpleTextSelection(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_vftable;
    }
    static Pickable<ISimpleTextSelection> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class ISimpleTextSelection;
}}

namespace Classes { namespace fl_accessibility {
class ISimpleTextSelection;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f07fb0 (TypeInfo "ISimpleTextSelection", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::ISimpleTextSelection> ClassTraits::fl_accessibility::ISimpleTextSelection::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ISimpleTextSelection> ctr(new (mh) ISimpleTextSelection(vm, Scaleform_GFx_AS3_fl_accessibility_ISimpleTextSelectionCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_accessibility::ISimpleTextSelection> itr(static_cast<InstanceTraits::fl_accessibility::ISimpleTextSelection*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_accessibility_ISimpleTextSelectionCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_MakeClassTraits

// @f4 0x1423bc560
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_accessibility_AccessibilityPropertiesCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class AccessibilityProperties
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AccessibilityProperties(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_vftable;
    }
    static Pickable<AccessibilityProperties> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class AccessibilityProperties
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AccessibilityProperties(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_vftable;
    }
};
}}

namespace Classes { namespace fl_accessibility {
class AccessibilityProperties;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f07e90 (TypeInfo "AccessibilityProperties", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::AccessibilityProperties> ClassTraits::fl_accessibility::AccessibilityProperties::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<AccessibilityProperties> ctr(new (mh) AccessibilityProperties(vm, Scaleform_GFx_AS3_fl_accessibility_AccessibilityPropertiesCI));
    Pickable<InstanceTraits::fl_accessibility::AccessibilityProperties> itr(new (mh) InstanceTraits::fl_accessibility::AccessibilityProperties(vm, Scaleform_GFx_AS3_fl_accessibility_AccessibilityPropertiesCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_MakeClassTraits

// @f4 0x1423bc640
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_accessibility_AccessibilityCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_accessibility_Accessibility_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class Accessibility
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Accessibility(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_vftable;
    }
    static Pickable<Accessibility> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class Accessibility;
}}

namespace Classes { namespace fl_accessibility {
class Accessibility
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Accessibility(ClassTraits::fl_accessibility::Accessibility& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_accessibility_Accessibility_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08070 (TypeInfo "Accessibility", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::Accessibility> ClassTraits::fl_accessibility::Accessibility::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Accessibility> ctr(new (mh) Accessibility(vm, Scaleform_GFx_AS3_fl_accessibility_AccessibilityCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_accessibility::Accessibility> itr(static_cast<InstanceTraits::fl_accessibility::Accessibility*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_accessibility_AccessibilityCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_accessibility::Accessibility> cl(new (mh) Classes::fl_accessibility::Accessibility(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_MakeClassTraits

// @f4 0x1423bc730
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_accessibility_ISearchableTextCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class ISearchableText
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ISearchableText(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_vftable;
    }
    static Pickable<ISearchableText> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class ISearchableText;
}}

namespace Classes { namespace fl_accessibility {
class ISearchableText;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08130 (TypeInfo "ISearchableText", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::ISearchableText> ClassTraits::fl_accessibility::ISearchableText::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ISearchableText> ctr(new (mh) ISearchableText(vm, Scaleform_GFx_AS3_fl_accessibility_ISearchableTextCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_accessibility::ISearchableText> itr(static_cast<InstanceTraits::fl_accessibility::ISearchableText*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_accessibility_ISearchableTextCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_MakeClassTraits

// @f4 0x1423bc810
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_accessibility_AccessibilityImplementationCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_accessibility {
class AccessibilityImplementation
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AccessibilityImplementation(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_vftable;
    }
    static Pickable<AccessibilityImplementation> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_accessibility {
class AccessibilityImplementation
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AccessibilityImplementation(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_vftable;
    }
};
}}

namespace Classes { namespace fl_accessibility {
class AccessibilityImplementation;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08190 (TypeInfo "AccessibilityImplementation", package "flash.accessibility"; its factory slot is this function)
Pickable<ClassTraits::fl_accessibility::AccessibilityImplementation> ClassTraits::fl_accessibility::AccessibilityImplementation::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<AccessibilityImplementation> ctr(new (mh) AccessibilityImplementation(vm, Scaleform_GFx_AS3_fl_accessibility_AccessibilityImplementationCI));
    Pickable<InstanceTraits::fl_accessibility::AccessibilityImplementation> itr(new (mh) InstanceTraits::fl_accessibility::AccessibilityImplementation(vm, Scaleform_GFx_AS3_fl_accessibility_AccessibilityImplementationCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_MakeClassTraits

// @f4 0x1423bc8f0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Accessibility_All {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Accessibility_All(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Accessibility_All

// @f4 0x1423bc910
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Accessibility_All_2 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Accessibility_All_2(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Accessibility_All_2

// @f4 0x1423bc930
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Accessibility_All {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Accessibility_All: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Accessibility_All(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Accessibility_All

// @f4 0x1423bc940
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Accessibility_All_2 {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Accessibility_All_2: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Accessibility_All_2(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Accessibility_All_2

// @f4 0x1423bc970
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_ctor

// @f4 0x1423bc9a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_accessibility_Accessibility_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_accessibility_Accessibility_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_accessibility_Accessibility_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_accessibility_Accessibility_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_accessibility_Accessibility_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_accessibility_Accessibility_ctor

// @f4 0x1423bc9d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_ctor

// @f4 0x1423bca00
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_ctor

// @f4 0x1423bca30
namespace ns_Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityImplementation_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned int u40;
	unsigned char u44;
};
extern void* Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityImplementation_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object* apThis);

Object* Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityImplementation_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityImplementation_vftable;
	apThis->u40 = 0;
	apThis->u44 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityImplementation_ctor

// @f4 0x1423bca60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_ctor

// @f4 0x1423bca90
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_ctor

// @f4 0x1423bcac0
namespace ns_Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_ctor {
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* self);
extern "C" void* Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_vftable;

struct Cls {
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
    uint8_t unk30[0x10];
    void* unk40;
    uint8_t unk48;
    uint8_t unk49[7];
    void* unk50;
    uint8_t unk58;
    uint8_t unk59[7];
    void* unk60;
    uint8_t unk68;
};

struct RefCounted {
    uint8_t unk00[0x18];
    volatile long refCount;
};

static inline void IncRef(RefCounted* r)
{
    ++r->refCount;
}

extern "C" Cls* Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_ctor(Cls* self)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(self);
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_vftable;

    void* a = self->unk28;
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x80);
    void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x10);
    void* d = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c) + 0x208);
    RefCounted* r1 = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(d) + 0x40);
    self->unk40 = r1;
    IncRef(r1);
    self->unk48 = 0;

    void* a2 = self->unk28;
    void* b2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a2) + 0x80);
    void* c2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b2) + 0x10);
    void* d2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c2) + 0x208);
    RefCounted* r2 = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(d2) + 0x40);
    self->unk50 = r2;
    IncRef(r2);
    self->unk58 = 0;

    void* a3 = self->unk28;
    void* b3 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a3) + 0x80);
    void* c3 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b3) + 0x10);
    void* d3 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c3) + 0x208);
    RefCounted* r3 = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(d3) + 0x40);
    self->unk60 = r3;
    IncRef(r3);
    self->unk68 = 0;

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_ctor

// @f4 0x1423bcb50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_ctor

// @f4 0x1423bcb80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_ctor

// @f4 0x1423bcbb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_dtor

// @f4 0x1423bcc20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_dtor

// @f4 0x1423bcca0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_dtor

// @f4 0x1423bcd10
namespace ns_Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_dtor {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void Scaleform_GFx_AS3_Instance_dtor(void* self);

struct Cls {
    uint8_t unk00[0x40];
    void* ptr40;
    uint8_t unk48[0x8];
    void* ptr50;
    uint8_t unk58[0x8];
    void* ptr60;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_dtor(Cls* self)
{
    void* p60 = self->ptr60;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p60) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(p60);
    }
    void* p50 = self->ptr50;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p50) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(p50);
    }
    void* p40 = self->ptr40;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p40) + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(p40);
    }
    Scaleform_GFx_AS3_Instance_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_dtor

// @f4 0x1423bcd50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_dtor

// @f4 0x1423bcdb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_dtor {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object);

struct ScriptObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
    uint32_t objectFlags;
    uint64_t objectData28;
    uint64_t objectData30;
    uint64_t propertyData38;
    uint64_t propertyData40;
    uint64_t propertyData48;
    uint64_t propertyData50;
    uint64_t propertyData58;
    uint64_t propertyData60;
    uint64_t propertyData68;
    uint64_t propertyData70;
    uint64_t propertyData78;
    uint64_t propertyData80;
    uintptr_t objectLink;
    uintptr_t ownerLink;
    uint64_t memberData98;
    uint64_t memberDataA0;
    void* memberStorage;
    uint64_t memberStorageSize;
    uint64_t objectDataB8;
    uint64_t objectDataC0;
    uintptr_t retainedObject;

    void Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_dtor();
};

void Scaleform_GFx_AS3_Traits_dtor(ScriptObject* object);

void ScriptObject::Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_dtor()
{
    const uintptr_t taggedObject = retainedObject;
    if (taggedObject)
    {
        if (taggedObject & 1)
        {
            retainedObject = taggedObject - 1;
            return Scaleform_GFx_AS3_Traits_dtor(this);
        }

        GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
        const uint32_t state = object->referenceState;
        const uint32_t referenceCountMask = 0x3fffff;
        if (state & referenceCountMask)
        {
            object->referenceState = state - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }

    return Scaleform_GFx_AS3_Traits_dtor(this);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_dtor

// @f4 0x1423bce10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_Accessibility_scalar_deleting_dtor

// @f4 0x1423bce80
namespace ns_Scaleform_GFx_AS3_Classes_fl_accessibility_Accessibility_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_accessibility_Accessibility_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_accessibility_Accessibility_scalar_deleting_dtor

// @f4 0x1423bcec0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityImplementation_scalar_deleting_dtor

// @f4 0x1423bcf30
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_scalar_deleting_dtor

// @f4 0x1423bcf70
namespace ns_Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityImplementation_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instance_dtor(void* apThis);

void* Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityImplementation_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityImplementation_scalar_deleting_dtor

// @f4 0x1423bcfb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_AccessibilityProperties_scalar_deleting_dtor

// @f4 0x1423bd020
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_scalar_deleting_dtor {
// The engine's memory manager interface. Only the block-free entry is used here.
class MemoryManager {
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual void Unused58();
    virtual void Free(void* block);
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

class Owner {
public:
    void ReleaseResources();
    Owner* Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_scalar_deleting_dtor(unsigned int flags);
};

Owner* Owner::Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_scalar_deleting_dtor(unsigned int flags)
{
    ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_scalar_deleting_dtor

// @f4 0x1423bd060
namespace ns_Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct AccessibilityProperties;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct AccessibilityProperties
{
    uint8_t pad0[0x40];
    Object4* m40; // +0x40
    uint8_t pad48[0x8];
    Object3* m50; // +0x50
    uint8_t pad58[0x8];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object5* Scaleform_Memory_pGlobalHeap;
void* Scaleform_GFx_AS3_Instance_dtor(void*);
void* Scaleform_GFx_ASStringNode_ReleaseNode(void*);

// src: PC_PDB_2019 0x1423bd060 (Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties scalar deleting destructor)
void* AccessibilityProperties_ScalarDeletingDestructor(AccessibilityProperties* self, int flags)
{
    void* value = self->m60;
    if (--self->m60->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value);
    }
    void* value3 = self->m50;
    if (--self->m50->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value3);
    }
    void* value5 = self->m40;
    if (--self->m40->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value5);
    }
    Scaleform_GFx_AS3_Instance_dtor(self);
    if ((flags & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_scalar_deleting_dtor

// @f4 0x1423bd0d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISearchableText_scalar_deleting_dtor

// @f4 0x1423bd140
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_accessibility_ISimpleTextSelection_scalar_deleting_dtor

// @f4 0x1423bd1d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_MakeInstance {
extern "C" void* Scaleform_GFx_AS3_Traits_Alloc(void* param);
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* self, void* param);
extern "C" void* Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityImplementation_vftable;

struct Result {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t unk44;
};

extern "C" Result** Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_MakeInstance(Result** out, void* param)
{
    void* obj = Scaleform_GFx_AS3_Traits_Alloc(param);
    if (obj != nullptr) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(obj, param);
        Result* result = static_cast<Result*>(obj);
        result->unk40 = 0;
        result->vtable = &Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityImplementation_vftable;
        result->unk44 = 0;
        *out = result;
        return out;
    }
    *out = nullptr;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_MakeInstance

// @f4 0x1423bd250
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_MakeInstance(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_MakeInstance

// @f4 0x1423bd2a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_MakeObject {
extern "C" void* Scaleform_GFx_AS3_Traits_Alloc(void* self);
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* self, void* arg);
extern "C" void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* self, void* arg);
extern "C" void* Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityImplementation_vftable;

struct Cls {
    void* vtable;
    uint8_t unk08[0x38];
    uint32_t unk40;
    uint8_t unk44;
};

extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_MakeObject(void* self, void* a, void* b)
{
    void* result = Scaleform_GFx_AS3_Traits_Alloc(b);
    Cls* obj = static_cast<Cls*>(result);
    if (obj != nullptr) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(obj, b);
        obj->vtable = &Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityImplementation_vftable;
        obj->unk40 = 0;
        obj->unk44 = 0;
    } else {
        obj = nullptr;
    }
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a, obj);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityImplementation_MakeObject

// @f4 0x1423bd310
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_MakeObject(void* object, void* destination, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_accessibility_AccessibilityProperties_ctor(found, source);
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(destination, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_accessibility_AccessibilityProperties_MakeObject
