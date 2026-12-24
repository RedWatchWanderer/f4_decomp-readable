// Functions of bsshader/BSEyeCenterExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stdlib.h>

// @f4 0x1428a28f0
namespace ns_BSEyeCenterExtraData_CreateClone {
class BSEyeCenterExtraData;

BSEyeCenterExtraData* BSEyeCenterExtraData_CreateClone(BSEyeCenterExtraData* self)
{
    return self;
}
}   // namespace ns_BSEyeCenterExtraData_CreateClone

// @f4 0x1428a2900
namespace ns_BSEyeCenterExtraData_CopyMembers {
void NiFloatsExtraData_CopyMembers();

void BSEyeCenterExtraData_CopyMembers(void)
{
    NiFloatsExtraData_CopyMembers();
    return;
}
}   // namespace ns_BSEyeCenterExtraData_CopyMembers

// @f4 0x1428a2910
namespace ns_BSEyeCenterExtraData_LoadBinary {
void NiFloatsExtraData_LoadBinary();

void BSEyeCenterExtraData_LoadBinary(void)
{
    NiFloatsExtraData_LoadBinary();
    return;
}
}   // namespace ns_BSEyeCenterExtraData_LoadBinary

// @f4 0x1428a2920
namespace ns_BSEyeCenterExtraData_LinkObject {
void NiFloatsExtraData_LinkObject();

void BSEyeCenterExtraData_LinkObject(void)
{
    NiFloatsExtraData_LinkObject();
    return;
}
}   // namespace ns_BSEyeCenterExtraData_LinkObject

// @f4 0x1428a2930
namespace ns_BSEyeCenterExtraData_RegisterStreamables {
void NiFloatsExtraData_RegisterStreamables();

void BSEyeCenterExtraData_RegisterStreamables(void)
{
    NiFloatsExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_BSEyeCenterExtraData_RegisterStreamables

// @f4 0x1428a2940
namespace ns_BSEyeCenterExtraData_SaveBinary {
void NiFloatsExtraData_SaveBinary();

void BSEyeCenterExtraData_SaveBinary(void)
{
    NiFloatsExtraData_SaveBinary();
    return;
}
}   // namespace ns_BSEyeCenterExtraData_SaveBinary

// @f4 0x1428a2950
namespace ns_BSEyeCenterExtraData_IsEqual {
// src: PC_PDB_2019 0x1428a2950
class NiObject;

class NiFloatsExtraData
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

class BSEyeCenterExtraData : public NiFloatsExtraData
{
public:
    virtual bool IsEqual(NiObject* pkObject) override;
};

// src: PC_PDB_2019 0x1428a2950
bool BSEyeCenterExtraData::IsEqual(NiObject* pkObject)
{
    return NiFloatsExtraData::IsEqual(pkObject);
}
}   // namespace ns_BSEyeCenterExtraData_IsEqual

// @f4 0x1428a2960
namespace ns_BSEyeCenterExtraData_CreateObject {
struct MemoryManager;
struct EyeCenterExtraData;
struct ExtraDataHeader
{
    const void* vtable;
    uint64_t referenceState;
    const char* name;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int32_t etMemContextS_2;
extern const void* const BSEyeCenterExtraData_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void NiExtraData_ctor_void(ExtraDataHeader* extra) throw();

struct EyeCenterExtraData : ExtraDataHeader
{
    uint32_t centerIndex;
    void* centerNode;

    EyeCenterExtraData() throw()
    {
        NiExtraData_ctor_void(this);
        centerNode = 0;

        vtable = BSEyeCenterExtraData_vftable;
        centerIndex = 0;
    }
};

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave()
    {
        etMemContextS_2 = previous;
    }
};

EyeCenterExtraData* BSEyeCenterExtraData_CreateObject()
{
    AllocationContext context;
    context.Enter(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(EyeCenterExtraData), 0, false);
    EyeCenterExtraData* extra = storage ? new (storage) EyeCenterExtraData : 0;
    context.Leave();
    return extra;
}
}   // namespace ns_BSEyeCenterExtraData_CreateObject

// @f4 0x1428a2a20
namespace ns_BSEyeCenterExtraData_ctor_NiPoint3_NiPoint3 {
// src: RTTI NiExtraData
// src: RTTI NiFloatsExtraData
class NiFloatsExtraData : public NiExtraData {
public:
    NiFloatsExtraData() { values = nullptr; size = 0; }

    uint32_t size;
    float* values;
};

// src: RTTI BSEyeCenterExtraData (a float-array extra data holding two eye centers)
class BSEyeCenterExtraData : public NiFloatsExtraData {
public:
    virtual ~BSEyeCenterExtraData();
};

void NiExtraData_ctor_void(BSEyeCenterExtraData* data);                                // NiExtraData constructor
void NiFloatsExtraData_SetArray(BSEyeCenterExtraData* data, uint32_t size, float* values);  // copies the float array

// src: RTTI (BSEyeCenterExtraData constructor from the left and right eye centers)
BSEyeCenterExtraData* BSEyeCenterExtraData_Construct(BSEyeCenterExtraData* data, const NiPoint3& left, const NiPoint3& right)
{
    NiExtraData_ctor_void(data);
    data->BSEyeCenterExtraData::BSEyeCenterExtraData();
    float values[6] = {left.x, left.y, left.z, right.x, right.y, right.z};
    NiFloatsExtraData_SetArray(data, 6, values);
    return data;
}
}   // namespace ns_BSEyeCenterExtraData_ctor_NiPoint3_NiPoint3

// @f4 0x1428a2ac0
namespace ns_CreateNS_BSEyeCenterExtraData_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSEyeCenterExtraData_CreateObject();

void CreateNS_BSEyeCenterExtraData_Create(void)
{
    BSEyeCenterExtraData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSEyeCenterExtraData_Create

// @f4 0x1428a2ad0
namespace ns_BSEyeCenterExtraData_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};
void NiExtraData_ctor_void(Object* apThis);
extern void* BSEyeCenterExtraData_vftable[];

Object* BSEyeCenterExtraData_ctor(Object* apThis)
{
	NiExtraData_ctor_void(apThis);
	apThis->u20 = 0;
	apThis->u18 = 0;
	apThis->pVtable = BSEyeCenterExtraData_vftable;
	return apThis;
}
}   // namespace ns_BSEyeCenterExtraData_ctor_void

// @f4 0x1428a2b00
namespace ns_BSEyeCenterExtraData_dtor {
uint64_t NiFree_void(uint64_t);
uint64_t NiExtraData_dtor(uint64_t);

extern unsigned char NiFloatsExtraData_vftable[];

uint64_t BSEyeCenterExtraData_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiFloatsExtraData_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    NiFree_void(value2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    return NiExtraData_dtor(arg1);
}
}   // namespace ns_BSEyeCenterExtraData_dtor

// @f4 0x1428a2b40
namespace ns_BSEyeCenterExtraData_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiFloatsExtraData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_void(void*, int);
void* NiExtraData_dtor(void*);

void* BSEyeCenterExtraData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = NiFloatsExtraData_vftable;
    NiFree_void(apArg1->m20, apArg2);
    apArg1->m20 = 0;
    NiExtraData_dtor(apArg1);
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
}   // namespace ns_BSEyeCenterExtraData_scalar_deleting_dtor

