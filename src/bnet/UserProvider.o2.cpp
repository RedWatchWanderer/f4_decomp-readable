// Functions of bnet/UserProvider in the original source (src: PDB 1.10.155).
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

// @f4 0x14264ab40
namespace ns_bnet_UserProvider_Release {
struct CountedObject
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[2];
    long refCount;
};

struct RefHolder
{
    CountedObject* object;
    CountedObject* previous;
};

void bnet_UserProvider_Release(RefHolder* holder)
{
    CountedObject* object = holder->previous;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    holder->previous = NULL;
    holder->object = NULL;
}
}   // namespace ns_bnet_UserProvider_Release
