// Functions of bsmain/BSBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include "types/NiStream.h"
#include "NiPoint3.h"
#include "types/BSBound.h"

// @f4 0x141cd76e0  bsmain/BSBound.cpp:39
namespace ns_BSBound_CreateClone {
class BSBound;

BSBound* BSBound_CreateClone(BSBound* self)
{
    return self;
}
}   // namespace ns_BSBound_CreateClone

// @f4 0x141cd76f0  bsmain/BSBound.cpp:48
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int Center_x;
	unsigned int Center_y;
	unsigned int Center_z;
	unsigned int Extents_x;
	unsigned int Extents_y;
	unsigned int u2c;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int Center_x;
	unsigned int Center_y;
	unsigned int Center_z;
	unsigned int Extents_x;
	unsigned int Extents_y;
	unsigned int Extents_z;
};

void NiExtraData_CopyMembers(Object*, Arg1*, NiCloningProcess&);

void BSBound_CopyMembers(Object* apThis, Arg1* pDest, NiCloningProcess& arCloneData)
{
	NiExtraData_CopyMembers(apThis, pDest, arCloneData);
	pDest->Center_x = apThis->Center_x;
	pDest->Center_y = apThis->Center_y;
	pDest->Center_z = apThis->Center_z;
	pDest->Extents_x = apThis->Extents_x;
	pDest->Extents_y = apThis->Extents_y;
	unsigned int u2c2 = apThis->u2c;
	pDest->Extents_z = u2c2;
}

// @f4 0x141cd7740  bsmain/BSBound.cpp:63
namespace ns_BSBound_LoadBinary {
// Reads a bound extra data: its base data, then its center and its dimensions.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (NiExtraData); LoadBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (BSBound); its fields as the NIF format names them (NifTools nif.xml).
class BSBound : public NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    NiPoint3 Center;
    NiPoint3 Extents;
};

void BSBound::LoadBinary(NiStream& arStream)
{
    NiExtraData::LoadBinary(arStream);
    Center.LoadBinary(arStream);
    Extents.LoadBinary(arStream);
}
}   // namespace ns_BSBound_LoadBinary

// @f4 0x141cd7780  bsmain/BSBound.cpp:75
void NiExtraData_LinkObject();

void BSBound_LinkObject(void)
{
    NiExtraData_LinkObject();
}

// @f4 0x141cd7790  bsmain/BSBound.cpp:87
unsigned char NiExtraData_RegisterStreamables();

bool BSBound_RegisterStreamables()
{
    unsigned char result = NiExtraData_RegisterStreamables();
    return result == 0;
}

// @f4 0x141cd77b0  bsmain/BSBound.cpp:96
uint64_t NiExtraData_SaveBinary();
uint64_t NiPoint3_SaveBinary(uint64_t, uint64_t);

void BSBound_SaveBinary(uint64_t self, uint64_t arStream)
{
    NiExtraData_SaveBinary();
    NiPoint3_SaveBinary(self + 0x18, arStream);
    NiPoint3_SaveBinary(self + 0x24, arStream);
}

// @f4 0x141cd7880  bsmain/BSBound.cpp:127
namespace ns_BSBound_CreateObject {
extern int MemoryManager_Instance_uiinitFence;
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* NiExtraData_SetName(void*, void*);
void* BSBound_ctor(void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BSBound_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x30, 0, 0);
    void* value5;
    if (result2 != 0)
    {
        void* result3 = BSBound_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    NiExtraData_SetName(value5, BSFixedString_QEmptyString_empty);
    return value5;
}
}   // namespace ns_BSBound_CreateObject

// @f4 0x141cd7920  bsmain/BSBound.cpp:163
namespace ns_BSBound_Find {
// twin propagate: copied from matched 0x141cc6d00 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x141cd7920 (BSBound* BSBound::Find(const NiObjectNET*))
struct RTTIEntry
{
    void*      data;
    RTTIEntry* next;
};

struct NiObjectNET;
struct NiFixedName;

extern RTTIEntry BSBound_ms_RTTI;
extern NiFixedName BSBound_TagS;

struct BSBound
{
    virtual void*      Unknown0();
    virtual void*      DeleteThis() throw();
    virtual RTTIEntry* GetRTTI();
};

BSBound* NiObjectNET_GetExtraData(NiObjectNET* object, NiFixedName* name) throw();

inline bool HasEntry(BSBound* owner)
{
    RTTIEntry* entry = owner->GetRTTI();
    if (entry != nullptr)
    {
        do
        {
            if (entry == &BSBound_ms_RTTI)
                return true;
            entry = entry->next;
        } while (entry);
    }
    return false;
}

inline BSBound* DynamicCast(BSBound* owner)
{
    if (!owner)
        return 0;
    return HasEntry(owner) ? owner : 0;
}

BSBound* BSBound_Find(NiObjectNET* apObject)
{
    BSBound* pb = 0;

    if (apObject)
        pb = DynamicCast(NiObjectNET_GetExtraData(apObject, &BSBound_TagS));

    return pb;
}
}   // namespace ns_BSBound_Find

