// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <cstdint>
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x14101f4e0
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f4f0
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f500
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f510
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f520
namespace ns_CombatCoverSearchDebugData_GetObjectType {
extern uint32_t CombatCoverSearchDebugData_GetClassType_local_static_guard, CombatCoverSearchDebugData_GetClassType_uiclassType;
extern const char str_CombatCoverSearchDebugData[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoverSearchDebugData; caches the registered type ID.
uint32_t CombatCoverSearchDebugData_GetObjectType() {
    if (!(CombatCoverSearchDebugData_GetClassType_local_static_guard & 1)) {
        CombatCoverSearchDebugData_GetClassType_local_static_guard |= 1;
        return CombatCoverSearchDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoverSearchDebugData);
    }
    return CombatCoverSearchDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatCoverSearchDebugData_GetObjectType

// @f4 0x14101f570
namespace ns_CombatPathT_GetPathDestination_CombatCoverUtilities {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

struct Actor
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatCoverUtilities(Actor* object, uint32_t typeID)
{
    uint32_t cachedTypeID = CombatPathDestinationNone_GetClassType_local_static_guard;
    if ((cachedTypeID & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard = cachedTypeID | 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown100;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoverUtilities

// @f4 0x14101f5e0
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
    extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
    extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
    uint32_t CombatObjectBase_GenerateClassType(const char* name);
}

struct Base {
    uint8_t unk00[0xc8];
};

struct Derived : Base {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationNone" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
Derived* Cast(void* obj, uint32_t typeId) {
    uint32_t guard = CombatPathDestinationNone_GetClassType_local_static_guard;
    uint32_t id;
    if (!(guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard = guard | 1;
        id = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = id;
    } else {
        id = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    return (id == typeId && obj) ? (Derived*)((uint8_t*)obj + 0xc8) : 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f650
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

struct Actor
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Actor* object, uint32_t typeId)
{
    uint32_t cachedTypeId;
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (cachedTypeId == typeId && object != NULL)
        return &object->unknown0a8;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f6c0
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct EmptyPathDestination
{
    // This query only needs the destination subobject's address.
};

struct PathRequest
{
    uint8_t requestHeader[0x70];
    EmptyPathDestination destination;
};

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

inline uint32_t GetDestinationType()
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        const uint32_t type = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = type;
        return type;
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

EmptyPathDestination* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(PathRequest* request, uint32_t type)
{
    if (GetDestinationType() == type && request)
        return &request->destination;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f730
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Actor
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(Actor* object, uint32_t typeId);

uint8_t* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Actor* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(object, typeId) == typeId && object != NULL)
        return &object->unknown0d0;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f770
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(void* a1);

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f7b0
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(void* a1);

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f7f0
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(void* a1);

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f830
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f840
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f850
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f890
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f8e0
namespace ns_CombatPathT_GetPathingRequest_CombatCoverUtilities {
// CombatPathT_GetPathingRequest_CombatCoverUtilities: qword getter at far offset 0xd0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetPathingRequest_CombatCoverUtilities(void* self) { return *(long long*)((char*)self + 0xd0); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoverUtilities

// @f4 0x14101f8f0
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f900
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f910
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f920
namespace ns_CombatPathRequest_GetRequest_CombatPathingGoalPolicyFindCover {
__int64 CombatPathRequest_GetRequest_CombatPathingGoalPolicyFindCover(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatPathingGoalPolicyFindCover

// @f4 0x14101f930
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover: qword getter at far offset 0xd0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* self) { return *(long long*)((char*)self + 0xd0); }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f940
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f950
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f960
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f970
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f980
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f990
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f9a0
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();

void CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x14101f9b0
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
struct SearchPolicy;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* type, const char* name, uint32_t seed, bool ignoreCase);

SearchPolicy* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindCover(void* search, uint32_t requestedType)
{
    const uint32_t flags = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    uint32_t policyType;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        uint32_t nameHash = 0;
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard = flags | 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&nameHash, "CombatPathingSearchPolicyStandard", 0, false);
        policyType = nameHash;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = policyType;
    }
    else
    {
        policyType = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }

    if (policyType == requestedType && search)
        return reinterpret_cast<SearchPolicy*>(static_cast<unsigned char*>(search) + 0x1e0);
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x14101fa30
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// the path request's data ahead of its search policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1e0];
};

// the search policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingSearchPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingSearchPolicy {
};

// src: reasoned name (returns the "CombatPathingSearchPolicyStandard" base when asked for that type id)
CombatPathingSearchPolicy* GetSearchPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = hash;
    }
    CombatPathingSearchPolicy* policy = 0;
    if (CombatPathingSearchPolicyStandard_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x14101fac0
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindCover {
void CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();

void CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindCover(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindCover

// @f4 0x14101fad0
namespace ns_CombatCoverLocation_HasCoverStance {
// Nothing in the executable names this function or the object it reads: no name covers the address and
// nothing anywhere refers to either, so both keep a placeholder built from the address.  The structure
// below is the read and nothing more - the code touches one dword at +0xa8 and writes nothing at all, so
// everything before that offset stays one opaque block rather than fields invented to fill it.
struct Holder
{
    unsigned char gap_00[0xa8];                 // +0x00: never looked at here
    unsigned int field_a8;                      // +0xa8: the only storage this function reaches
};

// Asks whether the stored value sits inside the closed range 2 through 5.  The value is read once and the
// question is then asked of it twice, at both ends; that single read is what the code does rather than two
// reads of the member, and it is why the value is held here.  The answer occupies one byte and every way
// through the function answers it the same way, so the whole job is the comparison.
//
// The bounds are left as the two ends of the range on purpose: the code reaches one subtraction and one
// unsigned comparison, which is where a compiler folds a two-ended question, and writing the subtraction
// out by hand instead - even at the same length - lands the load in a different register and subtracts the
// other way round.  Which side of the range the value comes from is not part of the question: read as a
// signed number the same two ends fold the same way, so nothing here says how the field was declared.
bool CombatCoverLocation_HasCoverStance(const Holder *self)
{
    unsigned int value = self->field_a8;

    return value >= 2 && value <= 5;
}
}   // namespace ns_CombatCoverLocation_HasCoverStance

// @f4 0x14101fae0
namespace ns_CombatEnterCoverPathController_HasEnteredCover {
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28;
    float value;
};

// src: reasoned - checks whether the record's float value is negative.
bool IsRecordValueNegative(const Record* record)
{
    return 0.0f > record->value;
}
}   // namespace ns_CombatEnterCoverPathController_HasEnteredCover

// @f4 0x14101faf0
namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 88-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 88);
}
}   // namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_InitialReserve

// @f4 0x14101fb30
namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_InitialReserve

// @f4 0x14101fb70
namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 24-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 24);
}
}   // namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_InitialReserve

// @f4 0x14101fdf0
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindCover {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

class CombatNavmeshSearch;
class CombatPathingRequest;

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatCoverSearch> spCoverSearch;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

template <class Goal, class Search>
class CombatPathingRequestGeneric;

// A smart pointer to an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class Unknown_SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_SmartPointer<CombatPathingRequest> spRequest;
};

// A path request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathRequestGeneric
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Goal GoalData;
    Search SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x14101fdf0
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindCover

// @f4 0x1410204f0
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindCover {
// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A 2D point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLockData;
class BSPathingAvoidNodeArray;
class IMovementParameters;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A place on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const Unknown_HeapArray<const BSNavmeshInfo*>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path ends.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    // Moves the goal; the client data of the old location stays.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        uint8_t uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The area a search stays in.  src: PC_PDB_2019 BSPathingSearchAreaRestrictions
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

// The restrictions of a search.  src: PC_PDB_2019 BSPathingRestrictions
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// The parameters of a search.  src: PC_PDB_2019 BSPathingSearchParameters
struct BSPathingSearchParameters {
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

// The actor a path is for.  src: PC_PDB_2019 BSPathingActorAttributes
struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData> spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown_SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown_SmallArray Actors;
    uint32_t uiFlags;
};

// How a path meanders.  src: PC_PDB_2019 MeanderSettingsData
struct MeanderSettingsData {
    int32_t eType;
    NiPoint2 AmplitudeRange;
    NiPoint2 WavelengthRange;
};

// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown_HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class Actor;
class BSPathingSolution;
class CombatPathingSearchArea;
class CombatNavmeshSearch;

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

// A combat request for a path.  src: PC_PDB_2019 CombatPathingRequest
class CombatPathingRequest : public BSPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatCoverSearch> spCoverSearch;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// A combat pathing request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathingRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x1410204f0
template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindCover

// @f4 0x141020570
namespace ns_CombatBlackboardMember_LoadObject_NiPointer {
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

struct RefCounted {
    void* vtable;
    long refCount;
};

extern "C" void CombatBlackboardMember_LoadObject_NiPointer(void* self, void* arg, RefCounted** slot)
{
    RefCounted* obj = static_cast<RefCounted*>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(arg));
    RefCounted* old = *slot;
    if (old != obj) {
        if (obj != nullptr) {
            _InterlockedIncrement(&obj->refCount);
        }
        *slot = obj;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = reinterpret_cast<void**>(old->vtable);
                typedef void (*ReleaseFunc)(RefCounted*);
                ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtbl[1]);
                release(old);
            }
        }
    }
}
}   // namespace ns_CombatBlackboardMember_LoadObject_NiPointer

