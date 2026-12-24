// Functions of shared/regions/TESRegionData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14028c480
namespace ns_TESRegionData_ctor_void {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct TESRegionData { virtual ~TESRegionData(); unsigned char m8; unsigned char m9; unsigned char ma; TESRegionData(); };
// src: RTTI
TESRegionData::TESRegionData() : m8(0), m9(0), ma(50) {}
}   // namespace ns_TESRegionData_ctor_void

// @f4 0x14028c4a0
namespace ns_TESRegionData_ctor_TESRegionData {
extern void* TESRegionData_vftable[];struct Object{void* vtable;bool overrideValue,hasRegion;unsigned char priority;Object* TESRegionData_ctor_TESRegionData(const Object&);};Object* Object::TESRegionData_ctor_TESRegionData(const Object& other){vtable=TESRegionData_vftable;overrideValue=other.overrideValue;priority=other.priority;hasRegion=other.hasRegion;return this;}
}   // namespace ns_TESRegionData_ctor_TESRegionData

// @f4 0x14028c4d0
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

// @f4 0x14028c4f0
namespace ns_TESRegionData_LoadRegionData {
// Takes a region data entry's header from a plugin record: its flags, and its priority when that is at most 100;
// fails without a header.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// The region data header (RDAT) as the modding community documents the REGN record (UESP, xEdit).
struct RDAT
{
    uint32_t type;
    uint8_t flags;
    uint8_t priority;
};

// Private stand-in until include/ has the type.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    bool LoadRegionData(const RDAT* header);

    uint8_t flags;
    unsigned char unknown009[0x1];
    uint8_t priority;
};

bool TESRegionData::LoadRegionData(const RDAT* header)
{
    if (!header)
        return false;
    flags = header->flags;
    if (header->priority <= 100)
        priority = header->priority;
    return true;
}
}   // namespace ns_TESRegionData_LoadRegionData

// @f4 0x14028c520
namespace ns_TESRegionData_SetPriority {
struct Record
{
    unsigned __int64 field00;
    unsigned short field08;
    unsigned char value;
};

// src: reasoned - stores a percentage up to one hundred and returns whether it was accepted.
bool SetPercentageIfValid(Record* record, unsigned char value)
{
    bool accepted = value <= 100;
    if (accepted)
        record->value = value;
    return accepted;
}
}   // namespace ns_TESRegionData_SetPriority

// @f4 0x14028c530
namespace ns_TESRegionData_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESRegionData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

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
}   // namespace ns_TESRegionData_scalar_deleting_dtor

// @f4 0x14028c580
namespace ns_TESRegionData_Initialize {
// Does nothing (an empty override or callback).
void TESRegionData_Initialize()
{
}
}   // namespace ns_TESRegionData_Initialize

// @f4 0x14028c590
namespace ns_TESRegionData_SetOverride {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    bool value;
};

// Stores the incoming value into the object's field.
void TESRegionData_SetOverride(Owner* p, bool value) { p->value = value; }
}   // namespace ns_TESRegionData_SetOverride
