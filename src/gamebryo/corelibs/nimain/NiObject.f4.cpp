// Functions of gamebryo/corelibs/nimain/NiObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b94b00
namespace ns_NiObject_Clone {

void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void* map);
void BSTScatterTableBase_dtor_NiObject_bool_256(void* map);

extern uint32_t BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern uint32_t BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern uint32_t NiObjectNET_ms_eCopyType;
extern uint8_t NiObjectNET_ms_cAppendCharacter;
extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;

// Hash table with an end-of-list sentinel, cleared by BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256.
struct HashTableA
{
    HashTableA() : capacity(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), entries(0) {}
    ~HashTableA() { BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this); }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint32_t* sentinel;
    uint64_t unk18;
    void* entries;
};

// Hash table with an end-of-list sentinel, cleared by BSTScatterTableBase_dtor_NiObject_bool_256.
struct HashTableB
{
    HashTableB() : capacity(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_bool_256), entries(0) {}
    ~HashTableB() { BSTScatterTableBase_dtor_NiObject_bool_256(this); }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint32_t* sentinel;
    uint64_t unk18;
    void* entries;
};

struct RequestData
{
    RequestData()
        : unk60(NiObjectNET_ms_eCopyType), unk64(NiObjectNET_ms_cAppendCharacter), unk68(NiPoint3_UNIT_ALL), unk6C(NiPoint3_UNIT_ALL_y),
          unk70(NiPoint3_UNIT_ALL_z)
    {
    }

    uint64_t unk00;
    HashTableA unk08;
    uint64_t unk30;
    HashTableB unk38;
    uint32_t unk60;
    uint8_t unk64;
    float unk68;
    float unk6C;
    float unk70;
};

struct RequestTarget
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void* Unk1A(RequestData& data);
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20(RequestData& data);
};

void* NiObject_Clone(RequestTarget* target)
{
    RequestData data;
    void* result = target->Unk1A(data);
    target->Unk20(data);
    return result;
}
}   // namespace ns_NiObject_Clone
