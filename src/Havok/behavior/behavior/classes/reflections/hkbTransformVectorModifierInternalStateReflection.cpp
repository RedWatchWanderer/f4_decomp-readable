// Functions of Havok/behavior/behavior/classes/reflections/hkbTransformVectorModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8890
namespace ns_finishLoadedObjecthkbTransformVectorModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbTransformVectorModifierInternalState_vftable;

void finishLoadedObjecthkbTransformVectorModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbTransformVectorModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbTransformVectorModifierInternalState

// @f4 0x141de88b0
namespace ns_cleanupLoadedObjecthkbTransformVectorModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbTransformVectorModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbTransformVectorModifierInternalState

// @f4 0x141de88c0
namespace ns_getVtablehkbTransformVectorModifierInternalState {
extern unsigned char hkbTransformVectorModifierInternalState_vftable[];

void* getVtablehkbTransformVectorModifierInternalState()
{
    return hkbTransformVectorModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbTransformVectorModifierInternalState

// @f4 0x141de88d0
namespace ns_hkbTransformVectorModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbTransformVectorModifierInternalState_vftable[];

Object* hkbTransformVectorModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbTransformVectorModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbTransformVectorModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de88e0
namespace ns_hkbTransformVectorModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbTransformVectorModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbTransformVectorModifierInternalState_dtor

// @f4 0x141de88f0
namespace ns_hkbTransformVectorModifierInternalState_operator_new_hkbTransformVectorModifierInternalStateR {
class hkbTransformVectorModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbTransformVectorModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbTransformVectorModifierInternalState_operator_new_hkbTransformVectorModifierInternalStateR

// @f4 0x141de8900
namespace ns_hkbTransformVectorModifierInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbTransformVectorModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbTransformVectorModifierInternalState_operator_delete

// @f4 0x141de8950
namespace ns_hkbTransformVectorModifierInternalState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    void* m_stack[11];          // +0x00
    hkMemoryAllocator* m_heap;  // +0x58
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern const void* hkBaseObject_vftable[];

class hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
        int size = object->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : object->m_memSizeAndFlags;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(p, size);
    }

    const void* const* vtable;   // +0x00
    uint16_t m_referenceCount;   // +0x08
    uint16_t m_memSizeAndFlags;  // +0x0A
};

struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

class hkbTransformVectorModifierInternalState : public hkReferencedObject {
public:
    void* hkbTransformVectorModifierInternalState_scalar_deleting_dtor(unsigned int flags);

    hkVector4f m_vectorOut;  // +0x10
};

// Scalar deleting destructor: resets the vtable to the base object's and frees the block when asked.
void* hkbTransformVectorModifierInternalState::hkbTransformVectorModifierInternalState_scalar_deleting_dtor(unsigned int flags)
{
    vtable = hkBaseObject_vftable;
    if (flags & 1) {
        operator delete(this, sizeof(hkbTransformVectorModifierInternalState));
    }
    return this;
}
}   // namespace ns_hkbTransformVectorModifierInternalState_scalar_deleting_dtor

// @f4 0x142b004c0
namespace ns_init_hkbTransformVectorModifierInternalStateClass {
extern unsigned char hkbTransformVectorModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbTransformVectorModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbTransformVectorModifierInternalStateClass()
{
    hkClass_ctor(hkbTransformVectorModifierInternalStateClass, "hkbTransformVectorModifierInternalState", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbTransformVectorModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbTransformVectorModifierInternalStateClass

// @f4 0x142b00530
namespace ns_init_hkbTransformVectorModifierInternalStateTypeInfo {
// Havok type registration record.  src: modding community (Havok hkTypeInfo)
struct hkTypeInfo {
    const char* typeName;      // 00
    const char* scopedName;    // 08
    void (*finishLoadedObjectFunction)(void* object, int finishing);  // 10
    void (*cleanupLoadedObjectFunction)(void* object);                // 18
    const void* vtable;        // 20
    uint64_t size;             // 28
};

extern hkTypeInfo hkbTransformVectorModifierInternalStateTypeInfo;  // hkbTransformVectorModifierInternalState's type info

const void* getVtablehkbTransformVectorModifierInternalState();
void finishLoadedObjecthkbTransformVectorModifierInternalState(void* object, int finishing);
void cleanupLoadedObjecthkbTransformVectorModifierInternalState(void* object);

// src: STRING "hkbTransformVectorModifierInternalState" (dynamic initializer of the type's registration record)
void InitHkbTransformVectorModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbTransformVectorModifierInternalState();
    hkbTransformVectorModifierInternalStateTypeInfo.typeName = "hkbTransformVectorModifierInternalState";
    hkbTransformVectorModifierInternalStateTypeInfo.scopedName = "!hkbTransformVectorModifierInternalState";
    hkbTransformVectorModifierInternalStateTypeInfo.finishLoadedObjectFunction = finishLoadedObjecthkbTransformVectorModifierInternalState;
    hkbTransformVectorModifierInternalStateTypeInfo.cleanupLoadedObjectFunction = cleanupLoadedObjecthkbTransformVectorModifierInternalState;
    hkbTransformVectorModifierInternalStateTypeInfo.vtable = vtable;
    hkbTransformVectorModifierInternalStateTypeInfo.size = 0x20;
}
}   // namespace ns_init_hkbTransformVectorModifierInternalStateTypeInfo
