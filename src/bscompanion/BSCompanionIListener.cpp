// Functions of bscompanion/BSCompanionIListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstring>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141b09b80  bscompanion/BSCompanionIListener.cpp:31
namespace ns_BSCompanionIListener_dtor {
// The destructor of BSCompanionIListener: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSCompanionIListener {
public:
    virtual ~BSCompanionIListener();
};

BSCompanionIListener::~BSCompanionIListener()
{
}
}   // namespace ns_BSCompanionIListener_dtor

// @f4 0x141b09ba0  bscompanion/BSCompanionIListener.cpp:36

void BSCompanionDirectListener_ctor(void*);

void BSCompanionIListener_Create()
{
    void* result = MemoryManager::Instance().Allocate(48, 0, false);
    if (result != 0) {
        BSCompanionDirectListener_ctor(result);
    }
}

// @f4 0x141b09bf0
namespace ns_BSCompanionIListener_scalar_deleting_dtor {
// src: RTTI (.?AVBSCompanionIListener@@)
class BSCompanionIListener {
public:
    virtual ~BSCompanionIListener() {}
};

// src: RTTI (slot 0 of BSCompanionIListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSCompanionIListener* object, unsigned int flags)
{
    object->BSCompanionIListener::~BSCompanionIListener();
    if (flags & 1) {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSCompanionIListener_scalar_deleting_dtor
