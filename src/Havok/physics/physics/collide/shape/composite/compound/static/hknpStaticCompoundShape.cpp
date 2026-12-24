// Functions of Havok/physics/physics/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e14190
namespace ns_hknpStaticCompoundShape_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpStaticCompoundShape_vftable[];
void hknpCompoundShape_ctor(void*);

void* hknpStaticCompoundShape_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hknpCompoundShape_ctor(apArg1);
    apArg1->m0 = hknpStaticCompoundShape_vftable;
    return apArg1;
}
}   // namespace ns_hknpStaticCompoundShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e141c0
namespace ns_hknpStaticCompoundShape_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb8];
    void* mc0; // +0xc0
};


extern unsigned char hknpStaticCompoundShape_vftable[];
void hknpCompoundShape_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hknpStaticCompoundShape_dtor(Object* apArg1)
{
    apArg1->m0 = hknpStaticCompoundShape_vftable;
    if (apArg1->mc0 != 0)
    {
        HkRemoveReference(apArg1->mc0);
        apArg1->mc0 = 0;
    }
    hknpCompoundShape_dtor(apArg1);
}
}   // namespace ns_hknpStaticCompoundShape_dtor

// @f4 0x141e14240
namespace ns_hknpStaticCompoundShape_getClassType {
extern unsigned char hknpStaticCompoundShapeClass[];

void* hknpStaticCompoundShape_getClassType()
{
    return hknpStaticCompoundShapeClass;
}
}   // namespace ns_hknpStaticCompoundShape_getClassType

// @f4 0x141e14250
namespace ns_hknpStaticCompoundShape_calcSize {
// src: PC_PDB_2019 0x141e14250
// hknpStaticCompoundShape::calcSize() const - virtual slot 5.
// The shape is 208 bytes (0xd0) wide; calcSize reports that fixed size.
class hknpStaticCompoundShape {
public:
    virtual int calcSize() const;
};

int hknpStaticCompoundShape::calcSize() const {
    return 208;
}
}   // namespace ns_hknpStaticCompoundShape_calcSize

// @f4 0x141e14260
namespace ns_hknpStaticCompoundShape_operator_delete {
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

void hknpStaticCompoundShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpStaticCompoundShape_operator_delete

// @f4 0x141e142b0
namespace ns_hknpStaticCompoundShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkMemoryRouter {
    char pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hknpStaticCompoundShape {
public:
    virtual ~hknpStaticCompoundShape();
    uint16_t m_propertyBag;
    uint16_t m_memSizeAndRefCount;
    char pad0C[0xC4];
};

// src: PC_PDB_2019 0x141e142b0
void* hknpStaticCompoundShape_scalar_deleting_dtor(hknpStaticCompoundShape* self, unsigned int flags) {
    self->hknpStaticCompoundShape::~hknpStaticCompoundShape();
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndRefCount;
        int numBytes = (memSize == 0xffff) ? 0xd0 : memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, numBytes);
    }
    return self;
}
}   // namespace ns_hknpStaticCompoundShape_scalar_deleting_dtor
