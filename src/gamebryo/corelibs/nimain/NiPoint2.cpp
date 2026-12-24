// Functions of gamebryo/corelibs/nimain/NiPoint2 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>

// @f4 0x141ba6330
namespace ns_NiPoint2_LoadBinary_NiStream {
class DispatchInterface141ba6330_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba6330_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPoint2_LoadBinary_NiStream(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141ba6330_2b*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141ba6330_49*>(value5)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace ns_NiPoint2_LoadBinary_NiStream

// @f4 0x141ba63a0
namespace ns_NiPoint2_SaveBinary_NiStream {
struct SaveStream
{
    virtual void Close();
    virtual bool IsOpen() const;
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual void Seek(size_t position);
    virtual size_t Read(void* destination, size_t size);
    virtual size_t Write(const void* source, uint32_t size);

    size_t bytesWritten;

    void WriteValue(const uint32_t& value)
    {
        bytesWritten += Write(&value, sizeof(value));
    }
};

struct SaveContext
{
    SaveStream* GetStream()
    {
        return *reinterpret_cast<SaveStream**>(reinterpret_cast<uint8_t*>(this) + 0x3a0);
    }
};

struct SavedPair
{
    uint32_t first;
    uint32_t second;
};

void NiPoint2_SaveBinary_NiStream(const SavedPair* pair, SaveContext* context)
{
    context->GetStream()->WriteValue(pair->first);
    context->GetStream()->WriteValue(pair->second);
}
}   // namespace ns_NiPoint2_SaveBinary_NiStream