// @f4 0x141cd79a0  bsmain/BSBound.cpp:135
namespace ns_CreateNS_BSBound_Create {
// Same code as 0x14019c020 (matched). Original: CreateNS_BSBound::Create
void BSBound_CreateObject();

void CreateNS_BSBound_Create(void)
{
    BSBound_CreateObject();
}
}   // namespace ns_CreateNS_BSBound_Create

// @f4 0x141cd79b0  bsmain/BSBound.h:57
namespace ns_BSBound_ctor {
// The bounding volume constructed here.  src: RTTI (BSBound)
struct BSBound {
    void* vtable;      // +0x00
    char pad08[0x10];
    float Center_x;        // +0x18
    float Center_y;        // +0x1c
    float Center_z;        // +0x20
    float Extents_x;        // +0x24
    float Extents_y;        // +0x28
    float Extents_z;        // +0x2c
};

// BSBound vtable.  src: RTTI
extern "C" void* BSBound_vftable[];

// The bound name passed to the base constructor.  src: reasoned name
extern "C" char BSBound_TagS[];

// The unit-extent values.  src: reasoned name
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

void NiExtraData_ctor_BSFixedString(void* self, void* name);

// Constructs a unit bounding box.  src: reasoned name
BSBound* BSBound_ctor(BSBound* self)
{
    NiExtraData_ctor_BSFixedString(self, BSBound_TagS);
    self->vtable = BSBound_vftable;

    self->Center_x = NiPoint3_ZERO;
    self->Center_y = NiPoint3_ZERO_y;
    self->Center_z = NiPoint3_ZERO_z;
    self->Extents_x = NiPoint3_ZERO;
    self->Extents_y = NiPoint3_ZERO_y;
    self->Extents_z = NiPoint3_ZERO_z;
    return self;
}
}   // namespace ns_BSBound_ctor

// @f4 0x141cd7a40
namespace ns_BSBound_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraData_dtor(void*, int);

void* BSBound_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiExtraData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSBound_scalar_deleting_dtor

// @f4 0x141cd7ac0  bsmain/BSBound.h:50
namespace ns_BSBound_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSBound_ms_RTTI;

class BSBound {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBound::GetRTTI() const
{
    return &BSBound_ms_RTTI;
}
}   // namespace ns_BSBound_GetRTTI

// @f4 0x141cd7ad0  bsmain/BSBound.h:97
class BSBound;

bool BSBound_KeepForExport(const BSBound*)
{
    return true;
}

// @f4 0x141cd7ae0  bsmain/BSBound.h:65
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t m_uiRefCount;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    float Center_x;
    float Center_y;
    float Center_z;
};

struct SourceStruct
{
    float x;
    float y;
    float z;
};

extern "C" void BSBound_SetCenter(TargetStruct* dest, SourceStruct* arCenter)
{
    dest->Center_x = arCenter->x;
    dest->Center_y = arCenter->y;
    dest->Center_z = arCenter->z;
}

// @f4 0x141cd7b00  bsmain/BSBound.h:69
// src: PDB 1.10.155 name BSBound::SetExtents; description (ours): copies the observed fields in order.
void BSBound_SetExtents(uint32_t* dest, const uint32_t* arExtents) {
    BSBound* pThis = reinterpret_cast<BSBound*>(dest);
    reinterpret_cast<uint32_t&>(pThis->Extents.x) = arExtents[0];
    reinterpret_cast<uint32_t&>(pThis->Extents.y) = arExtents[1];
    reinterpret_cast<uint32_t&>(pThis->Extents.z) = arExtents[2];
}

// @f4 0x142af4d80  bsmain/BSBound.cpp:29
namespace ns_init_BSBound_TagS {
class BSFixedString;

extern BSFixedString BSBound_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSBound_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBBXFixedString()
{
    BSFixedString_ctor_char(&BSBound_TagS, "BBX");
    atexit_atonexit(atexit_BSBound_TagS);
}
}   // namespace ns_init_BSBound_TagS

// @f4 0x142af4db0  bsmain/BSBound.cpp:24
namespace ns_init_BSBound_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBound_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBound type by name.  src: STRING "BSBound"
void init_BSBound_ms_RTTI()
{
    NiRTTI_ctor(&BSBound_ms_RTTI, "BSBound", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSBound_ms_RTTI

// @f4 0x142bfe730
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSBound::TagS'

extern char BSBound_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSBound_TagS() { BSFixedString_dtor(&BSBound_TagS); }
