// Functions of bssystemutilities/BSSysInfoSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292cf70
namespace ns_BSSysInfoSystemUtility_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSSysInfoSystemUtility_vftable[];
}

void BSSysInfoSystemUtility_dtor(void* self)
{
    *(void**)self = BSSysInfoSystemUtility_vftable;
}
}   // namespace ns_BSSysInfoSystemUtility_dtor

// @f4 0x14292cf90
namespace ns_BSSysInfoSystemUtility_Initialize {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void BSSysInfoSystemUtility_Initialize(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s1();
    return;
}
}   // namespace ns_BSSysInfoSystemUtility_Initialize

// @f4 0x14292cfa0
namespace ns_BSSysInfoSystemUtility_Destroy {
class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Notify();  // slot 2
    uint32_t state;  // 08
};

// Sets the state to 20 and calls slot 2.
void BSSysInfoSystemUtility_Destroy(Object* object)
{
    object->state = 20;
    object->Notify();
}
}   // namespace ns_BSSysInfoSystemUtility_Destroy

// @f4 0x14292cfc0
namespace ns_BSSysInfoSystemUtility_GetLanguage {
// Returns the index of a name in the 21-entry lookup table, or 20 when not found.
extern const char* BSSysInfoSystemUtility_LanguageStringsA[21];

int BSSysInfoSystemUtility_GetLanguage(const char* name)
{
    int index = 20;
    const char* const* entry = BSSysInfoSystemUtility_LanguageStringsA;
    for (int i = 0; i < 21; ++i)
    {
        if (index != 20)
            break;
        if (_stricmp(entry[i], name) == 0)
            index = i;
    }
    return index;
}
}   // namespace ns_BSSysInfoSystemUtility_GetLanguage

// @f4 0x14292d030
namespace ns_BSSysInfoSystemUtility_GetEFIGSLanguage {
// Values up to 5 stay; 8 stays; everything else becomes 1.
int32_t BSSysInfoSystemUtility_GetEFIGSLanguage(int32_t value)
{
    if (value > 5 && value != 8) {
        value = 1;
    }
    return value;
}
}   // namespace ns_BSSysInfoSystemUtility_GetEFIGSLanguage

// @f4 0x14292d050
namespace ns_BSSysInfoSystemUtility_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* BSSysInfoSystemUtility_vftable[];

Object* BSSysInfoSystemUtility_ctor(Object* apThis)
{
	apThis->u8 = 0x14;
	apThis->pVtable = BSSysInfoSystemUtility_vftable;
	return apThis;
}
}   // namespace ns_BSSysInfoSystemUtility_ctor

// @f4 0x14292d070
namespace ns_BSSysInfoSystemUtility_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSSysInfoSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSSysInfoSystemUtility
{
public:
	virtual ~BSSysInfoSystemUtility() {}

	void* BSSysInfoSystemUtility_scalar_deleting_dtor(unsigned int flags);
};

void* BSSysInfoSystemUtility::BSSysInfoSystemUtility_scalar_deleting_dtor(unsigned int flags)
{
	this->BSSysInfoSystemUtility::~BSSysInfoSystemUtility();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSSysInfoSystemUtility_scalar_deleting_dtor

// @f4 0x14292d0c0
namespace ns_BSSysInfoSystemUtility_DoDestroy {
class BSSysInfoSystemUtility;

void BSSysInfoSystemUtility_DoDestroy(BSSysInfoSystemUtility*)
{
}
}   // namespace ns_BSSysInfoSystemUtility_DoDestroy

// @f4 0x14292d0d0
namespace ns_BSSysInfoSystemUtility_DoInitialize {
class BSSysInfoSystemUtility;

void BSSysInfoSystemUtility_DoInitialize(BSSysInfoSystemUtility*)
{
}
}   // namespace ns_BSSysInfoSystemUtility_DoInitialize
