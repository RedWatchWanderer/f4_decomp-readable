// Functions of Scaleform/gfx/as3/obj/system/as3_obj_system_capabilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <cstring>
#include "shared/MemberFnPtr.h"
#include "shared/ThunkInfo.h"
#include "shared/Scaleform_GFx_AS3_ThunkFunc.h"

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

// @f4 0x1422a6ea0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::ApplicationDomain, 0, SPtr<Instances::fl_system::ApplicationDomain> >; }}}

// @f4 0x1422a6f50  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::SecurityDomain, 0, SPtr<Instances::fl_system::SecurityDomain> >; }}}

// @f4 0x1422a7000  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc1<Classes::fl_system::IME, 0, const Value, const Scaleform::GFx::ASString&>; }}}

// @f4 0x1422a7100  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::IME, 1, Scaleform::GFx::ASString>; }}}

// @f4 0x1422a7170  Scaleform/gfx/as3/obj/system/as3_obj_system_securitypanel.cpp:74
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_system_SecurityPanelCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};

namespace fl_system
{
class SecurityPanel;
}
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_system
{
class SecurityPanel : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_system
{
class SecurityPanel;
}
}

namespace Classes
{
namespace fl_system
{
class SecurityPanel
{
private:
    SecurityPanel(ClassTraits::Traits& traits);
    char data[0x88];

    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityPanel;
};
}
}

namespace ClassTraits
{
namespace fl_system
{
class SecurityPanel : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    SecurityPanel(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace ClassTraits
{
namespace fl_system
{
// src: PC_PDB_2019 0x1422a7170
Pickable<Traits> SecurityPanel::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(SecurityPanel), 0)) SecurityPanel(vm, Scaleform_GFx_AS3_fl_system_SecurityPanelCI));
    InstanceTraits::fl_system::SecurityPanel* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_system::SecurityPanel), 0))
            InstanceTraits::fl_system::SecurityPanel;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_system_SecurityPanelCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_system::SecurityPanel), 0)) Classes::fl_system::SecurityPanel(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_MakeClassTraits

// @f4 0x1422a7410  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 0, bool>; }}}

// @f4 0x1422a74a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 1, bool>; }}}

// @f4 0x1422a7510  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc1<Classes::fl_system::IME, 5, const Value, const Scaleform::GFx::ASString&>; }}}

// @f4 0x1422a7700  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 2, bool>; }}}

// @f4 0x1422a7770  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 3, bool>; }}}

// @f4 0x1422a78d0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 4, bool>; }}}

// @f4 0x1422a7940  Scaleform/gfx/as3/obj/system/as3_obj_system_imeconversionmode.cpp:76
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_system_IMEConversionModeCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};

namespace fl_system
{
class IMEConversionMode;
}
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_system
{
class IMEConversionMode : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_system
{
class IMEConversionMode;
}
}

namespace Classes
{
namespace fl_system
{
class IMEConversionMode
{
private:
    IMEConversionMode(ClassTraits::Traits& traits);
    char data[0x90];

    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::IMEConversionMode;
};
}
}

