// Functions of game/ai/combat/CombatBehaviorFlee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <float.h>
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14114b540
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlee {
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

struct CombatPathDestinationNone {
    uint32_t unk00;
};

struct CombatPathWithNoDestination {
    void* vtable;
    uint8_t pathData[0x100];
    CombatPathDestinationNone destination;
};

inline uint32_t GetCombatPathDestinationNoneNameID()
{
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// src: STRING "CombatPathDestinationNone" (returns the destination part when the requested type id matches)
CombatPathDestinationNone* CombatPathDestinationNone_QueryDestination(CombatPathWithNoDestination* path, uint32_t typeId)
{
    if (GetCombatPathDestinationNoneNameID() == typeId && path)
        return &path->destination;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlee

// @f4 0x14114b5b0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlee_2 {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorFlee(void* a1, int a2)
{
    int& flag = CombatPathDestinationNone_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationNone_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlee_2

// @f4 0x14114b620
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlee_3 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_532[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatBehaviorFlee_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_532);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlee_3

// @f4 0x14114b690
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlee_4 {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;

int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorFlee_3(void* a1, int a2)
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard = CombatPathDestinationNone_GetClassType_local_static_guard | 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }

    if (CombatPathDestinationNone_GetClassType_uiclassType != a2 || a1 == nullptr)
    {
        return nullptr;
    }

    return reinterpret_cast<uint8_t*>(a1) + 0x78;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlee_4

// @f4 0x14114b700
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlee {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* CombatPathT_GetPathRequest_CombatBehaviorFlee(SomeObject* object, uint32_t kind)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlee

// @f4 0x14114b740
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlee_2 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorFlee_2(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlee_2

// @f4 0x14114b780
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlee_3 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorFlee_3(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlee_3

// @f4 0x14114b7c0
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlee_4 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorFlee_4(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlee_4

// @f4 0x14114b800
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlee {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorFlee(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlee

// @f4 0x14114b810
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlee_2 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorFlee_2(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlee_2

// @f4 0x14114b820
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlee_3 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorFlee_3() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlee_3

// @f4 0x14114b860
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlee_4 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorFlee_4() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlee_4

// @f4 0x14114b8b0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlee {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorFlee(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlee

// @f4 0x14114b8c0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlee_2 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorFlee_2(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlee_2

// @f4 0x14114b8d0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlee_3 {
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

void* CombatPathT_GetPathingRequest_CombatBehaviorFlee_3(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlee_3

// @f4 0x14114b8e0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlee_4 {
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

void* CombatPathT_GetPathingRequest_CombatBehaviorFlee_4(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlee_4

// @f4 0x14114b8f0
namespace ns_CombatPathRequest_GetRequest_CombatBehaviorFlee {
__int64 CombatPathRequest_GetRequest_CombatBehaviorFlee(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatBehaviorFlee

// @f4 0x14114b900
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlee {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatBehaviorFlee(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlee

// @f4 0x14114b910
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlee_2 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatBehaviorFlee_2(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlee_2

// @f4 0x14114b920
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlee_3 {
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

void* CombatPathT_GetRequest_CombatBehaviorFlee_3(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlee_3

// @f4 0x14114b930
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlee_4 {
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

void* CombatPathT_GetRequest_CombatBehaviorFlee_4(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlee_4

// @f4 0x14114b940
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlee {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee();

void CombatPathT_GetRequestType_CombatBehaviorFlee(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlee

// @f4 0x14114b950
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlee_2 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee();

void CombatPathT_GetRequestType_CombatBehaviorFlee_2(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlee_2

// @f4 0x14114b960
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlee_3 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee();

void CombatPathT_GetRequestType_CombatBehaviorFlee_3(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlee_3

// @f4 0x14114b970
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlee_4 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee();

void CombatPathT_GetRequestType_CombatBehaviorFlee_4(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlee();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlee_4

// @f4 0x14114b980
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlee {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_537[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlee(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_537, 0, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlee

// @f4 0x14114ba00
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlee_2 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_537[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlee_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_537, 0, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlee_2

// @f4 0x14114ba80
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFlee {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_18;
extern unsigned char CombatBehaviorTreeConditionalNode_type_18[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFlee()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_18 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_18 = CombatBehaviorTreeConditionalNode_local_static_guard_18 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_18, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee);
    }
    return CombatBehaviorTreeConditionalNode_type_18;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFlee

// @f4 0x14114bae0
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFlee_2 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_20;
extern unsigned char CombatBehaviorTreeConditionalNode_type_20[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee_2();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFlee_2()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_20 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_20 = CombatBehaviorTreeConditionalNode_local_static_guard_20 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_20, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee_2);
    }
    return CombatBehaviorTreeConditionalNode_type_20;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFlee_2

// @f4 0x14114bb40
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFlee_3 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_19;
extern unsigned char CombatBehaviorTreeConditionalNode_type_19[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee_3();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFlee_3()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_19 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_19 = CombatBehaviorTreeConditionalNode_local_static_guard_19 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_19, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee_3);
    }
    return CombatBehaviorTreeConditionalNode_type_19;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFlee_3

// @f4 0x14114bba0
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorFlee {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_4;
extern FixedString CombatBehaviorTreeNodeEvaluateFunction_type_4;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee();

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorFlee()
{
    if (!(CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_4 & 1))
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_4 |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeEvaluateFunction_type_4, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee);
    }
    return &CombatBehaviorTreeNodeEvaluateFunction_type_4;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorFlee

// @f4 0x14114bc00
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorFlee_2 {
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_6;   // the registered node's storage
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_6;             // registration-state flags (bit 0 = registered)
extern unsigned char atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee_2;   // argument block passed to the registrar
// The game's existing string literal "CombatBehaviorTreeNodeEvaluateFunction"
// (its .rdata copy; referenced instead of emitting a duplicate).  src: the string content
extern unsigned char string_529;

// Placeholder callees (Q9 debt): bound by address, signatures inferred from the call sites.
extern void BSFixedString_ctor_char(unsigned char* out, const char* name);
extern int atexit_atonexit(void* arg);

void* CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorFlee_2()
{
    int flags = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_6;
    unsigned char* result;
    if ((flags & 1) != 0) {
        result = &CombatBehaviorTreeNodeEvaluateFunction_type_6;
    } else {
        flags |= 1;
        result = &CombatBehaviorTreeNodeEvaluateFunction_type_6;
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_6 = flags;
        BSFixedString_ctor_char(result, (const char*)&string_529);
        atexit_atonexit(&atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee_2);
    }
    return result;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorFlee_2

// @f4 0x14114bc60
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorFlee_3 {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_5;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_5[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee_3();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorFlee_3()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_5 & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_5 = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_5 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_5, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee_3);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_5;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorFlee_3

// @f4 0x14114bcc0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFlee {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_87;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_69[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFlee()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_87 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_87 = CombatBehaviorTreeNodeObjectBase_local_static_guard_87 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_69, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee);
    }
    return CombatBehaviorTreeNodeObjectBase_type_69;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFlee

// @f4 0x14114bd20
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_85;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_68[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_2();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_85 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_85 = CombatBehaviorTreeNodeObjectBase_local_static_guard_85 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_68, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_68;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_GetType

// @f4 0x14114bd80
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetType {
struct NodeName
{
    uint64_t storage;
};

extern NodeName CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_83; // initialisation flags of the function-local name object

void BSFixedString_ctor_char(NodeName* name, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_3();

NodeName* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_83 & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_83 |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_3);
    }
    return &CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetType

// @f4 0x14114bde0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_81;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_65[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_4();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_81 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_81 = CombatBehaviorTreeNodeObjectBase_local_static_guard_81 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_65, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_4);
    }
    return CombatBehaviorTreeNodeObjectBase_type_65;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_GetType

// @f4 0x14114be40
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_80;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_64[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_5();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_80 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_80 = CombatBehaviorTreeNodeObjectBase_local_static_guard_80 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_64, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_5);
    }
    return CombatBehaviorTreeNodeObjectBase_type_64;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_GetType

// @f4 0x14114bea0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_82;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_66[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_6();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_82 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_82 = CombatBehaviorTreeNodeObjectBase_local_static_guard_82 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_66, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_6);
    }
    return CombatBehaviorTreeNodeObjectBase_type_66;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_GetType

// @f4 0x14114bf00
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_89;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_71[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_7();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_89 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_89 = CombatBehaviorTreeNodeObjectBase_local_static_guard_89 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_71, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_7);
    }
    return CombatBehaviorTreeNodeObjectBase_type_71;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_GetType

// @f4 0x14114bf60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_86;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_8();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_86 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_86 = CombatBehaviorTreeNodeObjectBase_local_static_guard_86 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_8);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetType

// @f4 0x14114bfc0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_88;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_70[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_9();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_88 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_88 = CombatBehaviorTreeNodeObjectBase_local_static_guard_88 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_70, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_9);
    }
    return CombatBehaviorTreeNodeObjectBase_type_70;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_GetType

// @f4 0x14114c020
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_79;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_10();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_79 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_79 = CombatBehaviorTreeNodeObjectBase_local_static_guard_79 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_10);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetType

// @f4 0x14114c080
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_84;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_67[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_11();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_84 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_84 = CombatBehaviorTreeNodeObjectBase_local_static_guard_84 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_67, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_11);
    }
    return CombatBehaviorTreeNodeObjectBase_type_67;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_GetType

// @f4 0x14114c0e0
namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorFlee {
void CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlee();

void CombatPathingRequestGeneric_GetType_CombatBehaviorFlee(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlee();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorFlee

// @f4 0x14114c0f0
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlee {
// A node popped from the search's open list; its location starts at 0x08.
struct SearchNode
{
    uint64_t header;
    uint8_t location[1];  // 0x08
};

// Combat navmesh search (CombatNavmeshSearchT<flee goal, tunnel search policy>).
struct FleeNavmeshSearch
{
    uint8_t pad000[0x1c0];
    SearchNode* goalNode;     // 0x1c0
    uint8_t pad1c8[8];
    uint8_t goalPolicy[8];    // 0x1d0

    bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlee(SearchNode* node);
};

uint8_t CombatPathingGoalPolicyFlee_IsGoal(void* goalPolicy, void* location);
void CombatNavmeshSearch_AddWaypoint(FleeNavmeshSearch* search, SearchNode* node);
void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(FleeNavmeshSearch* search);

// Evaluates a node against the goal: 5 = expand it, 2 = it is the goal; returns whether the search is finished.
bool FleeNavmeshSearch::CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlee(SearchNode* node)
{
    int result = CombatPathingGoalPolicyFlee_IsGoal(goalPolicy, node->location);
    if (result == 5)
    {
        CombatNavmeshSearch_AddWaypoint(this, node);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(this);
    }
    else if (result == 2)
    {
        goalNode = node;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlee

// @f4 0x14114c160
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlee_2 {
extern "C" uint8_t CombatPathingGoalPolicyFlee_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(void* self);

struct Object {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlee_2(Object* self, void* param)
{
    uint32_t result = CombatPathingGoalPolicyFlee_IsGoal(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, param);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlee_2

// @f4 0x14114c2b0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_LoadGame {
// src: PC_PDB_2019 0x14114c2b0

struct SingletonArray { unsigned char pad00[0x18]; unsigned int size; };
struct CombatBehaviorStack { void* pBuffer; unsigned int uiBufferSize; unsigned int uiSize; };
struct ObjectPtr { void* pThread; unsigned long long uiPosition; };
struct CombatBehaviorThread {
    CombatBehaviorStack Stack;
    unsigned char pad10[0x108];
    unsigned int uiStackPosition;
    unsigned char pad11c[0xc];
    ObjectPtr context;
};
struct BGSLoadGameBuffer { void** vtable; unsigned char pad08[0x28]; };
struct BGSLoadFormBuffer { BGSLoadGameBuffer base; unsigned char pad28[0x20]; };
struct BGSWorldLocation {
    float x, y, z;
    unsigned char pad0c[4];
    void* pCell;
    unsigned int uiVersion;
    unsigned char pad1c[0xc];
};
struct StaticBlackboard {
    BGSWorldLocation worldLocation;
    unsigned char pad28[8];
};

extern "C" {
    extern const float NiPoint3_ZERO_2;
    extern const float NiPoint3_ZERO_y;
    extern const float NiPoint3_ZERO_z;
    SingletonArray* BSTSingletonImplicit_QInstance_CombatBehaviorFlee();
    void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, unsigned int);
    void* CombatStaticBlackboard_ctor_CombatBehaviorFlee(void*);
    void CombatStaticBlackboard_LoadGame_CombatBehaviorFlee(void*, BGSLoadGameBuffer*);
    void BGSWorldLocation_LoadGame(BGSWorldLocation*, BGSLoadGameBuffer*);
    void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer*, void*, unsigned int, unsigned int);
}

namespace nss {
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

void CombatBehaviorTreeCreateContextNode::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const {
    CombatBehaviorStack* stack = &apThread->Stack;
    SingletonArray* singleton = BSTSingletonImplicit_QInstance_CombatBehaviorFlee();
    unsigned int newSize = singleton->size + 3;
    newSize &= 0xfffffffc;
    newSize += 0x20;
    newSize &= 0xfffffffc;
    newSize += stack->uiSize;
    CombatBehaviorStack_CheckBuffer(stack, newSize);
    unsigned int position = stack->uiSize;
    stack->uiSize = newSize;
    StaticBlackboard* blackboard = (StaticBlackboard*)((char*)stack->pBuffer + position);
    if (blackboard) {
        CombatStaticBlackboard_ctor_CombatBehaviorFlee(blackboard);
        blackboard->worldLocation.x = NiPoint3_ZERO_2;
        blackboard->worldLocation.y = NiPoint3_ZERO_y;
        blackboard->worldLocation.z = NiPoint3_ZERO_z;
        *(unsigned long long*)&blackboard->worldLocation.pCell = 0;
        (&blackboard->worldLocation.uiVersion)[0] = 0;
    }
    blackboard = (StaticBlackboard*)((char*)stack->pBuffer + position);
    CombatStaticBlackboard_LoadGame_CombatBehaviorFlee(blackboard, (BGSLoadGameBuffer*)apLoadGameBuffer);
    unsigned char version = ((unsigned char (__fastcall*)(BGSLoadGameBuffer*))apLoadGameBuffer->base.vtable[1])((BGSLoadGameBuffer*)apLoadGameBuffer);
    if (version >= 8) {
        BGSWorldLocation_LoadGame(&blackboard->worldLocation, (BGSLoadGameBuffer*)apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian((BGSLoadGameBuffer*)apLoadGameBuffer, &blackboard->worldLocation.uiVersion, 4, 4);
    }
    newSize = stack->uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(stack, newSize);
    unsigned int secondPosition = (&stack->uiSize)[0];
    stack->uiSize = newSize;
    ObjectPtr* destination = (ObjectPtr*)((char*)stack->pBuffer + secondPosition);
    destination->pThread = apThread->context.pThread;
    destination->uiPosition = apThread->context.uiPosition;
    ObjectPtr replacement;
    replacement.pThread = apThread;
    *(unsigned int*)&replacement.uiPosition = apThread->uiStackPosition - 1;
    apThread->context = replacement;
}
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_LoadGame

// @f4 0x14114c3e0
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFlee {
// The buffer object.  src: reasoned name
struct Obj
{
    void* m_p0;            // 0x00
    char pad008[4];
    int m_iC;              // 0x0c
    char pad010[0x110];
    unsigned int m_i120;   // 0x120
};

// Appends the new region.  src: reasoned name
extern "C" void CombatBehaviorStack_CheckBuffer(Obj* a1, int a2);

// Reads the region.  src: reasoned name
extern "C" void CombatBehaviorEnableBlackboardFlag_LoadGame(void* a1, void* a2);

// Appends eight bytes and reads the result.
// src: reasoned name
void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFlee(void* self, Obj* a2, void* a3)
{
    int& cur = a2->m_iC;
    int offset = cur + 8;
    CombatBehaviorStack_CheckBuffer(a2, offset);
    cur = offset;
    CombatBehaviorEnableBlackboardFlag_LoadGame((char*)a2->m_p0 + a2->m_i120, a3);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFlee

// @f4 0x14114c430
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_LoadGame {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorFaceAngle_ctor(unsigned __int64, float, unsigned int);
void CombatBehaviorFaceAngle_LoadGame(unsigned __int64, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_LoadGame(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	CombatBehaviorFaceAngle_ctor(v2, 0.0f, 0);
	}
	CombatBehaviorFaceAngle_LoadGame((unsigned __int64)apArg1->u120 + apArg1->u0, auiArg2);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_LoadGame

// @f4 0x14114c490
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_LoadGame {
// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
};

// src: PDB 1.10.155
struct CombatBehaviorFleeBase
{
    void* spPath;
    void* spAimController;
};

// Stack slot used while the flee node is loaded.
struct FleeNode
{
    CombatBehaviorFleeBase base;
    float fTime;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, unsigned int newSize);
void CombatBehaviorFleeBase_LoadGame(CombatBehaviorFleeBase* base, void* buffer);
void BGSLoadGameBuffer_LoadDataEndian(void* buffer, void* data, unsigned int count, unsigned int elementSize);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>::LoadGame  // src: PDB 1.10.155
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_LoadGame(void* aThis, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    unsigned int v5 = apThread->Stack.uiSize + 0x18;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, v5);
    unsigned int uiSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = v5;
    unsigned char* v7 = apThread->Stack.pBuffer + uiSize;
    if (v7 != nullptr)
    {
        FleeNode* node = (FleeNode*)v7;
        node->fTime = FLT_MAX;
        node->base.spPath = nullptr;
        node->base.spAimController = nullptr;
    }
    CombatBehaviorFleeBase* v8 = (CombatBehaviorFleeBase*)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    CombatBehaviorFleeBase_LoadGame(v8, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &v8[1], 4, 4);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_LoadGame

// @f4 0x14114c510
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_LoadGame {
struct Pair
{
    Pair() throw() : a(0), b(0) {}
    uint64_t a;
    uint64_t b;
};

struct Buffer
{
    char* data;             // 0x00
    char pad08[4];
    uint32_t size;          // 0x0c
    char pad10[0x120 - 0x10];
    uint32_t cursor;        // 0x120
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);
void CombatBehaviorFleeBase_LoadGame(void* target, void* arg);

struct Node
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_LoadGame(Buffer* buffer, void* arg);
};

void Node::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_LoadGame(Buffer* buffer, void* arg)
{
    uint32_t newSize = buffer->size + 0x10;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t oldSize = buffer->size;
    buffer->size = newSize;
    new (buffer->data + oldSize) Pair();
    CombatBehaviorFleeBase_LoadGame(buffer->data + buffer->cursor, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_LoadGame

// @f4 0x14114c570
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFleeBase_LoadGame(void* self, void* arg);

struct Cls {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_LoadGame(Cls* self, Cls* other, void* arg)
{
    uint32_t newOffset = other->offset0c + 0x10;
    CombatBehaviorStack_CheckBuffer(other, newOffset);
    uint32_t oldOffset = other->offset0c;
    other->offset0c = newOffset;
    uint8_t* p = other->data + oldOffset;
    if (p != nullptr) {
        *reinterpret_cast<uint64_t*>(p) = 0;
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
    }
    void* target = other->data + other->offset120;
    CombatBehaviorFleeBase_LoadGame(target, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_LoadGame

// @f4 0x14114c5d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_LoadGame {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorFleeToCover {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorFleeToCover()
    {
        value00 = 0;
        value08 = 0;
        value10 = 0;
        value18 = 0;
        value20 = 0;
    }

    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
    uint64_t value18;
    uint64_t value20;

    // CombatBehaviorFleeToCover::LoadGame  // src: modding community (Buffout 4 PDB)
    void LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorFleeToCover and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    thread->stack.Allocate<CombatBehaviorFleeToCover>();
    thread->GetObject<CombatBehaviorFleeToCover>()->LoadGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_LoadGame

// @f4 0x14114c640
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_LoadGame

// @f4 0x14114c670
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_LoadGame {
extern float AITimer_fTimer;

struct Object {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
};

struct Container {
    uint8_t* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

void CombatBehaviorStack_CheckBuffer(Container* container, uint32_t size);
void AITimer_LoadGame(void* destination, void* source);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_LoadGame(Container* container, Container* other, void* source)
{
    uint32_t newSize = other->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(other, newSize);

    uint32_t oldSize = other->unk0c;
    other->unk0c = newSize;
    uint8_t* block = other->data + oldSize;

    if (block != 0)
    {
        *(uint32_t*)(block + 0) = 0xff7fffff;
        *(uint32_t*)(block + 4) = 0xff7fffff;
        *(uint32_t*)(block + 8) = 0xff7fffff;
        *(uint32_t*)(block + 12) = 0xff7fffff;
        float value = AITimer_fTimer;
        *(uint32_t*)(block + 4) = 0x461c4000;
        *(float*)(block + 0) = value;
        float value2 = AITimer_fTimer;
        *(uint32_t*)(block + 12) = 0x3f800000;
        *(float*)(block + 8) = value2;
    }

    uint8_t* target = other->data + other->offset120;
    AITimer_LoadGame(target, source);
    AITimer_LoadGame(target + 8, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_LoadGame

// @f4 0x14114c720
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFollowPath_ctor_void(void* ptr);
extern "C" void CombatBehaviorFollowPath_LoadGame(void* ptr, void* src);

struct Cls {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_LoadGame(Cls* self, Cls* other, void* src)
{
    uint32_t newOffset = other->offset0c + 8;
    CombatBehaviorStack_CheckBuffer(other, newOffset);
    uint32_t oldOffset = other->offset0c;
    other->offset0c = newOffset;
    void* dst = other->data + oldOffset;
    if (dst != nullptr) {
        CombatBehaviorFollowPath_ctor_void(dst);
    }
    void* dst2 = other->data + other->offset120;
    CombatBehaviorFollowPath_LoadGame(dst2, src);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_LoadGame

// @f4 0x14114c780
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_LoadGame

// @f4 0x14114c7b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorTrackTarget_ctor(void* ptr, float value, bool flag);
extern "C" void CombatBehaviorTrackTarget_LoadGame(void* ptr, void* arg);
extern "C" float real_7f7fffff;

struct Cls {
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_LoadGame(Cls* self, Cls* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t ecx = obj->unk0c;
    obj->unk0c = ebx;
    void* ptr = static_cast<uint8_t*>(*reinterpret_cast<void**>(obj)) + ecx;
    if (ptr != nullptr) {
        CombatBehaviorTrackTarget_ctor(ptr, real_7f7fffff, true);
    }
    void* ptr2 = static_cast<uint8_t*>(*reinterpret_cast<void**>(obj)) + obj->unk120;
    CombatBehaviorTrackTarget_LoadGame(ptr2, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_LoadGame

// @f4 0x14114c8b0
namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorFlee {
struct Object;

struct Member8_Object
{
	char data[0x18];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member20_Object k20;
};

void CombatPathRequest_LoadGame_CombatBehaviorFlee();
void CombatPathingGoalPolicyRetreat_LoadGame(void*, unsigned __int64);
void CombatPathingSearchPolicyStandard_LoadGame(void*, unsigned __int64);

void CombatPathRequestGeneric_LoadGame_CombatBehaviorFlee(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathRequest_LoadGame_CombatBehaviorFlee();
	CombatPathingGoalPolicyRetreat_LoadGame(&apThis->k8, auiArg1);
	CombatPathingSearchPolicyStandard_LoadGame(&apThis->k20, auiArg1);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorFlee

// @f4 0x14114c8f0
namespace ns_CombatPathT_LoadGame_CombatBehaviorFlee {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: symbol map (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14114c8f0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorFlee

// @f4 0x14114ca60
namespace ns_CombatPathT_LoadGame_CombatBehaviorFlee_2 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: symbol map (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14114ca60
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorFlee_2

// @f4 0x14114cbd0
namespace ns_CombatPathT_LoadGame_CombatBehaviorFlee_3 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: symbol map (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14114cbd0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorFlee_3

// @f4 0x14114cd40
namespace ns_CombatPathT_LoadGame_CombatBehaviorFlee_4 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: symbol map (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14114cd40
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->eState == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->eState == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorFlee_4

// @f4 0x14114ceb0
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorFlee {
struct Object
{
    void* unk00;
};

void CombatPathingRequest_LoadGame(Object* self);
void CombatPathingGoalPolicyRetreat_LoadGame(void* self, void* arg);
void CombatPathingSearchPolicyStandard_LoadGame(void* self, void* arg);

void CombatPathingRequestGeneric_LoadGame_CombatBehaviorFlee(Object* self, void* arg)
{
    CombatPathingRequest_LoadGame(self);
    CombatPathingGoalPolicyRetreat_LoadGame((char*)self + 0x168, arg);
    CombatPathingSearchPolicyStandard_LoadGame((char*)self + 0x180, arg);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorFlee

// @f4 0x14114cef0
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorFlee {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorFlee(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_void(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorFlee(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorFlee(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorFlee(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_void(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorFlee

// @f4 0x14114e190
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlee {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlee(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlee

// @f4 0x14114e1a0
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlee_2 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlee_2(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlee_2

// @f4 0x14114e1b0
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlee_3 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlee_3(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlee_3

// @f4 0x14114e1c0
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlee_4 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlee_4(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlee_4

// @f4 0x14114e1d0
namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorFlee {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatBehaviorFlee()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorFlee

// @f4 0x14114e1e0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlee {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlee()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlee

// @f4 0x14114e1f0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlee_2 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlee_2()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlee_2

// @f4 0x14114e200
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlee_3 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlee_3()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlee_3

// @f4 0x14114e210
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlee_4 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlee_4()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlee_4

// @f4 0x14114e220
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorFlee {
// src: PDB 1.10.155

class CombatNavmeshSearch;
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct GoalPol {
    uint64_t f00;
    NiPoint3 pos;
    float f14;
};
struct SearchPol {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
};

extern "C" bool CombatPathingRequest_SetupSearch(void* self, CombatNavmeshSearch* search);
extern "C" GoalPol* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlee(CombatNavmeshSearch* search);
extern "C" SearchPol* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(CombatNavmeshSearch* search);

struct SetupReq {
    uint8_t unk00[0x168];
    GoalPol goal;
    SearchPol searchPol;

    bool SetupSearch(CombatNavmeshSearch* search);
};

bool SetupReq::SetupSearch(CombatNavmeshSearch* search) {
    bool ok = CombatPathingRequest_SetupSearch(this, search);
    if (ok) {
        GoalPol* dstGoal = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlee(search);
        if (dstGoal) {
            *dstGoal = goal;
        }
        SearchPol* dstSearch = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(search);
        if (dstSearch) {
            *dstSearch = searchPol;
        }
    }
    return ok;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorFlee

// @f4 0x14114e3b0
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlee {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlee(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlee(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlee(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlee

// @f4 0x14114e3c0
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlee_2 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlee(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlee_2(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlee(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlee_2

// @f4 0x14114e3d0
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlee_3 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlee(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlee_3(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlee(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlee_3

// @f4 0x14114e3e0
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlee_4 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlee(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlee_4(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlee(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlee_4

// @f4 0x14114e3f0
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlee {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorFlee(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlee

// @f4 0x14114e440
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlee_2 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorFlee_2(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlee_2

// @f4 0x14114e4a0
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorFlee {
// src: PC_PDB_2019 0x14114e4a0
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread_global;

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// The context the expression evaluates: an empty base is enough, the code only calls a stored member function on it.
class CombatBehaviorContextFlee {
public:
    bool IsFleeing() const;
};

// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};

class CombatBehaviorThread {
public:
    void Ascend();

    uint8_t unk00[0x138];
    const CombatBehaviorTreeNode* pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;  // 0x140
    uint32_t eStatus;                             // 0x148
};

class CombatBehaviorTreeNode {
public:
    uint8_t unk00[0x20];
};

template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(CombatBehaviorController_pCurrentThread_global);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorFlee

// @f4 0x14114e530
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorFlee_2 {
uint64_t CombatBehaviorController_GetCurrentCombatState();
typedef uint64_t (*MemberCallback_24)(uint64_t);
uint64_t CombatBehaviorThread_Ascend_void(uint64_t);

uint64_t CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorFlee(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
    const uint64_t callResult281 = CombatBehaviorController_GetCurrentCombatState();
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback_24*>(arg1 + 0x28))(callResult281);
    if (!(static_cast<uint8_t>(callResult361) != 0)) {
        *reinterpret_cast<uint32_t*>(arg2 + 0x148) = 1;
    }
    const uint64_t value531 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
    if (value151 != value531) {
        return callResult361;
    } else {
        const uint64_t callResult651 = CombatBehaviorThread_Ascend_void(arg2);
        return callResult651;
    }
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorFlee_2

// @f4 0x14114e590
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorFlee_3 {
extern "C" void* CombatBehaviorController_GetCurrentCombatState(void* self);
extern "C" void CombatBehaviorThread_Ascend_void(void* self);

struct Cls {
    uint8_t unk00[0x138];
    void* f138;
    uint8_t unk140[0x8];
    uint32_t f148;
};

extern "C" void CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorFlee_2(Cls* self, Cls* obj)
{
    void* saved = obj->f138;
    void* result = CombatBehaviorController_GetCurrentCombatState(self);
    bool ok = reinterpret_cast<bool(__fastcall*)(void*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28))(result);
    if (ok) {
        obj->f148 = 1;
    }
    if (saved == obj->f138) {
        CombatBehaviorThread_Ascend_void(obj);
    }
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorFlee_3

// @f4 0x14114e5f0
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFlee {
struct CombatBehaviorThread;

class CombatBehaviorNodeVariant;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFlee(CombatBehaviorNodeVariant* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFlee

// @f4 0x14114e620
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFaceAngle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Update(BehaviorThread* thread)
{
    CombatBehaviorFaceAngle_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Update

// @f4 0x14114e630
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFleeBase_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Update(BehaviorThread* thread)
{
    CombatBehaviorFleeBase_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Update

// @f4 0x14114e640
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFleeBase_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Update(BehaviorThread* thread)
{
    CombatBehaviorFleeBase_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Update

// @f4 0x14114e650
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFleeBase_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Update(BehaviorThread* thread)
{
    CombatBehaviorFleeBase_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Update

// @f4 0x14114e660
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFleeToCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Update(BehaviorThread* thread)
{
    CombatBehaviorFleeToCover_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Update

// @f4 0x14114e670
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Update {
struct CombatBehaviorThread;

class CombatBehaviorDecoratorNode;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Update(CombatBehaviorDecoratorNode* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Update

// @f4 0x14114e6a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorHide_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Update(BehaviorThread* thread)
{
    CombatBehaviorHide_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Update

// @f4 0x14114e6b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFollowPath_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Update(BehaviorThread* thread)
{
    CombatBehaviorFollowPath_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Update

// @f4 0x14114e6c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorPanic_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Update(BehaviorThread* thread)
{
    CombatBehaviorPanic_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Update

// @f4 0x14114e6d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Update {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Update()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Update

// @f4 0x14114e6e0
namespace ns_CombatBehaviorTrackTarget_Update {
// Does nothing (an empty override or callback).
void CombatBehaviorTrackTarget_Update()
{
}
}   // namespace ns_CombatBehaviorTrackTarget_Update

// @f4 0x14114e6f0
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorFlee {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Flee_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorFlee

// @f4 0x14114e720
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorFlee_2 {
// src: RTTI CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>, virtual slot 10:
// sets the thread's current context while the node is created, then puts the old one back.
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
void* CombatBehaviorContextHide_Update(void* a_node);

struct CombatBehaviorTreeCreateContextNode_Hide
{
	void* CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorFlee(void* a_context, void* a_node);
};

void* CombatBehaviorTreeCreateContextNode_Hide::CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorFlee(void* a_context, void* a_node)
{
	void* old = CombatBehaviorController_pCurrentThread;
	CombatBehaviorController_pCurrentThread = a_context;
	void* result = CombatBehaviorContextHide_Update(a_node);
	CombatBehaviorController_pCurrentThread = old;
	return result;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorFlee_2

// @f4 0x14114e770
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlee {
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

void CombatPathT_UpdateDestination_CombatBehaviorFlee(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlee

// @f4 0x14114e7a0
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlee_2 {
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

void CombatPathT_UpdateDestination_CombatBehaviorFlee_2(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlee_2

// @f4 0x14114e7d0
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlee_3 {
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

void CombatPathT_UpdateDestination_CombatBehaviorFlee_3(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlee_3

// @f4 0x14114e800
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlee_4 {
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

void CombatPathT_UpdateDestination_CombatBehaviorFlee_4(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlee_4

// @f4 0x14114e830
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee {
struct Other
{
    uint8_t unk00[0x20];
    uint32_t state; // 0x20
};

struct Object
{
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee(const Other* other) const;
};

// Whether the other object is in state 1.
bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee(const Other* other) const
{
    return other->state == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee

// @f4 0x14114e840
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee_2 {
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee_2: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee_2(const Other* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee_2(const Other* a_other)
{
    return a_other->value == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee_2

// @f4 0x14114e850
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee_3 {
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee_3: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee_3(const Other* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee_3(const Other* a_other)
{
    return a_other->value == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlee_3

// @f4 0x14114e860
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Validate {
// CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Validate(const Other* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Validate(const Other* a_other)
{
    return a_other->value == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Validate

// @f4 0x14114e870
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Validate {
// CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Validate(const Other* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Validate(const Other* a_other)
{
    return a_other->value == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Validate

// @f4 0x14114e880
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFlee {
class CombatBehaviorEnableBlackboardFlag;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFlee(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFlee

// @f4 0x14114e890
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Validate {
class CombatBehaviorFaceAngle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Validate

// @f4 0x14114e8a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Validate

// @f4 0x14114e8b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Validate {
class CombatBehaviorFleeThroughDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Validate

// @f4 0x14114e8c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Validate {
class CombatBehaviorFleeToAlly;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Validate

// @f4 0x14114e8d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Validate {
class CombatBehaviorFleeToCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Validate

// @f4 0x14114e8e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Validate {
class CombatBehaviorForceSuccess;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Validate

// @f4 0x14114e8f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Validate {
class CombatBehaviorHide;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Validate

// @f4 0x14114e900
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Validate {
class CombatBehaviorMoveToReference;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Validate

// @f4 0x14114e910
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Validate {
class CombatBehaviorPanic;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Validate

// @f4 0x14114e920
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Validate {
class CombatBehaviorTrackTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Validate

// @f4 0x142abda80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee

// @f4 0x142abdab0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorFlee {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorFlee()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorFlee

// @f4 0x142abdac0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee

// @f4 0x142abdad0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_2

// @f4 0x142abdae0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_3

// @f4 0x142abdaf0
namespace ns_init_DEG_15_CombatBehaviorFlee {
extern float DEG_1_CombatBehaviorFlee;
extern float DEG_15_CombatBehaviorFlee;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorFlee()
{
    DEG_15_CombatBehaviorFlee = DEG_1_CombatBehaviorFlee * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorFlee

// @f4 0x142abdb10
namespace ns_init_DEG_180_CombatBehaviorFlee {
extern float DEG_1_CombatBehaviorFlee;
extern float DEG_180_CombatBehaviorFlee;

// Derives one global setting from another at startup.
void init_DEG_180_CombatBehaviorFlee()
{
    DEG_180_CombatBehaviorFlee = DEG_1_CombatBehaviorFlee * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatBehaviorFlee

// @f4 0x142abdb30
namespace ns_init_DEG_1_CombatBehaviorFlee {
extern float DEG_TO_RAD_CombatBehaviorFlee;
extern float DEG_1_CombatBehaviorFlee;

void init_DEG_1_CombatBehaviorFlee()
{
    DEG_1_CombatBehaviorFlee = DEG_TO_RAD_CombatBehaviorFlee;
}
}   // namespace ns_init_DEG_1_CombatBehaviorFlee

// @f4 0x142abdb50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorFlee {
extern unsigned char EmptyIdentifierSC_CombatBehaviorFlee[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorFlee()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatBehaviorFlee, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorFlee

// @f4 0x142abdb60
namespace ns_init_FleeTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlee {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFlee FleeTree;
// vtable of CombatBehaviorTreeFlee (src: RTTI)
extern const void* const CombatBehaviorTreeFlee_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_FleeTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Flee": dynamic initializer of the global CombatBehaviorTreeFlee
void InitCombatBehaviorTreeFlee()
{
    CombatBehaviorTree_ctor(&FleeTree, "Flee");
    FleeTree.vtable = CombatBehaviorTreeFlee_vftable;
    atexit_atonexit(atexit_FleeTree);
}
}   // namespace ns_init_FleeTree

// @f4 0x142abdba0
namespace ns_init_HideTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeHide {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeHide HideTree;
// vtable of CombatBehaviorTreeHide (src: RTTI)
extern const void* const CombatBehaviorTreeHide_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_HideTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Hide": dynamic initializer of the global CombatBehaviorTreeHide
void InitCombatBehaviorTreeHide()
{
    CombatBehaviorTree_ctor(&HideTree, "Hide");
    HideTree.vtable = CombatBehaviorTreeHide_vftable;
    atexit_atonexit(atexit_HideTree);
}
}   // namespace ns_init_HideTree

// @f4 0x142abdbe0
namespace ns_init_HidingBlackboardFlag {
extern unsigned char HidingBlackboardFlag[];
void CombatBlackboardFlag_ctor(void*, const char*, int);
void atexit_atonexit(void (*)());
void atexit_HidingBlackboardFlag();

void init_HidingBlackboardFlag()
{
    CombatBlackboardFlag_ctor(HidingBlackboardFlag, "Hiding", 1);
    atexit_atonexit(atexit_HidingBlackboardFlag);
}
}   // namespace ns_init_HidingBlackboardFlag

// @f4 0x142abdc10
namespace ns_init_LastFleeDoorKey {
extern char string_960;

struct KeyObject {
    void* vtable;
};

extern KeyObject LastFleeDoorKey;
extern char CombatBlackboardKey_BSTTuple_TESObjectREFR_AITimeStamp_vftable;
extern __declspec(thread) int etMemContextS_2;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_LastFleeDoorKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_LastFleeDoorKey() {
    CombatBlackboardMemberBase_ctor(&LastFleeDoorKey, &string_960);
    LastFleeDoorKey.vtable = &CombatBlackboardKey_BSTTuple_TESObjectREFR_AITimeStamp_vftable;
    int saved = etMemContextS_2;
    etMemContextS_2 = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &LastFleeDoorKey);
    etMemContextS_2 = saved;
    return atexit_atonexit(atexit_LastFleeDoorKey);
}
}   // namespace ns_init_LastFleeDoorKey

// @f4 0x142abdc90
namespace ns_init_autoRegisterCombatPathingRequestFlee {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlee();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorFlee(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatBehaviorFlee(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorFlee(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestFlee();

extern StaticSlot autoRegisterCombatPathingRequestFlee;
extern StaticSlot autoRegisterCombatPathingRequestFlee_at_8;
extern StaticSlot autoRegisterCombatPathingRequestFlee_at_10;
extern StaticSlot autoRegisterCombatPathingRequestFlee_at_18;
extern StaticSlot autoRegisterCombatPathingRequestFlee_at_20;
extern StaticSlot autoRegisterCombatPathingRequestFlee_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_55;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_56;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_57;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_58;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_59;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_60;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFlee() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorFlee(&autoRegisterCombatPathingRequestFlee, CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlee());
    AutoRegisterPathBuilderFactory_ctor_CombatBehaviorFlee(&autoRegisterCombatPathingRequestFlee_at_8, CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlee());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorFlee(&autoRegisterCombatPathingRequestFlee_at_10);
    autoRegisterCombatPathingRequestFlee.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_55;
    autoRegisterCombatPathingRequestFlee_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_56;
    autoRegisterCombatPathingRequestFlee_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_57;
    autoRegisterCombatPathingRequestFlee_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_58;
    autoRegisterCombatPathingRequestFlee_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_59;
    autoRegisterCombatPathingRequestFlee_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_60;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestFlee);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestFlee

// @f4 0x142abdd30
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlee {
extern float fHk2BSScaleSC_CombatBehaviorFlee;
extern float fBS2HkScaleSC_CombatBehaviorFlee;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlee()
{
    fBS2HkScaleSC_CombatBehaviorFlee = 1.0f / fHk2BSScaleSC_CombatBehaviorFlee;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlee

// @f4 0x142abdd50
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlee {
extern float DEG_15_CombatBehaviorFlee;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorFlee;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlee()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorFlee = DEG_15_CombatBehaviorFlee;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlee

// @f4 0x142abdd70
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorFlee {
extern float DEG_1_CombatBehaviorFlee;
extern float fSmallAngleS_CombatBehaviorFlee;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorFlee()
{
    fSmallAngleS_CombatBehaviorFlee = DEG_1_CombatBehaviorFlee;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorFlee

// @f4 0x142abdd90
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlee {
extern float DEG_1_CombatBehaviorFlee;
extern float fSmallAngleSpeedS_CombatBehaviorFlee;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlee()
{
    fSmallAngleSpeedS_CombatBehaviorFlee = DEG_1_CombatBehaviorFlee;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlee

// @f4 0x142abddb0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlee {
extern float fBS2HkScaleSC_CombatBehaviorFlee;
extern float vBS2HkScaleSC_CombatBehaviorFlee;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorFlee;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorFlee;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlee()
{
	vBS2HkScaleSC_CombatBehaviorFlee = fBS2HkScaleSC_CombatBehaviorFlee;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorFlee = fBS2HkScaleSC_CombatBehaviorFlee;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorFlee = fBS2HkScaleSC_CombatBehaviorFlee;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlee

// @f4 0x142abdde0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlee {
extern float fHk2BSScaleSC_CombatBehaviorFlee;
extern float vHk2BSScaleSC_CombatBehaviorFlee;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorFlee;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorFlee;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlee()
{
	vHk2BSScaleSC_CombatBehaviorFlee = fHk2BSScaleSC_CombatBehaviorFlee;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorFlee = fHk2BSScaleSC_CombatBehaviorFlee;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorFlee = fHk2BSScaleSC_CombatBehaviorFlee;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlee

// @f4 0x142bec3e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee {
struct RefCountedObject {
    void** vtable;
    long refCount;
};

struct RefSlot {
    RefCountedObject* object;
    uint64_t reserved;
};

typedef void (*ReleaseMethod)(RefCountedObject* self);

extern RefSlot BSTSingletonSDMBase_pinstanceS_3;

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee(void)
{
    int i = 0x1fffff;
    RefSlot* slot = &BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --slot;
        RefCountedObject* object = slot->object;
        if (object != NULL) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) {
                ReleaseMethod release = ((ReleaseMethod*)object->vtable)[1];
                release(object);
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlee

// @f4 0x142bec440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee

// @f4 0x142bec450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_2

// @f4 0x142bec460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlee_3

// @f4 0x142bec470
namespace ns_atexit_FleeTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FleeTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_FleeTree() { CombatBehaviorTree_dtor(&FleeTree); }
}   // namespace ns_atexit_FleeTree

// @f4 0x142bec480
namespace ns_atexit_HideTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HideTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_HideTree() { CombatBehaviorTree_dtor(&HideTree); }
}   // namespace ns_atexit_HideTree

// @f4 0x142bec490
namespace ns_atexit_HidingBlackboardFlag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HidingBlackboardFlag;
void BSFixedString_dtor(void *object);

void atexit_HidingBlackboardFlag() { BSFixedString_dtor(&HidingBlackboardFlag); }
}   // namespace ns_atexit_HidingBlackboardFlag

// @f4 0x142bec4a0
namespace ns_atexit_LastFleeDoorKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LastFleeDoorKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_LastFleeDoorKey() { CombatBlackboardMemberBase_dtor(&LastFleeDoorKey); }
}   // namespace ns_atexit_LastFleeDoorKey

// @f4 0x142bec4b0
namespace ns_atexit_autoRegisterCombatPathingRequestFlee {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IPathBuilderFactoryBase_vftable[];
extern unsigned char IBSTCreator_BSPathingRequest_vftable[];
extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* autoRegisterCombatPathingRequestFlee;
extern void* autoRegisterCombatPathingRequestFlee_at_8;
extern void* autoRegisterCombatPathingRequestFlee_at_10;
extern void* autoRegisterCombatPathingRequestFlee_at_18;
extern void* autoRegisterCombatPathingRequestFlee_at_20;
extern void* autoRegisterCombatPathingRequestFlee_at_28;

void* atexit_autoRegisterCombatPathingRequestFlee()
{
    autoRegisterCombatPathingRequestFlee_at_28 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFlee_at_20 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFlee_at_18 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFlee_at_10 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFlee_at_8 = IPathBuilderFactoryBase_vftable;
    autoRegisterCombatPathingRequestFlee = IBSTCreator_BSPathingRequest_vftable;
    return IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestFlee

// @f4 0x142bec4f0
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorFlee {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_36;
void BSTArray_DestructItems_CombatBehaviorChargingMovement_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorFlee()
{
    if (BSTSingletonImplicit_instance_36.heap.data) {
        BSTArray_DestructItems_CombatBehaviorChargingMovement_2(&BSTSingletonImplicit_instance_36, 0, BSTSingletonImplicit_instance_36.base.size);
        BSTSingletonImplicit_instance_36.heap.Deallocate();
        BSTSingletonImplicit_instance_36.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_36.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_36.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorFlee

// @f4 0x142bec550
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_18;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_18); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee

// @f4 0x142bec560
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_20;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee_2() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_20); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee_2

// @f4 0x142bec570
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_19;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee_3() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_19); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlee_3

// @f4 0x142bec580
namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeEvaluateFunction_type_4;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee() { BSFixedString_dtor(&CombatBehaviorTreeNodeEvaluateFunction_type_4); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee

// @f4 0x142bec590
namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeEvaluateFunction_type_6;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee_2() { BSFixedString_dtor(&CombatBehaviorTreeNodeEvaluateFunction_type_6); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee_2

// @f4 0x142bec5a0
namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeEvaluateFunction_type_5;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee_3() { BSFixedString_dtor(&CombatBehaviorTreeNodeEvaluateFunction_type_5); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorFlee_3

// @f4 0x142bec5b0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_69;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_69); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee

// @f4 0x142bec5c0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_68;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_2() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_68); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_2

// @f4 0x142bec5d0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_3() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_3

// @f4 0x142bec5e0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_65;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_4() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_65); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_4

// @f4 0x142bec5f0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_5 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_64;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_5() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_64); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_5

// @f4 0x142bec600
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_6 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_66;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_6() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_66); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_6

// @f4 0x142bec610
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_7 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_71;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_7() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_71); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_7

// @f4 0x142bec620
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_8 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_8() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_8

// @f4 0x142bec630
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_9 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_70;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_9() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_70); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_9

// @f4 0x142bec640
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_10() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_10

// @f4 0x142bec650
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_11 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_67;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_11() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_67); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee_11
