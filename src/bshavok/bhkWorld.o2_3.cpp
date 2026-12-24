// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141d76020
namespace ns_hkAlignedAllocate {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_alignedAlloc(void* self, uint32_t offset, uint32_t value);

extern "C" void hkAlignedAllocate_int_int_int(uint32_t value, uint32_t index)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* base = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
    hkMemoryRouter_alignedAlloc(base, index * 0x8200, value);
}
}   // namespace ns_hkAlignedAllocate

// @f4 0x141d76060
namespace ns_hkAlignedDeallocate {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_alignedFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void hkAlignedDeallocate_bhkWorld(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(r->m_heap, p);
}
}   // namespace ns_hkAlignedDeallocate

// @f4 0x141d76110
namespace ns_hkSignal2_subscribe_void_hknpWorld_hknpBodyManager_char {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern const void* hkSlot_vftable[];
extern const void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_vftable[];

class hknpWorld;
class hknpBodyManager;

class HeapAllocator
{
public:
    virtual void V00();
    virtual void* BlockAlloc(int numBytes);
};

struct MemoryRouter
{
    uint8_t unk00[0x58];
    HeapAllocator* heap;
};

typedef void (*BodyManagerCallback)(hknpWorld* world, hknpBodyManager* manager);

struct SignalSlot
{
    const void* const* vtable;
    SignalSlot* next;
    void* object;
    BodyManagerCallback function;

    void Init(SignalSlot* nextSlot, void* owner)
    {
        next = nextSlot;
        object = owner;
    }
};

struct BodyManagerSignal
{
    SignalSlot* slots;

    SignalSlot* GetFirst() const { return reinterpret_cast<SignalSlot*>(reinterpret_cast<uintptr_t>(slots) & ~static_cast<uintptr_t>(3)); }
    uint32_t GetFlags() const { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slots)) & 3; }

    SignalSlot* hkSignal2_subscribe_void_hknpWorld_hknpBodyManager_char(BodyManagerCallback function);
};

SignalSlot* BodyManagerSignal::hkSignal2_subscribe_void_hknpWorld_hknpBodyManager_char(BodyManagerCallback function)
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    SignalSlot* slot = static_cast<SignalSlot*>(router->heap->BlockAlloc(sizeof(SignalSlot)));
    if (slot)
    {
        slot->vtable = hkSlot_vftable;
        slot->next = GetFirst();
        void** owner = &slot->object;
        *owner = 0;
        slots = reinterpret_cast<SignalSlot*>(reinterpret_cast<uintptr_t>(slot) | GetFlags());
        slot->function = function;
        slot->vtable = hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_vftable;
        return slot;
    }
    return 0;
}
}   // namespace ns_hkSignal2_subscribe_void_hknpWorld_hknpBodyManager_char

// @f4 0x141d76190
namespace ns_hkSignal2_subscribe_void_hknpWorld_hknpConstraintManager_char {
// src: PDB 1.10.155 - hkSignal2<hknpWorld*,hknpConstraintManager*>::subscribe<void (*)(hknpWorld*,hknpConstraintManager*)>

extern const unsigned char hkSlot_vftable[]; // hkSlot::`vftable'
extern const unsigned char hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_vftable[]; // GlobalSlot vftable

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    unsigned __int64 owner;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_void_hknpWorld_hknpConstraintManager_char(Signal* signal, const void* method)
{
    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = hkSlot_vftable;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->owner = 0;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_vftable;
        return slot;
    }
    return nullptr;
}
}   // namespace ns_hkSignal2_subscribe_void_hknpWorld_hknpConstraintManager_char

// @f4 0x141d76210
namespace ns_hkSignal2_subscribe_void_hknpWorld_hknpMotionManager_char {
// src: PDB 1.10.155 - hkSignal2<hknpWorld*,hknpMotionManager*>::subscribe<void (*)(hknpWorld*,hknpMotionManager*)>

extern const unsigned char hkSlot_vftable[]; // hkSlot::`vftable'
extern const unsigned char hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_vftable[]; // GlobalSlot vftable

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    unsigned __int64 owner;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_void_hknpWorld_hknpMotionManager_char(Signal* signal, const void* method)
{
    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = hkSlot_vftable;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->owner = 0;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_vftable;
        return slot;
    }
    return nullptr;
}
}   // namespace ns_hkSignal2_subscribe_void_hknpWorld_hknpMotionManager_char

