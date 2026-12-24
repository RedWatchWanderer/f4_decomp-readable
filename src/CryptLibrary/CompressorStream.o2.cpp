// Functions of CryptLibrary/CompressorStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <memory>
#include <windows.h>
#include <bitset>
#include <atomic>
#include <vector>
#include <chrono>

// @f4 0x14264aed0
namespace ns_CryptLibrary_CompressorStream_ctor {
struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
	char pad21[0xf];
	unsigned __int64 u30;
	unsigned short u38;
};
void CryptLibrary_CompressorStream_Reset(Object* apThis);

Object* CryptLibrary_CompressorStream_ctor(Object* apThis)
{
	apThis->u20 = 1;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	CryptLibrary_CompressorStream_Reset(apThis);
	return apThis;
}
}   // namespace ns_CryptLibrary_CompressorStream_ctor

// @f4 0x14264af00
namespace ns_CryptLibrary_CompressorStream_dtor {
// A buffer holder with two blocks, a size flag and two ownership flags.  src: reasoned name
struct BufferHolder {
    char pad00[0x10];       // +0x00
    void* first;            // +0x10
    char pad18[8];          // +0x18
    uint8_t firstOwned;     // +0x20
    char pad21[0x0f];       // +0x21
    void* second;           // +0x30
    uint8_t secondOwned;    // +0x38
    uint8_t secondShared;   // +0x39
};

// The allocator's block release entry point.  src: reasoned name
extern "C" void (*CryptLibrary_Hasher_256_dtor_data)(void* block);

extern "C" void inflateEnd_2(void* block);
extern "C" void deflateEnd_2(void* block);

// Releases both blocks the holder owns.  src: reasoned name
void ReleaseBlocks(BufferHolder* self)
{
    if (self->second != NULL) {
        if (self->secondOwned) {
            if (self->secondShared)
                deflateEnd_2(self->second);
            else
                inflateEnd_2(self->second);
        }
        CryptLibrary_Hasher_256_dtor_data(self->second);
    }

    if (self->firstOwned && self->first != NULL)
        CryptLibrary_Hasher_256_dtor_data(self->first);
}
}   // namespace ns_CryptLibrary_CompressorStream_dtor
