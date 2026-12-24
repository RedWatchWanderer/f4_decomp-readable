// Functions of CryptLibrary/CompressorStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <stdexcept>
#include <bitset>
#include <memory>

// @f4 0x14264b600
namespace ns_CryptLibrary_CompressorStream_DeleteData {
struct ResourceState;

void deflateEnd_2(ResourceState* resource);
void inflateEnd_2(ResourceState* resource);

extern void (*CryptLibrary_Hasher_256_dtor_data)(void* allocation);

struct ResourceBuffer
{
    void* storageOwner;
    size_t storageSize;
    void* buffer;
    size_t bufferSize;
    bool ownsBuffer;
    void* allocator;
    ResourceState* resource;
    bool releaseResource;
    bool releaseExtendedResource;

    void CryptLibrary_CompressorStream_DeleteData();
};

void ResourceBuffer::CryptLibrary_CompressorStream_DeleteData()
{
    ResourceState* current = resource;
    if (current)
    {
        if (releaseResource)
        {
            if (releaseExtendedResource)
                deflateEnd_2(current);
            else
                inflateEnd_2(current);
        }
        CryptLibrary_Hasher_256_dtor_data(resource);
    }

    if (ownsBuffer)
    {
        void* allocation = buffer;
        if (allocation)
            CryptLibrary_Hasher_256_dtor_data(allocation);
    }
}
}   // namespace ns_CryptLibrary_CompressorStream_DeleteData

// @f4 0x14264b670
namespace ns_CryptLibrary_CompressorStream_Reset {
extern uint64_t (*CryptLibrary_CryptLibrary_sAllocator)(uint32_t);
extern uint64_t (*CryptLibrary_Hasher_256_dtor_data)(uint64_t);

extern unsigned char CryptLibrary_CompressorAllocator_zalloc_address[];
extern unsigned char CryptLibrary_CompressorAllocator_zfree_address[];

uint64_t CryptLibrary_CompressorStream_Reset(uint64_t arg1)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x38) = 0;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value131 == 0)) {
        CryptLibrary_Hasher_256_dtor_data(value131);
    }
    const uint8_t value281 = *reinterpret_cast<const uint8_t*>(arg1 + 0x20);
    if (!(value281 == 0)) {
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value341 == 0)) {
            CryptLibrary_Hasher_256_dtor_data(value341);
        }
    }
    const uint64_t callResult541 = CryptLibrary_CryptLibrary_sAllocator(0x58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x24) = 0xffffffffffffffffULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult541;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult541 + 0x30) = reinterpret_cast<uintptr_t>(CryptLibrary_CompressorAllocator_zalloc_address);
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value931 + 0x38) = reinterpret_cast<uintptr_t>(CryptLibrary_CompressorAllocator_zfree_address);
    const uint64_t value1081 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value1081 + 0x40) = static_cast<uint64_t>(0);
    const uint64_t value1161 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(value1161) = static_cast<uint64_t>(0);
    const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    *reinterpret_cast<uint32_t*>(value1231 + 0x8) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x39) = static_cast<uint8_t>(0);
    return value1231;
}
}   // namespace ns_CryptLibrary_CompressorStream_Reset

// @f4 0x14264b700
namespace ns_CryptLibrary_CompressorStream_SetDeflateMode {
struct Object;

struct Object
{
    uint8_t pad0[0x24];
    int m24;
    int m28;
    uint8_t pad2c[0x4];
    void* m30;
    uint8_t m38;
    uint8_t m39;
};

void CryptLibrary_CompressorStream_Reset(Object*);
extern "C" int deflateInit2_(void*, int, int, int, int, int, const char*, int);

int CryptLibrary_CompressorStream_SetDeflateMode(Object* self)
{
    if (self->m38 != 0 && self->m39 == 0)
    {
        CryptLibrary_CompressorStream_Reset(self);
    }
    if (self->m38 == 0)
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        int errorCode = 4;
        int status = deflateInit2_(self->m30, self->m24, 8, 15, self->m28, 0, "1.2.8", 0x58);
        switch (status)
        {
        case -4:
            errorCode = 3;
            break;
        case 0:
            self->m38 = 1;
            self->m39 = 1;
            goto tail_p2;
        }
        return errorCode;
    }
    tail_p2:
    return 0;
}
}   // namespace ns_CryptLibrary_CompressorStream_SetDeflateMode

// @f4 0x14264b790
namespace ns_CryptLibrary_CompressorStream_SetInflateMode {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t m38;
    uint8_t m39;
};

void CryptLibrary_CompressorStream_Reset(Object*);
extern "C" int inflateInit2_(void*, int, const char*, int);

int CryptLibrary_CompressorStream_SetInflateMode(Object* apArg1)
{
    if (apArg1->m38 != 0 && apArg1->m39 != 0)
    {
        CryptLibrary_CompressorStream_Reset(apArg1);
    }
    if (apArg1->m38 == 0)
    {
        int errorCode = 4;
        int status = inflateInit2_(apArg1->m30, errorCode + 0xb, "1.2.8", errorCode + 0x54);
        switch (status)
        {
        case -4:
            errorCode = 3;
            break;
        case 0:
            apArg1->m38 = 1;
            apArg1->m39 = 0;
            break;
        }
        if (status != 0)
        {
            return errorCode;
        }
    }
    return 0;
}
}   // namespace ns_CryptLibrary_CompressorStream_SetInflateMode