// @f4 0x1410205c0
namespace ns_CombatBlackboardMember_MergeObjects_NiPointer {
class CombatBlackboardMemberBase;

class CombatCoverLocation;

template <class T0, class T1> class CombatBlackboardMember;

template <class T> class NiPointer;

// src: RTTI (slot 5 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>'s vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatBlackboardMember_MergeObjects_NiPointer(CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>* object)
{
}
}   // namespace ns_CombatBlackboardMember_MergeObjects_NiPointer

// @f4 0x1410205d0
namespace ns_CombatCoverLocation_QActive {
struct Obj {
    char m_pad_0x0[0xac];
    unsigned m_value;
};

unsigned CombatCoverLocation_QActive(Obj* self) { return (self->m_value >> 13) & 1; }
}   // namespace ns_CombatCoverLocation_QActive

// @f4 0x1410205e0
namespace ns_CombatCoverSearchData_QActor {
// CombatCoverSearchData_QActor: copy dword from arg1 to arg2, return arg2.
// src: reasoned â€” load/store/return-second shape (L42 companion).
int* CombatCoverSearchData_QActor(int* src, int* out) { *out = *src; return out; }
}   // namespace ns_CombatCoverSearchData_QActor

// @f4 0x1410205f0
namespace ns_CombatCoverSearchData_QActorAttackOffset {
struct CoverSearchWeights
{
    float distanceWeight;
    float directionWeight;
    float exposureWeight;
    float pathWeight;
    float obstacleWeight;
    float heightWeight;
    float reachabilityWeight;
    float fullCoverWeight;
    float partialCoverWeight;
};

float CombatCoverSearchData_QActorAttackOffset(const CoverSearchWeights* weights, uint32_t coverKind)
{
    if (coverKind == 6)
        return weights->fullCoverWeight;
    return weights->partialCoverWeight;
}
}   // namespace ns_CombatCoverSearchData_QActorAttackOffset

// @f4 0x141020610
namespace ns_CombatCoverSearchData_QActorRadius {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    float unk18;
};

float CombatCoverSearchData_QActorRadius(C* self)
{
    return self->unk18;
}
}   // namespace ns_CombatCoverSearchData_QActorRadius

// @f4 0x141020620
namespace ns_CombatCoverSearchData_QActorSpeed {
// Stand-in for the object this getter reads; only the field at 0x24 is known.
struct Unk {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    float unk24;
};

float CombatCoverSearchData_QActorSpeed(Unk* obj) {
    return obj->unk24;
}
}   // namespace ns_CombatCoverSearchData_QActorSpeed

// @f4 0x141020630
namespace ns_CombatCoverLocation_QActorStance {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    unsigned int unka8;
};

unsigned int CombatCoverLocation_QActorStance(C* self)
{
    return self->unka8;
}
}   // namespace ns_CombatCoverLocation_QActorStance

// @f4 0x141020640
namespace ns_BSTArray_QAllocSize_bhkCollisionQueryResultHandle {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize_bhkCollisionQueryResultHandle(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_QAllocSize_bhkCollisionQueryResultHandle

// @f4 0x141020650
namespace ns_CombatCoverLocation_QAttackLocation {
// CombatCoverLocation_QAttackLocation: returns address 0x8c into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* CombatCoverLocation_QAttackLocation(void* self) { return (char*)self + 0x8c; }
}   // namespace ns_CombatCoverLocation_QAttackLocation

// @f4 0x141020660
namespace ns_CombatCoverLocation_QAttackOffset {
// src: reasoned - float at offset 0xb4
float CombatCoverLocation_QAttackOffset(void* self)
{
    return *(float*)((char*)self + 0xb4);
}
}   // namespace ns_CombatCoverLocation_QAttackOffset

// @f4 0x141020670
namespace ns_CombatCoverData_QBothEdgesOpen {
// An object whose byte at +6 carries a two-bit state in its low bits.
struct StateBitsObject
{
	unsigned int unk00;
	unsigned short unk04;
	unsigned char m_flags;  // 06

	bool CombatCoverData_QBothEdgesOpen() const;
};

// True when both low state bits are set.
bool StateBitsObject::CombatCoverData_QBothEdgesOpen() const
{
	return (m_flags & 3) == 3;
}
}   // namespace ns_CombatCoverData_QBothEdgesOpen

// @f4 0x141020680
namespace ns_CombatCoverSearchData_QCanCrouch {
// An object with two byte counters at +0x2E and +0x2F (its earlier fields are not known here).
struct ByteCounterObject
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	int unk28;
	short unk2C;
	unsigned char m_limit;  // 2E
	unsigned char m_count;  // 2F

	bool CombatCoverSearchData_QCanCrouch() const;
};

// Whether the count at +0x2F is below the limit at +0x2E.
bool ByteCounterObject::CombatCoverSearchData_QCanCrouch() const
{
	return m_count < m_limit;
}
}   // namespace ns_CombatCoverSearchData_QCanCrouch

// @f4 0x141020690
namespace ns_CombatCoverEdgeSegment_QCenter {
struct Object;

struct Object
{
	char pad00[0x8];
	float f8;
	float fc;
};

float CombatCoverEdgeSegment_QCenter(Object* apThis)
{

	return (apThis->fc + apThis->f8) * 0.5f;
}
}   // namespace ns_CombatCoverEdgeSegment_QCenter

// @f4 0x1410206b0
namespace ns_BSNavmeshCoverEdge_QContinuous_CombatCoverUtilities {
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;

struct FlagsHolder {
    int unk00;
    uint32_t flags;
};

uint32_t BSNavmeshCoverEdge_QContinuous_CombatCoverUtilities(const FlagsHolder* holder)
{
    return (BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask | BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) & holder->flags;
}
}   // namespace ns_BSNavmeshCoverEdge_QContinuous_CombatCoverUtilities

// @f4 0x1410206c0
namespace ns_CombatCoverSearch_QCoverEdge {
// An 88-byte record held in an array by the owner below.
struct Record58
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
};

// An object whose array of 88-byte records starts at the pointer held at +0x88.
struct RecordArrayOwner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	Record58* m_records;  // 88

	Record58* CombatCoverSearch_QCoverEdge(unsigned int a_index);
};

// Returns the address of record a_index.
Record58* RecordArrayOwner::CombatCoverSearch_QCoverEdge(unsigned int a_index)
{
	return &m_records[a_index];
}
}   // namespace ns_CombatCoverSearch_QCoverEdge

// @f4 0x1410206d0
namespace ns_CombatCoverEdge_QCoverEdgeIndex {
// CombatCoverEdge_QCoverEdgeIndex: indexed word getter, table at 0x50.
// src: reasoned â€” unsigned index keeps zero-extend + scaled word load (L37).
unsigned short CombatCoverEdge_QCoverEdgeIndex(void* self, unsigned int index) {
    return *(unsigned short*)((char*)self + 0x50 + (size_t)index * 2);
}
}   // namespace ns_CombatCoverEdge_QCoverEdgeIndex

// @f4 0x1410206e0
namespace ns_CombatCoverEdgeLocation_QCoverEdgeIndex {
unsigned short CombatCoverEdgeLocation_QCoverEdgeIndex(const unsigned short* value)
{
    return *value;
}
}   // namespace ns_CombatCoverEdgeLocation_QCoverEdgeIndex

// @f4 0x1410206f0
namespace ns_CombatNavmeshCoverEdge_QCoverEdgeIndex {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint16_t unk34;
};

unsigned int CombatNavmeshCoverEdge_QCoverEdgeIndex(UnkObject* self) {
    return self->unk34;
}
}   // namespace ns_CombatNavmeshCoverEdge_QCoverEdgeIndex