// @f4 0x1428a2bc0
namespace ns_BSEyeCenterExtraData_GetRTTI {
class NiRTTI;
class BSEyeCenterExtraData;
extern const NiRTTI BSEyeCenterExtraData_ms_RTTI;

// src: RTTI identifies the receiver of BSEyeCenterExtraData_GetRTTI_void. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSEyeCenterExtraData_GetRTTI(const BSEyeCenterExtraData*)
{
    return &BSEyeCenterExtraData_ms_RTTI;
}
}   // namespace ns_BSEyeCenterExtraData_GetRTTI

// @f4 0x1428a2bd0
namespace ns_BSEyeCenterExtraData_KeepForExport {
class BSEyeCenterExtraData;

bool BSEyeCenterExtraData_KeepForExport(const BSEyeCenterExtraData*)
{
    return true;
}
}   // namespace ns_BSEyeCenterExtraData_KeepForExport

// @f4 0x1428a2be0
namespace ns_AlignPointer8 {
// Rounds the pointer up to 8 bytes; null stays null.
void* AlignPointer8(char* pointer)
{
    if (!pointer) {
        return 0;
    }
    return reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
}
}   // namespace ns_AlignPointer8

// @f4 0x1428a2c00
namespace ns_AlignAddress8 {
extern "C" uintptr_t AlignAddress8(void* self)
{
    if (self == nullptr)
    {
        return 0;
    }

    uintptr_t addr = reinterpret_cast<uintptr_t>(self) + 7;
    addr &= ~0x7;

    return addr;
}
}   // namespace ns_AlignAddress8

// @f4 0x1428a2d50
namespace ns_MinIntRef {
// Returns the one of the two with the smaller value (the first on a tie).
const int32_t* MinIntRef(const int32_t* a, const int32_t* b)
{
    return *a <= *b ? a : b;
}
}   // namespace ns_MinIntRef

// @f4 0x1428a34b0
namespace ns_ReturnFalse {
// Always false (a trivial override).
bool ReturnFalse_2()
{
    return false;
}
}   // namespace ns_ReturnFalse

// @f4 0x1428a34c0
namespace ns_FindLastNotGreater {
struct SearchArray
{
    int* data;
    unsigned int offset;
};

// src: reasoned 0x1428a34c0
unsigned int FindLastNotGreater(SearchArray* array, int key, int first, int last)
{
    int lo = first;
    int hi = last;
    int remaining = hi - lo;
    while (remaining > 0)
    {
        int mid = (lo + 1 + hi) / 2;
        if (key >= *(const int*)((uint8_t*)array->data + 4 * mid + array->offset))
            lo = mid;
        else
            hi = mid - 1;
        remaining = hi - lo;
    }
    return (unsigned int)lo;
}
}   // namespace ns_FindLastNotGreater

// @f4 0x1428a3b80
namespace f4m_1428a3b80 {
namespace Umbra
{
static inline uint32_t* upgradeLegacyTome(uint32_t* buffer)
{
    if (buffer)
    {
        uint32_t header = buffer[0];
        if ((header & 0xFFFF0000u) == 0xD6000000u)
        {
            uint32_t version = header & 0xFFFFu;
            if (version < 0x12u)
            {
                // Q14: legacy version dispatch branches keep the unsigned version compare un-narrowed (matches out-of-line copy at 0x1428a56f0)
                if (version == 0x11u)
                    return 0;
                if (version == 0x10u)
                    return 0;
                return 0;
            }
        }
    }
    return buffer;
}

// src: reasoned (Umbra TomeLoader endian-swap, size check and legacy upgrade helper called by loadFromStream at 0x1428a5140, ordered before freeTome at 0x1428a3c60)
uint32_t* fixupTome(uint32_t* buffer, size_t size, void* allocator)
{
    (void)allocator;

    if (buffer)
    {
        uint32_t header = buffer[0];
        if ((header & 0xFFFF0000u) != 0xD6000000u &&
            (((header & 0xFFu) << 8) | ((header >> 8) & 0xFFu)) == 0xD600u)
        {
            uint32_t* words = buffer;
            for (size_t count = size >> 2; count != 0; --count)
            {
                uint32_t highBytes = (words[0] >> 16) | (words[0] & 0xFF0000u);
                uint32_t lowBytes = (words[0] << 16) | (words[0] & 0xFF00u);
                *words++ = (highBytes >> 8) | (lowBytes << 8);
            }
        }
    }

    uint32_t header = buffer[0];
    if (header != 0xBAADC0DEu && static_cast<int>(header & 0xFFFFu) > 1 && buffer[2] > size)
        return 0;

    uint32_t* upgraded = upgradeLegacyTome(buffer);
    return upgraded ? upgraded : buffer;
}
}
}   // namespace f4m_1428a3b80

// @f4 0x142b4f660
namespace ns_init_BSEyeCenterExtraData_Key {
class BSFixedString;

extern BSFixedString BSEyeCenterExtraData_Key;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSEyeCenterExtraData_Key();

// src: The initializer's string literal supplies the name.
void InitializeECEDFixedString()
{
    BSFixedString_ctor_char(&BSEyeCenterExtraData_Key, "ECED");
    atexit_atonexit(atexit_BSEyeCenterExtraData_Key);
}
}   // namespace ns_init_BSEyeCenterExtraData_Key

// @f4 0x142b4f690
namespace ns_init_BSEyeCenterExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSEyeCenterExtraData_ms_RTTI;
extern TypeInfo NiFloatsExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEyeCenterExtraData type by name.  src: STRING "BSEyeCenterExtraData"
void init_BSEyeCenterExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSEyeCenterExtraData_ms_RTTI, "BSEyeCenterExtraData", &NiFloatsExtraData_ms_RTTI);
}
}   // namespace ns_init_BSEyeCenterExtraData_ms_RTTI

// @f4 0x142c0b6d0
namespace ns_atexit_BSEyeCenterExtraData_Key {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSEyeCenterExtraData_Key;
void BSFixedString_dtor(void *object);

void atexit_BSEyeCenterExtraData_Key() { BSFixedString_dtor(&BSEyeCenterExtraData_Key); }
}   // namespace ns_atexit_BSEyeCenterExtraData_Key