namespace ClassTraits
{
namespace fl_system
{
class IMEConversionMode : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    IMEConversionMode(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace ClassTraits
{
namespace fl_system
{
// src: PC_PDB_2019 0x1422a7940
Pickable<Traits> IMEConversionMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(IMEConversionMode), 0)) IMEConversionMode(vm, Scaleform_GFx_AS3_fl_system_IMEConversionModeCI));
    InstanceTraits::fl_system::IMEConversionMode* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_system::IMEConversionMode), 0))
            InstanceTraits::fl_system::IMEConversionMode;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_system_IMEConversionModeCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_system::IMEConversionMode), 0)) Classes::fl_system::IMEConversionMode(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_MakeClassTraits

// @f4 0x1422a7a20  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 5, bool>; }}}

// @f4 0x1422a7a90  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 6, bool>; }}}

// @f4 0x1422a7b00  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 7, bool>; }}}

// @f4 0x1422a7b70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 8, bool>; }}}

// @f4 0x1422a7be0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 9, bool>; }}}

// @f4 0x1422a7c50  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 10, bool>; }}}

// @f4 0x1422a7cc0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 11, bool>; }}}

// @f4 0x1422a7d30  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 12, bool>; }}}

// @f4 0x1422a7dc0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 13, bool>; }}}

// @f4 0x1422a7e30  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::System, 1, unsigned long>; }}}

// @f4 0x1422a7ea0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 14, bool>; }}}

// @f4 0x1422a7f80  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 15, Scaleform::GFx::ASString>; }}}

// @f4 0x1422a8100  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 16, bool>; }}}

// @f4 0x1422a8190  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 17, Scaleform::GFx::ASString>; }}}

// @f4 0x1422a8220  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 18, Scaleform::GFx::ASString>; }}}

// @f4 0x1422a8290  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc1<Classes::fl_system::System, 6, const Value, const Scaleform::GFx::ASString&>; }}}

// @f4 0x1422a8390  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 19, double>; }}}

// @f4 0x1422a8400  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 20, Scaleform::GFx::ASString>; }}}

// @f4 0x1422a8470  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 21, Scaleform::GFx::ASString>; }}}

// @f4 0x1422a84e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 22, double>; }}}

// @f4 0x1422a8550  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 23, double>; }}}

// @f4 0x1422a85c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 24, double>; }}}

// @f4 0x1422a8710  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 25, Scaleform::GFx::ASString>; }}}

// @f4 0x1422a8780  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Classes::fl_system::Capabilities, 26, Scaleform::GFx::ASString>; }}}

// @f4 0x1422a87f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Instances::fl_system::ApplicationDomain, 0, SPtr<Instances::fl_system::ApplicationDomain> >; }}}

// @f4 0x1422a88a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc1<Instances::fl_system::ApplicationDomain, 1, Value, const Scaleform::GFx::ASString&>; }}}

// @f4 0x1422a89a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc1<Instances::fl_system::ApplicationDomain, 2, bool, const Scaleform::GFx::ASString&>; }}}

// @f4 0x1422a8c10  Scaleform/gfx/as3/obj/system/as3_obj_system_ime.cpp:196
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IME_MakeClassTraits {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x68];
    uint64_t traitsFlags;
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace ClassTraits {
namespace fl_system {
class IME;
} // namespace fl_system
} // namespace ClassTraits

namespace ClassTraits {
namespace fl_events {
class EventDispatcher : public ClassTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace ClassTraits

namespace InstanceTraits {
namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);

public:
    uint8_t eventDispatcherData[0x70];
};
} // namespace fl_events
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo Scaleform_GFx_AS3_fl_system_IMECI;
extern void* Scaleform_GFx_AS3_ClassTraits_fl_system_IME_vftable[];
extern void* Scaleform_GFx_AS3_Classes_fl_system_IME_vftable[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Classes {
namespace fl_system {
// The class object of IME.
class IME : public Class {
public:
    IME(ClassTraits::Traits& traits) : Class(traits)
    {
        vtable = Scaleform_GFx_AS3_Classes_fl_system_IME_vftable;
    }
};
} // namespace fl_system
} // namespace Classes

namespace ClassTraits {
namespace fl_system {
// The class traits of IME.
class IME : public ClassTraits::fl_events::EventDispatcher {
public:
    IME(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_system_IME_vftable;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of IME.  src: PC_PDB_2019 0x1422a8c10
Pickable<Traits> IME::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) IME(vm, Scaleform_GFx_AS3_fl_system_IMECI));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_events::EventDispatcher(vm, Scaleform_GFx_AS3_fl_system_IMECI));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_system::IME(*ctr.pV);
    return ctr;
}
} // namespace fl_system
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IME_MakeClassTraits

// @f4 0x1422a8ee0  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_SecurityDomain {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_system {
class SecurityDomain : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422a8ee0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_system::SecurityDomain>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_system::SecurityDomain> from)
{
    to.AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_SecurityDomain

// @f4 0x1422aa310  Scaleform/gfx/as3/obj/system/as3_obj_system_applicationdomain.cpp:86
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_AS3Constructor {
// src: PC_PDB_2019 0x1422aa310
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
class VMAppDomain;
template<int Stat> class RefCountBaseGC {
    char collectorState[32];
    unsigned refs;
    void ReleaseInternal() const;
public:
    void AddRef() { refs = (refs + 1) & 0x8fbfffff; }
    void Release() { if (refs & 0x3fffff) { --refs; ReleaseInternal(); } }
};
template<class T> class SPtr {
    T* pObject;
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }
public:
    T* operator->() const { return pObject; }
    ~SPtr() { Release(); }
    SPtr& operator=(const SPtr& rhs) {
        if (&rhs != this) {
            if (rhs.pObject) rhs.pObject->AddRef();
            Release();
            pObject = rhs.pObject;
        }
        return *this;
    }
};
class VMAppDomain : public RefCountBaseGC<328> {
public:
    SPtr<VMAppDomain> AddNewChild(VM&);
};
class VM { public: VMAppDomain& GetFrameAppDomain() const; };
struct Traits { char state[128]; VM* pVM; };
namespace Instances { namespace fl_system { class ApplicationDomain; } }
struct Value {
    unsigned Flags;
    void* Bonus;
    Instances::fl_system::ApplicationDomain* object;
    bool IsNullOrUndefined() const {
        unsigned kind = Flags & 31;
        return !kind || (((kind >= 12 && kind <= 15) || kind == 10) && !object);
    }
};
namespace Instances { namespace fl_system {
class ApplicationDomain {
    char objectBase[32];
    Traits* pTraits;
    char instanceState[16];
    SPtr<VMAppDomain> VMDomain;
public:
    virtual void AS3Constructor(unsigned argc, const Value* argv);
};
void ApplicationDomain::AS3Constructor(unsigned argc, const Value* argv) {
    VM& vm = *pTraits->pVM;
    if (argc && !argv->IsNullOrUndefined())
        VMDomain = argv->object->VMDomain->AddNewChild(vm);
    else
        VMDomain = vm.GetFrameAppDomain().AddNewChild(vm);
}
} }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_AS3Constructor

// @f4 0x1422aa410  Scaleform/gfx/as3/obj/system/as3_obj_system_loadercontext.cpp:49
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_AS3Constructor {
// ApplicationDomain vftable (no symbol-map name)
extern const void* const Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~0x70400000;
                }
                void Release()
                {
                    if ((RefCount & 0x3FFFFF) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                virtual ~RefCountBaseGC();

                void* unk08[3];
                unsigned RefCount;
            };

            template <class T>
            class Pickable
            {
            public:
                explicit Pickable(T* p) : pV(p) {}
                T* GetPtr() const { return pV; }

                T* pV;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }
                SPtr(const Pickable<T>& v) : pObject(v.GetPtr()) {}
                ~SPtr()
                {
                    if (pObject && !((UPInt)pObject & 1))
                        pObject->Release();
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class VMAppDomain : public RefCountBaseGC<328>
            {
            };

            class VM
            {
            public:
                VMAppDomain& GetFrameAppDomain() const;
            };

            class Traits
            {
            public:
                void* Alloc() const;

                char unk00[0x80];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            class Object : public RefCountBaseGC<328>
            {
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                bool AsBool() const { return value.VBool; }
                Object* GetObject() const { return (Object*)value.VS.p1; }

                unsigned long Flags;
                void* Bonus;
                union VU
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                    bool VBool;
                } value;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);

                    public:
                        InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                        VM& GetVM() const { return *pTraits->pVM; }

                        InstanceTraits::Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_system
                {
                    // the ApplicationDomain vftable has no symbol-map name: stored by hand
                    class __declspec(novtable) ApplicationDomain : public fl::Object
                    {
                    public:
                        __forceinline ApplicationDomain(InstanceTraits::Traits& t)
                            : fl::Object(t), VMDomain((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable, &GetVM().GetFrameAppDomain()))
                        {
                        }

                        SPtr<VMAppDomain> VMDomain;
                    };

                    class LoaderContext : public fl::Object
                    {
                    public:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        SPtr<fl::Object> securityDomain;
                        SPtr<ApplicationDomain> applicationDomain;
                        bool checkPolicyFile;
                    };

                    // src: PC_PDB_2019 0x1422aa410
                    void LoaderContext::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        if (argc > 0 && !argv[0].IsNullOrUndefined())
                            checkPolicyFile = argv[0].AsBool();
                        if (argc > 1 && !argv[1].IsNullOrUndefined())
                        {
                            ApplicationDomain* parentDomain = static_cast<ApplicationDomain*>(argv[1].GetObject());
                            InstanceTraits::Traits& itr = parentDomain->GetInstanceTraits();
                            applicationDomain = SPtr<ApplicationDomain>(Pickable<ApplicationDomain>(new (itr.Alloc()) ApplicationDomain(itr)));
                            applicationDomain->VMDomain.SetPtr(parentDomain->VMDomain.pObject);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_AS3Constructor

// @f4 0x1422aaab0  Scaleform/gfx/as3/obj/system/as3_obj_system_ime.cpp:42
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_conversionModeSet {
namespace Scaleform
{
class RefCountVImpl
{
public:
    void Release();
    virtual void vfn00() = 0;
    virtual void vfn01() = 0;
    virtual void vfn02() = 0;
    virtual void vfn03() = 0;
    virtual void vfn04() = 0;
    virtual void vfn05() = 0;
};

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr(T* apObject) : pObject(apObject) {}
    ~Ptr()
    {
        if (pObject)
        {
            pObject->Release();
        }
    }

    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }
};

class IMEManagerBase : public RefCountVImpl
{
public:
    virtual void SetConversionMode(unsigned int mode) = 0;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;
    bool operator==(const char* apStr) const
    {
        return std::strcmp(pNode->pData, apStr) == 0;
    }
};

class ASString : public ASConstString
{
};

class StateBag
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual IMEManagerBase* GetStateAddRef(unsigned int state) const;
};

class MovieImpl
{
public:
    uint64_t unk00;
    uint64_t unk08;
    StateBag stateBag;
};

namespace AS3
{
class Value
{
public:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value0;
    uint64_t value1;
};

struct MovieHolder
{
    uint64_t unk00;
    uint64_t unk08;
    MovieImpl* pMovie;
};

class VM
{
public:
    uint64_t unk000; uint64_t unk008; uint64_t StringManagerRef; uint64_t GC;
    uint64_t UI; uint64_t unk028; uint64_t MHeap; uint64_t XMLSupport_;
    uint64_t OpStack_pCurrent; uint64_t OpStack_pStack; uint64_t OpStack_pCurrentPage; uint64_t OpStack_pReserved;
    uint64_t unk060; uint64_t RegisterFile_pRF; uint64_t unk070; uint64_t RegisterFile_pCurrentPage;
    uint64_t RegisterFile_pReserved; uint64_t ScopeStack_Data_Data; uint64_t ScopeStack_Data_Size; uint64_t ScopeStack_Data_Policy;
    uint64_t ScopeStack_Data_pHeap; uint64_t unk0a8; uint64_t unk0b0; uint64_t ExceptionObj_Bonus;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t GlobalObjects_Data_Data; uint64_t GlobalObjects_Data_Size;
    uint64_t GlobalObjects_Data_Policy; uint64_t unk0e8; uint64_t CallStack_Size; uint64_t CallStack_NumPages;
    uint64_t CallStack_MaxPages; uint64_t CallStack_Pages; uint64_t unk110; uint64_t CallStack_DefaultValue_ScopeStackBaseInd;
    uint64_t CallStack_DefaultValue_CP; uint64_t CallStack_DefaultValue_pRegisterFile; uint64_t CallStack_DefaultValue_pHeap; uint64_t CallStack_DefaultValue_pFile;
    uint64_t unk140; uint64_t CallStack_DefaultValue_pSavedScope; uint64_t CallStack_DefaultValue_OriginationTraits; uint64_t CallStack_DefaultValue_pScopeStack;
    uint64_t CallStack_DefaultValue_PrevInitialStackPos; uint64_t CallStack_DefaultValue_DefXMLNamespace; uint64_t CallStack_DefaultValue_PrevFirstStackPos; uint64_t unk178;
    uint64_t CallStack_DefaultValue_Invoker_Bonus; uint64_t unk188; uint64_t unk190; uint64_t SystemDomain;
    uint64_t CurrentDomain; uint64_t PublicNamespace; uint64_t AS3Namespace; uint64_t VectorNamespace;
    uint64_t ProxyNamespace; uint64_t XMLNamespace; uint64_t TraitsClassClass; uint64_t TraitsObject;
    uint64_t TraitsNamespace; uint64_t TraitsFunction; uint64_t TraitsBoolean; uint64_t TraitsNumber;
    uint64_t TraitsInt; uint64_t TraitsUint; uint64_t TraitsString; uint64_t TraitsArray;
    uint64_t TraitsQName; uint64_t TraitsCatch; uint64_t TraitsVector; uint64_t TraitsVector_int;
    uint64_t TraitsVector_uint; uint64_t TraitsVector_Number; uint64_t TraitsVector_String; uint64_t TraitsApplicationDomain;
    uint64_t TraitsDomain; uint64_t TraitsNull; uint64_t TraitsVoid; uint64_t NoFunctionTraits;
    uint64_t DefXMLNamespace; uint64_t TraitaGlobalObject; uint64_t GlobalObject; uint64_t unk298;
    uint64_t GlobalObjectValue_Bonus; uint64_t unk2a8; uint64_t unk2b0; uint64_t VMAbcFilesWeak_Data_Data;
    uint64_t VMAbcFilesWeak_Data_Size; uint64_t VMAbcFilesWeak_Data_Policy;
    MovieHolder* pHolder;
};

class Traits
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t FirstOwnSlotNum; uint64_t Parent; uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size; uint64_t VArray_Data_Policy; uint64_t Set; uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber; uint64_t unk68; uint64_t Flags; uint64_t unk78;
    VM* pVM;
};

class Class
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;
};

namespace Classes
{
namespace fl_system
{
class IME : public Class
{
public:
    void conversionModeSet(const Value& result, const ASString& value);
};

// src: PC_PDB_2019 0x1422aaab0
void IME::conversionModeSet(const Value& result, const ASString& value)
{
    (void)result;
    Ptr<IMEManagerBase> pIME(pTraits->pVM->pHolder->pMovie->stateBag.GetStateAddRef(27));
    unsigned int uiMode = 0;
    if (pIME)
    {
        if (value == "ALPHANUMERIC_FULL")
            uiMode = 0;
        if (value == "ALPHANUMERIC_HALF")
            uiMode = 1;
        if (value == "JAPANESE_HIRAGANA")
            uiMode = 4;
        if (value == "JAPANESE_KATAKANA_FULL")
            uiMode = 8;
        if (value == "JAPANESE_KATAKANA_HALF")
            uiMode = 22;
        pIME->SetConversionMode(uiMode);
    }
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_conversionModeSet

// @f4 0x1422aace0  Scaleform/gfx/as3/obj/system/as3_obj_system_ime.cpp:100
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_enabledGet {
namespace Scaleform {
class RefCountVImpl;
}
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::Release

namespace Scaleform { namespace GFx { namespace AS3 {

class Item {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool GetBool();   // slot 9
};

class ItemRef : public Item {};

class Provider {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual Item* GetItem(unsigned int id);   // slot 3
};

struct Holder {
    char pad00[0x10];
    Provider provider;        // 0x10
};

struct Registry {
    char pad00[0x10];
    Holder* pHolder;          // 0x10
};

struct Owner {
    char pad00[0x2d0];
    Registry* pRegistry;      // 0x2d0
};

struct VM {
    char pad00[0x80];
    Owner* pOwner;            // 0x80
};

class Class {
public:
    char pad00[0x28];
    VM* pVM;                  // 0x28
};

struct Ptr {
    Item* p;
    Ptr(Item* i) : p(i) {}
    ~Ptr() { if (p) Scaleform_RefCountImpl_Release((Scaleform::RefCountVImpl*)p); }
};

namespace Classes { namespace fl_system {

class IME : public Class {
public:
    void enabledGet(bool& result);
};

// src: PC_PDB_2019 0x1422aace0
void IME::enabledGet(bool& result)
{
    Ptr item(pVM->pOwner->pRegistry->pHolder->provider.GetItem(0x1b));
    if (item.p)
        result = item.p->GetBool();
}

}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_enabledGet

// @f4 0x1422aad40  Scaleform/gfx/as3/obj/system/as3_obj_system_ime.cpp:116
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_enabledSet {
namespace Scaleform {

// The reference count of an object with a virtual destructor.
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

    int RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Scaleform_RefCountImpl_Release();                       // RefCountVImpl::Release (no decorated name in the symbol map)
    void Release() { Scaleform_RefCountImpl_Release(); }
};

// A strong reference that adopts the pointer it is given.
template <class C>
class Ptr {
public:
    explicit Ptr(C* p) : pObject(p) {}
    ~Ptr() { if (pObject) pObject->Release(); }

    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }

    C* pObject;
};

namespace GFx {

// A piece of state a movie hands out by type.
class State : public RefCountVImpl {
public:
    enum StateType { State_IMEManager = 0x1b };   // type name from Scaleform; enumerator named here, value from the call
};

// The input-method editor of a movie; EnableIME is its ninth virtual function.
class IMEManagerBase : public State {
public:
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void EnableIME(bool enable);
};

// Holds a movie's states; GetStateAddRef is its fourth virtual function.
class StateBag {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual State* GetStateAddRef(State::StateType state) const;
};

class Movie : public RefCountImplCore, public StateBag {
};

class MovieImpl : public Movie {
};

// The ActionScript side of a movie.
class MovieRoot {
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    char unk00[0x10];
    MovieImpl* pMovieImpl;   // 10
};

namespace AS3 {

class VM {
public:
    MovieRoot* GetMovieRoot() const { return pMovieRoot; }

    char unk000[0x2d0];
    MovieRoot* pMovieRoot;   // 2d0 (ASVM)
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;   // 80
};

class Value;

class Object {
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char unk00[0x28];
    Traits* pTraits;   // 28
};

class Class : public Object {
public:
    char unk30[0x20];
};

namespace Classes {
namespace fl_system {

// flash.system.IME (layout from the pack: a Class of 0x50 bytes).  src: PC_PDB_2019
class IME : public Class {
public:
    void enabledSet(const Value& result, bool value);
};

// IME.enabled = value: switches the movie's input-method editor on or off, when the movie has one.
// src: PC_PDB_2019 0x1422aad40
void IME::enabledSet(const Value& result, bool value)
{
    MovieImpl* proot = GetVM().GetMovieRoot()->GetMovieImpl();
    Ptr<IMEManagerBase> pIMEManager(static_cast<IMEManagerBase*>(proot->GetStateAddRef(State::State_IMEManager)));
    if (pIMEManager.GetPtr())
        pIMEManager->EnableIME(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_enabledSet

// @f4 0x1422aada0  Scaleform/gfx/as3/obj/system/as3_obj_system_system.cpp:37
namespace ns_Scaleform_GFx_AS3_escapeMultiByteInternal {
namespace Scaleform {

typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };

class MemoryHeap
{
public:
    virtual void UnknownVirtual00();  // placeholder slots, not used here
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void Free(void* p);
};

namespace Memory {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap
}

class StringDataPtr
{
public:
    StringDataPtr(const char* pstr) : pStr(pstr), Size(pstr ? strlen(pstr) : 0) {}

    const char* pStr;
    UPInt       Size;
};

class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::Scaleform_Memory_pGlobalHeap->Free(this);
        }
        UPInt GetSize() const { return Size & 0x7FFFFFFFFFFFFFFF; }

        UPInt         Size;      // the top bit is a flag
        volatile long RefCount;
        char          Data[1];   // the text follows the header in the same block
    };

    String();
    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<UPInt>(3)); }
    const char* ToCStr() const { return GetData()->Data; }
    UPInt GetSize() const { return GetData()->GetSize(); }

private:
    UPInt HeapTypeBits;   // data pointer, heap type in the low two bits
};

template<class T, int Stat, class Policy>
class ArrayLH_POD
{
public:
    T* Data;
    UPInt Size;
    Policy SizePolicy;
};

template<class T, int Stat, class Policy>
class ArrayLH : public ArrayLH_POD<T, Stat, Policy> {};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayLH_POD<T, Stat, Policy>
{
    MemoryHeap* pHeap;
};

template<class T, int Stat> struct AllocatorPagedCC {};
template<class T, int Shift, int Increment, int Stat>
class ArrayPagedCC
{
    AllocatorPagedCC<T, Stat> Allocator;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
    T DefaultValue;
};

namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }

    const char*            pData;
    class ASStringManager* pManager;
    ASStringNode*          pLower;
    unsigned int           RefCount;
    unsigned int           HashFlags;
    unsigned int           Size;
};

class ASString;
class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, UPInt length);
    ASString CreateString(const char* pstr, UPInt length);
};

class ASConstString
{
public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASConstString() { pNode->Release(); }

    const char* ToCStr() const { return pNode->pData; }
    unsigned int GetSize() const { return pNode->Size; }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    void operator=(const ASString& src)
    {
        ASStringNode* pnode = src.pNode;
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

inline ASString ASStringManager::CreateString(const char* pstr, UPInt length)
{
    return ASString(CreateStringNode(pstr, length));
}

namespace ASUtils { namespace AS3 {
void Escape(const char* psrc, UPInt length, String& result, bool encodeAll);
} }

namespace AS3 {

template<int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
    uintptr_t CollectorAndFlags; // Tagged collector pointer.
    RefCountBaseGC* Next;
    RefCountBaseGC* Prev;
    mutable unsigned RefCount; // Count and collector flags share this word.
};

typedef RefCountBaseGC<328> GASRefCountBase;

template<class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            uintptr_t bits = reinterpret_cast<uintptr_t>(pObject);
            if (bits & 1)
                pObject = reinterpret_cast<T*>(bits - 1);
            else
                pObject->Release();
        }
    }

    T& operator*() const { return *pObject; }
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

class Value
{
public:
    enum KindType
    {
        kClassTraits = 9
    };
    enum { kKindMask = 0x1f };

    ~Value()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kClassTraits; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    union Extra { void* uiUnknown00; /* meaning unknown */ } Bonus;
    union VU {
        double VNumber;
        struct { void* First; void* Second; } ObjectPair;
    } value;
};

class VM;
class VMAbcFile;
class VMAppDomain : public GASRefCountBase {};
class StringManager;
class FlashUI;
class ASRefCountCollector;
class XMLSupport;

namespace Abc { enum MultinameKind { MN_QName = 0 }; }

class Multiname
{
public:
    Multiname(const VM& vm, const StringDataPtr& name);

private:
    Abc::MultinameKind    Kind;
    SPtr<GASRefCountBase> Obj;
    Value                 Name;
};

class Class;

class Slots
{
    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;   // meaning unknown
    unsigned __int64 uiUnknown10;   // meaning unknown
    unsigned __int64 uiUnknown18;   // meaning unknown
    unsigned __int64 uiUnknown20;   // meaning unknown
    unsigned __int64 uiUnknown28;   // meaning unknown
};

class Traits : public GASRefCountBase, public Slots
{
    unsigned __int64 FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    int TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    unsigned __int64 pVTable_pObject;   // pVTable (an AutoPtr), not used here
    unsigned __int64 uiUnknownA0;   // pVTable (an AutoPtr), not used here
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits { class Traits; }

namespace ClassTraits {
class Traits : public AS3::Traits
{
public:
    bool IsValid() const { return ITraits.GetPtr() != NULL; }

private:
    SPtr<InstanceTraits::Traits> ITraits;
};
}

class Object : public GASRefCountBase
{
    SPtr<AS3::Traits> pTraits;
    void* DynAttrs;          // a HashLH: one pointer
    void* pUserDataHolder;
};

class Class : public Object
{
    unsigned __int64 uiUnknown40;   // meaning unknown
    unsigned __int64 uiUnknown48;   // meaning unknown
};

namespace Classes { namespace fl_system {
// Guessed name: the class object of flash.system.System (looked up as "flash.utils.System").
class System : public Class
{
public:
    bool useCodePage;   // guessed name: picks the code page escape
};
} }

class ValueStack
{
    struct Page;
    Value* Top;
    Value* Base;
    Page* CurrentPage;
    Page* uiUnknown18; // meaning unknown
};

class ValueRegisterFile
{
    struct Page;
    unsigned short Size;
    Value* Registers;
    unsigned uiUnknown10; // meaning unknown
    Page* CurrentPage;
    Page* uiUnknown20; // meaning unknown
};

class CallFrame
{
    bool uiUnknown00; // meaning unknown
    bool uiUnknown01; // meaning unknown
    UPInt SavedScopeSize;
    UPInt uiUnknown10; // meaning unknown
    ValueRegisterFile* Registers;
    MemoryHeap* Heap;
    VMAbcFile* File;
    int MethodBodyIndex;
    const ArrayDH<Value, 2, ArrayDefaultPolicy>* SavedScope;
    uintptr_t uiUnknown40; // meaning unknown
    ArrayDH<Value, 2, ArrayDefaultPolicy>* ScopeStack;
    Value* SavedTop;
    void* uiUnknown58; // meaning unknown
    Value* SavedBase;
    Value Invoker;
};

// Guessed: the AS3 string manager holds the built-in string nodes, then the GFx string manager.
class StringManager
{
public:
    ASString CreateString(const char* pstr, UPInt length) const
    {
        return GetStringManager()->CreateString(pstr, length);
    }
    ASStringManager* GetStringManager() const { return pStringManager;
    }

    ASStringNode*    Builtins[65];
    ASStringManager* pStringManager;   // at 0x208
};

namespace Instances { namespace fl { class GlobalObject; } }

class VM
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);

private:
    struct GCGuard { ASRefCountCollector* Collector; };
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
};

Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(const ClassTraits::Traits& ctr);
void Scaleform_GFx_ASUtils_Escape(const char* psrc, UPInt length, String& result);

// src: PC_PDB_2019 0x1422aada0
void escapeMultiByteInternal(VM& vm, ASString& result, const ASString& value)
{
    bool useCodePage = false;
    Multiname mn(vm, "flash.utils.System");
    const ClassTraits::Traits* ctr = vm.Resolve2ClassTraits(mn, vm.GetCurrentAppDomain());
    if (ctr && ctr->IsValid())
        useCodePage = static_cast<Classes::fl_system::System&>(Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(*ctr)).useCodePage;

    String escapedStr;
    if (useCodePage)
        Scaleform_GFx_ASUtils_Escape(value.ToCStr(), value.GetSize(), escapedStr);
    else
        ASUtils::AS3::Escape(value.ToCStr(), value.GetSize(), escapedStr, false);

    result = vm.GetStringManager().CreateString(escapedStr.ToCStr(), escapedStr.GetSize());
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_escapeMultiByteInternal

// @f4 0x1422aaf60  Scaleform/gfx/as3/obj/system/as3_obj_system_applicationdomain.cpp:67
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_getDefinition {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1422aaf60 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr) : pStr(pstr), Size(pstr ? strlen(pstr) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (member)
        struct ASStringNode
        {
            const char* pData;
        };

        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetBuffer)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* GetBuffer() const { return pNode->pData; }
        };

        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;
            class Object;
            class Class;
            class VMAppDomain;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operators, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, kind helpers, SetNull, Assign, assignment, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9,
                    kObject = 12
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                    uint8_t unknown000[0x8];
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VU(Object* v) { VS._1.VObj = v; }

                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType v) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(v); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void SetNull()
                {
                    Release();
                    SetKind(kObject);
                    value = nullptr;
                }

                void Assign(Class* v);
                Value& operator=(Class* v)
                {
                    Assign(v);
                    return *this;
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

                void ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enum value)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (members, constructor)
            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& name);

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (base, members, GetVM, GetConstructor)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                Class& GetConstructor();   // Traits::GetConstructor (src: PDB 1.10.155)

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, member, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    uint8_t unknown088[0x40];
                    SPtr<InstanceTraits::Traits> ITraits;
                };
            }

            // src: PDB 1.10.155 (GetClassTrait)
            class VMAppDomain
            {
            public:
                ClassTraits::Traits** GetClassTrait(const Multiname& mn);
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, getDefinition)
                    class ApplicationDomain : public Object
                    {
                    public:
                        void getDefinition(Value& result, const ASString& name);

                        uint8_t unknown030[0x10];
                        SPtr<VMAppDomain> VMDomain;
                    };

                    void ApplicationDomain::getDefinition(Value& result, const ASString& name)
                    {
                        // the class registered under the name in this domain, or null
                        ClassTraits::Traits** traits = VMDomain->GetClassTrait(Multiname(GetVM(), name.GetBuffer()));
                        result.SetNull();
                        if (traits != 0)
                        {
                            result = &(*traits)->GetInstanceTraits().GetConstructor();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_getDefinition

// @f4 0x1422ab3f0  Scaleform/gfx/as3/obj/system/as3_obj_system_capabilities.cpp:162
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_manufacturerGet {
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;
    uint32_t HashFlags;

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString
{
public:
    ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const char* pstr);
    void Append(const ASString& str);

    ASStringNode* pNode;
};

class ASStringManager
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    ASStringNode EmptyStringNode;
};

namespace AS3 {

class StringManager
{
public:
    ASString Builtins[65];
    ASStringManager* pStringManager;

    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }
};

class VM
{
public:
    uint64_t unk00;
    uint64_t unk08;
    StringManager* StringManagerRef;

    StringManager& GetStringManager() { return *StringManagerRef; }
};

class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, FirstOwnSlotNum, Parent, VArray_Data_Data;
    uint64_t VArray_Data_Size, VArray_Data_Policy, Set, FirstOwnSlotInd, FixedValueSlotNumber, unk68, Flags, unk78;
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;

    VM& GetVM() const { return pTraits->GetVM(); }

    void manufacturerGet(ASString& result);
};

// src: PC_PDB_2019 0x1422ab3f0
void Capabilities::manufacturerGet(ASString& result)
{
    result = "Scaleform ";
    ASString osName = GetVM().GetStringManager().CreateEmptyString();
    osName = "Windows";
    result.Append(osName);
}

} // namespace fl_system
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_manufacturerGet

// @f4 0x1422ab830  Scaleform/gfx/as3/obj/system/as3_obj_system_system.cpp:63
namespace ns_Scaleform_GFx_AS3_unescapeMultiByteInternal {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            enum
            {
                Size_Mask = 0x7FFFFFFF
            };

            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&RefCount)) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }
            const char* ToCStr() const { return pNode->pData; }
            UPInt GetSize() const { return pNode->Size; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            __forceinline ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
        };