// @f4 0x141020700
namespace ns_CombatCoverSearch_QCoverEdgeLocation {
// An object whose array of pointer-sized entries starts at the pointer held at +0xB8.
struct EntryArrayOwner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void** m_entries;  // B8

	void** CombatCoverSearch_QCoverEdgeLocation(unsigned int a_index);
};

// Returns the address of entry a_index.
void** EntryArrayOwner::CombatCoverSearch_QCoverEdgeLocation(unsigned int a_index)
{
	return &m_entries[a_index];
}
}   // namespace ns_CombatCoverSearch_QCoverEdgeLocation

// @f4 0x141020710
namespace ns_CombatCoverSearch_QCoverEdgeLocationCount {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    unsigned int unkc8;
};

unsigned int CombatCoverSearch_QCoverEdgeLocationCount(C* self)
{
    return self->unkc8;
}
}   // namespace ns_CombatCoverSearch_QCoverEdgeLocationCount

// @f4 0x141020720
namespace ns_CombatCoverSearch_QCoverEdgeSegment {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAtA0Stride18(const uint64_t* const* fields, uint32_t index) {
    return fields[20] + static_cast<size_t>(index) * 3;
}
}   // namespace ns_CombatCoverSearch_QCoverEdgeSegment

// @f4 0x141020740
namespace ns_CombatCoverEdgeLocation_QCoverEdgeSegmentIndex {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int CombatCoverEdgeLocation_QCoverEdgeSegmentIndex(UnkObject* self) {
    return self->unk02;
}
}   // namespace ns_CombatCoverEdgeLocation_QCoverEdgeSegmentIndex

// @f4 0x141020750
namespace ns_CombatNavmeshCoverEdge_QCoverKey {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int CombatNavmeshCoverEdge_QCoverKey(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_CombatNavmeshCoverEdge_QCoverKey

// @f4 0x141020760
namespace ns_CombatCoverEdgeLocation_QCoverOffset {
// The object whose float at 4 is read.
struct ScalarHolder
{
    uint32_t unk00;
    float value;
};

float CombatCoverEdgeLocation_QCoverOffset(ScalarHolder* self)
{
    return self->value;
}
}   // namespace ns_CombatCoverEdgeLocation_QCoverOffset

// @f4 0x141020770
namespace ns_CombatCoverData_QCoverType {
int CombatCoverData_QCoverType(int *value)
{
    return *value;
}
}   // namespace ns_CombatCoverData_QCoverType

// @f4 0x141020780
namespace ns_CombatCoverLocation_QCoverType {
enum COVER_TYPE { COVER_NONE = 0, COVER_A = 1, COVER_B = 2, COVER_C = 3, COVER_D = 4 };

struct CombatFlagsT
{
    unsigned int flags;
    bool IsSet(int bit) const { return (flags >> bit) & 1; }
};

struct CombatCoverEdgeSegment
{
    char pad[6];
    short sFlags;
    bool IsFlagSet(int bit) const { return ((unsigned int)sFlags >> bit) & 1; }
};

class CombatCoverLocation
{
public:
    COVER_TYPE QCoverType() const;
    bool QLeanCover() const { return Flags.IsSet(10) && CoverEdgeSegment.IsFlagSet(2); }
    bool QBlindCover() const { return Flags.IsSet(10) && !CoverEdgeSegment.IsFlagSet(2); }
    char pad00[0x68];
    CombatCoverEdgeSegment CoverEdgeSegment;
    char pad2[0xac - 0x68 - 8];
    CombatFlagsT Flags;
};

// src: PC_PDB_2019 0x141020780
COVER_TYPE CombatCoverLocation::QCoverType() const
{
    if (Flags.IsSet(1))
        return COVER_A;
    if (QLeanCover())
        return COVER_C;
    return QBlindCover() ? COVER_B : COVER_D;
}
}   // namespace ns_CombatCoverLocation_QCoverType

// @f4 0x1410207f0
namespace ns_CombatCoverSearchData_QCrouchCoverHeight {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint16_t unk2C;
    uint8_t unk2E;
    uint8_t unk2F;
};

unsigned int CombatCoverSearchData_QCrouchCoverHeight(UnkObject* self) {
    return self->unk2F;
}
}   // namespace ns_CombatCoverSearchData_QCrouchCoverHeight

// @f4 0x141020800
namespace ns_CombatCoverLocation_QCurrentCoverLocation {
struct MovementState {
    const NiPoint3* CombatCoverLocation_QCurrentCoverLocation() const;