// @f4 0x141d76290
namespace ns_hkSignal2_subscribe_bhkWorld {
// hkSignal2_subscribe_bhkWorld: subscribes a member function of a bhkTrapListener to a Havok two-argument signal: a new member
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
    Slot* hkSignal2_subscribe_bhkWorld(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

// src: RTTI (class name)
class __single_inheritance bhkTrapListener;

typedef hkSignal2<hknpWorld*, hknpBodyId> SignalType;
typedef void (bhkTrapListener::*SlotMethod)(hknpWorld*, hknpBodyId);

template SignalType::Slot* SignalType::hkSignal2_subscribe_bhkWorld<bhkTrapListener, SlotMethod>(bhkTrapListener* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_bhkWorld

// @f4 0x141d76320
namespace ns_hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpSolverData_char {
// hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpSolverData_char: subscribes a member function of a hknpBSWorld to a Havok two-argument signal: a new member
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
    Slot* hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpSolverData_char(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
class hknpSolverData;

// src: RTTI (class name)
class __single_inheritance hknpBSWorld;

typedef hkSignal2<hknpWorld*, hknpSolverData*> SignalType;
typedef void (hknpBSWorld::*SlotMethod)(hknpWorld*, hknpSolverData*);

template SignalType::Slot* SignalType::hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpSolverData_char<hknpBSWorld, SlotMethod>(hknpBSWorld* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpSolverData_char

// @f4 0x141d763b0
namespace ns_hkSignal3_subscribe_bhkWorld {
// hkSignal3_subscribe_bhkWorld: subscribes a member function of a hknpBSWorld to a Havok three-argument signal: a new member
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

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the three-argument signal)
template <typename P0, typename P1, typename P2>
struct hkSignal3 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1, P2 p2) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1, p2); }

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
    Slot* hkSignal3_subscribe_bhkWorld(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
class hknpConstraintCinfo;
// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: RTTI (class name)
class __single_inheritance hknpBSWorld;

typedef hkSignal3<hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId> SignalType;
typedef void (hknpBSWorld::*SlotMethod)(hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId);

template SignalType::Slot* SignalType::hkSignal3_subscribe_bhkWorld<hknpBSWorld, SlotMethod>(hknpBSWorld* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal3_subscribe_bhkWorld

// @f4 0x141d76440
namespace ns_hkSignal2_subscribe_bhkWorld_2 {
// src: PDB 1.10.155 - hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::subscribe<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>)>
// Registers: rcx = signal, rdx = observer, r8 = method, r9 = debug name (unused).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char hkSlot_vftable[]; // hkSlot::`vftable'
extern const unsigned char hkSignal2_MemberSlot_vftable_12[]; // member slot `vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    void* observer;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_bhkWorld_2(Signal* signal, void* observer, const void* method, const char* name)
{
    (void)name;
    void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = hkSlot_vftable;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->observer = observer;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = hkSignal2_MemberSlot_vftable_12;
        return slot;
    }
    return nullptr;
}
}   // namespace ns_hkSignal2_subscribe_bhkWorld_2

// @f4 0x141d764d0
namespace ns_hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpBodyId_char {
// hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpBodyId_char: subscribes a member function of a hknpBSWorld to a Havok two-argument signal: a new member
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
    Slot* hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpBodyId_char(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

// src: RTTI (class name)
class __single_inheritance hknpBSWorld;

typedef hkSignal2<hknpWorld*, hknpBodyId> SignalType;
typedef void (hknpBSWorld::*SlotMethod)(hknpWorld*, hknpBodyId);

template SignalType::Slot* SignalType::hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpBodyId_char<hknpBSWorld, SlotMethod>(hknpBSWorld* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_hknpBSWorld_void_hknpBSWorld_hknpWorld_hknpBodyId_char

// @f4 0x141d76560
namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_ctor_bhkWorld {
extern void BSReadWriteLock_LockForRead(void* object);

// src: reasoned name; initializes a retained pointer and acquires its non-null object.
void** InitializeRetainedObjectPointer(void** destination, void* object)
{
    *destination = object;
    if (object)
        BSReadWriteLock_LockForRead(object);
    return destination;
}
}   // namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_ctor_bhkWorld

// @f4 0x141d76590
namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_ctor

// @f4 0x141d765b0
namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_ctor

// @f4 0x141d765d0
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_ctor

// @f4 0x141d765f0
namespace ns_BSTArray_ctor_bhkWorld {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkWorld: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkWorld(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkWorld

// @f4 0x141d76610
namespace ns_BSTArray_ctor_bhkWorld_2 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkWorld_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkWorld_2(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkWorld_2

// @f4 0x141d76630
namespace ns_BSTArray_ctor_bhkWorld_3 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkWorld_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkWorld_3(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkWorld_3

// @f4 0x141d76650
namespace ns_BSTArray_ctor_bhkWorld_4 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkWorld_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkWorld_4(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkWorld_4

// @f4 0x141d76670
namespace ns_BSTArray_ctor_bhkWorld_5 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkWorld_5: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkWorld_5(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkWorld_5

// @f4 0x141d76690
namespace ns_BSTArray_ctor_bhkWorld_6 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkWorld_6: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkWorld_6(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkWorld_6

// @f4 0x141d766b0
namespace ns_BSTArray_ctor_bhkWorld_7 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkWorld_7: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkWorld_7(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkWorld_7

// @f4 0x141d766d0
namespace ns_BSTArray_ctor_bhkWorld_8 {
// A heap-allocated BSTArray: allocator block, then the element count.
struct HeapArrayHeader {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// src: reasoned name (constructs the allocator, then the element count, and returns the array)
HeapArrayHeader* HeapArrayHeader_Construct(HeapArrayHeader* array)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkWorld_8

// @f4 0x141d766f0
namespace ns_BSTArray_ctor_bhkWorld_9 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkWorld_8: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkWorld_8(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkWorld_9

// @f4 0x141d76710
namespace ns_BSTArray_ctor_bhkWorld_10 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkWorld_9: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkWorld_9(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkWorld_10

// @f4 0x141d76ba0
namespace ns_DeferredPhysicsWorld_Command_ctor_bhkWorld {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141d76ba0 {
    // Takes a reference.
    hkRefPtr_141d76ba0(const hkRefPtr_141d76ba0& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A Havok record: three ints, a vector, a reference-counted object, an int and a pointer.  src: reasoned (layout)
struct HavokReferenceRecord {
    HavokReferenceRecord(const HavokReferenceRecord& other);

    int32_t a;
    int32_t b;
    int32_t c;
    __m128 vector;
    hkRefPtr_141d76ba0 object;
    int32_t d;
    void* user;
};

// src: reasoned (copy constructor)
HavokReferenceRecord::HavokReferenceRecord(const HavokReferenceRecord& other)
    : a(other.a), b(other.b), c(other.c), vector(other.vector), object(other.object), d(other.d), user(other.user)
{
}
}   // namespace ns_DeferredPhysicsWorld_Command_ctor_bhkWorld

// @f4 0x141d76c20
namespace ns_DeferredPhysicsWorld_Command_ctor_bhkWorld_2 {
class hknpBSWorld;

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode {
        SCALE_SURFACE = 0
    };
};

class hknpScaledConvexShape : public hknpShape {
};

struct hknpApiCommand {
    uint32_t m_field0;
    uint32_t m_field4;
    uint32_t m_field8;
};

namespace DeferredPhysicsWorld {

struct hknpBSScaleConvexShapeCommand : public hknpApiCommand {
    hkVector4f m_scale;
    hkRefPtr<hknpScaledConvexShape> spScaledConvexShape;
    hknpShape::ScaleMode m_scaleMode;
};

template <class T>
struct Command {
    Command(const T& arNPCommand, hknpBSWorld* apPhysicsWorld);

    T NPCommand;
    hknpBSWorld* pPhysicsWorld;
};

// src: PC_PDB_2019 0x141d76c20
template <>
Command<hknpBSScaleConvexShapeCommand>::Command(
    const hknpBSScaleConvexShapeCommand& arNPCommand,
    hknpBSWorld* apPhysicsWorld)
    : NPCommand(arNPCommand)
    , pPhysicsWorld(apPhysicsWorld) {
}

} // namespace DeferredPhysicsWorld
}   // namespace ns_DeferredPhysicsWorld_Command_ctor_bhkWorld_2

// @f4 0x141d76c90
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyMassCommand_ctor {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
};

Object* DeferredPhysicsWorld_Command_hknpSetBodyMassCommand_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	unsigned int v0 = apArg1->uc;
	apThis->u10 = auiArg2;
	apThis->uc = v0;
	return apThis;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyMassCommand_ctor

// @f4 0x141d76cb0
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand {
struct VectorRecord
{
    uint32_t type;
    uint32_t flags;
    uint32_t index;
    uint32_t count;
    __m128 vector;
    void* payload;

    VectorRecord& DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand(const VectorRecord& source);
};

VectorRecord& VectorRecord::DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand(const VectorRecord& source)
{
    type = source.type;
    flags = source.flags;
    index = source.index;
    count = source.count;
    vector = source.vector;
    payload = source.payload;
    return *this;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand

// @f4 0x141d76ce0
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand_ctor_hknpSetBodyPositionCommand_hknpBSWorld {
uint64_t DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand_ctor_hknpSetBodyPositionCommand_hknpBSWorld(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value7;
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value9);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg3;
    return arg1;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand_ctor_hknpSetBodyPositionCommand_hknpBSWorld

// @f4 0x141d76d10
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand {
// src: reasoned name. Copies a fixed-size header block including its trailing word.
struct Base
{
    int field00;    // 0x00
    int field04;    // 0x04
    int field08;    // 0x08
    int field0C;    // 0x0C
    __m128 v10;     // 0x10
    __m128 v20;     // 0x20
    __m128 v30;     // 0x30
    __m128 v40;     // 0x40
    uint64_t field50;  // 0x50
};

Base* DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand(Base* self, Base* src)
{
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    self->field0C = src->field0C;
    __m128 a = src->v20;
    __m128 b = src->v30;
    __m128 c = src->v40;
    __m128 d = src->v10;
    self->v10 = d;
    self->v20 = a;
    self->v30 = b;
    self->v40 = c;
    self->field50 = src->field50;
    return self;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand

// @f4 0x141d76d60
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand_ctor_hknpSetBodyTransformCommand_hknpBSWorld {
// src: reasoned name. Copies a fixed-size header block and stores a trailing id.
struct Base
{
    int field00;    // 0x00
    int field04;    // 0x04
    int field08;    // 0x08
    int field0C;    // 0x0C
    __m128 v10;     // 0x10
    __m128 v20;     // 0x20
    __m128 v30;     // 0x30
    __m128 v40;     // 0x40
};

struct Big : Base
{
    uint64_t field50;  // 0x50
};

Big* DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand_ctor_hknpSetBodyTransformCommand_hknpBSWorld(Big* self, Base* src, uint64_t id)
{
    uint64_t* tail = &self->field50;
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    self->field0C = src->field0C;
    __m128 a = src->v20;
    __m128 b = src->v30;
    __m128 c = src->v40;
    __m128 d = src->v10;
    self->v10 = d;
    self->v20 = a;
    self->v30 = b;
    self->v40 = c;
    *tail = id;
    return self;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand_ctor_hknpSetBodyTransformCommand_hknpBSWorld

// @f4 0x141d76da0
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand {
struct DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_Data
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint8_t unknown00c[0x4];
    __m128 unknown010;
    __m128 unknown020;
    uint64_t unknown030;
};

DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_Data* DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand(DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_Data* object, const DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_Data& source)
{
    object->unknown000 = source.unknown000;
    object->unknown004 = source.unknown004;
    object->unknown008 = source.unknown008;
    object->unknown010 = source.unknown010;
    object->unknown020 = source.unknown020;
    object->unknown030 = source.unknown030;
    return object;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand

// @f4 0x141d76dd0
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_hknpSetBodyVelocityCommand_hknpBSWorld {
// src: reasoned name. Copies a short header block and stores a trailing id.
struct Data
{
    int field00;      // 0x00
    int field04;      // 0x04
    int field08;      // 0x08
    __m128 v10;       // 0x10
    __m128 v20;       // 0x20
    uint64_t field30; // 0x30
};

Data* DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_hknpSetBodyVelocityCommand_hknpBSWorld(Data* self, Data* src, uint64_t id)
{
    uint64_t* tail = &self->field30;
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    Data* result = self;
    self->v10 = src->v10;
    self->v20 = src->v20;
    *tail = id;
    return result;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_hknpSetBodyVelocityCommand_hknpBSWorld

// @f4 0x141d76e00
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_ctor {
// src: PC_PDB_2019 0x141d76e00 (declaration types; members are read and written at byte offsets)

extern uint8_t hkSlot_vftable[];
extern uint8_t hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_vftable[];

uint64_t hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_ctor(uint8_t* a0, uint8_t* a1, uint64_t a2)
{
    *(uint64_t*)(a0) = (uint64_t)hkSlot_vftable;
    *(uint64_t*)(a0 + 0x8) = (*(uint64_t*)(a1) & 0xfffffffffffffffcull);
    ((uint64_t*)(a0 + 0x10))[0] = (uint64_t)0;
    *(uint64_t*)(a1) = ((uint64_t)(*(uint32_t*)(a1) & 3) | (uint64_t)a0);
    *(uint64_t*)(a0 + 0x18) = a2;
    *(uint64_t*)(a0) = (uint64_t)hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_vftable;
    return (uint64_t)a0;
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_ctor

// @f4 0x141d76e40
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_ctor {
// src: PC_PDB_2019 0x141d76e40 (declaration types; members are read and written at byte offsets)

extern uint8_t hkSlot_vftable[];
extern uint8_t hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_vftable[];

uint64_t hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_ctor(uint8_t* a0, uint8_t* a1, uint64_t a2)
{
    *(uint64_t*)(a0) = (uint64_t)hkSlot_vftable;
    *(uint64_t*)(a0 + 0x8) = (*(uint64_t*)(a1) & 0xfffffffffffffffcull);
    ((uint64_t*)(a0 + 0x10))[0] = (uint64_t)0;
    *(uint64_t*)(a1) = ((uint64_t)(*(uint32_t*)(a1) & 3) | (uint64_t)a0);
    *(uint64_t*)(a0 + 0x18) = a2;
    *(uint64_t*)(a0) = (uint64_t)hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_vftable;
    return (uint64_t)a0;
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_ctor

// @f4 0x141d76e80
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_ctor {
class hknpWorld;
class hknpMotionManager;

// A signal keeps a singly linked list of slots; the low two bits of the head pointer are flags.
struct hkSlot;
struct hkSignal {
    hkSlot* slots;
    uint32_t GetFlags() const { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slots)) & 3; }
    hkSlot* GetFirst() const { return reinterpret_cast<hkSlot*>(reinterpret_cast<uintptr_t>(slots) & ~static_cast<uintptr_t>(3)); }
};

// src: RTTI
struct hkSlot {
    hkSlot(hkSignal* signal) : next(signal->GetFirst()) {
        void** slot = &object;
        *slot = 0;
        signal->slots = reinterpret_cast<hkSlot*>(reinterpret_cast<uintptr_t>(this) | signal->GetFlags());
    }

    virtual void Unk00();
    virtual void Unk01() = 0;

    hkSlot* next;  // +0x08
    void* object;  // +0x10
};

// src: RTTI
template <class P1, class P2>
struct hkSignal2 : hkSignal {
    template <class F>
    struct GlobalSlot : hkSlot {
        GlobalSlot(hkSignal2* signal, F function);

        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();

        F function;  // +0x18
    };
};

// src: RTTI (hkSignal2<hknpWorld*, hknpMotionManager*>::GlobalSlot vtable)
template <>
template <>
hkSignal2<hknpWorld*, hknpMotionManager*>::GlobalSlot<void (*)(hknpWorld*, hknpMotionManager*)>::GlobalSlot(
    hkSignal2* signal, void (*callback)(hknpWorld*, hknpMotionManager*))
    : hkSlot(signal), function(callback) {}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_ctor

// @f4 0x141d76ec0
namespace ns_hkSignal2_MemberSlot_ctor_bhkWorld {
// src: RTTI (??_7hkSlot@@6B@ at hkSlot_vftable, and the MemberSlot vtable at hkSignal2_MemberSlot_vftable_13: MemberSlot of bhkTrapListener).
extern const void* const hkSlot_vftable;
extern const void* const hkSignal2_MemberSlot_vftable_13;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class bhkTrapListener
{
};

// MemberSlot<bhkTrapListener, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76ec0 : HavokSlot
{
	typedef void (bhkTrapListener::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76ec0* hkSignal2_MemberSlot_ctor_bhkWorld(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76ec0* MemberSlot_141d76ec0::hkSignal2_MemberSlot_ctor_bhkWorld(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &hkSlot_vftable;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &hkSignal2_MemberSlot_vftable_13;
	return this;
}
}   // namespace ns_hkSignal2_MemberSlot_ctor_bhkWorld

// @f4 0x141d76f00
namespace ns_hkSignal2_MemberSlot_ctor_bhkWorld_2 {
// src: RTTI (??_7hkSlot@@6B@ at hkSlot_vftable, and the MemberSlot vtable at hkSignal2_MemberSlot_vftable_10: MemberSlot of hknpBSWorld).
extern const void* const hkSlot_vftable;
extern const void* const hkSignal2_MemberSlot_vftable_10;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76f00 : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76f00* hkSignal2_MemberSlot_ctor_bhkWorld_2(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76f00* MemberSlot_141d76f00::hkSignal2_MemberSlot_ctor_bhkWorld_2(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &hkSlot_vftable;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &hkSignal2_MemberSlot_vftable_10;
	return this;
}
}   // namespace ns_hkSignal2_MemberSlot_ctor_bhkWorld_2

// @f4 0x141d76f40
namespace ns_hkSignal3_MemberSlot_ctor {
// src: RTTI (??_7hkSlot@@6B@ at hkSlot_vftable, and the MemberSlot vtable at hkSignal3_MemberSlot_vftable_2: MemberSlot of hknpBSWorld).
extern const void* const hkSlot_vftable;
extern const void* const hkSignal3_MemberSlot_vftable_2;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76f40 : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76f40* hkSignal3_MemberSlot_ctor(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76f40* MemberSlot_141d76f40::hkSignal3_MemberSlot_ctor(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &hkSlot_vftable;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &hkSignal3_MemberSlot_vftable_2;
	return this;
}
}   // namespace ns_hkSignal3_MemberSlot_ctor

// @f4 0x141d76f80
namespace ns_hkSignal2_MemberSlot_ctor_bhkWorld_3 {
// src: RTTI (??_7hkSlot@@6B@ at hkSlot_vftable, and the MemberSlot vtable at hkSignal2_MemberSlot_vftable_12: MemberSlot of hknpBSWorld).
extern const void* const hkSlot_vftable;
extern const void* const hkSignal2_MemberSlot_vftable_12;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76f80 : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76f80* hkSignal2_MemberSlot_ctor_bhkWorld_3(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76f80* MemberSlot_141d76f80::hkSignal2_MemberSlot_ctor_bhkWorld_3(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &hkSlot_vftable;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &hkSignal2_MemberSlot_vftable_12;
	return this;
}
}   // namespace ns_hkSignal2_MemberSlot_ctor_bhkWorld_3

// @f4 0x141d76fc0
namespace ns_hkSignal2_MemberSlot_ctor_bhkWorld_4 {
// src: RTTI (??_7hkSlot@@6B@ at hkSlot_vftable, and the MemberSlot vtable at hkSignal2_MemberSlot_vftable_11: MemberSlot of hknpBSWorld).
extern const void* const hkSlot_vftable;
extern const void* const hkSignal2_MemberSlot_vftable_11;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76fc0 : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76fc0* hkSignal2_MemberSlot_ctor_bhkWorld_4(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76fc0* MemberSlot_141d76fc0::hkSignal2_MemberSlot_ctor_bhkWorld_4(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &hkSlot_vftable;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &hkSignal2_MemberSlot_vftable_11;
	return this;
}
}   // namespace ns_hkSignal2_MemberSlot_ctor_bhkWorld_4
