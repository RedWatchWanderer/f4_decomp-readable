// Functions of bshavok/hknpSafeEaseConstraintsAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include "havok_base.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141dcdef0
namespace ns_hknpSafeEaseConstraintsAction_ctor {
struct Arg1;
struct Object;

struct Member558_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x558];
	Member558_Arg1 k558;
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Arg1* p50;
};

extern char str_hknpSafeEaseConstraintsAction[];
extern void* hknpSafeEaseConstraintsAction_vftable[];
void hknpEaseConstraintsAction_ctor();
void hknpSafeEaseConstraintsAction_onConstraintDestroyedSignal();
void hkSignal2_subscribe_hknpSafeEaseConstraintsAction(void*, Object*, void*, void*);

Object* hknpSafeEaseConstraintsAction_ctor(Object* apThis, Arg1* apArg1)
{
	hknpEaseConstraintsAction_ctor();
	apThis->p50 = apArg1;
	apThis->pVtable = hknpSafeEaseConstraintsAction_vftable;
	hkSignal2_subscribe_hknpSafeEaseConstraintsAction(&apArg1->k558, apThis, hknpSafeEaseConstraintsAction_onConstraintDestroyedSignal, str_hknpSafeEaseConstraintsAction);
	return apThis;
}
}   // namespace ns_hknpSafeEaseConstraintsAction_ctor

// @f4 0x141dcdf50
namespace ns_hknpSafeEaseConstraintsAction_dtor {
struct World
{
    char pad[0x558];
    char constraintList[8];     // 0x558
};

class hknpAction_hknpEaseConstraintsAction_dtor
{
public:
    virtual ~hknpAction_hknpEaseConstraintsAction_dtor() throw();
    char pad[0x48];
    World* world;        // 0x50
};

void hkSignal_unsubscribeAll(void* list, void* action) throw();

class hknpSafeEaseConstraintsAction : public hknpAction_hknpEaseConstraintsAction_dtor
{
public:
    virtual ~hknpSafeEaseConstraintsAction() throw();
};

hknpSafeEaseConstraintsAction::~hknpSafeEaseConstraintsAction() throw()
{
    hkSignal_unsubscribeAll(world->constraintList, this);
}
}   // namespace ns_hknpSafeEaseConstraintsAction_dtor

// @f4 0x141dcdf90
namespace ns_hknpSafeEaseConstraintsAction_onConstraintDestroyedSignal {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    int m38;
    uint8_t pad3c[0x14];
    void* m50;
};

struct Object2
{
    int m0;
};

void* hknpActionManager_removeAction(void*, void*, Object*);
void* hknpEaseConstraintsAction_restoreConstraints(Object*, void*, float, int);
void* hknpBSWorld_getActionManager(void*);

void hknpSafeEaseConstraintsAction_onConstraintDestroyedSignal(Object* apArg1, void* apArg2, int apArg3)
{
    __int64 tmp;
    __int64 value;
    void* value2;
    int cur;
    Object2* cur2;
    __int64 cur3;
    void* result;
    void* result2;
    void* result3;
    value = (__int64)apArg1->m38;
    cur = 0;
    cur3 = cur;
    if (value > 0)
    {
        value2 = apArg1->m30;
        cur2 = (Object2*)value2;
        do
        {
            if (cur2->m0 == apArg3)
            {
                goto L_3a;
            }
            cur = cur + 1;
            cur2 = (Object2*)((uint8_t*)cur2 + 0x4);
            cur3 = cur3 + 1;
        } while (cur3 < value);
        return;
        L_3a: ;
        if (cur != -1)
        {
            result = hknpEaseConstraintsAction_restoreConstraints(apArg1, apArg1->m50, 0.0f, cur);
            result2 = hknpBSWorld_getActionManager(apArg1->m50);
            result3 = hknpActionManager_removeAction(result2, &tmp, apArg1);
        }
    }
}
}   // namespace ns_hknpSafeEaseConstraintsAction_onConstraintDestroyedSignal

// @f4 0x141dce050
namespace ns_hkSignal2_subscribe_hknpSafeEaseConstraintsAction {
// hkSignal2_subscribe_hknpSafeEaseConstraintsAction: subscribes a member function of a hknpSafeEaseConstraintsAction to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_hknpSafeEaseConstraintsAction(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: RTTI (class name)
class __single_inheritance hknpSafeEaseConstraintsAction;

typedef hkSignal2<hknpWorld*, hknpConstraintId> SignalType;
typedef void (hknpSafeEaseConstraintsAction::*SlotMethod)(hknpWorld*, hknpConstraintId);

template SignalType::Slot* SignalType::hkSignal2_subscribe_hknpSafeEaseConstraintsAction<hknpSafeEaseConstraintsAction, SlotMethod>(hknpSafeEaseConstraintsAction* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_hknpSafeEaseConstraintsAction

// @f4 0x141dce130
namespace ns_hkSignal2_MemberSlot_operator_new_hknpSafeEaseConstraintsAction {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpSafeEaseConstraintsAction()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpSafeEaseConstraintsAction

// @f4 0x141dce160
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpSafeEaseConstraintsAction {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpSafeEaseConstraintsAction(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpSafeEaseConstraintsAction

// @f4 0x141dce1a0
namespace ns_hknpSafeEaseConstraintsAction_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpSafeEaseConstraintsAction_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpSafeEaseConstraintsAction_operator_delete

// @f4 0x141dce1f0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpSafeEaseConstraintsAction {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpSafeEaseConstraintsAction; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpSafeEaseConstraintsAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpSafeEaseConstraintsAction

// @f4 0x141dce230
namespace ns_hknpSafeEaseConstraintsAction_scalar_deleting_dtor {
extern uint8_t hknpSafeEaseConstraintsAction_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object {
    void* vtable;
    uint16_t unk08;
    uint16_t unk0a;
    uint8_t unk0c[0x44];
    void* unk50;
};

struct TlsBlock {
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

void hkSignal_unsubscribeAll(void* target, void* object);
void hknpEaseConstraintsAction_dtor(void* object);

Object* hknpSafeEaseConstraintsAction_scalar_deleting_dtor(Object* object, int flags)
{
    object->vtable = hknpSafeEaseConstraintsAction_vftable;
    hkSignal_unsubscribeAll((char*)object->unk50 + 0x558, object);
    hknpEaseConstraintsAction_dtor(object);

    if (flags & 1)
    {
        uint32_t size = 0x58;
        uint16_t stored = object->unk0a;
        if (stored != 0xffff)
            size = stored;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = (Allocator*)tls->unk58;
        allocator->unk10(object, size);
    }

    return object;
}
}   // namespace ns_hknpSafeEaseConstraintsAction_scalar_deleting_dtor

// @f4 0x141dce2b0
namespace ns_hkSignal2_MemberSlot_call_hknpSafeEaseConstraintsAction {
// call: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;  // src: RTTI
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

class __single_inheritance hknpSafeEaseConstraintsAction;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpConstraintId>::MemberSlot<hknpSafeEaseConstraintsAction, void (hknpSafeEaseConstraintsAction::*)(hknpWorld*, hknpConstraintId)>::call(hknpWorld* p0, hknpConstraintId p1);
}   // namespace ns_hkSignal2_MemberSlot_call_hknpSafeEaseConstraintsAction

// @f4 0x141dce310
namespace ns_hkSignal2_MemberSlot_matchMethod_hknpSafeEaseConstraintsAction {
int hkSignal2_MemberSlot_matchMethod_hknpSafeEaseConstraintsAction(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_hknpSafeEaseConstraintsAction

// @f4 0x142af8f20
namespace ns_init_bhkConvert_fBS2HkScaleSC_hknpSafeEaseConstraintsAction {
extern float fHk2BSScaleSC_hknpSafeEaseConstraintsAction;
extern float fBS2HkScaleSC_hknpSafeEaseConstraintsAction;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_hknpSafeEaseConstraintsAction()
{
    fBS2HkScaleSC_hknpSafeEaseConstraintsAction = 1.0f / fHk2BSScaleSC_hknpSafeEaseConstraintsAction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_hknpSafeEaseConstraintsAction

// @f4 0x142af8f40
namespace ns_init_bhkConvert_vBS2HkScaleSC_hknpSafeEaseConstraintsAction {
extern float fBS2HkScaleSC_hknpSafeEaseConstraintsAction;
extern float vBS2HkScaleSC_hknpSafeEaseConstraintsAction;
extern float vBS2HkScaleSC_m128_f32_1_hknpSafeEaseConstraintsAction;
extern float vBS2HkScaleSC_m128_f32_2_hknpSafeEaseConstraintsAction;

void init_bhkConvert_vBS2HkScaleSC_hknpSafeEaseConstraintsAction()
{
	vBS2HkScaleSC_hknpSafeEaseConstraintsAction = fBS2HkScaleSC_hknpSafeEaseConstraintsAction;
	vBS2HkScaleSC_m128_f32_1_hknpSafeEaseConstraintsAction = fBS2HkScaleSC_hknpSafeEaseConstraintsAction;
	vBS2HkScaleSC_m128_f32_2_hknpSafeEaseConstraintsAction = fBS2HkScaleSC_hknpSafeEaseConstraintsAction;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_hknpSafeEaseConstraintsAction