    uint8_t unk00[0x80];
    NiPoint3 basePosition;
    NiPoint3 activePosition;
    uint8_t unk98[0x10];
    int32_t state;
};

// The position to use for the current state.
const NiPoint3* MovementState::CombatCoverLocation_QCurrentCoverLocation() const {
    switch (state) {
    case 2:
    case 3:
    case 4:
    case 5:
        return &activePosition;
    default:
        return &basePosition;
    }
}
}   // namespace ns_CombatCoverLocation_QCurrentCoverLocation

// @f4 0x141020820
namespace ns_CombatCoverSearch_QCurrentDistance {
// src: reasoned - float at offset 0x164
float CombatCoverSearch_QCurrentDistance(void* self)
{
    return *(float*)((char*)self + 0x164);
}
}   // namespace ns_CombatCoverSearch_QCurrentDistance

// @f4 0x141020830
namespace ns_CombatCoverSearch_QCurrentLocation {
// CombatCoverSearch_QCurrentLocation: returns address 0x158 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* CombatCoverSearch_QCurrentLocation(void* self) { return (char*)self + 0x158; }
}   // namespace ns_CombatCoverSearch_QCurrentLocation

// @f4 0x141020840
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
// CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel: qword getter at far offset 0x118.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(void* self) { return *(long long*)((char*)self + 0x118); }
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x141020850
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover {
// CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover: qword getter at far offset 0x118.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover(void* self) { return *(long long*)((char*)self + 0x118); }
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindCover

// @f4 0x141020860
namespace ns_CombatCoverEdge_QEdge {
void* CombatCoverEdge_QEdge(void* value)
{
    return value;
}
}   // namespace ns_CombatCoverEdge_QEdge

// @f4 0x141020870
namespace ns_CombatNavmeshCoverEdge_QEdge {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* CombatNavmeshCoverEdge_QEdge(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_CombatNavmeshCoverEdge_QEdge

// @f4 0x141020880
namespace ns_CoverSegment_QEndIndex {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0A;
};

unsigned int CoverSegment_QEndIndex(UnkObject* self) {
    return self->unk0A;
}
}   // namespace ns_CoverSegment_QEndIndex

// @f4 0x141020890
namespace ns_BSNavmeshCoverEdge_QExtendEdge {
extern const uint32_t BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK[];

class BSNavmeshCoverEdge
{
public:
    uint16_t usVertexArray[4];
    uint32_t uiData;

    unsigned int QExtendEdge(unsigned int auiDirection) const;
};

// src: PC_PDB_2019 0x141020890
unsigned int BSNavmeshCoverEdge::QExtendEdge(unsigned int auiDirection) const
{
    uint64_t index = auiDirection;
    uint32_t data = *(const uint32_t*)((const uint8_t*)this + 4);
    const uint8_t* table = (const uint8_t*)BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK;
    index += index;
    data &= *(const uint32_t*)(table + index * 8);
    uint32_t shift = *(const uint32_t*)(table + index * 8 + 12);
    return data >> shift;
}
}   // namespace ns_BSNavmeshCoverEdge_QExtendEdge

// @f4 0x1410208b0
namespace ns_CombatCoverData_QExtendEdge {
// Reasoned: bit 4 or bit 3 of the signed 16-bit flags at 0x06, chosen by the argument.
struct CombatCoverData_QExtendEdge_Object
{
    bool CombatCoverData_QExtendEdge(int32_t which) const;

    uint8_t unk00[6];
    int16_t flags; // 0x06
};

bool CombatCoverData_QExtendEdge_Object::CombatCoverData_QExtendEdge(int32_t which) const
{
    int32_t f = flags;
    if (which)
        return (((uint32_t)f >> 4) & 1) ? true : false;
    return (((uint32_t)f >> 3) & 1) ? true : false;
}
}   // namespace ns_CombatCoverData_QExtendEdge

// @f4 0x1410208e0
namespace ns_CombatCoverData_QFlags {
// Reasoned: whether all bits of the mask are set in the 16-bit flags at 0x06.
struct CombatCoverData_QFlags_Object
{
    bool CombatCoverData_QFlags(uint16_t mask) const;

    uint8_t  unk00[6];
    uint16_t flags; // 0x06
};

bool CombatCoverData_QFlags_Object::CombatCoverData_QFlags(uint16_t mask) const
{
    return (flags & mask) == mask;
}
}   // namespace ns_CombatCoverData_QFlags

// @f4 0x141020900
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
struct CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel_Base {


    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
};


void* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x141020910
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover {
struct CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel_Base {


    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
};


void* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindCover

// @f4 0x141020920
namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFindCover {
// CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFindCover: returns address 0x168 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFindCover(void* self) { return (char*)self + 0x168; }
}   // namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFindCover

// @f4 0x141020970
namespace ns_BSNavmeshCoverEdge_QHasLOS_uint {
struct BSNavmeshCoverEdge_QHasLOS_uint_Info
{
    uint32_t mask;
    uint8_t  unk04[0xc];
};

extern const BSNavmeshCoverEdge_QHasLOS_uint_Info BSNavmeshCoverEdgeBase_LOS_MASK[]; // 16-byte entries

// Reasoned: this object's flags (0x04) under the mask for entry i.
struct BSNavmeshCoverEdge_QHasLOS_uint_Object
{
    uint32_t BSNavmeshCoverEdge_QHasLOS_uint(uint32_t index) const;

    uint32_t unk00;
    uint32_t flags; // 0x04
};

uint32_t BSNavmeshCoverEdge_QHasLOS_uint_Object::BSNavmeshCoverEdge_QHasLOS_uint(uint32_t index) const
{
    return BSNavmeshCoverEdgeBase_LOS_MASK[index].mask & flags;
}
}   // namespace ns_BSNavmeshCoverEdge_QHasLOS_uint

// @f4 0x141020990
namespace ns_BSNavmeshCoverEdge_QHasLOS_CombatCoverUtilities {
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK_1_uiMask;

struct FlagsHolder {
    int unk00;
    uint32_t flags;
};

uint32_t BSNavmeshCoverEdge_QHasLOS_CombatCoverUtilities(const FlagsHolder* holder)
{
    return (BSNavmeshCoverEdgeBase_LOS_MASK_1_uiMask | BSNavmeshCoverEdgeBase_LOS_MASK) & holder->flags;
}
}   // namespace ns_BSNavmeshCoverEdge_QHasLOS_CombatCoverUtilities

// @f4 0x1410209a0
namespace ns_CombatCoverSearchData_QHighCoverHeight {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint8_t unk2C;
    uint8_t unk2D;
};

unsigned int CombatCoverSearchData_QHighCoverHeight(UnkObject* self) {
    return self->unk2D;
}
}   // namespace ns_CombatCoverSearchData_QHighCoverHeight

// @f4 0x1410209b0
namespace ns_BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_QInstance {
// BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_QInstance: reads a global pointer.
// src: reasoned â€” DAT_-bound global load.
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
void* BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_QInstance(void* self) { return BSTSingletonSDMBase_pinstanceS_CombatCoverMap; }
}   // namespace ns_BSTSingletonSDM_CombatCoverMap_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x1410209c0
namespace ns_BSTSingletonSDMBase_QInstance_CombatCoverMap {
// BSTSingletonSDMBase_QInstance_CombatCoverMap: reads a global pointer.
// src: reasoned â€” DAT_-bound global load.
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
void* BSTSingletonSDMBase_QInstance_CombatCoverMap(void* self) { return BSTSingletonSDMBase_pinstanceS_CombatCoverMap; }
}   // namespace ns_BSTSingletonSDMBase_QInstance_CombatCoverMap

// @f4 0x1410209d0
namespace ns_CombatCoverEdgeSegment_QLOSOffset {
// src: reasoned - indexed float at 0x10
float CombatCoverEdgeSegment_QLOSOffset(void* self, unsigned int index)
{
    return ((float*)((char*)self + 0x10))[index];
}
}   // namespace ns_CombatCoverEdgeSegment_QLOSOffset

// @f4 0x1410209e0
namespace ns_CombatCoverData_QLedgeCover {
// src: REASONED tests whether the leading 32-bit value is one.
bool IsLeadingValueOne(const uint32_t* value) {
    return *value == 1;
}
}   // namespace ns_CombatCoverData_QLedgeCover

// @f4 0x1410209f0
namespace ns_CombatCoverSearchData_QLowCoverHeight {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t unk2A;
};

unsigned int CombatCoverSearchData_QLowCoverHeight(UnkObject* self) {
    return self->unk2A;
}
}   // namespace ns_CombatCoverSearchData_QLowCoverHeight

// @f4 0x141020a00
namespace ns_CombatCoverSearchData_QLowNarrowCoverHeight {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t unk2A;
    uint8_t unk2B;
};

unsigned int CombatCoverSearchData_QLowNarrowCoverHeight(UnkObject* self) {
    return self->unk2B;
}
}   // namespace ns_CombatCoverSearchData_QLowNarrowCoverHeight

// @f4 0x141020a10
namespace ns_FixedStrings_QMantleDistance {
extern char FixedStrings_strMantleDistance;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QMantleDistance() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QMantleDistance() const
{
    return &FixedStrings_strMantleDistance;
}
}   // namespace ns_FixedStrings_QMantleDistance

// @f4 0x141020a20
namespace ns_FixedStrings_QMantleHeight {
extern char FixedStrings_strMantleHeight;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QMantleHeight() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QMantleHeight() const
{
    return &FixedStrings_strMantleHeight;
}
}   // namespace ns_FixedStrings_QMantleHeight

// @f4 0x141020a30
namespace ns_CombatCoverData_QMaxCoverHeight {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
};

unsigned int CombatCoverData_QMaxCoverHeight(UnkObject* self) {
    return self->unk05;
}
}   // namespace ns_CombatCoverData_QMaxCoverHeight

// @f4 0x141020a40
namespace ns_CoverHeightArray_QMaxHeight {
// CoverHeightArray_QMaxHeight: byte getter at far offset 0x211.
// src: reasoned â€” movzx via byte arithmetic (Q4).
unsigned char CoverHeightArray_QMaxHeight(void* self) { return *(unsigned char*)((char*)self + 0x211); }
}   // namespace ns_CoverHeightArray_QMaxHeight

// @f4 0x141020a50
namespace ns_CombatCoverSearchData_QMidCoverHeight {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint8_t unk2C;
};

unsigned int CombatCoverSearchData_QMidCoverHeight(UnkObject* self) {
    return self->unk2C;
}
}   // namespace ns_CombatCoverSearchData_QMidCoverHeight

// @f4 0x141020a60
namespace ns_CombatCoverData_QMinCoverHeight {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int CombatCoverData_QMinCoverHeight(UnkObject* self) {
    return self->unk04;
}
}   // namespace ns_CombatCoverData_QMinCoverHeight

