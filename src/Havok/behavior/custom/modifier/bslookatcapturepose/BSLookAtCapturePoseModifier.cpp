// Functions of Havok/behavior/custom/modifier/bslookatcapturepose/BSLookAtCapturePoseModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141f6c190
namespace ns_BSLookAtCapturePoseModifier_ctor_void {
enum hkbNodeType { HKB_NODE_TYPE_BS_LOOK_AT_CAPTURE_POSE = 0x80 };

struct hkBool
{
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    char m_bool;
};

class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual void Update();
protected:
    unsigned char nodeBody[0x48];
};

// src: RTTI
class hkbModifier : public hkbNode {
protected:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
    hkBool m_enable;            // 0x50
    hkBool m_padModifier[3];
    char pad54[4];
};

// src: PC_PDB_2019 0x141f6c190
class BSLookAtCapturePoseModifier : public hkbModifier {
public:
    BSLookAtCapturePoseModifier();
private:
    int m_capturePoseEventId;           // 0x58
    hkBool m_capturePoseOnActivate;     // 0x5c
    hkBool m_capturePose;               // 0x5d
};

BSLookAtCapturePoseModifier::BSLookAtCapturePoseModifier()
    : hkbModifier(HKB_NODE_TYPE_BS_LOOK_AT_CAPTURE_POSE), m_capturePoseEventId(-1), m_capturePoseOnActivate(false), m_capturePose(false)
{
}
}   // namespace ns_BSLookAtCapturePoseModifier_ctor_void

// @f4 0x141f6c1d0
namespace ns_BSLookAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f6c1d0

struct hkFinishLoadedObjectFlag { int m_finishing; };
struct hkbNode { void* __ptr64 __pvtbl; };
struct hkbModifier : hkbNode {
    char pad_0x08[0x38];
    struct { char pad[3]; uint8_t m_storage; } m_type;
};
struct __declspec(align(16)) BSLookAtCapturePoseModifier : hkbModifier {
    char pad_0x48[0x50];
    BSLookAtCapturePoseModifier(hkFinishLoadedObjectFlag flag);
};
extern void __fastcall hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* thisPtr, hkFinishLoadedObjectFlag flag);
extern const unsigned char BSLookAtCapturePoseModifier_vftable[];

__fastcall BSLookAtCapturePoseModifier::BSLookAtCapturePoseModifier(hkFinishLoadedObjectFlag flag) {
    hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag);
    __pvtbl = const_cast<void*>(reinterpret_cast<const void*>(BSLookAtCapturePoseModifier_vftable));
    if (flag.m_finishing != 0) m_type.m_storage = 0x80;
}
}   // namespace ns_BSLookAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f6c210
namespace ns_BSLookAtCapturePoseModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSLookAtCapturePoseModifier_ctor_BSLookAtCapturePoseModifier(void* mem, void* arg);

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
    return mem ? BSLookAtCapturePoseModifier_ctor_BSLookAtCapturePoseModifier(mem, arg) : 0;
}
}   // namespace ns_BSLookAtCapturePoseModifier_cloneNode

// @f4 0x141f6c260
namespace ns_BSLookAtCapturePoseModifier_activate {
// Copies the byte at +0x5C into the byte at +0x5D.
// src: reasoned name

class ByteLagCopy
{
public:
    void Apply();

    char pad00[0x5C];
    unsigned char m_source;   // +0x5C
    unsigned char m_target;   // +0x5D
};

void ByteLagCopy::Apply()
{
    m_target = m_source;
}
}   // namespace ns_BSLookAtCapturePoseModifier_activate

// @f4 0x141f6c270
namespace ns_BSLookAtCapturePoseModifier_getActiveEvents {
class BSLookAtCapturePoseModifier;

extern char hkContainerHeapAllocator_s_alloc;  // the bone set

void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(void* context, void* set, int64_t bone, int count);

// src: RTTI (slot 21 of BSLookAtCapturePoseModifier's vtable); the function's name is not known. Registers the
// modifier's bone (+0x58, when valid) in the context with hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64.
void BSLookAtCapturePoseModifier_getActiveEvents(BSLookAtCapturePoseModifier* object, void* context)
{
    int bone = *reinterpret_cast<int*>(reinterpret_cast<char*>(object) + 0x58);
    if (bone >= 0) {
        hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(context, &hkContainerHeapAllocator_s_alloc, bone, 1);
    }
}
}   // namespace ns_BSLookAtCapturePoseModifier_getActiveEvents

// @f4 0x141f6c2a0
namespace ns_BSLookAtCapturePoseModifier_handleEvent {
class BSLookAtCapturePoseModifier;

extern uint8_t hkbContextConstants_cEventChangedNodeStateFlagC;  // the "pose captured" flag bits

// src: RTTI (slot 9 of BSLookAtCapturePoseModifier's vtable); the function's name is not known. When the event is the
// one the modifier waits for (+0x58, not -1), marks it captured (+0x5D) and sets the capture bits in the context.
void BSLookAtCapturePoseModifier_handleEvent(BSLookAtCapturePoseModifier* object, char* context, const int* event)
{
    char* bytes = reinterpret_cast<char*>(object);
    int id = *reinterpret_cast<int*>(bytes + 0x58);
    if (id != -1 && id == *event) {
        bytes[0x5D] = 1;
        context[0x40] |= hkbContextConstants_cEventChangedNodeStateFlagC;
    }
}
}   // namespace ns_BSLookAtCapturePoseModifier_handleEvent

// @f4 0x141f6c940
namespace ns_BSLookAtCapturePoseModifier_ctor_BSLookAtCapturePoseModifier {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned char u5c;
	unsigned char u5d;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned char u5c;
	unsigned char u5d;
};

extern void* hkbModifier_vftable[];
extern void* BSLookAtCapturePoseModifier_vftable[];
void hkbNode_ctor_hkbNode();

Object* BSLookAtCapturePoseModifier_ctor_BSLookAtCapturePoseModifier(Object* apThis, Arg1* apArg1)
{
	hkbNode_ctor_hkbNode();
	apThis->pVtable = hkbModifier_vftable;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = BSLookAtCapturePoseModifier_vftable;
	apThis->u58 = apArg1->u58;
	apThis->u5c = (unsigned char)apArg1->u5c;
	apThis->u5d = (unsigned char)apArg1->u5d;
	return apThis;
}
}   // namespace ns_BSLookAtCapturePoseModifier_ctor_BSLookAtCapturePoseModifier

// @f4 0x141f6c9b0
namespace ns_BSLookAtCapturePoseModifier_operator_new {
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
void* BSLookAtCapturePoseModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSLookAtCapturePoseModifier_operator_new

// @f4 0x141f6c9e0
namespace ns_BSLookAtCapturePoseModifier_operator_delete {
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
void BSLookAtCapturePoseModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSLookAtCapturePoseModifier_operator_delete

// @f4 0x141f6ca30
namespace ns_BSLookAtCapturePoseModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSLookAtCapturePoseModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSLookAtCapturePoseModifier(void* object, uint32_t flags) {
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
}   // namespace ns_BSLookAtCapturePoseModifier_scalar_deleting_dtor
