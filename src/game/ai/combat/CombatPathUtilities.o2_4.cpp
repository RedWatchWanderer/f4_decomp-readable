// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141228620
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_11 {
// Lazily initialised type id and its one-time init sentinel.
extern "C" {
extern int CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern int CombatPathRequestRotatePath_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char* aName);
}

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath,
// CombatPathDestinationLocation>.  Only the queried sub-object is materialised.
struct CombatPathT {
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* unk88;   // 0x88
    void* unk90;   // 0x90
    void* unk98;   // 0x98
    void* unka0;   // 0xa0
    void* unka8;   // 0xa8
    void* unkb0;   // 0xb0
    void* unkb8;   // 0xb8
    void* unkc0;   // 0xc0
    void* unkc8;   // 0xc8
    void* rotatePath; // 0xd0
};

// Returns the rotate-path sub-object when the requested type id matches.
extern "C" void* CombatPathT_GetPathRequest_CombatPathUtilities_11(CombatPathT* aThis, int aType) {
    int id;
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        id = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
        CombatPathRequestRotatePath_GetClassType_uiclassType = id;
    } else {
        id = CombatPathRequestRotatePath_GetClassType_uiclassType;
    }
    if (id == aType && aThis)
        return &aThis->rotatePath;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_11

// @f4 0x141228690
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_12 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_982[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_12(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_982);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 272;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_12

// @f4 0x141228700
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_13 {
extern "C" uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern "C" const char string_982[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatPathUtilities_13(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_982);
        CombatPathRequestStandard_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_13

// @f4 0x141228770
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_14 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_982[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_14(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_982);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 264;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_14

// @f4 0x1412287e0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_15 {
extern "C" uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestStraightPath_GetClassType_uiclassType;
extern "C" const char string_985[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatPathUtilities_15(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathRequestStraightPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_985);
        CombatPathRequestStraightPath_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestStraightPath_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_15

// @f4 0x141228850
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_16 {
extern "C" uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern "C" const char string_984[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatPathUtilities_16(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_984);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_16

// @f4 0x1412288c0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_17 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_984[];
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_17(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_984);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 288;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_17

// @f4 0x141228930
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_18 {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xe0];
	Membere0_Object ke0;
};

unsigned int CombatPathRequestGeneric_GetClassType_CombatPathUtilities();

unsigned int CombatPathT_GetPathRequest_CombatPathUtilities_18(Object* apThis, unsigned int auiArg1)
{
	unsigned int r0 = CombatPathRequestGeneric_GetClassType_CombatPathUtilities();
	if ((unsigned int)r0 == (unsigned int)auiArg1)
	{
	if (apThis)
	{
	return (unsigned int)&apThis->ke0;
	}
	}
	return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_18

// @f4 0x141228970
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_19 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_986[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_19(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_986);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 216;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_19

// @f4 0x1412289e0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_20 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_986[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_20(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_986);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_20

// @f4 0x141228a50
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_21 {
extern "C" uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern "C" const char string_986[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatPathUtilities_21(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_986);
        CombatPathRequestFlight_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_21

// @f4 0x141228ac0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_22 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_990[];
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_22(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_990);
        CombatPathRequestFlyingAttack_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlyingAttack_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_22

// @f4 0x141228b30
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_23 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_989[];
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestHover_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_23(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_989);
        CombatPathRequestHover_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestHover_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_23

// @f4 0x141228ba0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_24 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_988[];
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_24(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_988);
        CombatPathRequestLanding_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestLanding_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_24

// @f4 0x141228c10
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_25 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_983[];
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_25(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_983);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_25

// @f4 0x141228c80
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_26 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_983[];
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_26(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_983);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 232;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_26

// @f4 0x141228cf0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_27 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_987[];
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_27(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_987);
        CombatPathRequestOrbit_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestOrbit_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_27

// @f4 0x141228d60
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_28 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_970[];
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestRotatePath_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_28(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_970);
        CombatPathRequestRotatePath_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestRotatePath_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_28

// @f4 0x141228dd0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_29 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_982[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_29(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_982);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 216;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_29

// @f4 0x141228e40
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_30 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_982[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_30(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_982);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_30

// @f4 0x141228eb0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_31 {
extern "C" uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern "C" const char string_982[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatPathUtilities_31(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_982);
        CombatPathRequestStandard_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_31

// @f4 0x141228f20
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_32 {
extern int CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern int CombatPathRequestStraightPath_GetClassType_uiclassType;

int CombatObjectBase_GenerateClassType(const char* name);

// Stand-in for CombatPathT<...>; only the requested sub-object field is needed.
struct CombatPath {
    char reserved[0x98];
    void* straightPathRequest;
};

// Virtual slot 16 of CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestStraightPath, CombatPathDestinationLocation>: returns the
// embedded straight-path request object when the requested type id matches.
// src: RTTI (owner) plus a reasoned name for the slot's behaviour.
void* GetStraightPathRequest(void* self, int id)
{
    int guard = CombatPathRequestStraightPath_GetClassType_local_static_guard;
    int typeId;
    if ((guard & 1) == 0) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard = guard | 1;
        typeId = CombatObjectBase_GenerateClassType("CombatPathRequestStraightPath");
        CombatPathRequestStraightPath_GetClassType_uiclassType = typeId;
    } else {
        typeId = CombatPathRequestStraightPath_GetClassType_uiclassType;
    }
    if (typeId != id || self == NULL) {
        return NULL;
    }
    return &((CombatPath*)self)->straightPathRequest;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_32

// @f4 0x141228f90
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_33 {
// The path part of the combat path object.
struct CombatPathData
{
    uint8_t pathData[0x98];
};

// The request part (CombatPathRequestWeightedMultiGoal), the second base at 0x98.
struct WeightedMultiGoalRequest
{
    uint64_t requestData;
};

// CombatPathT<CombatSharedPathT<CombatPath, ..., CombatPathRequestWeightedMultiGoal, ...>, CombatPathDestinationLocations>
class WeightedMultiGoalCombatPath : public CombatPathData, public WeightedMultiGoalRequest
{
public:
    WeightedMultiGoalRequest* CombatPathT_GetPathRequest_CombatPathUtilities_32(uint32_t type);
};

extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// Returns the request part when asked for the request type, otherwise null.
WeightedMultiGoalRequest* WeightedMultiGoalCombatPath::CombatPathT_GetPathRequest_CombatPathUtilities_32(uint32_t type)
{
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1))
    {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
    }
    if (CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType == type)
        return this;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_33

// @f4 0x141229000
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_34 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_984[];
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_33(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_984);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 232;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_34

// @f4 0x141229070
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_35 {
struct Object;

struct Memberc0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xc0];
	Memberc0_Object kc0;
};

unsigned int CombatPathRequestGeneric_GetClassType_CombatPathUtilities();

unsigned int CombatPathT_GetPathRequest_CombatPathUtilities_34(Object* apThis, unsigned int auiArg1)
{
	unsigned int r0 = CombatPathRequestGeneric_GetClassType_CombatPathUtilities();
	if ((unsigned int)r0 == (unsigned int)auiArg1)
	{
	if (apThis)
	{
	return (unsigned int)&apThis->kc0;
	}
	}
	return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_35

// @f4 0x1412290b0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_36 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_986[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_35(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_986);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 184;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_36

// @f4 0x141229120
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_37 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_986[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_36(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_986);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_37

// @f4 0x141229190
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_38 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_986[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_37(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_986);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_38

// @f4 0x141229200
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_39 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_990[];
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_38(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_990);
        CombatPathRequestFlyingAttack_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlyingAttack_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_39

// @f4 0x141229270
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_40 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_989[];
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestHover_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_39(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_989);
        CombatPathRequestHover_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestHover_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_40

// @f4 0x1412292e0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_41 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_988[];
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_40(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_988);
        CombatPathRequestLanding_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestLanding_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_41

// @f4 0x141229350
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_42 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_983[];
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_41(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_983);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_42

// @f4 0x1412293c0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_43 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_983[];
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_42(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_983);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 200;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_43

// @f4 0x141229430
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_44 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_987[];
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_43(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_987);
        CombatPathRequestOrbit_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestOrbit_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_44

// @f4 0x1412294a0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_45 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_970[];
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestRotatePath_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_44(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_970);
        CombatPathRequestRotatePath_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestRotatePath_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_45

// @f4 0x141229510
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_46 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_982[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_45(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_982);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 184;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_46

// @f4 0x141229580
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_47 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_982[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_46(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_982);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_47

// @f4 0x1412295f0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_48 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_982[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_47(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_982);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_48

// @f4 0x141229660
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_49 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_985[];
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStraightPath_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_48(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_985);
        CombatPathRequestStraightPath_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStraightPath_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_49

// @f4 0x1412296d0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_50 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_984[];
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_49(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_984);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_50

// @f4 0x141229740
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_51 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_984[];
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_50(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_984);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 200;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_51

// @f4 0x1412297b0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_52 {
// CombatPathT_GetPathRequest_CombatPathUtilities_51: returns the embedded member at +0x88 when the type id matches.
int CombatPathRequestGeneric_GetClassType_CombatPathUtilities();

struct Obj {
    char pad[0x88];
    char member[8];
};

void* CombatPathT_GetPathRequest_CombatPathUtilities_51(Obj* self, int type)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathUtilities() == type && self) {
        return &self->member;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_52

// @f4 0x1412297f0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_53 {
struct FlightPathRequestInterface;

struct CombatPathRequestFlight
{
    unsigned char pathRequestState[0x80];
    unsigned char flightInterface;
};

extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

FlightPathRequestInterface* CombatPathT_GetPathRequest_CombatPathUtilities_52(CombatPathRequestFlight* request, uint32_t requestedType)
{
    uint32_t flightType;
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        flightType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        CombatPathRequestFlight_GetClassType_uiclassType = flightType;
    }
    else
    {
        flightType = CombatPathRequestFlight_GetClassType_uiclassType;
    }

    if (flightType == requestedType && request)
        return reinterpret_cast<FlightPathRequestInterface*>(&request->flightInterface);
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_53

// @f4 0x141229860
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_54 {
struct FlightPathRequest {};
struct CombatPathRequest
{
    uint8_t requestState[0x40];
    FlightPathRequest flight;
};

extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
uint32_t CombatObjectBase_GenerateClassType(const char* name);

FlightPathRequest* CombatPathT_GetPathRequest_CombatPathUtilities_53(CombatPathRequest* request, uint32_t type)
{
    uint32_t flightType;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1))
    {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        flightType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        CombatPathRequestFlight_GetClassType_uiclassType = flightType;
    }
    else
        flightType = CombatPathRequestFlight_GetClassType_uiclassType;

    if (flightType == type && request)
        return &request->flight;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_54

// @f4 0x1412298d0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_55 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_986[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_54(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_986);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_55

// @f4 0x141229940
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_56 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_990[];
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_55(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_990);
        CombatPathRequestFlyingAttack_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlyingAttack_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_56

// @f4 0x1412299b0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_57 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_989[];
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestHover_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_56(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_989);
        CombatPathRequestHover_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestHover_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_57

// @f4 0x141229a20
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_58 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_988[];
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_57(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_988);
        CombatPathRequestLanding_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestLanding_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_58

// @f4 0x141229a90
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_59 {
extern unsigned int CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_uiclassType;
unsigned int CombatObjectBase_GenerateClassType(const char* name);

struct CombatPathRequestMultiGoalPath {
    char pad[0x40];
    int member;
};

void* CombatPathT_GetPathRequest_CombatPathUtilities_58(CombatPathRequestMultiGoalPath* object, unsigned int typeId)
{
    if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
    }
    if (CombatPathRequestMultiGoal_GetClassType_uiclassType == typeId && object != 0) {
        return &object->member;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_59

// @f4 0x141229b00
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_60 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_983[];
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_59(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_983);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 144;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_60

// @f4 0x141229b70
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_61 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_987[];
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_60(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_987);
        CombatPathRequestOrbit_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestOrbit_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_61

// @f4 0x141229be0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_62 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_970[];
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestRotatePath_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_61(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_970);
        CombatPathRequestRotatePath_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestRotatePath_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_62

// @f4 0x141229c50
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_63 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_982[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_62(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_982);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 128;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_63

// @f4 0x141229cc0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_64 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_982[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_63(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_982);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_64

// @f4 0x141229d30
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_65 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_982[];
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_64(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_982);
        CombatPathRequestStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_65

// @f4 0x141229da0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_66 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_985[];
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStraightPath_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_65(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_985);
        CombatPathRequestStraightPath_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestStraightPath_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_66

// @f4 0x141229e10
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_67 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_984[];
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_66(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_984);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_67

// @f4 0x141229e80
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_68 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_984[];
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_67(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_984);
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 144;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_68

// @f4 0x141229ef0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities

// @f4 0x141229f00
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_2 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_2(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_2

// @f4 0x141229f10
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_3 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_3(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_3

// @f4 0x141229f20
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_4 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_4(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_4

// @f4 0x141229f30
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_5 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_5(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_5

// @f4 0x141229f40
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_6 {
// src: PC_PDB_2019 0x141229f40
class CombatCoveredPath;
class CombatPathRequestHover;
class CombatPathDestinationNone;

template <class Path>
class CombatSharedPathT
{
public:
    static unsigned int GetClassType();
};

template <class Path, class Request, class Destination>
class CombatPathT
{
public:
    virtual unsigned int GetPathType() const;
};

// src: PC_PDB_2019 0x141229f40
template <>
unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover,
                         CombatPathDestinationNone>::GetPathType() const
{
    return CombatSharedPathT<CombatCoveredPath>::GetClassType();
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_6

// @f4 0x141229f50
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_7 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_6(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_7

// @f4 0x141229f60
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_8 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_7(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_8

// @f4 0x141229f70
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_9 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_8(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_9

// @f4 0x141229f80
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_10 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_9(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_10

// @f4 0x141229f90
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_11 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_10(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_11

// @f4 0x141229fa0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_12 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_11(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_12

// @f4 0x141229fb0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_13 {
// src: PC_PDB_2019 0x141229fb0
class CombatCoveredPath;
class CombatPathRequestStraightPath;
class CombatPathDestinationLocation;

template <class Path>
class CombatSharedPathT
{
public:
    static unsigned int GetClassType();
};

template <class Path, class Request, class Destination>
class CombatPathT
{
public:
    virtual unsigned int GetPathType() const;
};

// src: PC_PDB_2019 0x141229fb0
template <>
unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath,
                         CombatPathDestinationLocation>::GetPathType() const
{
    return CombatSharedPathT<CombatCoveredPath>::GetClassType();
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_13

// @f4 0x141229fc0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_14 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_12(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_14

// @f4 0x141229fd0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_15 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_13(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_15

// @f4 0x141229fe0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_16 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_14(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_16

// @f4 0x141229ff0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_17 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_15(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_17

// @f4 0x14122a000
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_18 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_16(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_18

// @f4 0x14122a010
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_19 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_17(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_19

// @f4 0x14122a020
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_20 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_18(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_20

// @f4 0x14122a030
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_21 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_19(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_21

// @f4 0x14122a040
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_22 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_20(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_22

// @f4 0x14122a050
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_23 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_21(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_23

// @f4 0x14122a060
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_24 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_22(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_24

// @f4 0x14122a070
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_25 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_23(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_25

// @f4 0x14122a080
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_26 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_24(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_26

// @f4 0x14122a090
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_27 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_25(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_27

// @f4 0x14122a0a0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_28 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_26(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_28

// @f4 0x14122a0b0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_29 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_27(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_29

// @f4 0x14122a0c0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_30 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_28(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_30

// @f4 0x14122a0d0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_31 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_29(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_31

// @f4 0x14122a0e0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_32 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_30(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_32

// @f4 0x14122a0f0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_33 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_31(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_33

// @f4 0x14122a100
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_34 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatPathUtilities_32(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_34

// @f4 0x14122a110
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_35 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_33() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_35

// @f4 0x14122a150
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_36 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_34() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_36

// @f4 0x14122a190
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_37 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_35() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_37

// @f4 0x14122a1d0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_38 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_36() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_38

// @f4 0x14122a210
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_39 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_37() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_39

// @f4 0x14122a250
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_40 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_38() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_40

// @f4 0x14122a290
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_41 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_39() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_41

// @f4 0x14122a2d0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_42 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_40() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_42

// @f4 0x14122a310
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_43 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_41() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_43

// @f4 0x14122a350
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_44 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_42() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_44

// @f4 0x14122a390
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_45 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_43() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_45

// @f4 0x14122a3d0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_46 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_44() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_46

// @f4 0x14122a410
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_47 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_45() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_47

// @f4 0x14122a450
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_48 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_46() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_48

// @f4 0x14122a490
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_49 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_47() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_49

// @f4 0x14122a4d0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_50 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_48() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_50

// @f4 0x14122a510
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_51 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_49() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_51

// @f4 0x14122a550
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_52 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_50() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_52

// @f4 0x14122a590
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_53 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_51() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_53

// @f4 0x14122a5d0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_54 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_52() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_54

// @f4 0x14122a610
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_55 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_53() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_55

// @f4 0x14122a650
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_56 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_54() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_56

// @f4 0x14122a690
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_57 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_55() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_57

// @f4 0x14122a6d0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_58 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_56() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_58

// @f4 0x14122a710
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_59 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_57() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_59

// @f4 0x14122a750
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_60 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_58() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_60

// @f4 0x14122a790
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_61 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_59() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_61

// @f4 0x14122a7d0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_62 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_60() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_62

// @f4 0x14122a810
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_63 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_61() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_63

// @f4 0x14122a850
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_64 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_62() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_64

// @f4 0x14122a890
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_65 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_63() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_65

// @f4 0x14122a8d0
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_66 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_64() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_66

// @f4 0x14122a910
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_67 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_65() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_67

// @f4 0x14122a950
namespace ns_CombatPathT_GetPathType_CombatPathUtilities_68 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPathUtilities_66() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPathUtilities_68

// @f4 0x14122aa10
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities

// @f4 0x14122aa20
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_2 {
struct Obj {
    char m_pad_0x0[0x110];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_2(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_2

// @f4 0x14122aa30
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_3 {
struct Obj {
    char m_pad_0x0[0xd0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_3(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_3

// @f4 0x14122aa40
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_4 {
struct Obj {
    char m_pad_0x0[0x108];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_4(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_4

// @f4 0x14122aa50
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_5 {
struct Obj {
    char m_pad_0x0[0xd0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_5(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_5

// @f4 0x14122aa60
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_6 {
struct Obj {
    char m_pad_0x0[0xd0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_6(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_6

// @f4 0x14122aa70
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_7 {
struct Obj {
    char m_pad_0x0[0xd0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_7(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_7

// @f4 0x14122aa80
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_8 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_8(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_8

// @f4 0x14122aa90
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_9 {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_9(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_9

// @f4 0x14122aaa0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_10 {
struct Obj {
    char m_pad_0x0[0xd0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_10(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_10

// @f4 0x14122aab0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_11 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_11(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_11

// @f4 0x14122aac0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_12 {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_12(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_12

// @f4 0x14122aad0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_13 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_13(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_13

// @f4 0x14122aae0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_14 {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_14(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_14

// @f4 0x14122aaf0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_15 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_15(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_15

// @f4 0x14122ab00
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_16 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_16(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_16

// @f4 0x14122ab10
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_17 {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_17(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_17

// @f4 0x14122ab20
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_18 {
struct Obj {
    char m_pad_0x0[0xe0];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_18(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_18

// @f4 0x14122ab30
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_19 {
struct Obj {
    char m_pad_0x0[0xd8];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_19(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_19

// @f4 0x14122ab40
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_20 {
struct Obj {
    char m_pad_0x0[0x98];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_20(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_20

// @f4 0x14122ab50
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_21 {
struct Obj {
    char m_pad_0x0[0xd0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_21(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_21

// @f4 0x14122ab60
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_22 {
struct Obj {
    char m_pad_0x0[0x98];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_22(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_22

// @f4 0x14122ab70
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_23 {
struct Obj {
    char m_pad_0x0[0x98];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_23(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_23

// @f4 0x14122ab80
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_24 {
struct Obj {
    char m_pad_0x0[0x98];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_24(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_24

// @f4 0x14122ab90
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_25 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_25(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_25

// @f4 0x14122aba0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_26 {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_26(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_26

// @f4 0x14122abb0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_27 {
struct Obj {
    char m_pad_0x0[0x98];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_27(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_27

// @f4 0x14122abc0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_28 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_28(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_28

// @f4 0x14122abd0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_29 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_29(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_29

// @f4 0x14122abe0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_30 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_30(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_30

// @f4 0x14122abf0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_31 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_31(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_31

// @f4 0x14122ac00
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_32 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_32(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_32

// @f4 0x14122ac10
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_33 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_33(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_33

// @f4 0x14122ac20
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_34 {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_34(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_34

// @f4 0x14122ac30
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_35 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_35(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_35

// @f4 0x14122ac40
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_36 {
struct Obj {
    char m_pad_0x0[0xb8];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_36(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_36

// @f4 0x14122ac50
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_37 {
// CombatPathT_GetPathingRequest_CombatPathUtilities_37: returns the pointer at +0x168 of the object held at +0x78.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    void*    value;  // 168
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    Inner* inner;  // 78

    void* CombatPathT_GetPathingRequest_CombatPathUtilities_37();
};

void* Object::CombatPathT_GetPathingRequest_CombatPathUtilities_37()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_37

// @f4 0x14122ac60
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_38 {
struct Obj {
    char m_pad_0x0[0xb0];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_38(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_38

// @f4 0x14122ac70
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_39 {
// CombatPathT_GetPathingRequest_CombatPathUtilities_39: returns the pointer at +0x168 of the object held at +0x78.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    void*    value;  // 168
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    Inner* inner;  // 78

    void* CombatPathT_GetPathingRequest_CombatPathUtilities_39();
};

void* Object::CombatPathT_GetPathingRequest_CombatPathUtilities_39()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_39

// @f4 0x14122ac80
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_40 {
// CombatPathT_GetPathingRequest_CombatPathUtilities_40: returns the pointer at +0x168 of the object held at +0x78.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    void*    value;  // 168
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    Inner* inner;  // 78

    void* CombatPathT_GetPathingRequest_CombatPathUtilities_40();
};

void* Object::CombatPathT_GetPathingRequest_CombatPathUtilities_40()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_40

// @f4 0x14122ac90
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_41 {
// CombatPathT_GetPathingRequest_CombatPathUtilities_41: returns the pointer at +0x168 of the object held at +0x78.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    void*    value;  // 168
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    Inner* inner;  // 78

    void* CombatPathT_GetPathingRequest_CombatPathUtilities_41();
};

void* Object::CombatPathT_GetPathingRequest_CombatPathUtilities_41()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_41

// @f4 0x14122aca0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_42 {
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

void* CombatPathT_GetPathingRequest_CombatPathUtilities_42(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_42

// @f4 0x14122acb0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_43 {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_43(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_43

// @f4 0x14122acc0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_44 {
// CombatPathT_GetPathingRequest_CombatPathUtilities_44: returns the pointer at +0x168 of the object held at +0x78.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    void*    value;  // 168
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    Inner* inner;  // 78

    void* CombatPathT_GetPathingRequest_CombatPathUtilities_44();
};

void* Object::CombatPathT_GetPathingRequest_CombatPathUtilities_44()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_44

// @f4 0x14122acd0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_45 {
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

void* CombatPathT_GetPathingRequest_CombatPathUtilities_45(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_45

// @f4 0x14122ace0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_46 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_46(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_46

// @f4 0x14122acf0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_47 {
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

void* CombatPathT_GetPathingRequest_CombatPathUtilities_47(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_47

// @f4 0x14122ad00
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_48 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_48(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_48

// @f4 0x14122ad10
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_49 {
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

void* CombatPathT_GetPathingRequest_CombatPathUtilities_49(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_49

// @f4 0x14122ad20
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_50 {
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

void* CombatPathT_GetPathingRequest_CombatPathUtilities_50(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_50

// @f4 0x14122ad30
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_51 {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_51(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_51

// @f4 0x14122ad40
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_52 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_52(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_52

// @f4 0x14122ad50
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_53 {
struct Obj {
    char m_pad_0x0[0x80];
    char* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_53(Obj* self) { return *(void**)(self->m_value + 0x168); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_53

// @f4 0x14122ad60
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_54 {
// CombatPathT_GetPathingRequest_CombatPathUtilities_54: returns the pointer at +0x168 of the object held at +0x40.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    void*    value;  // 168
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    Inner* inner;  // 40

    void* CombatPathT_GetPathingRequest_CombatPathUtilities_54();
};

void* Object::CombatPathT_GetPathingRequest_CombatPathUtilities_54()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_54

// @f4 0x14122ad70
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_55 {
// CombatPathT_GetPathingRequest_CombatPathUtilities_55: returns the pointer at +0x168 of the object held at +0x78.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    void*    value;  // 168
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    Inner* inner;  // 78

    void* CombatPathT_GetPathingRequest_CombatPathUtilities_55();
};

void* Object::CombatPathT_GetPathingRequest_CombatPathUtilities_55()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_55

// @f4 0x14122ad80
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_56 {
// CombatPathT_GetPathingRequest_CombatPathUtilities_56: returns the pointer at +0x168 of the object held at +0x40.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    void*    value;  // 168
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    Inner* inner;  // 40

    void* CombatPathT_GetPathingRequest_CombatPathUtilities_56();
};

void* Object::CombatPathT_GetPathingRequest_CombatPathUtilities_56()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_56

// @f4 0x14122ad90
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_57 {
// CombatPathT_GetPathingRequest_CombatPathUtilities_57: returns the pointer at +0x168 of the object held at +0x40.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    void*    value;  // 168
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    Inner* inner;  // 40

    void* CombatPathT_GetPathingRequest_CombatPathUtilities_57();
};

void* Object::CombatPathT_GetPathingRequest_CombatPathUtilities_57()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_57

// @f4 0x14122ada0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_58 {
// CombatPathT_GetPathingRequest_CombatPathUtilities_58: returns the pointer at +0x168 of the object held at +0x40.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    void*    value;  // 168
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    Inner* inner;  // 40

    void* CombatPathT_GetPathingRequest_CombatPathUtilities_58();
};

void* Object::CombatPathT_GetPathingRequest_CombatPathUtilities_58()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_58

// @f4 0x14122adb0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_59 {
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

void* CombatPathT_GetPathingRequest_CombatPathUtilities_59(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_59

// @f4 0x14122adc0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_60 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_60(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_60

// @f4 0x14122add0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_61 {
// CombatPathT_GetPathingRequest_CombatPathUtilities_61: returns the pointer at +0x168 of the object held at +0x40.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    void*    value;  // 168
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    Inner* inner;  // 40

    void* CombatPathT_GetPathingRequest_CombatPathUtilities_61();
};

void* Object::CombatPathT_GetPathingRequest_CombatPathUtilities_61()
{
    return inner->value;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_61

// @f4 0x14122ade0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_62 {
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

void* CombatPathT_GetPathingRequest_CombatPathUtilities_62(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_62

// @f4 0x14122adf0
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_63 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_63(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_63

// @f4 0x14122ae00
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_64 {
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

void* CombatPathT_GetPathingRequest_CombatPathUtilities_64(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_64

// @f4 0x14122ae10
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_65 {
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

void* CombatPathT_GetPathingRequest_CombatPathUtilities_65(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_65

// @f4 0x14122ae20
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_66 {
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

void* CombatPathT_GetPathingRequest_CombatPathUtilities_66(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_66

// @f4 0x14122ae30
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_67 {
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

void* CombatPathT_GetPathingRequest_CombatPathUtilities_67(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_67

// @f4 0x14122ae40
namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_68 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* CombatPathT_GetPathingRequest_CombatPathUtilities_68(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPathUtilities_68

// @f4 0x14122ae50
namespace ns_CombatMathUtilities_LineSegment_GetPosition {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Plane {
    Vector3 point;   // +0x00
    Vector3 normal;  // +0x0c
    float d;         // +0x18

    float Distance(const Vector3& p) const;
};

// src: reasoned name - signed distance from a point to the plane
float Plane::Distance(const Vector3& p) const {
    Vector3 diff = { p.x - point.x, p.y - point.y, p.z - point.z };
    return (diff.y * normal.y + diff.x * normal.x + diff.z * normal.z) / d;
}
}   // namespace ns_CombatMathUtilities_LineSegment_GetPosition

// @f4 0x14122ae90
namespace ns_GetPtr_CombatPathUtilities {
__int64 GetPtr_CombatPathUtilities(const __int64* value)
{
    return *value;
}
}   // namespace ns_GetPtr_CombatPathUtilities

// @f4 0x14122aea0
namespace ns_GetPtr_CombatPathUtilities_2 {
__int64 GetPtr_CombatPathUtilities_2(const __int64* value)
{
    return *value;
}
}   // namespace ns_GetPtr_CombatPathUtilities_2

// @f4 0x14122aeb0
namespace ns_GetPtr_CombatPathUtilities_3 {
__int64 GetPtr_CombatPathUtilities_3(const __int64* value)
{
    return *value;
}
}   // namespace ns_GetPtr_CombatPathUtilities_3

// @f4 0x14122aec0
namespace ns_GetPtr_CombatPathUtilities_4 {
__int64 GetPtr_CombatPathUtilities_4(const __int64* value)
{
    return *value;
}
}   // namespace ns_GetPtr_CombatPathUtilities_4

// @f4 0x14122aed0
namespace ns_GetPtr_CombatPathUtilities_5 {
__int64 GetPtr_CombatPathUtilities_5(const __int64* value)
{
    return *value;
}
}   // namespace ns_GetPtr_CombatPathUtilities_5

// @f4 0x14122aee0
namespace ns_CombatPathRequest_GetRequest_CombatPathUtilities {
__int64 CombatPathRequest_GetRequest_CombatPathUtilities(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatPathUtilities

// @f4 0x14122aef0
namespace ns_CombatPathRequest_CombatPathingRequestStandard_GetRequest {
__int64 CombatPathRequest_CombatPathingRequestStandard_GetRequest(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_GetRequest

// @f4 0x14122af00
namespace ns_CombatPathT_GetRequest_CombatPathUtilities {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities

// @f4 0x14122af10
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_2 {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_2(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_2

// @f4 0x14122af20
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_3 {
// Returns the pointer stored at +0xD0.

struct Object
{
	void* CombatPathT_GetRequest_CombatPathUtilities_3() const;

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	void* unkD0;  // D0
};

void* Object::CombatPathT_GetRequest_CombatPathUtilities_3() const
{
	return unkD0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_3

// @f4 0x14122af30
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_4 {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_4(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_4

// @f4 0x14122af40
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_5 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatPathUtilities_5(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_5

// @f4 0x14122af50
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_6 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatPathUtilities_6(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_6

// @f4 0x14122af60
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_7 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatPathUtilities_7(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_7

// @f4 0x14122af70
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_8 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatPathUtilities_8(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_8

// @f4 0x14122af80
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_9 {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_9(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_9

// @f4 0x14122af90
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_10 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatPathUtilities_10(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_10

// @f4 0x14122afa0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_11 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatPathUtilities_11(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_11

// @f4 0x14122afb0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_12 {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_12(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_12

// @f4 0x14122afc0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_13 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatPathUtilities_13(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_13

// @f4 0x14122afd0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_14 {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_14(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_14

// @f4 0x14122afe0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_15 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatPathUtilities_15(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_15

// @f4 0x14122aff0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_16 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatPathUtilities_16(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_16

// @f4 0x14122b000
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_17 {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_17(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_17

// @f4 0x14122b010
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_18 {
struct Obj {
    char m_pad_0x0[0xe0];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_18(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_18

// @f4 0x14122b020
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_19 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_19(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_19

// @f4 0x14122b030
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_20 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_20(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_20

// @f4 0x14122b040
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_21 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatPathUtilities_21(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_21

// @f4 0x14122b050
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_22 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_22(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_22

// @f4 0x14122b060
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_23 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_23(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_23

// @f4 0x14122b070
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_24 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_24(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_24

// @f4 0x14122b080
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_25 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_25(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_25

// @f4 0x14122b090
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_26 {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_26(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_26

// @f4 0x14122b0a0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_27 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_27(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_27

// @f4 0x14122b0b0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_28 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_28(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_28

// @f4 0x14122b0c0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_29 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_29(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_29

// @f4 0x14122b0d0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_30 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_30(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_30

// @f4 0x14122b0e0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_31 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatPathUtilities_31(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_31

// @f4 0x14122b0f0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_32 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_32(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_32

// @f4 0x14122b100
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_33 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_33(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_33

// @f4 0x14122b110
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_34 {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_34(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_34

// @f4 0x14122b120
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_35 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_35(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_35

// @f4 0x14122b130
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_36 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_36(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_36

// @f4 0x14122b140
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_37 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_37(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_37

// @f4 0x14122b150
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_38 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_38(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_38

// @f4 0x14122b160
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_39 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_39(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_39

// @f4 0x14122b170
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_40 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_40(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_40

// @f4 0x14122b180
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_41 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_41(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_41

// @f4 0x14122b190
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_42 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_42(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_42

// @f4 0x14122b1a0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_43 {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_43(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_43

// @f4 0x14122b1b0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_44 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_44(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_44

// @f4 0x14122b1c0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_45 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_45(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_45

// @f4 0x14122b1d0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_46 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_46(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_46

// @f4 0x14122b1e0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_47 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_47(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_47

// @f4 0x14122b1f0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_48 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_48(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_48

// @f4 0x14122b200
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_49 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_49(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_49

// @f4 0x14122b210
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_50 {
// Virtual slot 17 of the covered-path combat path type: returns the pointer held at 0x78.

struct CombatCoveredPathT
{
	void* CombatPathT_GetRequest_CombatPathUtilities_50() const;

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	void* unk78;     // 78
};

void* CombatCoveredPathT::CombatPathT_GetRequest_CombatPathUtilities_50() const
{
	return unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_50

// @f4 0x14122b220
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_51 {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_51(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_51

// @f4 0x14122b230
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_52 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_52(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_52

// @f4 0x14122b240
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_53 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_53(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_53

// @f4 0x14122b250
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_54 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_54(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_54

// @f4 0x14122b260
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_55 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_55(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_55

// @f4 0x14122b270
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_56 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_56(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_56

// @f4 0x14122b280
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_57 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_57(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_57

// @f4 0x14122b290
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_58 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_58(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_58

// @f4 0x14122b2a0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_59 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_59(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_59

// @f4 0x14122b2b0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_60 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_60(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_60

// @f4 0x14122b2c0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_61 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_61(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_61

// @f4 0x14122b2d0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_62 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_62(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_62

// @f4 0x14122b2e0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_63 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* CombatPathT_GetRequest_CombatPathUtilities_63(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_63

// @f4 0x14122b2f0
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_64 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_64(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_64

// @f4 0x14122b300
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_65 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_65(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_65

// @f4 0x14122b310
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_66 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_66(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_66

// @f4 0x14122b320
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_67 {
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

void* CombatPathT_GetRequest_CombatPathUtilities_67(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_67

// @f4 0x14122b330
namespace ns_CombatPathT_GetRequest_CombatPathUtilities_68 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* CombatPathT_GetRequest_CombatPathUtilities_68(Obj* self) { return self->m_value; }
}   // namespace ns_CombatPathT_GetRequest_CombatPathUtilities_68

// @f4 0x14122b340
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities {
void CombatPathRequestGeneric_GetClassType_CombatPathUtilities();

void CombatPathT_GetRequestType_CombatPathUtilities(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathUtilities();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities

// @f4 0x14122b350
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_2 {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_2() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_2

// @f4 0x14122b390
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_3 {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_3() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_3

// @f4 0x14122b3d0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_4 {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_4() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_4

// @f4 0x14122b410
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_5 {
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard, CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern const char string_990[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_5() {
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_990);
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_5

// @f4 0x14122b450
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_6 {
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard, CombatPathRequestHover_GetClassType_uiclassType;
extern const char string_989[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_6() {
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        return CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_989);
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_6

// @f4 0x14122b490
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_7 {
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard, CombatPathRequestLanding_GetClassType_uiclassType;
extern const char string_988[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_7() {
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        return CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_988);
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_7

// @f4 0x14122b4d0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_8 {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char string_983[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_8() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_983);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_8

// @f4 0x14122b510
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_9 {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetRequestType_CombatPathUtilities_9()
{
    uint32_t fl = CombatPathRequestMultiGoal_GetClassType_local_static_guard;
    if ((fl & 1) == 0) {
        fl |= 1;
        CombatPathRequestMultiGoal_GetClassType_local_static_guard = fl;
        uint32_t h = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
        CombatPathRequestMultiGoal_GetClassType_uiclassType = h;
        return h;
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_9

// @f4 0x14122b550
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_10 {
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard, CombatPathRequestOrbit_GetClassType_uiclassType;
extern const char string_987[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_10() {
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        return CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_987);
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_10

// @f4 0x14122b590
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_11 {
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard, CombatPathRequestRotatePath_GetClassType_uiclassType;
extern const char string_970[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestRotatePath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_11() {
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_970);
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_11

// @f4 0x14122b5d0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_12 {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_12() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_12

// @f4 0x14122b610
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_13 {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_13() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_13

// @f4 0x14122b650
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_14 {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_14() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_14

// @f4 0x14122b690
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_15 {
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard, CombatPathRequestStraightPath_GetClassType_uiclassType;
extern const char string_985[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_15() {
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_985);
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_15

// @f4 0x14122b6d0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_16 {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char string_984[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_16() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_984);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_16

// @f4 0x14122b710
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_17 {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char string_984[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_17() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_984);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_17

// @f4 0x14122b750
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_18 {
void CombatPathRequestGeneric_GetClassType_CombatPathUtilities();

void CombatPathT_GetRequestType_CombatPathUtilities_18(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathUtilities();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_18

// @f4 0x14122b760
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_19 {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_19() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_19

// @f4 0x14122b7a0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_20 {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_20() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_20

// @f4 0x14122b7e0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_21 {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_21() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_21

// @f4 0x14122b820
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_22 {
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard, CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern const char string_990[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_22() {
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_990);
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_22

// @f4 0x14122b860
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_23 {
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard, CombatPathRequestHover_GetClassType_uiclassType;
extern const char string_989[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_23() {
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        return CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_989);
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_23

// @f4 0x14122b8a0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_24 {
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard, CombatPathRequestLanding_GetClassType_uiclassType;
extern const char string_988[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_24() {
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        return CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_988);
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_24

// @f4 0x14122b8e0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_25 {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char string_983[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_25() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_983);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_25

// @f4 0x14122b920
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_26 {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char string_983[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_26() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_983);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_26

// @f4 0x14122b960
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_27 {
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard, CombatPathRequestOrbit_GetClassType_uiclassType;
extern const char string_987[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_27() {
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        return CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_987);
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_27

// @f4 0x14122b9a0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_28 {
// Cached type identifier for the CombatPathRequestRotatePath path request.
// src: RTTI (virtual function slot 20 of CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestRotatePath, CombatPathDestinationLocation>)
extern int CombatPathRequestRotatePath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard;

// Resolves a named type identifier by name.  src: call site (CombatObjectBase_GenerateClassType)
int CombatObjectBase_GenerateClassType(const char* name);

int CombatPathRequestRotatePath_GetTypeID()
{
    if ((CombatPathRequestRotatePath_GetClassType_local_static_guard & 1u) == 0u) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1u;
        CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_28

// @f4 0x14122b9e0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_29 {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_28() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_29

// @f4 0x14122ba20
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_30 {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_29() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_30

// @f4 0x14122ba60
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_31 {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_30() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_31

// @f4 0x14122baa0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_32 {
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard, CombatPathRequestStraightPath_GetClassType_uiclassType;
extern const char string_985[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_31() {
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_985);
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_32

// @f4 0x14122bae0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_33 {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char string_984[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_32() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_984);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_33

// @f4 0x14122bb20
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_34 {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char string_984[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_33() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_984);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_34

// @f4 0x14122bb60
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_35 {
void CombatPathRequestGeneric_GetClassType_CombatPathUtilities();

void CombatPathT_GetRequestType_CombatPathUtilities_34(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathUtilities();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_35

// @f4 0x14122bb70
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_36 {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_35() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_36

// @f4 0x14122bbb0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_37 {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_36() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_37

// @f4 0x14122bbf0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_38 {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_37() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_38

// @f4 0x14122bc30
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_39 {
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard, CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern const char string_990[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_38() {
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_990);
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_39

// @f4 0x14122bc70
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_40 {
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard, CombatPathRequestHover_GetClassType_uiclassType;
extern const char string_989[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_39() {
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        return CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_989);
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_40

// @f4 0x14122bcb0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_41 {
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard, CombatPathRequestLanding_GetClassType_uiclassType;
extern const char string_988[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_40() {
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        return CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_988);
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_41

// @f4 0x14122bcf0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_42 {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char string_983[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_41() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_983);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_42

// @f4 0x14122bd30
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_43 {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char string_983[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_42() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_983);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_43

// @f4 0x14122bd70
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_44 {
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint32_t CombatPathT_GetRequestType_CombatPathUtilities_43()
{
    const uint32_t guard = CombatPathRequestOrbit_GetClassType_local_static_guard;
    if (!(guard & 1))
    {
        CombatPathRequestOrbit_GetClassType_local_static_guard = guard | 1;
        const uint32_t requestType = CombatObjectBase_GenerateClassType("CombatPathRequestOrbit");
        CombatPathRequestOrbit_GetClassType_uiclassType = requestType;
        return requestType;
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_44

// @f4 0x14122bdb0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_45 {
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard, CombatPathRequestRotatePath_GetClassType_uiclassType;
extern const char string_970[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestRotatePath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_44() {
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_970);
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_45

// @f4 0x14122bdf0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_46 {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_45() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_46

// @f4 0x14122be30
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_47 {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_46() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_47

// @f4 0x14122be70
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_48 {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_47() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_48

// @f4 0x14122beb0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_49 {
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard, CombatPathRequestStraightPath_GetClassType_uiclassType;
extern const char string_985[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_48() {
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_985);
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_49

// @f4 0x14122bef0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_50 {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char string_984[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_49() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_984);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_50

// @f4 0x14122bf30
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_51 {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char string_984[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_50() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_984);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_51

// @f4 0x14122bf70
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_52 {
void CombatPathRequestGeneric_GetClassType_CombatPathUtilities();

void CombatPathT_GetRequestType_CombatPathUtilities_51(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathUtilities();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_52

// @f4 0x14122bf80
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_53 {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_52() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_53

// @f4 0x14122bfc0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_54 {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_53() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_54

// @f4 0x14122c000
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_55 {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_54() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_55

// @f4 0x14122c040
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_56 {
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard, CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern const char string_990[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_55() {
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_990);
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_56

// @f4 0x14122c080
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_57 {
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard, CombatPathRequestHover_GetClassType_uiclassType;
extern const char string_989[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_56() {
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        return CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_989);
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_57

// @f4 0x14122c0c0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_58 {
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard, CombatPathRequestLanding_GetClassType_uiclassType;
extern const char string_988[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_57() {
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        return CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_988);
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_58

// @f4 0x14122c100
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_59 {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char string_983[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_58() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_983);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_59

// @f4 0x14122c140
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_60 {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char string_983[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_59() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_983);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_60

// @f4 0x14122c180
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_61 {
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard, CombatPathRequestOrbit_GetClassType_uiclassType;
extern const char string_987[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_60() {
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        return CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_987);
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_61

// @f4 0x14122c1c0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_62 {
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard, CombatPathRequestRotatePath_GetClassType_uiclassType;
extern const char string_970[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestRotatePath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_61() {
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_970);
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_62

// @f4 0x14122c200
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_63 {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_62() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_63

// @f4 0x14122c240
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_64 {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_63() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_64

// @f4 0x14122c280
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_65 {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_64() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_65

// @f4 0x14122c2c0
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_66 {
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard, CombatPathRequestStraightPath_GetClassType_uiclassType;
extern const char string_985[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_65() {
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_985);
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_66

// @f4 0x14122c300
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_67 {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char string_984[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_66() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_984);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_67

// @f4 0x14122c340
namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_68 {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char string_984[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathT_GetRequestType_CombatPathUtilities_67() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_984);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPathUtilities_68

// @f4 0x14122c380
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathUtilities {
// The function-local static type id of "CombatPathingSearchPolicyStandard" and its guard bits.
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
// Hash a string into `hash` (BSCRC32 of a C string).
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

// Stand-in for CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<...Standard>>.
struct NavmeshSearch {
    char pad000[0x238];
    char standardPolicy[8];  // 238

    void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathUtilities(uint32_t typeId);
};

// src: RTTI - CombatNavmeshSearchT<...>, virtual function slot 9: the CombatPathingSearchPolicyStandard part when
// asked for its type id, else null.
void* NavmeshSearch::CombatNavmeshSearchT_GetSearchPolicy_CombatPathUtilities(uint32_t typeId)
{
    if ((CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = hash;
    }
    if (CombatPathingSearchPolicyStandard_GetClassType_uiclassType == typeId && this != NULL)
    {
        return standardPolicy;
    }
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathUtilities

// @f4 0x14122c400
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathUtilities_2 {
// The function-local static type id of "CombatPathingSearchPolicyStandard" and its guard bits.
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
// Hash a string into `hash` (BSCRC32 of a C string).
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

// Stand-in for CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<...Standard>>.
struct NavmeshSearch {
    char pad000[0x238];
    char standardPolicy[8];  // 238

    void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathUtilities_2(uint32_t typeId);
};

// src: RTTI - CombatNavmeshSearchT<...>, virtual function slot 9: the CombatPathingSearchPolicyStandard part when
// asked for its type id, else null.
void* NavmeshSearch::CombatNavmeshSearchT_GetSearchPolicy_CombatPathUtilities_2(uint32_t typeId)
{
    if ((CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = hash;
    }
    if (CombatPathingSearchPolicyStandard_GetClassType_uiclassType == typeId && this != NULL)
    {
        return standardPolicy;
    }
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathUtilities_2

// @f4 0x14122c480
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathUtilities {
void CombatPathingRequestGeneric_GetClassType_CombatPathUtilities();

void CombatPathingRequestGeneric_GetType_CombatPathUtilities(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathUtilities();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathUtilities

// @f4 0x14122c490
namespace ns_BSTArray_InitialReserve_CombatPathUtilities {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CombatPathUtilities(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CombatPathUtilities(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 20);
}
}   // namespace ns_BSTArray_InitialReserve_CombatPathUtilities

// @f4 0x14122c4d0
namespace ns_BSTArray_InitialReserve_CombatPathUtilities_2 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CombatPathUtilities_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CombatPathUtilities_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace ns_BSTArray_InitialReserve_CombatPathUtilities_2

// @f4 0x14122c510
namespace ns_BSTArray_InitialReserve_CombatPathUtilities_3 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CombatPathUtilities_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CombatPathUtilities_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace ns_BSTArray_InitialReserve_CombatPathUtilities_3

// @f4 0x14122c550
namespace ns_BSTArray_Insert_u_int_BSTTuple3_u_int_float_NiPoint3 {
struct Element
{
    Element(const Element& other) : a(other.a), b(other.b), c(other.c), d(other.d), e(other.e) {}

    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
    uint32_t e;
};

struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert_u_int_BSTTuple3_u_int_float_NiPoint3(Array* array, uint32_t index, const Element* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t capacity = array->capacity;
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->data, capacity, index, sizeof(Element));
    if (inserted)
        new (&((Element*)array->data)[index]) Element(*value);
    return inserted;
}
}   // namespace ns_BSTArray_Insert_u_int_BSTTuple3_u_int_float_NiPoint3

// @f4 0x14122c5f0
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Insert {
struct ScratchHeap;
struct Entry
{
    uint32_t id;
    uint32_t flags;
    uint32_t first;
    uint32_t count;

    Entry(const Entry& source)
        : id(source.id), flags(source.flags), first(source.first), count(source.count)
    {
    }
};

class BSScrapArrayAllocator
{
public:
    ScratchHeap* heap;
    Entry* entries;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

struct ScrapArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* count, ScrapAllocatorFunctor* allocator, Entry* entries,
                   uint32_t capacity, uint32_t position, uint32_t elementSize);

bool BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Insert(ScrapArray* array, uint32_t position, const Entry& entry)
{
    ScrapAllocatorFunctor allocator(array);
    const bool inserted = BSTArrayBase_InsertUninitialized(&array->count, &allocator, array->entries, array->capacity, position, sizeof(Entry));
    if (inserted)
        new (array->entries + position) Entry(entry);
    return inserted;
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Insert

// @f4 0x14122c680
namespace ns_BSTArray_InsertUninitialized_CombatPathUtilities {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_CombatPathUtilities(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_CombatPathUtilities(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 20);
}
}   // namespace ns_BSTArray_InsertUninitialized_CombatPathUtilities

// @f4 0x14122c6c0
namespace ns_BSTArray_InsertUninitialized_CombatPathUtilities_2 {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_CombatPathUtilities_2(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace ns_BSTArray_InsertUninitialized_CombatPathUtilities_2

// @f4 0x14122c700
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathUtilities {
extern "C" int CombatPathingGoalPolicyFollow_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(void* self);

struct Object {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathUtilities(Object* self, void* param)
{
    int result = CombatPathingGoalPolicyFollow_IsGoal(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, param);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathUtilities

// @f4 0x14122c770
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathUtilities_2 {
extern "C" int CombatPathingGoalPolicyFollow_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(void* self);

struct Object {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathUtilities_2(Object* self, void* param)
{
    int result = CombatPathingGoalPolicyFollow_IsGoal(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, param);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathUtilities_2

// @f4 0x14122c920
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathUtilities {
void CombatPathingSearchPolicyStandard_LoadGame(char*, void*);
void CombatPathingGoalPolicyFollow_LoadGame(char*, void*);
void CombatPathRequest_LoadGame_CombatPathUtilities(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void CombatPathRequestGeneric_LoadGame_CombatPathUtilities(char* p0, void* p1)
{
    CombatPathRequest_LoadGame_CombatPathUtilities(p0);
    CombatPathingGoalPolicyFollow_LoadGame((p0 + 0x8), p1);
    CombatPathingSearchPolicyStandard_LoadGame((p0 + 0x70), p1);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathUtilities

// @f4 0x14122c960
namespace ns_CombatPathT_LoadGame_CombatPathUtilities {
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

// src: symbol map (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x68];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationFollowActor)
class CombatPathDestinationFollowActor
{
public:
    virtual ~CombatPathDestinationFollowActor();

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x40];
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

// src: PC_PDB_2019 0x14122c960
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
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

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>;
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities

// @f4 0x14122cae0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_2 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_2

// @f4 0x14122cc50
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_3 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_3

// @f4 0x14122cdc0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_4 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationRef_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, arg);
    CombatPathDestinationRef_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_4

// @f4 0x14122cf30
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_5 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestFlyingAttack_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestFlyingAttack_LoadGame(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_5

// @f4 0x14122d090
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_6 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestHover_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestHover_LoadGame(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_6

// @f4 0x14122d1f0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_7 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub1_08;
    uint64_t sub1_10;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestLanding_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestLanding_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_7

// @f4 0x14122d360
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_8 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocations_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocations_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_8

// @f4 0x14122d4d0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_9 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationRefs_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(&sub1, arg);
    CombatPathDestinationRefs_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_9

// @f4 0x14122d640
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_10 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub1_08;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestOrbit_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestOrbit_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_10

// @f4 0x14122d7b0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_11 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_11

// @f4 0x14122d920
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_12 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_12

// @f4 0x14122da90
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_13 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_13

// @f4 0x14122dc00
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_14 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationRef_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationRef_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_14

// @f4 0x14122dd70
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_15 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_15

// @f4 0x14122dee0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_16 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1_00;
    uint64_t sub1_08;
    uint64_t sub1_10;
    uint64_t sub1_18;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestWeightedMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocations_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestWeightedMultiGoal_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocations_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_16

// @f4 0x14122e050
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_17 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestWeightedMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationRefs_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestWeightedMultiGoal_LoadGame(&sub1, arg);
    CombatPathDestinationRefs_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_17

// @f4 0x14122e1c0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_18 {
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

// src: symbol map (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x68];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationFollowActor)
class CombatPathDestinationFollowActor
{
public:
    virtual ~CombatPathDestinationFollowActor();

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x40];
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

// src: PC_PDB_2019 0x14122e1c0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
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

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>;
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_18

// @f4 0x14122e340
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_19 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_19

// @f4 0x14122e4b0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_20 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_20

// @f4 0x14122e620
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_21 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationRef_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, arg);
    CombatPathDestinationRef_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_21

// @f4 0x14122e790
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_22 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestFlyingAttack_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequestFlyingAttack_LoadGame(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_22

// @f4 0x14122e8f0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_23 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestHover_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequestHover_LoadGame(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_23

// @f4 0x14122ea50
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_24 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1_00;
    uint64_t sub1_08;
    uint64_t sub1_10;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestLanding_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequestLanding_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_24

// @f4 0x14122ebc0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_25 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocations_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocations_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_25

// @f4 0x14122ed30
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_26 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationRefs_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(&sub1, arg);
    CombatPathDestinationRefs_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_26

// @f4 0x14122eea0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_27 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1_00;
    uint64_t sub1_08;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestOrbit_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequestOrbit_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_27

// @f4 0x14122f010
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_28 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_28

// @f4 0x14122f180
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_29 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_29

// @f4 0x14122f2f0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_30 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_30

// @f4 0x14122f460
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_31 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationRef_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationRef_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_31

// @f4 0x14122f5d0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_32 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1_00;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_32

// @f4 0x14122f740
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_33 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1_00;
    uint64_t sub1_08;
    uint64_t sub1_10;
    uint64_t sub1_18;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestWeightedMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocations_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequestWeightedMultiGoal_LoadGame(&sub1_00, arg);
    CombatPathDestinationLocations_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_33

// @f4 0x14122f8b0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_34 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestWeightedMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationRefs_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequestWeightedMultiGoal_LoadGame(&sub1, arg);
    CombatPathDestinationRefs_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_34

// @f4 0x14122fa20
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_35 {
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

// src: symbol map (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x68];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationFollowActor)
class CombatPathDestinationFollowActor
{
public:
    virtual ~CombatPathDestinationFollowActor();

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x40];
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

// src: PC_PDB_2019 0x14122fa20
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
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

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>;
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_35

// @f4 0x14122fba0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_36 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub2;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_36

// @f4 0x14122fd10
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_37 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_37

// @f4 0x14122fe80
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_38 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub2;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationRef_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, arg);
    CombatPathDestinationRef_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_38

// @f4 0x14122fff0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_39 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestFlyingAttack_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestFlyingAttack_LoadGame(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_39

// @f4 0x141230150
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_40 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestHover_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestHover_LoadGame(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_40

// @f4 0x1412302b0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_41 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestLanding_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestLanding_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_41

// @f4 0x141230420
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_42 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocations_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(&sub1, arg);
    CombatPathDestinationLocations_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_42

// @f4 0x141230590
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_43 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub2;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationRefs_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(&sub1, arg);
    CombatPathDestinationRefs_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_43

// @f4 0x141230700
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_44 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t unk80;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestOrbit_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestOrbit_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_44

// @f4 0x141230870
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_45 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_45

// @f4 0x1412309e0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_46 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub2;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_46

// @f4 0x141230b50
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_47 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_47

// @f4 0x141230cc0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_48 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub2;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationRef_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationRef_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_48

// @f4 0x141230e30
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_49 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_49
