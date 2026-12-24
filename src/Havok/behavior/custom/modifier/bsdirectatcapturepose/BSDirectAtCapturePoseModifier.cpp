// Functions of Havok/behavior/custom/modifier/bsdirectatcapturepose/BSDirectAtCapturePoseModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <atomic>
#include <xmmintrin.h>

// @f4 0x141f65200
namespace ns_BSDirectAtCapturePoseModifier_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned int m58; // +0x58
    uint8_t m5c;
    uint8_t m5c_hi; // +0x5c
};

extern unsigned char BSDirectAtCapturePoseModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* BSDirectAtCapturePoseModifier_ctor_void(Object* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x81);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = BSDirectAtCapturePoseModifier_vftable;
    (&apArg1->m58)[0] = 0xffffffff;
    (&apArg1->m5c)[0] = 0x0; apArg1->m5c_hi = 0x0;
    return apArg1;
}
}   // namespace ns_BSDirectAtCapturePoseModifier_ctor_void

// @f4 0x141f65240
namespace ns_BSDirectAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class BSDirectAtCapturePoseModifier : public hkbNode
{
public:
    BSDirectAtCapturePoseModifier(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141f65240
BSDirectAtCapturePoseModifier::BSDirectAtCapturePoseModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0x81;
    }
}
}   // namespace ns_BSDirectAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f65280
namespace ns_BSDirectAtCapturePoseModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSDirectAtCapturePoseModifier_ctor_BSDirectAtCapturePoseModifier(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x60);
    return mem ? BSDirectAtCapturePoseModifier_ctor_BSDirectAtCapturePoseModifier(mem, arg) : 0;
}
}   // namespace ns_BSDirectAtCapturePoseModifier_cloneNode

// @f4 0x141f652d0
namespace ns_BSDirectAtCapturePoseModifier_activate {
// src: RTTI
// BSDirectAtCapturePoseModifier, virtual function slot 7.
// Layout: vtable pointer at 0x00, state bytes at 0x5C/0x5D.

class BSDirectAtCapturePoseModifier
{
public:
    virtual int activate();

    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    unsigned char unk5C;
    unsigned char unk5D;
};

static_assert(offsetof(BSDirectAtCapturePoseModifier, unk5C) == 0x5C, "");
static_assert(offsetof(BSDirectAtCapturePoseModifier, unk5D) == 0x5D, "");

// Reads one byte of state and copies it to the adjacent byte, returning the value.
int BSDirectAtCapturePoseModifier::activate()
{
    int result = unk5C;
    unk5D = result;
    return result;
}
}   // namespace ns_BSDirectAtCapturePoseModifier_activate

// @f4 0x141f652e0
namespace ns_BSDirectAtCapturePoseModifier_getActiveEvents {
class BSDirectAtCapturePoseModifier;

extern char hkContainerHeapAllocator_s_alloc;  // the bone set

void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(void* context, void* set, int64_t bone, int count);

// src: RTTI (slot 21 of BSDirectAtCapturePoseModifier's vtable); the function's name is not known. Registers the
// modifier's bone (+0x58, when valid) in the context with hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64.
void BSDirectAtCapturePoseModifier_getActiveEvents(BSDirectAtCapturePoseModifier* object, void* context)
{
    int bone = *reinterpret_cast<int*>(reinterpret_cast<char*>(object) + 0x58);
    if (bone >= 0) {
        hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(context, &hkContainerHeapAllocator_s_alloc, bone, 1);
    }
}
}   // namespace ns_BSDirectAtCapturePoseModifier_getActiveEvents

// @f4 0x141f65310
namespace ns_BSDirectAtCapturePoseModifier_handleEvent {
class BSDirectAtCapturePoseModifier;

extern uint8_t hkbContextConstants_cEventChangedNodeStateFlagC;  // the "pose captured" flag bits

// src: RTTI (slot 9 of BSDirectAtCapturePoseModifier's vtable); the function's name is not known. When the event is
// the one the modifier waits for (+0x58, not -1), marks it captured (+0x5D) and sets the capture bits in the context.
void BSDirectAtCapturePoseModifier_handleEvent(BSDirectAtCapturePoseModifier* object, char* context, const int* event)
{
    char* bytes = reinterpret_cast<char*>(object);
    int id = *reinterpret_cast<int*>(bytes + 0x58);
    if (id != -1 && id == *event) {
        bytes[0x5D] = 1;
        context[0x40] |= hkbContextConstants_cEventChangedNodeStateFlagC;
    }
}
}   // namespace ns_BSDirectAtCapturePoseModifier_handleEvent

// @f4 0x141f656e0
namespace ns_BSDirectAtCapturePoseModifier_ctor_BSDirectAtCapturePoseModifier {
// src: RTTI (BSDirectAtCapturePoseModifier vftable at 0x142ea4678); copy
// constructor of the Havok behavior modifier.

extern "C" char hkbModifier_vftable[];  // ??_7hkbModifier@@6B@
extern "C" char BSDirectAtCapturePoseModifier_vftable[];  // ??_7BSDirectAtCapturePoseModifier@@6B@

// Base node copy constructor.
extern "C" void hkbNode_ctor_hkbNode(void* self, const void* other);

struct hkbNode
{
    uint8_t m_auData[0x50];

    hkbNode(const hkbNode& other)
    {
        hkbNode_ctor_hkbNode(this, &other);
    }
};

struct __declspec(align(8)) hkbModifier : hkbNode
{
    uint8_t m_bFlag50;      // 0x50
    uint8_t m_auPadding[7]; // 0x51..0x57

    hkbModifier(const hkbModifier& other)
        : hkbNode(other)
    {
        *(char**)this = hkbModifier_vftable;
        m_bFlag50 = other.m_bFlag50;
    }
};

struct BSDirectAtCapturePoseModifier : hkbModifier
{
    int32_t m_iValue58;  // 0x58
    uint8_t m_bFlag5c;   // 0x5c
    uint8_t m_bFlag5d;   // 0x5d

    BSDirectAtCapturePoseModifier(const BSDirectAtCapturePoseModifier& other);
};

BSDirectAtCapturePoseModifier::BSDirectAtCapturePoseModifier(
    const BSDirectAtCapturePoseModifier& other)
    : hkbModifier(other)
{
    *(char**)this = BSDirectAtCapturePoseModifier_vftable;
    m_iValue58 = other.m_iValue58;
    m_bFlag5c = other.m_bFlag5c;
    m_bFlag5d = other.m_bFlag5d;
}
}   // namespace ns_BSDirectAtCapturePoseModifier_ctor_BSDirectAtCapturePoseModifier

// @f4 0x141f65750
namespace ns_BSDirectAtCapturePoseModifier_operator_new {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSDirectAtCapturePoseModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSDirectAtCapturePoseModifier_operator_new

// @f4 0x141f65780
namespace ns_BSDirectAtCapturePoseModifier_operator_delete {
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
void BSDirectAtCapturePoseModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSDirectAtCapturePoseModifier_operator_delete

// @f4 0x141f657d0
namespace ns_BSDirectAtCapturePoseModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSDirectAtCapturePoseModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSDirectAtCapturePoseModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 96 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSDirectAtCapturePoseModifier_scalar_deleting_dtor
