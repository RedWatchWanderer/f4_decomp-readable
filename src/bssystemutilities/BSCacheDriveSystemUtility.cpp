// Functions of bssystemutilities/BSCacheDriveSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d320
namespace ns_BSCacheDriveSystemUtility_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSCacheDriveSystemUtility_vftable[];
}

void BSCacheDriveSystemUtility_dtor(void* self)
{
    *(void**)self = BSCacheDriveSystemUtility_vftable;
}
}   // namespace ns_BSCacheDriveSystemUtility_dtor

// @f4 0x14292d340
namespace ns_BSCacheDriveSystemUtility_Initialize {
class TaskState {
public:
    virtual void onFirst() = 0;
    virtual void onActivate() = 0;
    virtual void onDeactivate() = 0;

    int unk08;
    int unk0c;
    int unk10;
    volatile int unk14;
    bool unk18;
    bool unk19;
};

void BSCacheDriveSystemUtility_Initialize(TaskState* self, bool enable) {
    if (self->unk18)
        return;
    if (self->unk14 != 0 && (self->unk14 != 2 || enable != 1 || self->unk19))
        return;
    self->onDeactivate();
    self->unk19 = enable;
    self->unk14 = 1;
    self->unk18 = true;
    self->onActivate();
}
}   // namespace ns_BSCacheDriveSystemUtility_Initialize

// @f4 0x14292d3a0
namespace ns_BSCacheDriveSystemUtility_Destroy {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void BSCacheDriveSystemUtility_Destroy(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s2();
    return;
}
}   // namespace ns_BSCacheDriveSystemUtility_Destroy

// @f4 0x14292d3b0
namespace ns_BSCacheDriveSystemUtility_QPartitionPrefix {
void *BSCacheDriveSystemUtility_QPartitionPrefix(const void *object, uint32_t index) {
  const char *bytes = static_cast<const char *>(object);
  void *const *entries = *reinterpret_cast<void *const *const *>(bytes + 8);
  if (entries && index < *reinterpret_cast<const uint32_t *>(bytes + 0x10)) {
    return entries[index];
  }
  return nullptr;
}
}   // namespace ns_BSCacheDriveSystemUtility_QPartitionPrefix

// @f4 0x14292d3d0
namespace ns_BSCacheDriveSystemUtility_ctor {
struct Object
{
	void** pVtable;
	volatile unsigned __int64 u8;
	volatile unsigned int u10;
	volatile unsigned int u14;
	volatile unsigned short u18;
};
extern void* BSCacheDriveSystemUtility_vftable[];

Object* BSCacheDriveSystemUtility_ctor(Object* apThis)
{
	apThis->pVtable = BSCacheDriveSystemUtility_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u14 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_BSCacheDriveSystemUtility_ctor

// @f4 0x14292d3f0
namespace ns_BSCacheDriveSystemUtility_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSCacheDriveSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSCacheDriveSystemUtility
{
public:
	virtual ~BSCacheDriveSystemUtility() {}

	void* BSCacheDriveSystemUtility_scalar_deleting_dtor(unsigned int flags);
};

void* BSCacheDriveSystemUtility::BSCacheDriveSystemUtility_scalar_deleting_dtor(unsigned int flags)
{
	this->BSCacheDriveSystemUtility::~BSCacheDriveSystemUtility();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSCacheDriveSystemUtility_scalar_deleting_dtor

// @f4 0x14292d440
namespace ns_BSCacheDriveSystemUtility_DoDestroy {
class BSCacheDriveSystemUtility;

void BSCacheDriveSystemUtility_DoDestroy(BSCacheDriveSystemUtility*)
{
}
}   // namespace ns_BSCacheDriveSystemUtility_DoDestroy

// @f4 0x14292d450
namespace ns_BSCacheDriveSystemUtility_DoFlush {
class BSCacheDriveSystemUtility;

void BSCacheDriveSystemUtility_DoFlush(BSCacheDriveSystemUtility*)
{
}
}   // namespace ns_BSCacheDriveSystemUtility_DoFlush

// @f4 0x14292d460
namespace ns_BSCacheDriveSystemUtility_DoInitialize {
class BSCacheDriveSystemUtility;

void BSCacheDriveSystemUtility_DoInitialize(BSCacheDriveSystemUtility*)
{
}
}   // namespace ns_BSCacheDriveSystemUtility_DoInitialize
