// Functions of bssystemutilities/BSAwardsSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d1e0
namespace ns_BSAwardsSystemUtility_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSAwardsSystemUtility_vftable[];
}

void BSAwardsSystemUtility_dtor(void* self)
{
    *(void**)self = BSAwardsSystemUtility_vftable;
}
}   // namespace ns_BSAwardsSystemUtility_dtor

// @f4 0x14292d200
namespace ns_BSAwardsSystemUtility_ctor {
struct DispatchObject { const void* dispatch; };
extern const char BSAwardsSystemUtility_vftable[];

DispatchObject* BSAwardsSystemUtility_ctor(DispatchObject* self)
{
    self->dispatch = BSAwardsSystemUtility_vftable;
    return self;
}
}   // namespace ns_BSAwardsSystemUtility_ctor

// @f4 0x14292d220
namespace ns_BSAwardsSystemUtility_DoInitialize {
class BSAwardsSystemUtility {
public:
    virtual void DoInitialize();
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoInitialize()
{
}
}   // namespace ns_BSAwardsSystemUtility_DoInitialize

// @f4 0x14292d230
namespace ns_BSAwardsSystemUtility_DoClearAward {
class BSAwardsSystemUtility {
public:
    virtual void DoClearAward(int id);
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoClearAward(int id)
{
}
}   // namespace ns_BSAwardsSystemUtility_DoClearAward

// @f4 0x14292d240
namespace ns_BSAwardsSystemUtility_DoDestroy {
class BSAwardsSystemUtility {
public:
    virtual void DoDestroy();
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoDestroy()
{
}
}   // namespace ns_BSAwardsSystemUtility_DoDestroy

// @f4 0x14292d250
namespace ns_BSAwardsSystemUtility_DoRegister {
class BSSteamAwardsSystemUtility {
public:
    virtual void DoRegister();
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSSteamAwardsSystemUtility::DoRegister()
{
}
}   // namespace ns_BSAwardsSystemUtility_DoRegister

// @f4 0x14292d260
namespace ns_BSAwardsSystemUtility_DoUnlockAward {
class BSAwardsSystemUtility {
public:
    virtual void DoUnlockAward(int id);
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoUnlockAward(int id)
{
}
}   // namespace ns_BSAwardsSystemUtility_DoUnlockAward

// @f4 0x14292d270
namespace ns_BSAwardsSystemUtility_DoGetUltimateAwardEarned {
class BSAwardsSystemUtility;

bool BSAwardsSystemUtility_DoGetUltimateAwardEarned(const BSAwardsSystemUtility*)
{
    return false;
}
}   // namespace ns_BSAwardsSystemUtility_DoGetUltimateAwardEarned

// @f4 0x14292d280
namespace ns_BSAwardsSystemUtility_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAwardsSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSAwardsSystemUtility
{
public:
	virtual ~BSAwardsSystemUtility() {}

	void* BSAwardsSystemUtility_scalar_deleting_dtor(unsigned int flags);
};

void* BSAwardsSystemUtility::BSAwardsSystemUtility_scalar_deleting_dtor(unsigned int flags)
{
	this->BSAwardsSystemUtility::~BSAwardsSystemUtility();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSAwardsSystemUtility_scalar_deleting_dtor