// @f4 0x141020a70
namespace ns_CombatCoverSearchData_QMinCoverHeight {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int CombatCoverSearchData_QMinCoverHeight(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_CombatCoverSearchData_QMinCoverHeight

// @f4 0x141020a80
namespace ns_CoverHeightArray_QMinHeight {
// CoverHeightArray_QMinHeight: byte getter at far offset 0x210.
// src: reasoned â€” movzx via byte arithmetic (Q4).
unsigned char CoverHeightArray_QMinHeight(void* self) { return *(unsigned char*)((char*)self + 0x210); }
}   // namespace ns_CoverHeightArray_QMinHeight

// @f4 0x141020a90
namespace ns_CombatCoverLocation_QNarrowCover {
// An object with a signed 16-bit flag word at +0x6E (its earlier fields are not known here).
struct ShortFlagObject
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	int unk68;
	short unk6C;
	short m_flags;  // 6E

	unsigned int CombatCoverLocation_QNarrowCover() const;
};

// Bit 2 of the flag word, as 0 or 1.
unsigned int ShortFlagObject::CombatCoverLocation_QNarrowCover() const
{
	return (m_flags & 4u) >> 2;
}
}   // namespace ns_CombatCoverLocation_QNarrowCover

// @f4 0x141020aa0
namespace ns_CombatCoverEdge_QNavmesh {
__int64 CombatCoverEdge_QNavmesh(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatCoverEdge_QNavmesh

// @f4 0x141020ab0
namespace ns_CombatNavmeshCoverEdge_QNavmesh {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* CombatNavmeshCoverEdge_QNavmesh(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_CombatNavmeshCoverEdge_QNavmesh

// @f4 0x141020ac0
namespace ns_CombatCoverEdge_QNormal {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* CombatCoverEdge_QNormal(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_CombatCoverEdge_QNormal

// @f4 0x141020ad0
namespace ns_CombatCoverLocation_QPartialCover {
struct Obj {
    char m_pad_0x0[0xac];
    unsigned m_value;
};

unsigned CombatCoverLocation_QPartialCover(Obj* self) { return (self->m_value >> 10) & 1; }
}   // namespace ns_CombatCoverLocation_QPartialCover

// @f4 0x141020ae0
namespace ns_FixedStrings_QPartialCover {
extern char FixedStrings_strPartialCover;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QPartialCover() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QPartialCover() const
{
    return &FixedStrings_strPartialCover;
}
}   // namespace ns_FixedStrings_QPartialCover

// @f4 0x141020af0
namespace ns_CombatCoverLocation_QPartialExposedCover {
// Reasoned: whether flag bit 10 (0xac) is set and the 16-bit flag bit 2 (0x6e) is not set.
struct CombatCoverLocation_QPartialExposedCover_Object
{
    bool CombatCoverLocation_QPartialExposedCover() const;
    bool IsA() const { return a ? true : false; }
    bool IsB() const { return ((uint32_t)(int32_t)flags6e >> 2) & 1; }

    uint8_t  unk00[0x6e];
    int16_t  flags6e; // 0x6e
    uint8_t  unk70[0x3c];
    uint32_t unkacLow : 10;
    uint32_t a : 1;
    uint32_t unkacHigh : 21;
};

bool CombatCoverLocation_QPartialExposedCover_Object::CombatCoverLocation_QPartialExposedCover() const
{
    return IsA() && !IsB();
}
}   // namespace ns_CombatCoverLocation_QPartialExposedCover

// @f4 0x141020b10
namespace ns_CombatCoverLocation_QPartialNarrowCover {
// Reasoned: whether flag bit 10 (0xac) is set and the 16-bit flag bit 2 (0x6e) is set.
struct CombatCoverLocation_QPartialNarrowCover_Object
{
    bool CombatCoverLocation_QPartialNarrowCover() const;
    bool IsA() const { return a ? true : false; }
    bool IsB() const { return ((uint32_t)(int32_t)flags6e >> 2) & 1; }

    uint8_t  unk00[0x6e];
    int16_t  flags6e; // 0x6e
    uint8_t  unk70[0x3c];
    uint32_t unkacLow : 10;
    uint32_t a : 1;
    uint32_t unkacHigh : 21;
};

bool CombatCoverLocation_QPartialNarrowCover_Object::CombatCoverLocation_QPartialNarrowCover() const
{
    return IsA() && IsB();
}
}   // namespace ns_CombatCoverLocation_QPartialNarrowCover

// @f4 0x141020b30
namespace ns_CombatCoverSearch_QResultLock {
// CombatCoverSearch_QResultLock: returns address 0x16c into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* CombatCoverSearch_QResultLock(void* self) { return (char*)self + 0x16c; }
}   // namespace ns_CombatCoverSearch_QResultLock

// @f4 0x141020b40
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
extern "C" void* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(void* self)
{
    if (self != nullptr)
    {
        return (void*)((uint8_t*)self + 0x1e0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x141020b50
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindCover {
extern "C" void* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindCover(void* self)
{
    if (self != nullptr)
    {
        return (void*)((uint8_t*)self + 0x1e0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindCover

// @f4 0x141020b60
namespace ns_CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyFindCover {
// CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyFindCover: returns address 0x178 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyFindCover(void* self) { return (char*)self + 0x178; }
}   // namespace ns_CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyFindCover

// @f4 0x141020b70
namespace ns_CombatCoverSearchData_QSecondaryThreatArray {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58;
};

void* CombatCoverSearchData_QSecondaryThreatArray(UnkObject* self) {
    return &self->unk58;
}
}   // namespace ns_CombatCoverSearchData_QSecondaryThreatArray

// @f4 0x141020b80
namespace ns_CombatController_QStance {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
};
int CombatController_QStance(const UnknownRecord* record)
{
    return record->unk74;
}
}   // namespace ns_CombatController_QStance

// @f4 0x141020b90
namespace ns_CoverSegment_QStartIndex {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
};

unsigned int CoverSegment_QStartIndex(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_CoverSegment_QStartIndex

// @f4 0x141020ba0
namespace ns_CombatCoverSearchData_QThreatAimLocation {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* CombatCoverSearchData_QThreatAimLocation(UnkObject* self) {
    return &self->unk48;
}
}   // namespace ns_CombatCoverSearchData_QThreatAimLocation

// @f4 0x141020bb0
namespace ns_CombatCoverSearch_QTraversalFlags {
struct ContainerStruct
{
    uint8_t unk00[0x138];
    void* unk138;
};

struct DataStruct
{
    uint8_t unk00[0xdc];
    uint8_t unkdc;
};

extern "C" uint8_t CombatCoverSearch_QTraversalFlags(ContainerStruct* self)
{
    void* data_ptr = self->unk138;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unkdc;
    }

    return 1;
}
}   // namespace ns_CombatCoverSearch_QTraversalFlags

// @f4 0x141020bd0
namespace ns_CombatNavmeshSearchNode_QUserData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint16_t unk24;
};

unsigned int CombatNavmeshSearchNode_QUserData(UnkObject* self) {
    return self->unk24;
}
}   // namespace ns_CombatNavmeshSearchNode_QUserData

// @f4 0x141020be0
namespace ns_BSNavmeshCoverEdge_QVertex {
// src: REASONED loads a word at the given unsigned index.
uint16_t ReadIndexedWord(const uint16_t* words, uint32_t index) {
    return words[index];
}
}   // namespace ns_BSNavmeshCoverEdge_QVertex

// @f4 0x141020bf0
namespace ns_CombatCoverEdge_QVertex {
// A 12-byte element: three floats (a point).
struct Point3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08
};

// Returns the address of element a_index of a run of points that starts two elements in (after a 24-byte header).
Point3* CombatCoverEdge_QVertex(Point3* a_points, unsigned int a_index)
{
	return &a_points[a_index + 2ull];
}
}   // namespace ns_CombatCoverEdge_QVertex

// @f4 0x141020c00
namespace ns_CombatNavmeshCoverEdge_QVertex {
// A 12-byte element: three floats (a point).
struct Point3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08
};

// Returns the address of element a_index of a run of points.
Point3* CombatNavmeshCoverEdge_QVertex(Point3* a_points, unsigned int a_index)
{
	return &a_points[a_index];
}
}   // namespace ns_CombatNavmeshCoverEdge_QVertex

// @f4 0x141020c10
namespace ns_BSNavmeshCoverEdge_QVertexPosition {
// The scale the table's counters are converted with.  src: reasoned name
extern "C" float BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT;

// Converts one table counter to a scaled float.  src: reasoned name
float BSNavmeshCoverEdge_QVertexPosition(const unsigned short* aTable, unsigned int aIndex)
{
    return aTable[aIndex] * BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT;
}
}   // namespace ns_BSNavmeshCoverEdge_QVertexPosition

// @f4 0x141020c30
namespace ns_CombatCoverSearchData_QVeryLowCoverHeight {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t unk29;
};

unsigned int CombatCoverSearchData_QVeryLowCoverHeight(UnkObject* self) {
    return self->unk29;
}
}   // namespace ns_CombatCoverSearchData_QVeryLowCoverHeight

// @f4 0x141020c40
namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFindCover {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern "C" bool CombatPathManager_QueuePath(void*, void*, const SmartPtr& p);
bool CombatPathRequest_Queue_CombatPathingGoalPolicyFindCover(Ref** self, void* arg2) {
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, arg2, SmartPtr(*self));
}
}   // namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFindCover

// @f4 0x141020c90
namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 0xd0);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141020cf0
namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141020d50
namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141020db0
namespace ns_CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141020e10
namespace ns_BSPathingStream_Trait_BSNavmeshInfo_Read_CombatCoverUtilities {
struct Source
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual uint8_t unknown060(uint32_t* outValue);
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void* unknown010(uint32_t value);
};

extern Manager* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

uint8_t BSPathingStream_Trait_BSNavmeshInfo_Read_CombatCoverUtilities(Source* object, void** result)
{
    uint32_t value = 0;
    uint8_t success = object->unknown060(&value);
    if (value != 0)
    {
        *result = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->unknown010(value);
    }
    else
    {
        *result = NULL;
    }
    return success;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshInfo_Read_CombatCoverUtilities

// @f4 0x141020e80
namespace ns_BSPathingStream_Trait_BSNavmeshEdgeHandle_Read {
class DispatchInterface_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

uint8_t BSPathingStream_Trait_BSNavmeshEdgeHandle_Read(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    reinterpret_cast<DispatchInterface_20*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value4 = outputValue1;
    if (!(value4 == 0)) {
        const uint64_t value5 = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface_35*>(value5)->Invoke(value4);
        *reinterpret_cast<uint64_t*>(arg2) = callResult2;
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4e*>(arg1)->Invoke(arg2 + 0x8);
        const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface_5b*>(arg1)->Invoke(arg2 + 0x10);
        return 1;
    }
    *reinterpret_cast<uint64_t*>(arg2) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_4e*>(arg1)->Invoke(arg2 + 0x8);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_5b*>(arg1)->Invoke(arg2 + 0x10);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshEdgeHandle_Read

// @f4 0x141020ef0
namespace ns_BSPathingStream_Trait_BSNavmeshTriHandle_Read {
class DispatchInterface_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

uint8_t BSPathingStream_Trait_BSNavmeshTriHandle_Read(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    reinterpret_cast<DispatchInterface_20*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value4 = outputValue1;
    if (!(value4 == 0)) {
        const uint64_t value5 = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface_35*>(value5)->Invoke(value4);
        *reinterpret_cast<uint64_t*>(arg2) = callResult2;
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface_4e*>(arg1)->Invoke(arg2 + 0x8);
        return 1;
    }
    *reinterpret_cast<uint64_t*>(arg2) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_4e*>(arg1)->Invoke(arg2 + 0x8);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshTriHandle_Read

// @f4 0x141020fb0
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindCover {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindCover(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindCover

// @f4 0x1410210a0
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathingGoalPolicyFindCover(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021170
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatSharedPathT_CombatPathingGoalPolicyFindCover(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021240
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatCoveredPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021310
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x1410213e0
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover {
struct Object;

struct Member178_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x170];
	unsigned __int64 u170;
	Member178_Object k178;
};

void CombatPathingRequest_SaveGame();
void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingRequest_SaveGame();
	CombatObjectT_Save_CombatObject(auiArg1, apThis->u170);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k178, auiArg1);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindCover

// @f4 0x141021430
namespace ns_CombatBlackboardMember_SaveObject_NiPointer {
void CombatObjectT_Save_CombatObject(void* a_target, void* a_value);

// A callback whose first argument is not used: passes the target and the value read through the reference on to
// CombatObjectT_Save_CombatObject.
void CombatBlackboardMember_SaveObject_NiPointer(void* a_context, void* a_target, void* const& a_value)
{
	CombatObjectT_Save_CombatObject(a_target, a_value);
}
}   // namespace ns_CombatBlackboardMember_SaveObject_NiPointer

// @f4 0x141021440
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_e9b7368c(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_e9b7368c(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_e9b7368c(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch; // +0x08 (+0x1d8)
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
protected:
    bool StartSearch();
};

// src: PC_PDB_2019 0x141021440
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        if (StartSearch()) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x1410216f0
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_e9b7368c(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_e9b7368c(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_e9b7368c(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch; // +0x08 (+0x1d8)
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
protected:
    bool StartSearch();
};

// src: PC_PDB_2019 0x1410216f0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        if (StartSearch()) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x141021bf0
namespace ns_BSTArray_SetAllocSize_bhkCollisionQueryResultHandle {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_bhkCollisionQueryResultHandle(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_bhkCollisionQueryResultHandle(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_bhkCollisionQueryResultHandle

// @f4 0x141021d90
namespace ns_BSTArray_SetSize_EdgeData {
class CountedArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool BSTArray_SetSize_EdgeData(uint32_t count);
};
bool BSTArrayHeapAllocator_Allocate(CountedArray* self, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(CountedArray* self, uint32_t count, uint32_t oldCount,
                   uint32_t frontCount, uint32_t backCount, uint32_t itemSize);
bool CountedArray::BSTArray_SetSize_EdgeData(uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (this->data != nullptr)
            this->size = count;
    } else if (count == this->size) {
        ok = true;
    } else if (count > this->capacity) {
        if (this->capacity == 0)
            ok = BSTArrayHeapAllocator_Allocate(this, count, 0x24);
        else
            ok = BSTArrayHeapAllocator_Reallocate(this, count, this->size, 0, 0, 0x24);
    }
    if (ok)
        this->size = count;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_EdgeData

// @f4 0x141021e20
namespace ns_CombatPathT_SetupDestination_CombatCoverUtilities {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoverUtilities(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 256, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoverUtilities

// @f4 0x141021e30
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 200, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021e40
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 168, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021e50
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 112, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021e60
namespace ns_CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFindCover {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFindCover()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFindCover

// @f4 0x141021e70
namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
class CombatCoveredPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021e80
namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021e90
namespace ns_CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
class CombatCoveredPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

// src: RTTI (slot 24 of CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021ea0
namespace ns_CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindCover;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

// src: RTTI (slot 24 of CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141021eb0
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindCover {
extern "C" bool CombatPathingRequest_SetupSearch(void* self, void* a);
extern "C" void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindCover(void* sink);
extern "C" void* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(void* sink);

struct Cls {
    uint8_t unk00[0x168];
    void* unk_168;
    void* unk_170;
    void* unk_178;
    void* unk_180;
    void* unk_188;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindCover(Cls* self, void* sink)
{
    bool result = CombatPathingRequest_SetupSearch(self, sink);
    if (result) {
        void* p1 = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindCover(sink);
        if (p1 != nullptr) {
            *reinterpret_cast<void**>(p1) = self->unk_168;
            void* old = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p1) + 8);
            void* nw = self->unk_170;
            if (old != nw) {
                if (nw != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted*>(nw)->refCount);
                }
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p1) + 8) = nw;
                if (old != nullptr) {
                    if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(old)->refCount) == 0) {
                        void** vtbl = *reinterpret_cast<void***>(old);
                        reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
                    }
                }
            }
        }
        void* p2 = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(sink);
        if (p2 != nullptr) {
            *reinterpret_cast<void**>(p2) = self->unk_178;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p2) + 8) = self->unk_180;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p2) + 0x10) = self->unk_188;
        }
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindCover

// @f4 0x141022060
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141022070
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141022080
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141022090
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindCover(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x1410220a0
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Counted
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;           // 0x08
};

struct Slot
{
    char pad00[0x18];
    Counted* held;          // 0x18
};

struct Inner
{
    char pad00[0x130];
    Slot* slot;             // 0x130
};

class Checker
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool Check(void* owner);  // 0x48
};

struct Owner
{
    char pad00[0x118];
    void* flagged;                    // 0x118
    char pad120[0x170 - 0x120];
    Checker* checker;       // 0x170
    char pad178[0x1d8 - 0x178];
    Inner* inner;           // 0x1d8

    bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel();
};

//@@BODY
bool Owner::CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel()
{
    bool result = flagged != 0;
    if (!result && checker->Check(this))
    {
        Slot* s = inner->slot;
        if (s)
        {
            Counted* p = s->held;
            if (p)
            {
                s->held = 0;
                if (AtomicDecrement(&p->refCount) == 0)
                    p->DeleteThis();
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x141022130
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Counted
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;           // 0x08
};

struct Slot
{
    char pad00[0x18];
    Counted* held;          // 0x18
};

struct Inner
{
    char pad00[0x130];
    Slot* slot;             // 0x130
};

class Checker
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool Check(void* owner);  // 0x48
};

struct Owner
{
    char pad00[0x118];
    void* flagged;                    // 0x118
    char pad120[0x170 - 0x120];
    Checker* checker;       // 0x170
    char pad178[0x1d8 - 0x178];
    Inner* inner;           // 0x1d8

    bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard();
};

//@@BODY
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::StartSearch in the 2019 PC symbols; placeholder name kept (template: CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,CombatPathingSearchPolicyStandard>::StartSearch)
bool Owner::CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard()
{
    bool result = flagged != 0;
    if (!result && checker->Check(this))
    {
        Slot* s = inner->slot;
        if (s)
        {
            Counted* p = s->held;
            if (p)
            {
                s->held = 0;
                if (AtomicDecrement(&p->refCount) == 0)
                    p->DeleteThis();
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x141022200
namespace ns_CombatPathT_UpdateDestination_CombatCoverUtilities {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatCoverUtilities(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoverUtilities

// @f4 0x141022230
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141022260
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141022290
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x1410222c0
namespace ns_BSPathingStream_Trait_BSNavmeshInfo_Write {
// Reasoned: calls the virtual at 0x58 with the referenced value, or 0.
class BSPathingStream_Trait_BSNavmeshInfo_Write_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();    virtual void Set(uint32_t value); // 0x58

    void BSPathingStream_Trait_BSNavmeshInfo_Write(const uint32_t* value);
};

void BSPathingStream_Trait_BSNavmeshInfo_Write_Object::BSPathingStream_Trait_BSNavmeshInfo_Write(const uint32_t* value)
{
    uint32_t v = 0;
    if (value)
        v = *value;
    Set(v);
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshInfo_Write

// @f4 0x1410222e0
namespace ns_BSPathingStream_Trait_BSNavmeshEdgeHandle_Write {
// Output stream interface: 32-bit writes at slot 5, 16-bit writes at slot 6, identifier writes at slot 11.
class SaveStream
{
public:
    virtual ~SaveStream();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void WriteUInt32(uint32_t value);
    virtual void WriteUInt16(uint16_t value);
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void WriteID(uint32_t id);
};

// Object whose identifier is its first field.
struct Identified
{
    uint32_t id;
};

// A saved record: referenced object, a 16-bit kind and a 32-bit value.
struct SavedRecord
{
    Identified* object;
    uint16_t kind;   // 0x08
    uint8_t pad0a[6];
    uint32_t value;  // 0x10
};

// Writes the record: the object's identifier (zero when none), the kind, then the value.
bool BSPathingStream_Trait_BSNavmeshEdgeHandle_Write(SaveStream* stream, const SavedRecord* record)
{
    Identified* object = record->object;
    uint32_t id = 0;
    if (object)
        id = object->id;
    stream->WriteID(id);
    stream->WriteUInt16(record->kind);
    stream->WriteUInt32(record->value);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshEdgeHandle_Write

// @f4 0x141022330
namespace ns_BSPathingStream_Trait_BSNavmeshTriHandle_Write {
struct Cls {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30(uint16_t value);
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58(uint32_t value);
};

struct Param {
    uint32_t* ptr;
    uint16_t value;
};

extern "C" bool BSPathingStream_Trait_BSNavmeshTriHandle_Write(Cls* self, Param* param)
{
    uint32_t* p = param->ptr;
    uint32_t value = 0;
    if (p != nullptr) {
        value = *p;
    }
    self->vf58(value);
    self->vf30(param->value);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshTriHandle_Write

// @f4 0x142ab7db0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities

// @f4 0x142ab7de0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatCoverUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatCoverUtilities()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatCoverUtilities

// @f4 0x142ab7df0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities

// @f4 0x142ab7e00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities

// @f4 0x142ab7e10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities

// @f4 0x142ab7e20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities

// @f4 0x142ab7e30
namespace ns_init_CombatCurrentCoverLocationKey {
extern char str_CombatCurrentCoverLocation;

struct KeyObject {
    void* vtable;
};

extern KeyObject CombatCurrentCoverLocationKey;
extern char CombatBlackboardKey_NiPointer_CombatCoverLocation_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatCurrentCoverLocationKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatCurrentCoverLocationKey() {
    CombatBlackboardMemberBase_ctor(&CombatCurrentCoverLocationKey, &str_CombatCurrentCoverLocation);
    CombatCurrentCoverLocationKey.vtable = &CombatBlackboardKey_NiPointer_CombatCoverLocation_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatCurrentCoverLocationKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatCurrentCoverLocationKey);
}
}   // namespace ns_init_CombatCurrentCoverLocationKey

// @f4 0x142ab7eb0
namespace ns_init_DEG_15_CombatCoverUtilities {
extern float DEG_1_CombatCoverUtilities;
extern float DEG_15_CombatCoverUtilities;

// Derives one global setting from another at startup.
void init_DEG_15_CombatCoverUtilities()
{
    DEG_15_CombatCoverUtilities = DEG_1_CombatCoverUtilities * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatCoverUtilities

// @f4 0x142ab7ed0
namespace ns_init_DEG_180_CombatCoverUtilities {
extern float DEG_1_CombatCoverUtilities;
extern float DEG_180_CombatCoverUtilities;

// Derives one global setting from another at startup.
void init_DEG_180_CombatCoverUtilities()
{
    DEG_180_CombatCoverUtilities = DEG_1_CombatCoverUtilities * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatCoverUtilities

// @f4 0x142ab7ef0
namespace ns_init_DEG_1_CombatCoverUtilities {
extern float DEG_TO_RAD_CombatCoverUtilities;
extern float DEG_1_CombatCoverUtilities;

void init_DEG_1_CombatCoverUtilities()
{
    DEG_1_CombatCoverUtilities = DEG_TO_RAD_CombatCoverUtilities;
}
}   // namespace ns_init_DEG_1_CombatCoverUtilities

// @f4 0x142ab7f10
namespace ns_init_DEG_30_CombatCoverUtilities {
extern float DEG_1_CombatCoverUtilities;
extern float DEG_30_CombatCoverUtilities;

// Derives one global setting from another at startup.
void init_DEG_30_CombatCoverUtilities()
{
    DEG_30_CombatCoverUtilities = DEG_1_CombatCoverUtilities * 30.0f;
}
}   // namespace ns_init_DEG_30_CombatCoverUtilities

// @f4 0x142ab7f30
namespace ns_init_DEG_90_CombatCoverUtilities {
extern float DEG_1_CombatCoverUtilities;
extern float DEG_90_CombatCoverUtilities;

// Derives one global setting from another at startup.
void init_DEG_90_CombatCoverUtilities()
{
    DEG_90_CombatCoverUtilities = DEG_1_CombatCoverUtilities * 90.0f;
}
}   // namespace ns_init_DEG_90_CombatCoverUtilities

// @f4 0x142ab7f50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatCoverUtilities {
extern unsigned char EmptyIdentifierSC_CombatCoverUtilities[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatCoverUtilities()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatCoverUtilities, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatCoverUtilities

// @f4 0x142ab7f60
namespace ns_init_autoRegisterCombatPathingRequestFindCover {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindCover(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindCover(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindCover(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestFindCover();

extern StaticSlot autoRegisterCombatPathingRequestFindCover;
extern StaticSlot autoRegisterCombatPathingRequestFindCover_at_8;
extern StaticSlot autoRegisterCombatPathingRequestFindCover_at_10;
extern StaticSlot autoRegisterCombatPathingRequestFindCover_at_18;
extern StaticSlot autoRegisterCombatPathingRequestFindCover_at_20;
extern StaticSlot autoRegisterCombatPathingRequestFindCover_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_13;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_14;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover_CombatCoveredPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_15;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_16;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFindCover() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindCover(&autoRegisterCombatPathingRequestFindCover, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindCover(&autoRegisterCombatPathingRequestFindCover_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindCover());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindCover(&autoRegisterCombatPathingRequestFindCover_at_10);
    autoRegisterCombatPathingRequestFindCover.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_13;
    autoRegisterCombatPathingRequestFindCover_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_14;
    autoRegisterCombatPathingRequestFindCover_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover_CombatPath;
    autoRegisterCombatPathingRequestFindCover_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindCover_CombatCoveredPath;
    autoRegisterCombatPathingRequestFindCover_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_15;
    autoRegisterCombatPathingRequestFindCover_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_16;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestFindCover);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestFindCover

// @f4 0x142ab8000
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatCoverUtilities {
extern float fHk2BSScaleSC_CombatCoverUtilities;
extern float fBS2HkScaleSC_CombatCoverUtilities;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatCoverUtilities()
{
    fBS2HkScaleSC_CombatCoverUtilities = 1.0f / fHk2BSScaleSC_CombatCoverUtilities;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatCoverUtilities

// @f4 0x142ab8020
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatCoverUtilities {
extern float DEG_15_CombatCoverUtilities;
extern float fMaxAngleToConsiderForwardC_CombatCoverUtilities;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatCoverUtilities()
{
    fMaxAngleToConsiderForwardC_CombatCoverUtilities = DEG_15_CombatCoverUtilities;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatCoverUtilities

// @f4 0x142ab8040
namespace ns_init_Movement_Constants_fSmallAngleS_CombatCoverUtilities {
extern float DEG_1_CombatCoverUtilities;
extern float fSmallAngleS_CombatCoverUtilities;

void init_Movement_Constants_fSmallAngleS_CombatCoverUtilities()
{
    fSmallAngleS_CombatCoverUtilities = DEG_1_CombatCoverUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatCoverUtilities

// @f4 0x142ab8060
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatCoverUtilities {
extern float DEG_1_CombatCoverUtilities;
extern float fSmallAngleSpeedS_CombatCoverUtilities;

void init_Movement_Constants_fSmallAngleSpeedS_CombatCoverUtilities()
{
    fSmallAngleSpeedS_CombatCoverUtilities = DEG_1_CombatCoverUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatCoverUtilities

// @f4 0x142ab8080
namespace ns_init_registerCombatCoverLocation {
struct GlobalObject;
extern GlobalObject registerCombatCoverLocation;
void AutoRegisterCombatObject_CombatCoverLocation_ctor(GlobalObject* object);
void atexit_registerCombatCoverLocation();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatCoverLocation()
{
    AutoRegisterCombatObject_CombatCoverLocation_ctor(&registerCombatCoverLocation);
    return atexit_atonexit(atexit_registerCombatCoverLocation);
}
}   // namespace ns_init_registerCombatCoverLocation

// @f4 0x142ab80a0
namespace ns_init_registerCombatCoverSearch {
struct GlobalObject;
extern GlobalObject registerCombatCoverSearch;
void AutoRegisterCombatObject_CombatCoverSearch_ctor(GlobalObject* object);
void atexit_registerCombatCoverSearch();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatCoverSearch()
{
    AutoRegisterCombatObject_CombatCoverSearch_ctor(&registerCombatCoverSearch);
    return atexit_atonexit(atexit_registerCombatCoverSearch);
}
}   // namespace ns_init_registerCombatCoverSearch

// @f4 0x142ab80c0
namespace ns_init_registerCombatCoverSearchDebugData {
struct GlobalObject;
extern GlobalObject registerCombatCoverSearchDebugData;
void AutoRegisterCombatObject_CombatCoverSearchDebugData_ctor(GlobalObject* object);
void atexit_registerCombatCoverSearchDebugData();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatCoverSearchDebugData()
{
    AutoRegisterCombatObject_CombatCoverSearchDebugData_ctor(&registerCombatCoverSearchDebugData);
    return atexit_atonexit(atexit_registerCombatCoverSearchDebugData);
}
}   // namespace ns_init_registerCombatCoverSearchDebugData

// @f4 0x142ab80e0
namespace ns_init_registerCombatCoverSearchResult {
struct GlobalObject;
extern GlobalObject registerCombatCoverSearchResult;
void AutoRegisterCombatObject_CombatCoverSearchResult_ctor(GlobalObject* object);
void atexit_registerCombatCoverSearchResult();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatCoverSearchResult()
{
    AutoRegisterCombatObject_CombatCoverSearchResult_ctor(&registerCombatCoverSearchResult);
    return atexit_atonexit(atexit_registerCombatCoverSearchResult);
}
}   // namespace ns_init_registerCombatCoverSearchResult

// @f4 0x142ab8100
namespace ns_init_registerCombatEnterCoverPathController {
struct GlobalObject;
extern GlobalObject registerCombatEnterCoverPathController;
void AutoRegisterCombatObject_CombatEnterCoverPathController_ctor(GlobalObject* object);
void atexit_registerCombatEnterCoverPathController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatEnterCoverPathController()
{
    AutoRegisterCombatObject_CombatEnterCoverPathController_ctor(&registerCombatEnterCoverPathController);
    return atexit_atonexit(atexit_registerCombatEnterCoverPathController);
}
}   // namespace ns_init_registerCombatEnterCoverPathController

// @f4 0x142ab8120
namespace ns_init_registerCombatMantlePathController {
struct GlobalObject;
extern GlobalObject registerCombatMantlePathController;
void AutoRegisterCombatObject_CombatMantlePathController_ctor(GlobalObject* object);
void atexit_registerCombatMantlePathController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMantlePathController()
{
    AutoRegisterCombatObject_CombatMantlePathController_ctor(&registerCombatMantlePathController);
    return atexit_atonexit(atexit_registerCombatMantlePathController);
}
}   // namespace ns_init_registerCombatMantlePathController

// @f4 0x142ab8140
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatCoverUtilities {
extern float fBS2HkScaleSC_CombatCoverUtilities;
extern float vBS2HkScaleSC_CombatCoverUtilities;
extern float vBS2HkScaleSC_m128_f32_1_CombatCoverUtilities;
extern float vBS2HkScaleSC_m128_f32_2_CombatCoverUtilities;

void init_bhkConvert_vBS2HkScaleSC_CombatCoverUtilities()
{
	vBS2HkScaleSC_CombatCoverUtilities = fBS2HkScaleSC_CombatCoverUtilities;
	vBS2HkScaleSC_m128_f32_1_CombatCoverUtilities = fBS2HkScaleSC_CombatCoverUtilities;
	vBS2HkScaleSC_m128_f32_2_CombatCoverUtilities = fBS2HkScaleSC_CombatCoverUtilities;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatCoverUtilities

// @f4 0x142ab8170
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatCoverUtilities {
extern float fHk2BSScaleSC_CombatCoverUtilities;
extern float vHk2BSScaleSC_CombatCoverUtilities;
extern float vHk2BSScaleSC_m128_f32_1_CombatCoverUtilities;
extern float vHk2BSScaleSC_m128_f32_2_CombatCoverUtilities;

void init_bhkConvert_vHk2BSScaleSC_CombatCoverUtilities()
{
	vHk2BSScaleSC_CombatCoverUtilities = fHk2BSScaleSC_CombatCoverUtilities;
	vHk2BSScaleSC_m128_f32_1_CombatCoverUtilities = fHk2BSScaleSC_CombatCoverUtilities;
	vHk2BSScaleSC_m128_f32_2_CombatCoverUtilities = fHk2BSScaleSC_CombatCoverUtilities;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatCoverUtilities

// @f4 0x142bea030
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities {
class HandleObject
{
public:
    virtual void ReleaseResources();
    virtual void DeleteThis();

    volatile long referenceFlags;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t slotState;
};

static const int32_t handleCount = 0x200000;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[handleCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities()
{
    int32_t remaining = handleCount - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + handleCount;
    do
    {
        HandleObject* object = (--entry)->object;
        if (object && !(_InterlockedDecrement(&object->referenceFlags) & 0x3ff))
        {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverUtilities

// @f4 0x142bea090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverUtilities

// @f4 0x142bea0a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverUtilities

// @f4 0x142bea0b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatCoverUtilities

// @f4 0x142bea0c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverUtilities

// @f4 0x142bea0d0
namespace ns_atexit_CombatCurrentCoverLocationKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatCurrentCoverLocationKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatCurrentCoverLocationKey() { CombatBlackboardMemberBase_dtor(&CombatCurrentCoverLocationKey); }
}   // namespace ns_atexit_CombatCurrentCoverLocationKey

// @f4 0x142bea0e0
namespace ns_atexit_autoRegisterCombatPathingRequestFindCover {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestFindCover;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestFindCover()
{
    autoRegisterCombatPathingRequestFindCover.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestFindCover

// @f4 0x142bea120
namespace ns_atexit_registerCombatCoverLocation {
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
};
extern CreatorRegistrations registerCombatCoverLocation;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_registerCombatCoverLocation()
{
    registerCombatCoverLocation.~CreatorRegistrations();
}
}   // namespace ns_atexit_registerCombatCoverLocation

// @f4 0x142bea130
namespace ns_atexit_registerCombatCoverSearch {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatCoverSearch;

void atexit_registerCombatCoverSearch()
{
    registerCombatCoverSearch = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatCoverSearch

// @f4 0x142bea140
namespace ns_atexit_registerCombatCoverSearchDebugData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatCoverSearchDebugData;

void atexit_registerCombatCoverSearchDebugData()
{
    registerCombatCoverSearchDebugData = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatCoverSearchDebugData

// @f4 0x142bea150
namespace ns_atexit_registerCombatCoverSearchResult {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatCoverSearchResult;

void atexit_registerCombatCoverSearchResult()
{
    registerCombatCoverSearchResult = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatCoverSearchResult

// @f4 0x142bea160
namespace ns_atexit_registerCombatEnterCoverPathController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatEnterCoverPathController;

void atexit_registerCombatEnterCoverPathController()
{
    registerCombatEnterCoverPathController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatEnterCoverPathController

// @f4 0x142bea170
namespace ns_atexit_registerCombatMantlePathController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatMantlePathController;

void atexit_registerCombatMantlePathController()
{
    registerCombatMantlePathController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatMantlePathController
