// Functions of bspathfinding/BSPathingActorAttributes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x142562110
namespace ns_BSPathingActorAttributes_Write {
class SaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void WriteBool(bool value);
    virtual void v09();
    virtual void v0a();
    virtual void EndBlock(uint32_t flags);
};

class Saveable {
public:
    virtual void v00();
    virtual uint32_t GetType();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void Save(SaveStream* stream);
};

struct PointRecord {
    void BSPathingActorAttributes_Write(SaveStream* stream);

    float x;
    float y;
    float z;
    uint32_t unk0c;
    Saveable* attachment;
    uint32_t flags;
    bool active;
};

// Writes the record to the stream.
void PointRecord::BSPathingActorAttributes_Write(SaveStream* stream) {
    stream->WriteFloat(x);
    stream->WriteFloat(y);
    stream->WriteFloat(z);
    stream->WriteUInt32(flags);
    stream->WriteBool(active);
    if (attachment) {
        uint32_t type = attachment->GetType();
        stream->WriteUInt32(type);
        attachment->Save(stream);
    } else {
        stream->WriteUInt32(0);
    }
    stream->EndBlock(0);
}
}   // namespace ns_BSPathingActorAttributes_Write

// @f4 0x1425621c0
namespace ns_BSPathingActorAttributes_Read {
class DispatchInterface_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t BSTPathingFactoryManager_Read_BSPathingLockData(uint64_t, uint64_t);
class DispatchInterface_6f {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t BSPathingActorAttributes_Read(uint64_t self, uint64_t arStream)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface_19*>(arStream)->Invoke(self);
    reinterpret_cast<DispatchInterface_26*>(arStream)->Invoke(self + 0x4);
    reinterpret_cast<DispatchInterface_33*>(arStream)->Invoke(self + 0x8);
    reinterpret_cast<DispatchInterface_40*>(arStream)->Invoke(self + 0x18);
    reinterpret_cast<DispatchInterface_4d*>(arStream)->Invoke(self + 0x1c);
    BSTPathingFactoryManager_Read_BSPathingLockData(arStream, self + 0x10);
    outputValue1 = 0;
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface_6f*>(arStream)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult7;
}
}   // namespace ns_BSPathingActorAttributes_Read