        namespace ASUtils
        {
            void Unescape(const char* psrc, UPInt length, String* pescapedStr);

            namespace AS3
            {
                bool Unescape(const char* psrc, UPInt length, String& unescapedStr, bool useUtf8);
            }
        }

        namespace AS3
        {
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                void Release()
                {
                    if ((RefCount & 0x3FFFFF) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                unsigned RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            template <class T>
            class SPtr
            {
            public:
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                T* pObject;
            };

            class Value
            {
            public:
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                bool IsRefCounted() const { return (int)(Flags & 0x1F) > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class VM;
            class VMAppDomain;
            class Class;

            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& name);

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class Traits
            {
            public:
                // GetConstructor: unnamed in the symbol map
                Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2() const;
                Class& GetConstructor() const { return Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(); }
            };

            namespace ClassTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    bool IsValid() const { return ITraits != 0; }

                    void* unk00[25];
                    void* ITraits;
                };
            }

            class Class
            {
            public:
                void* unk00[10];
                bool useCodePage;
            };

            class StringManager
            {
            public:
                __forceinline ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[49];
                VMAppDomain* CurrentDomain;
            };

            // src: PC_PDB_2019 0x1422ab830
            void unescapeMultiByteInternal(VM& vm, ASString& result, const ASString& value)
            {
                bool useSystemCodePage = false;
                Multiname mn(vm, StringDataPtr("flash.utils.System", 18));
                const ClassTraits::Traits* ctr = vm.Resolve2ClassTraits(mn, vm.GetCurrentAppDomain());
                if (ctr && ctr->IsValid())
                    useSystemCodePage = ctr->GetConstructor().useCodePage;

                String unescapedStr;
                if (useSystemCodePage)
                    ASUtils::Unescape(value.ToCStr(), value.GetSize(), &unescapedStr);
                else if (!ASUtils::AS3::Unescape(value.ToCStr(), value.GetSize(), unescapedStr, false))
                    return;
                result = vm.GetStringManager().CreateString(unescapedStr.ToCStr(), unescapedStr.GetSize());
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_unescapeMultiByteInternal
