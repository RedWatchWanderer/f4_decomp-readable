// Functions of shared/regions/TESRegionData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "shared/PolymorphicObject.h"

// @f4 0x14028c480  shared/regions/TESRegionData.cpp:24
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct TESRegionData { virtual ~TESRegionData(); unsigned char bOverride; unsigned char bIgnore; unsigned char cPriority; TESRegionData(); };
// src: RTTI
TESRegionData::TESRegionData() : bOverride(0), bIgnore(0), cPriority(50) {}

// @f4 0x14028c4a0  shared/regions/TESRegionData.cpp:33
namespace ns_TESRegionData_ctor_2 {
extern void* TESRegionData_vftable[];struct TESRegionData{void* vtable;bool bOverride,bIgnore;unsigned char cPriority;TESRegionData* TESRegionData_ctor_2(const TESRegionData&);};TESRegionData* TESRegionData::TESRegionData_ctor_2(const TESRegionData& aData){vtable=TESRegionData_vftable;bOverride=aData.bOverride;cPriority=aData.cPriority;bIgnore=aData.bIgnore;return this;}
}   // namespace ns_TESRegionData_ctor_2

// @f4 0x14028c4d0  shared/regions/TESRegionData.cpp:42
namespace ns_TESRegionData_dtor {
// Object whose vtable is installed here (src: RTTI TESRegionData).
struct TESRegionData {
    const void* const* vtable;
};

// vtable of TESRegionData (src: RTTI .?AVTESRegionData@@)
extern const void* const TESRegionData_vftable[];

// src: RTTI (constructor of TESRegionData with nothing to do but install its vtable)
void ConstructTESRegionData(TESRegionData* object)
{
    object->vtable = TESRegionData_vftable;
}
}   // namespace ns_TESRegionData_dtor

// @f4 0x14028c4f0  shared/regions/TESRegionData.cpp:65
namespace ns_TESRegionData_LoadRegionData {
// Takes a region data entry's header from a plugin record: its flags, and its priority when that is at most 100;
// fails without a header.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// The region data header (RDAT) as the modding community documents the REGN record (UESP, xEdit).
struct REGION_DATA_BASE
{
    uint32_t iDataTypeID;
    uint8_t bOverride;
    uint8_t cPriority;
};

// Private stand-in until include/ has the type.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    bool LoadRegionData(REGION_DATA_BASE* header);

    uint8_t bOverride;
    unsigned char unknown009[0x1];
    uint8_t cPriority;
};

bool TESRegionData::LoadRegionData(REGION_DATA_BASE* apData)
{
    if (!apData)
        return false;
    bOverride = apData->bOverride;
    if (apData->cPriority <= 100)
        cPriority = apData->cPriority;
    return true;
}
}   // namespace ns_TESRegionData_LoadRegionData

// @f4 0x14028c520  shared/regions/TESRegionData.cpp:81
// src: PDB 1.10.155 name TESRegionData::SetPriority.
struct Record
{
    unsigned __int64 field00;
    unsigned short field08;
    unsigned char cPriority;
};

// src: reasoned - stores a percentage up to one hundred and returns whether it was accepted.
bool TESRegionData_SetPriority(Record* record, unsigned char acPriority)
{
    bool blegit = acPriority <= 100;
    if (blegit)
        record->cPriority = acPriority;
    return blegit;
}

// @f4 0x14028c530
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESRegionData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionData_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESRegionData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x14028c580  shared/regions/TESRegionData.h:89
// Does nothing (an empty override or callback).
void TESRegionData_Initialize()
{
}

// @f4 0x14028c590  shared/regions/TESRegionData.h:93
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    bool bOverride;
};

// Stores the incoming value into the object's field.
void TESRegionData_SetOverride(Owner* p, bool abNewOverride) { p->bOverride = abNewOverride; }
