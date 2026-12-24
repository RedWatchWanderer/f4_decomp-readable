// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1417f1070
namespace ns_hkMath_max2_int_int_hkXmlTagfileWriter {
int hkMath_max2_int_int_hkXmlTagfileWriter(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_max2_int_int_hkXmlTagfileWriter

// @f4 0x1417f1c40
namespace ns_hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_ctor_hkXmlTagfileWriter {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_hkDataObject_Handle_int_HandleOps_reserve(void* self, const char* name, uint32_t length);

struct State
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State* hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_ctor_hkXmlTagfileWriter(State* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        hkMapBase_hkDataObject_Handle_int_HandleOps_reserve(self, &hkContainerHeapAllocator_s_alloc, length);

    return self;
}
}   // namespace ns_hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_ctor_hkXmlTagfileWriter

// @f4 0x1417f1c80
namespace ns_hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_ctor_hkXmlTagfileWriter_2 {
void hkMapBase_hkDataObject_Handle_int_HandleOps_ctor(void*);

void* hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_ctor_hkXmlTagfileWriter_2(void* apArg1)
{
    hkMapBase_hkDataObject_Handle_int_HandleOps_ctor(apArg1);
    return apArg1;
}
}   // namespace ns_hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_ctor_hkXmlTagfileWriter_2

// @f4 0x1417f1cc0
namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_ctor {
void hkMapBase_hkDataObject_Handle_int_HandleOps_init(void*);

void* hkMapBase_hkDataObject_Handle_int_HandleOps_ctor(void* apArg1)
{
    hkMapBase_hkDataObject_Handle_int_HandleOps_init(apArg1);
    return apArg1;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_ctor

// @f4 0x1417f1d90
namespace ns_Indenter_ctor_int {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    unsigned char m14; // +0x14
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object*, int);

Object* Indenter_ctor_int(Object* apArg1, int apArg2, unsigned char apArg3)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    (&apArg1->m10)[0] = apArg2;
    (&apArg1->m8)[0] = 0;
    apArg1->m14 = apArg3;
    if (apArg1->m8 == ((&apArg1->mc)[0] & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 1);
    }
    auto t1 = apArg1->m8;
    Object2* __restrict sub = (Object2*)((uint8_t*)apArg1->m0 + (__int64)t1);
    sub->m0 = 0;
    return apArg1;
}
}   // namespace ns_Indenter_ctor_int

// @f4 0x1417f1ed0
namespace ns_hkArray_hkDataClass_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f1ed0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataClass_hkContainerHeapAllocator_dtor

// @f4 0x1417f1f60
namespace ns_Context_dtor {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern "C" Object hkContainerHeapAllocator_s_alloc;

void SeenObjects_dtor(uint64_t* object);

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void Context_dtor(ValueBuffer* buffer)
{
    SeenObjects_dtor(&buffer->unk18);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Object* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_Context_dtor

// @f4 0x1417f1fc0
namespace ns_Indenter_dtor_hkXmlTagfileWriter {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct ByteBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void Indenter_dtor_hkXmlTagfileWriter(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_Indenter_dtor_hkXmlTagfileWriter
