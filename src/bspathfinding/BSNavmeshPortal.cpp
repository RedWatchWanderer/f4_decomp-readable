// Functions of bspathfinding/BSNavmeshPortal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "types/BSPathingDoor.h"

// @f4 0x14250ff60  bspathfinding/BSNavmeshPortal.cpp:38
struct BSPathingStreamWrite {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void WriteUInt16(uint16_t value);
    virtual void Unused7();
    virtual void WriteUInt8(uint8_t value);
    virtual void Unused9();
    virtual void Unused10();
    virtual void DoWriteNumericID(uint32_t value);
};

// Writes the record's 32-bit id, 16-bit index and byte (offsets 0, 4 and 6) to the stream.
void BSNavmeshTriangleEdgePortal_Write(const char* record, BSPathingStreamWrite& arStream)
{
    arStream.DoWriteNumericID(*reinterpret_cast<const uint32_t*>(record));
    arStream.WriteUInt16(*reinterpret_cast<const uint16_t*>(record + 4));
    arStream.WriteUInt8(*(record + 6));
}

// @f4 0x14250ffb0  bspathfinding/BSNavmeshPortal.cpp:52
class DispatchInterface_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual bool DoReadNumericID(uint64_t) = 0;
};
class DispatchInterface_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t GetStaticDataVersionNumber() = 0;
};
class DispatchInterface_50 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t DoRead(uint64_t) = 0;
};

uint64_t BSNavmeshTriangleEdgePortal_Read(uint64_t self, uint64_t arStream)
{
    reinterpret_cast<DispatchInterface_19*>(arStream)->DoReadNumericID(self);
    reinterpret_cast<DispatchInterface_26*>(arStream)->DoRead(self + 0x4);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_2f*>(arStream)->GetStaticDataVersionNumber();
    if (!(static_cast<uint32_t>(callResult3) < 0x80)) {
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arStream);
        return reinterpret_cast<DispatchInterface_50*>(arStream)->DoRead(self + 0x6);
    }
    *reinterpret_cast<uint8_t*>(self + 0x6) = 3;
    return callResult3;
}

// @f4 0x142510020  bspathfinding/BSNavmeshPortal.cpp:73
struct Visitor {
    virtual void Unused0();
    virtual void FixupNumericID(void* object);
};

// Lets the visitor it is given visit the object (the visitor's second virtual function).
void BSNavmeshTriangleEdgePortal_FixupNumericID(void* object, Visitor* arVisitor)
{
    arVisitor->FixupNumericID(object);
}

// @f4 0x142510040  bspathfinding/BSNavmeshPortal.cpp:82
struct BSNavmeshTriangleEdgePortal
{
    uint32_t OtherMeshID;
    uint16_t sTriangle;
    uint8_t EdgeIndex;

    bool IsValid() const;
};

// src: PC_PDB_2019 0x142510040
bool BSNavmeshTriangleEdgePortal::IsValid() const
{
    bool bvalid = true;
    if (OtherMeshID == 0)
        bvalid = false;
    else if (sTriangle == UINT16_MAX)
        bvalid = false;
    else if (EdgeIndex >= 3)
        bvalid = false;
    return bvalid;
}

// @f4 0x142510070  bspathfinding/BSNavmeshPortal.cpp:103
struct Cls {
    void* spDoor;
    uint16_t iOwningTriangleIndex;
};

struct Vtbl {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

extern "C" void BSNavmeshTriangleDoorPortal_Write(Cls* self, Vtbl** obj)
{
    Vtbl* v = *obj;
    reinterpret_cast<void(*)(void*, uint16_t)>(v->unk30)(obj, self->iOwningTriangleIndex);
    void* p = self->spDoor;
    if (p != nullptr) {
        int r = reinterpret_cast<BSPathingDoor*>(p)->GetType();
        Vtbl* v2 = *obj;
        reinterpret_cast<void(*)(void*, int)>(v2->unk20)(obj, r);
        void* p2 = self->spDoor;
        reinterpret_cast<BSPathingDoor*>(p2)->Write(*reinterpret_cast<BSPathingStreamWrite*>(obj));
        return;
    }
    Vtbl* v3 = *obj;
    reinterpret_cast<void(*)(void*, int)>(v3->unk20)(obj, 0);
}

// @f4 0x1425100e0  bspathfinding/BSNavmeshPortal.cpp:115
struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual bool DoRead(void* value);
};

void BSTPathingFactoryManager_Read_BSPathingDoor(BSPathingStreamRead* stream, void* object);

// Reads the object's member at +0x8 from the stream (its seventh virtual function), then the rest with BSTPathingFactoryManager_Read_BSPathingDoor.
void BSNavmeshTriangleDoorPortal_Read(char* object, BSPathingStreamRead& arStream)
{
    arStream.DoRead(object + 8);
    BSTPathingFactoryManager_Read_BSPathingDoor(&arStream, object);
}

// @f4 0x142510120  bspathfinding/BSNavmeshPortal.cpp:127
namespace ns_BSNavmeshTriangleDoorPortal_FixupNumericID {
struct BSPathingDoor
{
    virtual void unk00();
    virtual void GetType();
    virtual void GetNumericID();
    virtual void Write();
    virtual void Read();
    virtual void Call(); // slot 5
};

struct BSNavmeshTriangleDoorPortal
{
    void BSNavmeshTriangleDoorPortal_FixupNumericID();

    BSPathingDoor* target; // 0x00
};

// Forwards to the target.
void BSNavmeshTriangleDoorPortal::BSNavmeshTriangleDoorPortal_FixupNumericID()
{
    target->Call();
}
}   // namespace ns_BSNavmeshTriangleDoorPortal_FixupNumericID

// @f4 0x142510130  bspathfinding/BSNavmeshPortal.cpp:136
struct BSNavmeshTriangleDoorPortal
{
    uint64_t spDoor;
    uint16_t iOwningTriangleIndex;
    bool IsValid();
};

bool BSNavmeshTriangleDoorPortal::IsValid()
{
    bool bvalid = true;
    if (spDoor == 0)
        return false;
    if (iOwningTriangleIndex == 0xffff)
        bvalid = false;
    return bvalid;
}
