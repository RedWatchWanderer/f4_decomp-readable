// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>
#include <stdlib.h>

// @f4 0x140deabc0
namespace ns_BSTScatterTableBase_GetAtImpl_BSTFreeListElem {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BSTFreeListElem(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x198);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTFreeListElem

// @f4 0x140deac60
namespace ns_BSTScatterTableBase_GetAtImpl_BSPathingRequest_64 {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BSPathingRequest_64(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPathingRequest_64

// @f4 0x140dead00
namespace ns_BSTScatterTableBase_GetAtImpl_BSResponse {
// BSTScatterTableBase_GetAtImpl_BSResponse: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_Actor_3(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSResponse(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSResponse(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_Actor_3(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSResponse

// @f4 0x140dead60
namespace ns_BSTScatterTableBase_GetAtImpl_IHandlerFunctor_Actor {
// BSTScatterTableBase_GetAtImpl_IHandlerFunctor_Actor: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_Actor_4(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_IHandlerFunctor_Actor(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_IHandlerFunctor_Actor(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_Actor_4(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_IHandlerFunctor_Actor

// @f4 0x140deae00
namespace ns_Actor_GetCannibal {
class Actor;

bool Actor_GetCannibal(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_GetCannibal

// @f4 0x140deae10
namespace ns_TESObjectWEAP_GetCantDrop {
struct TESObjectWEAP_GetCantDrop_Other
{
    bool IsSet() const { return flag ? true : false; }
    uint8_t  unk00[0x110];
    uint32_t unkLow : 17;
    uint32_t flag   : 1;
    uint32_t unkHigh : 14;
};

// Reasoned: the flag of the given object (bit 17 at 0x110), or this object's own (bit 17 at 0x2a8).
struct TESObjectWEAP_GetCantDrop_Object
{
    bool TESObjectWEAP_GetCantDrop(const TESObjectWEAP_GetCantDrop_Other* other) const;
    bool IsSet() const { return flag ? true : false; }

    uint8_t  unk00[0x2a8];
    uint32_t unkLow : 17;
    uint32_t flag   : 1;
    uint32_t unkHigh : 14;
};

bool TESObjectWEAP_GetCantDrop_Object::TESObjectWEAP_GetCantDrop(const TESObjectWEAP_GetCantDrop_Other* other) const
{
    if (other)
        return other->IsSet();
    return IsSet();
}
}   // namespace ns_TESObjectWEAP_GetCantDrop

// @f4 0x140deae30
namespace ns_TESForm_GetChildCanUse {
// src: reasoned name (a flag test: bit 29 of the uint32_t at offset 0x10; its real name is not known yet).
uint8_t TESForm_GetChildCanUse(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x10) & 0x20000000) != 0;
}
}   // namespace ns_TESForm_GetChildCanUse

// @f4 0x140deae40
namespace ns_TESRace_GetChildRace {
struct Object
{
    char pad00[0x1a0];
    uint32_t flags;             // 0x1a0

    uint32_t TESRace_GetChildRace() const;
};

uint32_t Object::TESRace_GetChildRace() const
{
    return (flags >> 2) & 1;
}
}   // namespace ns_TESRace_GetChildRace

// @f4 0x140deae50
namespace ns_CombatPathMovementMessage_GetClassType {
extern uint32_t CombatPathMovementMessage_GetClassType_local_static_guard;
extern const char str_CombatPathMovementMessage[];
extern uint32_t CombatPathMovementMessage_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathMovementMessage_GetClassType()
{
    if ((CombatPathMovementMessage_GetClassType_local_static_guard & 1) == 0) {
        CombatPathMovementMessage_GetClassType_local_static_guard |= 1;
        CombatPathMovementMessage_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathMovementMessage);
    }
    return CombatPathMovementMessage_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathMovementMessage_GetClassType

// @f4 0x140deae90
namespace ns_MovementMessageNewPath_GetClassType {
extern int MovementMessageNewPath_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageNewPath_GetClassType()
{
    if (MovementMessageNewPath_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessageNewPath_GetClassType_icrc, "MovementMessageNewPath", 0, 0);
    }
    return MovementMessageNewPath_GetClassType_icrc;
}
}   // namespace ns_MovementMessageNewPath_GetClassType

// @f4 0x140deaed0
namespace ns_MovementMessagePathComplete_GetClassType {
extern int MovementMessagePathComplete_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessagePathComplete_GetClassType()
{
    if (MovementMessagePathComplete_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessagePathComplete_GetClassType_icrc, "MovementMessagePathComplete", 0, 0);
    }
    return MovementMessagePathComplete_GetClassType_icrc;
}
}   // namespace ns_MovementMessagePathComplete_GetClassType

// @f4 0x140deaf10
namespace ns_MovementMessagePathFailed_GetClassType {
extern int MovementMessagePathFailed_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessagePathFailed_GetClassType()
{
    if (MovementMessagePathFailed_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessagePathFailed_GetClassType_icrc, "MovementMessagePathFailed", 0, 0);
    }
    return MovementMessagePathFailed_GetClassType_icrc;
}
}   // namespace ns_MovementMessagePathFailed_GetClassType

// @f4 0x140deaf50
namespace ns_MovementMessageUpdateRequestImmediate_GetClassType {
extern int MovementMessageUpdateRequestImmediate_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageUpdateRequestImmediate_GetClassType()
{
    if (MovementMessageUpdateRequestImmediate_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessageUpdateRequestImmediate_GetClassType_icrc, "MovementMessageNewPathImmediate", 0, 0);
    }
    return MovementMessageUpdateRequestImmediate_GetClassType_icrc;
}
}   // namespace ns_MovementMessageUpdateRequestImmediate_GetClassType

// @f4 0x140deafe0
namespace ns_bhkCharacterController_GetCurrentState {
struct Object;

struct Member2a0_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x2a0];
	Member2a0_Object k2a0;
	unsigned __int64 u2b8;
};

unsigned int hknpCharacterContext_getState(void*);
void hknpCharacterStateManager_getState(unsigned __int64, unsigned int);

void bhkCharacterController_GetCurrentState(Object* apThis)
{
	unsigned __int64 v0 = apThis->u2b8;
	unsigned int r0 = hknpCharacterContext_getState(&apThis->k2a0);
	hknpCharacterStateManager_getState(v0, (unsigned int)r0);
}
}   // namespace ns_bhkCharacterController_GetCurrentState

// @f4 0x140deb060
namespace ns_Actor_GetEditorLocation {
struct Obj {
    char m_pad_0x0[0x2f8];
    void* m_value;
};

void* Actor_GetEditorLocation(Obj* self) { return self->m_value; }
}   // namespace ns_Actor_GetEditorLocation

// @f4 0x140deb070
namespace ns_AIProcess_GetEmotionsDisposition {
// Returns zero.
int AIProcess_GetEmotionsDisposition() { return 0; }
}   // namespace ns_AIProcess_GetEmotionsDisposition

// @f4 0x140deb080
namespace ns_AIProcess_GetEquippedWeapons {
uint64_t AIProcess_ForEachEquippedItem_lambda_8c842921(uint64_t, uint8_t, uint64_t);

uint32_t AIProcess_GetEquippedWeapons(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = arg2;
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    AIProcess_ForEachEquippedItem_lambda_8c842921(arg1, 0x2b, reinterpret_cast<uintptr_t>(&outputValue2));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    return value4;
}
}   // namespace ns_AIProcess_GetEquippedWeapons

// @f4 0x140deb0b0
namespace ns_Actor_GetEquippedWeight {
// Tests the object's state.  src: reasoned name
extern "C" bool Actor_IsOnMount(void* self);

// Computes the fallback value.  src: reasoned name
extern "C" float Actor_CalcEquippedWeight(void* self);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x3ac];
    float m_f3ac;  // 0x3ac
};

// Returns the object's value, or a fallback.
// src: reasoned name
float Actor_GetEquippedWeight(Self* self)
{
    if (Actor_IsOnMount(self))
        return 0.0f;

    if (self->m_f3ac >= 0.0f)
        return self->m_f3ac;

    return Actor_CalcEquippedWeight(self);
}
}   // namespace ns_Actor_GetEquippedWeight

// @f4 0x140deb100
namespace ns_Actor_GetExclusiveBranch {
struct Obj {
    char m_pad_0x0[0x370];
    void* m_value;
};

void* Actor_GetExclusiveBranch(Obj* self) { return self->m_value; }
}   // namespace ns_Actor_GetExclusiveBranch

// @f4 0x140deb110
namespace ns_BGSBodyPart_GetExplosionChance {
// movzx eax, byte ptr [rcx + 0x118]. // src: reasoned name

unsigned char BGSBodyPart_GetExplosionChance(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x118);
}
}   // namespace ns_BGSBodyPart_GetExplosionChance

// @f4 0x140deb120
namespace ns_BGSBodyPart_GetExplosionSpecialDebris {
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
    uint8_t unk50;
};

void* BGSBodyPart_GetExplosionSpecialDebris(UnkObject* self) {
    return &self->unk50;
}
}   // namespace ns_BGSBodyPart_GetExplosionSpecialDebris

// @f4 0x140deb130
namespace ns_BGSBodyPart_GetExplosionSpecialDebrisScale {
float BGSBodyPart_GetExplosionSpecialDebrisScale(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x110);
}
}   // namespace ns_BGSBodyPart_GetExplosionSpecialDebrisScale

// @f4 0x140deb140
namespace ns_ActorPackage_GetFOEnableAggroRadiusBehavior {
// src: reasoned name (a flag test: bit 6 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableAggroRadiusBehavior(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x40) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableAggroRadiusBehavior

// @f4 0x140deb150
namespace ns_ActorPackage_GetFOEnableAvoidRadiationBehavior {
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    bool flag : 1;
};
bool ActorPackage_GetFOEnableAvoidRadiationBehavior(const Record* record)
{
    return record->flag;
}
}   // namespace ns_ActorPackage_GetFOEnableAvoidRadiationBehavior

// @f4 0x140deb160
namespace ns_ActorPackage_GetFOEnableFriendlyFireComments {
// src: reasoned name (a flag test: bit 5 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableFriendlyFireComments(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x20) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableFriendlyFireComments

// @f4 0x140deb170
namespace ns_ActorPackage_GetFOEnableGreetCorpseBehavior {
// src: reasoned name (a flag test: bit 3 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableGreetCorpseBehavior(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x8) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableGreetCorpseBehavior

// @f4 0x140deb180
namespace ns_ActorPackage_GetFOEnableHellosToPlayer {
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    bool flag : 1;
};
bool ActorPackage_GetFOEnableHellosToPlayer(const Record* record)
{
    return record->flag;
}
}   // namespace ns_ActorPackage_GetFOEnableHellosToPlayer

// @f4 0x140deb190
namespace ns_ActorPackage_GetFOEnableIdleChatterBehavior {
struct Unk {
    int unk00; int unk04; int unk08; int unk0c; int unk10;
    int unk14; int unk18; int unk1c; int unk20; int unk24;
    unsigned short unk28 : 7;
    unsigned short unk28_high : 1;
    bool ActorPackage_GetFOEnableIdleChatterBehavior();
};

bool Unk::ActorPackage_GetFOEnableIdleChatterBehavior()
{
    return unk28_high;
}
}   // namespace ns_ActorPackage_GetFOEnableIdleChatterBehavior

// @f4 0x140deb1a0
namespace ns_ActorPackage_GetFOEnableIdleChatterOffforScene {
struct Object
{
    bool ActorPackage_GetFOEnableIdleChatterOffforScene() const;

    uint8_t unk00[0x28];
    uint16_t unkBits : 10; // 0x28
    uint16_t flag : 1;    // bit 10
};

// Returns flag bit 10.
bool Object::ActorPackage_GetFOEnableIdleChatterOffforScene() const
{
    return flag;
}
}   // namespace ns_ActorPackage_GetFOEnableIdleChatterOffforScene

// @f4 0x140deb1b0
namespace ns_ActorPackage_GetFOEnableObserveCombatBehavior {
// src: reasoned name (a flag test: bit 2 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableObserveCombatBehavior(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x4) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableObserveCombatBehavior

// @f4 0x140deb1c0
namespace ns_ActorPackage_GetFOEnableRandomConversations {
// src: reasoned name (a flag test: bit 1 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableRandomConversations(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x2) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableRandomConversations

// @f4 0x140deb1d0
namespace ns_ActorPackage_GetFOEnableReactionToPlayerActions {
// src: reasoned name (a flag test: bit 4 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableReactionToPlayerActions(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x10) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableReactionToPlayerActions

// @f4 0x140deb1e0
namespace ns_ActorPackage_GetFOEnableWorldInteractions {
struct Object
{
    bool ActorPackage_GetFOEnableWorldInteractions() const;

    uint8_t unk00[0x28];
    uint16_t unkBits : 9; // 0x28
    uint16_t flag : 1;    // bit 9
};

// Returns flag bit 9.
bool Object::ActorPackage_GetFOEnableWorldInteractions() const
{
    return flag;
}
}   // namespace ns_ActorPackage_GetFOEnableWorldInteractions

// @f4 0x140deb1f0
namespace ns_IMovementState_GetFaceTargetSource {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
};


void IMovementState_GetFaceTargetSource(Object* apArg1)
{
    apArg1->vf26();
}
}   // namespace ns_IMovementState_GetFaceTargetSource

// @f4 0x140deb200
namespace ns_BSTFactoryManager_GetFactory_BSPathingRequest {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry { uint32_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BSPathingRequest

// @f4 0x140deb4c0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTFreeListElem {
// BSTScatterTableEntry<uint, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>*>: one slot of the hash table.
struct UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry {
    uint32_t key;
    void* value;
    UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>*: the counts of a hash table.
struct UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* GetNewEntry(UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntryKernel::GetNewEntry(UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* entries)
{
    UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTFreeListElem

// @f4 0x140deb520
namespace ns_BSTScatterTableKernel_GetNewEntry_BSResponse {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSResponse

// @f4 0x140deb6b0
namespace ns_Calendar_GetPackedDate {
extern "C" int Calendar_GetYear(void* self);
extern "C" char Calendar_GetDay(void* self);
extern "C" int Calendar_GetMonth(void* self);

extern "C" int Calendar_GetPackedDate(void* self)
{
    int a = Calendar_GetYear(self);
    int b = Calendar_GetDay(self);
    int c = Calendar_GetMonth(self);
    return ((a << 4) | c) << 9 | b;
}
}   // namespace ns_Calendar_GetPackedDate

// @f4 0x140deb710
namespace ns_Actor_GetPowerAttackPercent {
class Actor;

bool Actor_GetPowerAttackPercent(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_GetPowerAttackPercent

// @f4 0x140deb720
namespace ns_TESActorBaseData_GetProtected {
// src: reasoned name (a flag test: bit 11 of the uint32_t at offset 0x8; its real name is not known yet).
uint8_t TESActorBaseData_GetProtected(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x8) & 0x800) != 0;
}
}   // namespace ns_TESActorBaseData_GetProtected

// @f4 0x140deb730
namespace ns_TESObjectWEAP_GetReach {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float TESObjectWEAP_GetReach(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        float value2 = *reinterpret_cast<float*>((arg1 + 0xCC));
        return value2;
    }
    float value1 = *reinterpret_cast<float*>((arg0 + 0x264));
    return value1;
}
}   // namespace ns_TESObjectWEAP_GetReach

// @f4 0x140deb750
namespace ns_FleePackage_GetRefFleeTo {
// FleePackage_GetRefFleeTo: returns the 32-bit handle at +0xF4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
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
    uint32_t unkF0;  // F0
    uint32_t handle;  // F4

    Handle FleePackage_GetRefFleeTo();
};

Handle Object::FleePackage_GetRefFleeTo()
{
    return Handle(handle);
}
}   // namespace ns_FleePackage_GetRefFleeTo

// @f4 0x140deb760
namespace ns_Crime_GetReportedflag {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int Crime_GetReportedflag(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_Crime_GetReportedflag

// @f4 0x140deb770
namespace ns_Actor_GetResetAI {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned Actor_GetResetAI(Obj* self) { return (self->m_value >> 17) & 1; }
}   // namespace ns_Actor_GetResetAI

// @f4 0x140deb780
namespace ns_ActorState_GetRunning {
void ActorState_DoGetMoveModeBits(void*, int);

void ActorState_GetRunning(void* apArg1)
{
    ActorState_DoGetMoveModeBits(apArg1, 0x80);
}
}   // namespace ns_ActorState_GetRunning

// @f4 0x140deb790
namespace ns_TES_GetSaveGridXY {
// src: REASONED copies the observed fields in order.
void CopyDword78To0And7CTo4(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[30];
    dest[1] = src[31];
}
}   // namespace ns_TES_GetSaveGridXY

// @f4 0x140deb7a0
namespace ns_ActorPackage_GetServicesEnabled {
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    bool flag : 1;
};
bool ActorPackage_GetServicesEnabled(const Record* record)
{
    return record->flag;
}
}   // namespace ns_ActorPackage_GetServicesEnabled

// @f4 0x140deb7b0
namespace ns_Actor_GetSoundCallbackSuccess {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned Actor_GetSoundCallbackSuccess(Obj* self) { return (self->m_value >> 28) & 1; }
}   // namespace ns_Actor_GetSoundCallbackSuccess

// @f4 0x140deb7c0
namespace ns_Actor_GetSpeakingAnimArchType {
struct Obj {
    char m_pad_0x0[0x310];
    void* m_value;
};

void* Actor_GetSpeakingAnimArchType(Obj* self) { return self->m_value; }
}   // namespace ns_Actor_GetSpeakingAnimArchType

// @f4 0x140deb7d0
namespace ns_ActorState_GetStanceModifier {
// Reasoned: 1 when the 4-bit mode in bits 14-17 of the flags at 0x0c is 6 or 8, else 0.
struct ActorState_GetStanceModifier_Object
{
    int32_t ActorState_GetStanceModifier() const;

    uint8_t  unk00[0xc];
    uint32_t unkLow : 14; // 0x0c
    uint32_t mode : 4;    // bits 14-17
    uint32_t unkHigh : 14;
};

int32_t ActorState_GetStanceModifier_Object::ActorState_GetStanceModifier() const
{
    bool result = mode == 6 || mode == 8;
    return result;
}
}   // namespace ns_ActorState_GetStanceModifier

// @f4 0x140deb7f0
namespace ns_PlayerCharacter_GetStealWarning {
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
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    long long unk398;
    long long unk3a0;
    long long unk3a8;
    long long unk3b0;
    long long unk3b8;
    long long unk3c0;
    long long unk3c8;
    long long unk3d0;
    long long unk3d8;
    long long unk3e0;
    long long unk3e8;
    long long unk3f0;
    long long unk3f8;
    long long unk400;
    long long unk408;
    long long unk410;
    long long unk418;
    long long unk420;
    long long unk428;
    long long unk430;
    long long unk438;
    long long unk440;
    long long unk448;
    long long unk450;
    long long unk458;
    long long unk460;
    long long unk468;
    long long unk470;
    long long unk478;
    long long unk480;
    long long unk488;
    long long unk490;
    long long unk498;
    long long unk4a0;
    long long unk4a8;
    long long unk4b0;
    long long unk4b8;
    long long unk4c0;
    long long unk4c8;
    long long unk4d0;
    long long unk4d8;
    long long unk4e0;
    long long unk4e8;
    long long unk4f0;
    long long unk4f8;
    long long unk500;
    long long unk508;
    long long unk510;
    long long unk518;
    long long unk520;
    long long unk528;
    long long unk530;
    long long unk538;
    long long unk540;
    long long unk548;
    long long unk550;
    long long unk558;
    long long unk560;
    long long unk568;
    long long unk570;
    long long unk578;
    long long unk580;
    long long unk588;
    long long unk590;
    long long unk598;
    long long unk5a0;
    long long unk5a8;
    long long unk5b0;
    long long unk5b8;
    long long unk5c0;
    long long unk5c8;
    long long unk5d0;
    long long unk5d8;
    long long unk5e0;
    long long unk5e8;
    long long unk5f0;
    long long unk5f8;
    long long unk600;
    long long unk608;
    long long unk610;
    long long unk618;
    long long unk620;
    long long unk628;
    long long unk630;
    long long unk638;
    long long unk640;
    long long unk648;
    long long unk650;
    long long unk658;
    long long unk660;
    long long unk668;
    long long unk670;
    long long unk678;
    long long unk680;
    long long unk688;
    long long unk690;
    long long unk698;
    long long unk6a0;
    long long unk6a8;
    long long unk6b0;
    long long unk6b8;
    long long unk6c0;
    long long unk6c8;
    long long unk6d0;
    long long unk6d8;
    long long unk6e0;
    long long unk6e8;
    long long unk6f0;
    long long unk6f8;
    long long unk700;
    long long unk708;
    long long unk710;
    long long unk718;
    long long unk720;
    long long unk728;
    long long unk730;
    long long unk738;
    long long unk740;
    long long unk748;
    long long unk750;
    long long unk758;
    long long unk760;
    long long unk768;
    long long unk770;
    long long unk778;
    long long unk780;
    long long unk788;
    long long unk790;
    long long unk798;
    long long unk7a0;
    long long unk7a8;
    long long unk7b0;
    long long unk7b8;
    long long unk7c0;
    long long unk7c8;
    long long unk7d0;
    long long unk7d8;
    long long unk7e0;
    long long unk7e8;
    long long unk7f0;
    long long unk7f8;
    long long unk800;
    long long unk808;
    long long unk810;
    long long unk818;
    long long unk820;
    long long unk828;
    long long unk830;
    long long unk838;
    long long unk840;
    long long unk848;
    long long unk850;
    long long unk858;
    long long unk860;
    long long unk868;
    long long unk870;
    long long unk878;
    long long unk880;
    long long unk888;
    long long unk890;
    long long unk898;
    long long unk8a0;
    long long unk8a8;
    long long unk8b0;
    long long unk8b8;
    long long unk8c0;
    long long unk8c8;
    long long unk8d0;
    long long unk8d8;
    long long unk8e0;
    long long unk8e8;
    long long unk8f0;
    long long unk8f8;
    long long unk900;
    long long unk908;
    long long unk910;
    long long unk918;
    long long unk920;
    long long unk928;
    long long unk930;
    long long unk938;
    long long unk940;
    long long unk948;
    long long unk950;
    long long unk958;
    long long unk960;
    long long unk968;
    long long unk970;
    long long unk978;
    long long unk980;
    long long unk988;
    long long unk990;
    long long unk998;
    long long unk9a0;
    long long unk9a8;
    long long unk9b0;
    long long unk9b8;
    long long unk9c0;
    long long unk9c8;
    long long unk9d0;
    long long unk9d8;
    long long unk9e0;
    long long unk9e8;
    long long unk9f0;
    long long unk9f8;
    long long unka00;
    unsigned int unka08;
};

unsigned int PlayerCharacter_GetStealWarning(C* self)
{
    return self->unka08;
}
}   // namespace ns_PlayerCharacter_GetStealWarning

// @f4 0x140deb800
namespace ns_ActorState_GetTalkingToPlayer {
struct Object
{
    uint32_t ActorState_GetTalkingToPlayer() const;

    uint8_t unk00[0x8];
    uint32_t unkBits : 28; // 0x08
    uint32_t flag : 1;    // bit 28
};

// Returns flag bit 28.
uint32_t Object::ActorState_GetTalkingToPlayer() const
{
    return flag;
}
}   // namespace ns_ActorState_GetTalkingToPlayer

// @f4 0x140deb810
namespace ns_ActorPackage_GetTarget {
// ActorPackage_GetTarget: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle ActorPackage_GetTarget();
};

Handle Object::ActorPackage_GetTarget()
{
    return Handle(handle);
}
}   // namespace ns_ActorPackage_GetTarget

// @f4 0x140deb820
namespace ns_Actor_GetTargetStatsObject {
struct Member
{
    uint8_t unk00;
};

struct Owner
{
    uint8_t unk00[0x110];
    Member member; // 0x110
};

// The owner of the member (the member lives at 0x110).
Owner* Actor_GetTargetStatsObject(Member* member)
{
    return reinterpret_cast<Owner*>(reinterpret_cast<uint8_t*>(member) - 0x110);
}
}   // namespace ns_Actor_GetTargetStatsObject

// @f4 0x140deb830
namespace ns_TESFaction_GetTrackCrime {
// src: reasoned name (a flag test: bit 6 of the uint32_t at offset 0x58; its real name is not known yet).
uint8_t TESFaction_GetTrackCrime(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x58) & 0x40) != 0;
}
}   // namespace ns_TESFaction_GetTrackCrime

// @f4 0x140deb840
namespace ns_TrespassPackage_GetTrespassOwner {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* TrespassPackage_GetTrespassOwner(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_TrespassPackage_GetTrespassOwner

// @f4 0x140deb850
namespace ns_BSNavmesh_GetTriangle_Safe {
struct BSNavmesh_GetTriangle_Safe_Entry
{
    uint8_t data[0x18];
};

// Reasoned: entry i (24-byte entries at 0x28, count at 0x38), or NULL out of range.
struct BSNavmesh_GetTriangle_Safe_Table
{
    BSNavmesh_GetTriangle_Safe_Entry* BSNavmesh_GetTriangle_Safe(uint16_t index);

    uint8_t              unk00[0x28];
    BSNavmesh_GetTriangle_Safe_Entry* entries; // 0x28
    uint64_t             unk30;
    uint32_t             count;   // 0x38
};

BSNavmesh_GetTriangle_Safe_Entry* BSNavmesh_GetTriangle_Safe_Table::BSNavmesh_GetTriangle_Safe(uint16_t index)
{
    if (index < count)
        return &entries[index];
    return NULL;
}
}   // namespace ns_BSNavmesh_GetTriangle_Safe

// @f4 0x140deb870
namespace ns_bhkCharacterController_GetUseCharRB {
extern uint8_t bhkCharacterController_bUseCharacterRBS_uValue_str;

uint32_t bhkCharacterController_GetUseCharRB()
{
    return bhkCharacterController_bUseCharacterRBS_uValue_str;
}
}   // namespace ns_bhkCharacterController_GetUseCharRB

// @f4 0x140deb880
namespace ns_DialogueResponse_GetUseEmotion {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

unsigned int DialogueResponse_GetUseEmotion(UnkObject* self) {
    return self->unk38;
}
}   // namespace ns_DialogueResponse_GetUseEmotion

// @f4 0x140deb890
namespace ns_Actor_GetUsesAttackPercents {
class Actor;

bool Actor_GetUsesAttackPercents(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_GetUsesAttackPercents

// @f4 0x140deb8a0
namespace ns_Actor_GetVampireFeed {
class Actor;

bool Actor_GetVampireFeed(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_GetVampireFeed

// @f4 0x140deb8b0
namespace ns_TESFaction_GetVendorFaction {
// src: reasoned name (a flag test: bit 14 of the uint32_t at offset 0x58; its real name is not known yet).
uint8_t TESFaction_GetVendorFaction(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x58) & 0x4000) != 0;
}
}   // namespace ns_TESFaction_GetVendorFaction

// @f4 0x140deb8c0
namespace ns_TESPackage_GetWaiting {
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    bool flag : 1;
};
bool TESPackage_GetWaiting(const Record* record)
{
    return record->flag;
}
}   // namespace ns_TESPackage_GetWaiting

// @f4 0x140deb8d0
namespace ns_Actor_GoToPrison {
class Actor;

// src: RTTI (slot 218 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_GoToPrison(Actor* object)
{
}
}   // namespace ns_Actor_GoToPrison

// @f4 0x140deb8e0
namespace ns_TESRace_GoesOverWater {
struct Object;

struct Object
{
	char pad00[0x1a0];
	unsigned int u1a0;
	char pad1a4[0x34];
	unsigned int u1d8;
};

unsigned char TESRace_GoesOverWater(Object* apThis)
{
	if (!((unsigned char)(apThis->u1a0 >> 7) & 1))
	{
	unsigned int v0 = apThis->u1d8 >> 2;
	if (!((unsigned char)(v0) & 1))
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_TESRace_GoesOverWater

// @f4 0x140deb900
namespace ns_DoNothingUnhandledPolicy_BSFixedString_HandleUnhandled {
// Empty stub: performs no work and returns to the caller.
void __stdcall DoNothingUnhandledPolicy_BSFixedString_HandleUnhandled() {}
}   // namespace ns_DoNothingUnhandledPolicy_BSFixedString_HandleUnhandled

// @f4 0x140deb910
namespace ns_AIProcess_HasCachedValues {
// AIProcess_HasCachedValues: whether the pointer at +0x58 is set.
// src: reasoned (name unknown)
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
    void*    value;  // 58

    bool AIProcess_HasCachedValues();
};

bool Object::AIProcess_HasCachedValues()
{
    return value != 0;
}
}   // namespace ns_AIProcess_HasCachedValues

// @f4 0x140deb920
namespace ns_bhkCharacterController_HasPhysicsStepSubscriptions {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
};


void bhkCharacterController_HasPhysicsStepSubscriptions(Object* apArg1)
{
    apArg1->vf70();
}
}   // namespace ns_bhkCharacterController_HasPhysicsStepSubscriptions

// @f4 0x140deb930
namespace ns_BSTScatterTableKernel_HashToEntry_Actor {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Actor

// @f4 0x140deb950
namespace ns_BSTScatterTableKernel_HashToEntry_Actor_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Actor_2

// @f4 0x140deb970
namespace ns_BSTScatterTableKernel_HashToEntry_BSPathingRequest {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSPathingRequest(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSPathingRequest

// @f4 0x140deb990
namespace ns_BSTScatterTableKernel_HashToEntry_Actor_3 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Actor_3

// @f4 0x140deb9b0
namespace ns_BSTScatterTableKernel_HashToEntry_Actor_4 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Actor_4

// @f4 0x140deb9d0
namespace ns_BSTScatterTableKernel_HashToEntry_IHandlerFunctor {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_IHandlerFunctor(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_IHandlerFunctor

// @f4 0x140deb9f0
namespace ns_BSTScatterTableKernel_HashToIndex_BSTFreeListElem {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSTFreeListElem(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSTFreeListElem

// @f4 0x140deba00
namespace ns_BSTScatterTableKernel_HashToIndex_BSResponse {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSResponse(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSResponse

// @f4 0x140deba10
namespace ns_BSTScatterTableKernel_HashToIndex_IHandlerFunctor {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_IHandlerFunctor(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_IHandlerFunctor

// @f4 0x140deba20
namespace ns_PlayerCharacter_IncNumCrimes {
// Reasoned: per-slot counters at 0xbe0.
struct PlayerCharacter_IncNumCrimes_Object
{
    void PlayerCharacter_IncNumCrimes(int32_t slot, int32_t amount);

    uint8_t unk000[0xbe0];
    int32_t counters[1]; // 0xbe0
};

void PlayerCharacter_IncNumCrimes_Object::PlayerCharacter_IncNumCrimes(int32_t slot, int32_t amount)
{
    counters[slot] += amount;
}
}   // namespace ns_PlayerCharacter_IncNumCrimes

// @f4 0x140deba30
namespace ns_VATS_IncrementKillCount {
// inc dword ptr [rcx + 0x80]. // src: reasoned name

void VATS_IncrementKillCount(void* self, void* a2)
{
    ++(*(int*)((char*)self + 0x80));
}
}   // namespace ns_VATS_IncrementKillCount

// @f4 0x140deba40
namespace ns_BSTFreeList_ActorMovementMessageMap_16_RawMessageHandlerWrapperType_Init {
struct BSTFreeListElem {
    char rawElem[24];
    BSTFreeListElem* pNext;
};

struct BSTFreeList {
    void* vtable;
    volatile long uiLock;
    BSTFreeListElem* pFree;
};

// BSTFreeList<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>::Init  // src: PDB 1.10.155
void BSTFreeList_ActorMovementMessageMap_16_RawMessageHandlerWrapperType_Init(BSTFreeList* freeList, unsigned int auiNumElem, BSTFreeListElem* apElem)
{
    freeList->pFree = apElem;
    while (_InterlockedCompareExchange(&freeList->uiLock, 1, 0) != 0)
        ;
    _mm_mfence();
    unsigned int count = auiNumElem - 1;
    if (count != 0) {
        unsigned __int64 remaining = count;
        do {
            apElem->pNext = apElem + 1;
            ++apElem;
            --remaining;
        } while (remaining != 0);
    }
    apElem->pNext = nullptr;
    _mm_mfence();
    _InterlockedCompareExchange(&freeList->uiLock, 0, 1);
}
}   // namespace ns_BSTFreeList_ActorMovementMessageMap_16_RawMessageHandlerWrapperType_Init

// @f4 0x140debaa0
namespace ns_BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer;
Singleton* DefaultMessageMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_DefaultMessageMap)
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = DefaultMessageMap_ctor(&BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140debad0
namespace ns_BSTSingletonSDMBase_InitSDM_DefaultMessageMap {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer;
Singleton* DefaultMessageMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DefaultMessageMap()
{
    if (!BSTSingletonSDMBase_pinstanceS_DefaultMessageMap)
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = DefaultMessageMap_ctor(&BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DefaultMessageMap

// @f4 0x140debb00
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_Actor_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_Actor_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_InitialReserve

// @f4 0x140debb40
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialReserve

// @f4 0x140debb80
namespace ns_BSTArray_InitialReserve_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 4);
}
}   // namespace ns_BSTArray_InitialReserve_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x140debbc0
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BGSObjectInstance_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BGSObjectInstance_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_InitialReserve

// @f4 0x140debc00
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x8) && count) {
        entries->size = count;
    }
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialSetup

// @f4 0x140debe10
namespace ns_MagicTarget_IsEffectTarget {
// MagicTarget_IsEffectTarget: 20 bytes.
// Nullary predicate: reports whether the callee returns a non-null result.

void* MagicTarget_FindEffect();

bool MagicTarget_IsEffectTarget()
{
    return MagicTarget_FindEffect() != 0;
}
}   // namespace ns_MagicTarget_IsEffectTarget

// @f4 0x140debf00
namespace ns_ActorState_IsSleeping {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ActorState_IsSleeping(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*)>(arg0))[36](arg0);
    bool value3 = result2 == 7;
    return value3;
}
}   // namespace ns_ActorState_IsSleeping

// @f4 0x140debf50
namespace ns_BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern "C" void BSTScatterTableBase_dtor_BSTFreeListElem(void* self);
extern "C" void* BSTFreeList_vftable_ActorMovementMessageMap;
extern "C" void* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;

extern "C" void BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
    if (obj != nullptr) {
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = nullptr;
        BSTScatterTableBase_dtor_BSTFreeListElem(reinterpret_cast<uint8_t*>(obj) + 0x220);
        *reinterpret_cast<void**>(obj) = &BSTFreeList_vftable_ActorMovementMessageMap;
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140debfa0
namespace ns_BSTSingletonSDMBase_KillSDM_DefaultMessageMap {
extern "C" void BSTScatterTableBase_dtor_BSTFreeListElem(void* self);
extern "C" void* BSTFreeList_vftable_ActorMovementMessageMap;
extern "C" void* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;

extern "C" void BSTSingletonSDMBase_KillSDM_DefaultMessageMap()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
    if (obj != nullptr) {
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = nullptr;
        BSTScatterTableBase_dtor_BSTFreeListElem(reinterpret_cast<uint8_t*>(obj) + 0x220);
        *reinterpret_cast<void**>(obj) = &BSTFreeList_vftable_ActorMovementMessageMap;
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DefaultMessageMap

// @f4 0x140dec030
namespace ns_Actor_MagicTargetIsActor {
class Actor;

bool Actor_MagicTargetIsActor(const Actor*)
{
    return true;
}
}   // namespace ns_Actor_MagicTargetIsActor

// @f4 0x140dec040
namespace ns_bhkCharacterControllerCinfo_MarkFlag {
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
};
void bhkCharacterControllerCinfo_MarkFlag(UnknownRecord* record, int value)
{
    record->unk64 |= value;
}
}   // namespace ns_bhkCharacterControllerCinfo_MarkFlag

// @f4 0x140dec050
namespace ns_FleePackage_ModFleeTimer {
struct Object;

struct Object
{
	char pad00[0xec];
	float fec;
};

void FleePackage_ModFleeTimer(Object* apThis, float afArg1)
{
	apThis->fec = afArg1 + apThis->fec;
}
}   // namespace ns_FleePackage_ModFleeTimer

// @f4 0x140dec070
namespace ns_TrespassPackage_ModNumberActors {
struct Record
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
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
};
void TrespassPackage_ModNumberActors(Record* record, int value)
{
    record->unke0 += value;
}
}   // namespace ns_TrespassPackage_ModNumberActors

// @f4 0x140dec080
namespace ns_Movement_MaxSpeeds_ModifyRotationSpeeds {
struct Object;

struct Object
{
    uint8_t pad0[0x40u];
    float m40; // +0x40
    float m44; // +0x44
    float m48; // +0x48
    float m4c; // +0x4c
    float m50; // +0x50
    float m54; // +0x54
    float m58; // +0x58
    float m5c; // +0x5c
    float m60; // +0x60
    float m64; // +0x64
    float m68; // +0x68
    float m6c; // +0x6c
};


void Movement_MaxSpeeds_ModifyRotationSpeeds(Object* apArg1, float apArg2)
{
    if (apArg2 >= 0.0f)
    {
        float value;
        value = apArg2 * apArg1->m44;
        (&apArg1->m40)[0] = apArg2 * ((&apArg1->m40)[0]);
        (&apArg1->m44)[0] = value;
        apArg1->m48 = apArg2 * apArg1->m48;
        (&apArg1->m4c)[0] = (apArg2 * (apArg1->m4c));
        apArg1->m50 = apArg2 * (apArg1->m50);
        (&apArg1->m54)[0] = apArg2 * (&apArg1->m54)[0];
        apArg1->m58 = apArg2 * apArg1->m58;
        (&apArg1->m5c)[0] = apArg2 * (&apArg1->m5c)[0];
        apArg1->m60 = apArg2 * apArg1->m60;
        (&apArg1->m64)[0] = apArg2 * (&apArg1->m64)[0];
        (&apArg1->m68)[0] = apArg2 * apArg1->m68;
        apArg1->m6c = apArg2 * (&apArg1->m6c)[0];
    }
}
}   // namespace ns_Movement_MaxSpeeds_ModifyRotationSpeeds

// @f4 0x140dec1b0
namespace ns_Movement_MaxSpeeds_ModifyTranslationSpeeds {
struct Object;

struct Object
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    float m30;
    float m34;
    float m38;
    float m3c;
};

void Movement_MaxSpeeds_ModifyTranslationSpeeds(Object* apArg1, float apArg2)
{
    if (apArg2 >= 0.0f)
    {
        float value;
        value = apArg2 * apArg1->m4;
        (&apArg1->m0)[0] = apArg2 * ((&apArg1->m0)[0]);
        (&apArg1->m4)[0] = value;
        apArg1->m8 = apArg2 * apArg1->m8;
        (&apArg1->mc)[0] = (apArg2 * (apArg1->mc));
        apArg1->m10 = apArg2 * apArg1->m10;
        apArg1->m14 = apArg2 * (&apArg1->m14)[0];
        apArg1->m18 = apArg2 * apArg1->m18;
        (&apArg1->m1c)[0] = apArg2 * (&apArg1->m1c)[0];
        apArg1->m20 = apArg2 * apArg1->m20;
        (&apArg1->m24)[0] = (&apArg1->m24)[0] * apArg2;
        apArg1->m28 = apArg2 * apArg1->m28;
        (&apArg1->m2c)[0] = apArg2 * (&apArg1->m2c)[0];
        apArg1->m30 = apArg2 * apArg1->m30;
        (&apArg1->m34)[0] = apArg2 * (&apArg1->m34)[0];
        apArg1->m38 = apArg2 * apArg1->m38;
        apArg1->m3c = apArg2 * (&apArg1->m3c)[0];
    }
}
}   // namespace ns_Movement_MaxSpeeds_ModifyTranslationSpeeds

// @f4 0x140dec290
namespace ns_BSTArray_MoveItems_BSMovementDataChangedEvent {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSMovementDataChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSMovementDataChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSMovementDataChangedEvent

// @f4 0x140dec2c0
namespace ns_BSTArray_MoveItems_BSSubGraphActivationUpdate {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSSubGraphActivationUpdatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSSubGraphActivationUpdate*));
}
}   // namespace ns_BSTArray_MoveItems_BSSubGraphActivationUpdate

// @f4 0x140dec2f0
namespace ns_BSTArray_MoveItems_ActorItemEquipped {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorItemEquipped_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActorItemEquipped_Event*));
}
}   // namespace ns_BSTArray_MoveItems_ActorItemEquipped

// @f4 0x140dec320
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorKill_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActorKill_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140dec350
namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAssaultCrime_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkAssaultCrime_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140dec380
namespace ns_BSTArray_MoveItems_AttachReference {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAttachReference_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkAttachReference_Event*));
}
}   // namespace ns_BSTArray_MoveItems_AttachReference

// @f4 0x140dec3b0
namespace ns_BSTArray_MoveItems_DisarmedEvent {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDisarmedEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDisarmedEvent_Event*));
}
}   // namespace ns_BSTArray_MoveItems_DisarmedEvent

// @f4 0x140dec3e0
namespace ns_BSTArray_MoveItems_FactionRankChange {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFactionRankChange_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkFactionRankChange_Event*));
}
}   // namespace ns_BSTArray_MoveItems_FactionRankChange

// @f4 0x140dec410
namespace ns_BSTArray_MoveItems_GrandTheftHorse {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkGrandTheftHorse_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkGrandTheftHorse_Event*));
}
}   // namespace ns_BSTArray_MoveItems_GrandTheftHorse

// @f4 0x140dec440
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMurderCrime_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMurderCrime_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140dec470
namespace ns_BSTArray_MoveItems_bhkCharacterMoveFinishEvent {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBhkCharacterMoveFinishEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBhkCharacterMoveFinishEvent*));
}
}   // namespace ns_BSTArray_MoveItems_bhkCharacterMoveFinishEvent

// @f4 0x140dec4a0
namespace ns_BSTArray_MoveItems_bhkCharacterStateChangeEvent {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBhkCharacterStateChangeEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBhkCharacterStateChangeEvent*));
}
}   // namespace ns_BSTArray_MoveItems_bhkCharacterStateChangeEvent

// @f4 0x140dec4d0
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_MoveItems {
class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

// A scrap-heap array of 8-byte items.
struct Array : BSScrapArrayAllocator, BSTArrayBase
{
    void BSTArray_Actor_BSScrapArrayAllocator_MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);
};

// Moves count items from srcIndex to destIndex.
void Array::BSTArray_Actor_BSScrapArrayAllocator_MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    MoveItems(data, destIndex, srcIndex, count, 8);
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_MoveItems

// @f4 0x140dec500
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_MoveItems {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_TESPackage_BSScrapArrayAllocator_MoveItems(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_MoveItems

// @f4 0x140dec530
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_MoveItems {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize10(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(items, dest, source, count, 0x10);
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_MoveItems

// @f4 0x140dec570
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTFreeListElem {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTFreeListElem()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTFreeListElem

// @f4 0x140dec580
namespace ns_BSTEventSource_BGSFootstepEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BGSFootstepEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BGSFootstepEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSFootstepEvent_Notify

// @f4 0x140dec880
namespace ns_BSTEventSource_ActorItemEquipped_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ActorItemEquipped_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ActorItemEquipped_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_Notify

// @f4 0x140decb80
namespace ns_BSTEventSource_ActorKill_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ActorKill_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ActorKill_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorKill_Event_Notify

// @f4 0x140dece80
namespace ns_BSTEventSource_AssaultCrime_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_AssaultCrime_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_AssaultCrime_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_Notify

// @f4 0x140ded180
namespace ns_BSTEventSource_AttachReference_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_AttachReference_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_AttachReference_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_AttachReference_Event_Notify

// @f4 0x140ded480
namespace ns_BSTEventSource_DisarmedEvent_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_DisarmedEvent_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DisarmedEvent_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_Notify

// @f4 0x140ded780
namespace ns_BSTEventSource_FactionRankChange_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_FactionRankChange_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_FactionRankChange_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_Notify

// @f4 0x140deda80
namespace ns_BSTEventSource_GrandTheftHorse_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_GrandTheftHorse_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_GrandTheftHorse_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_Notify

// @f4 0x140dedd80
namespace ns_BSTEventSource_MurderCrime_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MurderCrime_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MurderCrime_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_Notify

// @f4 0x140dee080
namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify

// @f4 0x140dee380
namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MovementMessageUpdateRequestImmediate_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MovementMessageUpdateRequestImmediate_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_Notify

// @f4 0x140dee680
namespace ns_BSTEventSource_PlayerCommandTypeEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PlayerCommandTypeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PlayerCommandTypeEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerCommandTypeEvent_Notify

// @f4 0x140dee980
namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_bhkCharacterStateChangeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_bhkCharacterStateChangeEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_Notify

// @f4 0x140deece0
namespace ns_Actor_PayFine {
class Actor;

// src: RTTI (slot 220 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_PayFine(Actor* object)
{
}
}   // namespace ns_Actor_PayFine

// @f4 0x140deecf0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWantBlockChannel {
// External helper: reads a flag out of the object in the fourth argument.
void ActorWantBlockChannel_Actor_int_operator_call(void* a1, void* a2, bool a3, void* a4, int* out);

// The animation data channel layout this function needs: a pair of embedded objects, a cached
// result dword and an actor pointer.
struct Channel {
    void* unk00;
    void* unk08;
    void* unk10;
    int   result;
    void* actor;
};

int BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWantBlockChannel(Channel* self, bool b)
{
    int value;
    ActorWantBlockChannel_Actor_int_operator_call(&self->actor, &self->unk10, b, self->actor, &value);
    return self->result = value;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWantBlockChannel

// @f4 0x140deed30
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel {
extern "C" void ActorCCNormDotUpChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorCCNormDotUpChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel

// @f4 0x140deed80
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorDirectionChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void ActorDirectionChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorDirectionChannel(Object* object, uint8_t flag)
{
    float result;
    ActorDirectionChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorDirectionChannel

// @f4 0x140deedd0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorDirectionDegreesChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void ActorDirectionDegreesChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorDirectionDegreesChannel(Object* object, uint8_t flag)
{
    float result;
    ActorDirectionDegreesChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorDirectionDegreesChannel

// @f4 0x140deee20
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorLeftWeaponSpeedChannel {
extern "C" void ActorLeftWeaponSpeedChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorLeftWeaponSpeedChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorLeftWeaponSpeedChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorLeftWeaponSpeedChannel

// @f4 0x140deee70
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorPitchChannel {
extern "C" void ActorPitchChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorPitchChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorPitchChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorPitchChannel

// @f4 0x140deeec0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorPitchDeltaChannel {
extern "C" void ActorPitchDeltaChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorPitchDeltaChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorPitchDeltaChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorPitchDeltaChannel

// @f4 0x140deef10
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorRollChannel {
extern "C" void ActorRollChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorRollChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorRollChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorRollChannel

// @f4 0x140deef60
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorSpeedChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void ActorSpeedChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorSpeedChannel(Object* object, uint8_t flag)
{
    float result;
    ActorSpeedChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorSpeedChannel

// @f4 0x140deefb0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorSpeedSmoothedChannel {
struct Val { float v; };
struct Smoother
{
    char pad00[0x10];
    float state[2];         // 0x10
    Val val;          // 0x18
    char pad1c[4];
    char sub[0x28];         // 0x20
    void* source;           // 0x48
};

void ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(void* sub, void* state, uint8_t flag, void* source, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorSpeedSmoothedChannel(Smoother* self, uint8_t flag)
{
    Val r;
    ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(self->sub, self->state, flag, self->source, &r.v);
    Val t; t.v = r.v;
    self->val = t;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorSpeedSmoothedChannel

// @f4 0x140def000
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTimeDeltaChannel {
extern "C" void ActorTimeDeltaChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTimeDeltaChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorTimeDeltaChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTimeDeltaChannel

// @f4 0x140def050
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTurnDeltaChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void ActorTurnDeltaChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTurnDeltaChannel(Object* object, uint8_t flag)
{
    float result;
    ActorTurnDeltaChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTurnDeltaChannel

// @f4 0x140def0a0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTurnDeltaSmoothedChannel {
struct Val { float v; };
struct Smoother
{
    char pad00[0x10];
    float state[2];         // 0x10
    Val val;          // 0x18
    char pad1c[4];
    char sub[0x20];         // 0x20
    void* source;           // 0x40
};

void ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(void* sub, void* state, uint8_t flag, void* source, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTurnDeltaSmoothedChannel(Smoother* self, uint8_t flag)
{
    Val r;
    ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(self->sub, self->state, flag, self->source, &r.v);
    Val t; t.v = r.v;
    self->val = t;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTurnDeltaSmoothedChannel

// @f4 0x140def0f0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWeaponSpeedChannel {
extern "C" void ActorWeaponSpeedChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWeaponSpeedChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorWeaponSpeedChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWeaponSpeedChannel

// @f4 0x140def140
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCOnStairsChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
};

void ActorCCOnStairsChannel_Actor_bool_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, void* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCOnStairsChannel(Object* object, uint8_t flag)
{
    uint8_t result;
    ActorCCOnStairsChannel_Actor_bool_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown020, &result);
    object->unknown018 = result;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCOnStairsChannel

// @f4 0x140def180
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCSuportChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
};

void ActorCCSuportChannel_Actor_bool_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, void* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCSuportChannel(Object* object, uint8_t flag)
{
    uint8_t result;
    ActorCCSuportChannel_Actor_bool_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown020, &result);
    object->unknown018 = result;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCSuportChannel

// @f4 0x140def1c0
namespace ns_ActorUtils_ArmorRatingVisitor_PostProcess {
class TESObjectARMO;

struct ArmorList : BSScrapArrayAllocator, BSTArrayBase {
};

namespace ActorUtils {

// Visitor over an actor's worn armor.  src: RTTI (class name)
struct ArmorRatingVisitor {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ArmorList armors;

    void PostProcess(TESObjectARMO* armor);
};

// Appends the visited armor to the collected list.
void ArmorRatingVisitor::PostProcess(TESObjectARMO* armor)
{
    ArmorList& list = armors;
    uint32_t currentCapacity = list.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&list);
    uint32_t index = list.AddUninitialized(functor, currentCapacity, sizeof(TESObjectARMO*));
    if (index != 0xFFFFFFFF)
        new (static_cast<TESObjectARMO**>(list.data) + index) TESObjectARMO*(armor);
}

}
}   // namespace ns_ActorUtils_ArmorRatingVisitor_PostProcess

// @f4 0x140def2e0
namespace ns_ActorValue_QANIMATION_MULT {
struct Ret {
    char m_pad_0x0[0x30];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QANIMATION_MULT() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x30); }
}   // namespace ns_ActorValue_QANIMATION_MULT

// @f4 0x140def4f0
namespace ns_ActorValue_QBLINDNESS {
struct Ret {
    char m_pad_0x0[0x50];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBLINDNESS() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x50); }
}   // namespace ns_ActorValue_QBLINDNESS

// @f4 0x140def510
namespace ns_ActorValue_QBLOODY_MESS {
struct Ret {
    char m_pad_0x0[0x60];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBLOODY_MESS() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x60); }
}   // namespace ns_ActorValue_QBLOODY_MESS

// @f4 0x140def720
namespace ns_ActorValue_QDEAFNESS {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlotB0() {
    return BSTSingletonImplicit_ActorValue_QInstance()[22];
}
}   // namespace ns_ActorValue_QDEAFNESS

// @f4 0x140defc90
namespace ns_bhkCharacterController_QIsSwimming {
uint32_t hknpCharacterContext_getState(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool bhkCharacterController_QIsSwimming(char* arg0)
{
    uint32_t result1 = hknpCharacterContext_getState((arg0 + 0x2A0));
    bool value2 = result1 == 5;
    return value2;
}
}   // namespace ns_bhkCharacterController_QIsSwimming

// @f4 0x140defdb0
namespace ns_Actor_QLastRiddenMount {
// Copies the current global value into the caller's output slot and returns that slot.
extern int BSUntypedPointerHandle_21_5_hNull;

int* Actor_QLastRiddenMount(void* self, int* out) {
    *out = BSUntypedPointerHandle_21_5_hNull;
    return out;
}
}   // namespace ns_Actor_QLastRiddenMount

// @f4 0x140defdc0
namespace ns_MenuTopicManager_QLastSpeaker {
// MenuTopicManager_QLastSpeaker: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle MenuTopicManager_QLastSpeaker();
};

Handle Object::MenuTopicManager_QLastSpeaker()
{
    return Handle(handle);
}
}   // namespace ns_MenuTopicManager_QLastSpeaker

// @f4 0x140defdd0
namespace ns_DetectionState_QLastVisibleLocation {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1C;
};

void* DetectionState_QLastVisibleLocation(UnkObject* self) {
    return &self->unk1C;
}
}   // namespace ns_DetectionState_QLastVisibleLocation

// @f4 0x140defde0
namespace ns_FixedStrings_QLeftWeaponSpeed {
extern char FixedStrings_strLeftWeaponSpeed;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QLeftWeaponSpeed() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QLeftWeaponSpeed() const
{
    return &FixedStrings_strLeftWeaponSpeed;
}
}   // namespace ns_FixedStrings_QLeftWeaponSpeed

// @f4 0x140defdf0
namespace ns_CFilter_QLinkedGroup {
struct Object
{
    uint32_t CFilter_QLinkedGroup() const;

    uint32_t unkBits : 15; // 0x00
    uint32_t flag : 1;    // bit 15
};

// Returns flag bit 15.
uint32_t Object::CFilter_QLinkedGroup() const
{
    return flag;
}
}   // namespace ns_CFilter_QLinkedGroup

// @f4 0x140defe00
namespace ns_MovementMessageWarpToLocation_QLocation {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* MovementMessageWarpToLocation_QLocation(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_MovementMessageWarpToLocation_QLocation

// @f4 0x140defe10
namespace ns_FixedStrings_QLookAtOutOfRange {
extern char FixedStrings_strLookAtOutOfRange;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QLookAtOutOfRange() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QLookAtOutOfRange() const
{
    return &FixedStrings_strLookAtOutOfRange;
}
}   // namespace ns_FixedStrings_QLookAtOutOfRange

// @f4 0x140defe20
namespace ns_ActorValue_QMOVEMENT_NOISE_MULT {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot160() {
    return BSTSingletonImplicit_ActorValue_QInstance()[44];
}
}   // namespace ns_ActorValue_QMOVEMENT_NOISE_MULT

// @f4 0x140df00d0
namespace ns_ActorValue_QROTATION_SPEED_CONDITION {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot210() {
    return BSTSingletonImplicit_ActorValue_QInstance()[66];
}
}   // namespace ns_ActorValue_QROTATION_SPEED_CONDITION

// @f4 0x140df0180
namespace ns_ActorValue_QSNEAK {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot228() {
    return BSTSingletonImplicit_ActorValue_QInstance()[69];
}
}   // namespace ns_ActorValue_QSNEAK

// @f4 0x140df01a0
namespace ns_ActorValue_QSTAMINA {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot240() {
    return BSTSingletonImplicit_ActorValue_QInstance()[72];
}
}   // namespace ns_ActorValue_QSTAMINA

// @f4 0x140df01c0
namespace ns_ActorValue_QSUSPICIOUS {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot250() {
    return BSTSingletonImplicit_ActorValue_QInstance()[74];
}
}   // namespace ns_ActorValue_QSUSPICIOUS

// @f4 0x140df0260
namespace ns_Actor_QSpeakingDone {
// Whether the actor is done speaking: bit 0x20 of its flags is clear.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 NiFlags.h
template <class Integral, class Owner>
class NiTFlags
{
public:
    Integral flags;   // 00
};

// src: RTTI (Actor), niFlags after CommonLibF4 Actor.h
class Actor
{
public:
    virtual ~Actor();

    bool QSpeakingDone() const;   // src: CommonLibF4 Actor.h (Actor slot 111; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x2C8];
    NiTFlags<uint32_t, Actor> niFlags;   // 2D0
};

bool Actor::QSpeakingDone() const
{
    return !static_cast<bool>((niFlags.flags >> 5) & 1);
}
}   // namespace ns_Actor_QSpeakingDone

// @f4 0x140df0270
namespace ns_PlayerCharacter_QSpeechChallengeReward {
// src: reasoned name (a flag test: bit 4 of the uint8_t at offset 0xE01; its real name is not known yet).
uint8_t PlayerCharacter_QSpeechChallengeReward(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0xE01) & 0x10) != 0;
}
}   // namespace ns_PlayerCharacter_QSpeechChallengeReward

// @f4 0x140df0280
namespace ns_FixedStrings_QStaggerMagnitude {
extern char FixedStrings_strStaggerMagnitude;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QStaggerMagnitude() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QStaggerMagnitude() const
{
    return &FixedStrings_strStaggerMagnitude;
}
}   // namespace ns_FixedStrings_QStaggerMagnitude

// @f4 0x140df0290
namespace ns_Actor_QStartSceneInfoRun {
// src: reasoned name (a flag test: bit 6 of the uint32_t at offset 0x440; its real name is not known yet).
uint8_t Actor_QStartSceneInfoRun(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x440) & 0x40) != 0;
}
}   // namespace ns_Actor_QStartSceneInfoRun

// @f4 0x140df02a0
namespace ns_BSTransformDeltaEvent_QStartTransform {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* BSTransformDeltaEvent_QStartTransform(UnkObject* self) {
    return &self->unk40;
}
}   // namespace ns_BSTransformDeltaEvent_QStartTransform

// @f4 0x140df02b0
namespace ns_MovementMessageSetStaticPath_QStaticPath {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int MovementMessageSetStaticPath_QStaticPath(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_MovementMessageSetStaticPath_QStaticPath

// @f4 0x140df02c0
namespace ns_TESFaction_QStealCrimeGoldMult {
float TESFaction_QStealCrimeGoldMult(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace ns_TESFaction_QStealCrimeGoldMult

// @f4 0x140df02d0
namespace ns_bhkWorld_QStepTime {
extern float bhkWorld_fStepTimeS;

float bhkWorld_QStepTime()
{
    return bhkWorld_fStepTimeS;
}
}   // namespace ns_bhkWorld_QStepTime

// @f4 0x140df02e0
namespace ns_CreatureSounds_QStopLoopWhenUnconscious {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int CreatureSounds_QStopLoopWhenUnconscious(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_CreatureSounds_QStopLoopWhenUnconscious

// @f4 0x140df02f0
namespace ns_TESTopicInfo_QSubtitlePriority {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
    uint8_t unk42;
};

unsigned int TESTopicInfo_QSubtitlePriority(UnkObject* self) {
    return self->unk42;
}
}   // namespace ns_TESTopicInfo_QSubtitlePriority

// @f4 0x140df0300
namespace ns_DialogueItem_QSubtitleShown {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint16_t unk3C;
    uint8_t unk3E;
};

unsigned int DialogueItem_QSubtitleShown(UnkObject* self) {
    return self->unk3E;
}
}   // namespace ns_DialogueItem_QSubtitleShown

// @f4 0x140df0310
namespace ns_bhkCharacterController_QSwimFloatHeight {
float bhkCharacterController_QSwimFloatHeight(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x344);
}
}   // namespace ns_bhkCharacterController_QSwimFloatHeight

// @f4 0x140df0320
namespace ns_FixedStrings_QSyncForwardState {
extern char FixedStrings_strSyncForwardState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncForwardState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncForwardState() const
{
    return &FixedStrings_strSyncForwardState;
}
}   // namespace ns_FixedStrings_QSyncForwardState

// @f4 0x140df0330
namespace ns_FixedStrings_QSyncJumpState {
extern char FixedStrings_strSyncJumpState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncJumpState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncJumpState() const
{
    return &FixedStrings_strSyncJumpState;
}
}   // namespace ns_FixedStrings_QSyncJumpState

// @f4 0x140df0340
namespace ns_FixedStrings_QSyncLocomotionState {
extern char FixedStrings_strSyncLocomotionState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncLocomotionState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncLocomotionState() const
{
    return &FixedStrings_strSyncLocomotionState;
}
}   // namespace ns_FixedStrings_QSyncLocomotionState

// @f4 0x140df0350
namespace ns_FixedStrings_QSyncSightedState {
extern char FixedStrings_strSyncSightedState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncSightedState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncSightedState() const
{
    return &FixedStrings_strSyncSightedState;
}
}   // namespace ns_FixedStrings_QSyncSightedState

// @f4 0x140df0360
namespace ns_FixedStrings_QSyncStrafeState {
extern char FixedStrings_strSyncStrafeState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncStrafeState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncStrafeState() const
{
    return &FixedStrings_strSyncStrafeState;
}
}   // namespace ns_FixedStrings_QSyncStrafeState

// @f4 0x140df0370
namespace ns_FixedStrings_QSyncTurnState {
extern char FixedStrings_strSyncTurnState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncTurnState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncTurnState() const
{
    return &FixedStrings_strSyncTurnState;
}
}   // namespace ns_FixedStrings_QSyncTurnState

// @f4 0x140df0380
namespace ns_BSBoneMap_QTag {
extern char BSBoneMap_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSBoneMap_QTag() const;
};

const void* BGSProcedureRangeExecState::BSBoneMap_QTag() const
{
    return &BSBoneMap_TagS;
}
}   // namespace ns_BSBoneMap_QTag

// @f4 0x140df0390
namespace ns_ExtraCanTalkToPlayer_QTalkToPlayer {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int ExtraCanTalkToPlayer_QTalkToPlayer(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_ExtraCanTalkToPlayer_QTalkToPlayer

// @f4 0x140df03a0
namespace ns_PathingRequestFlyAction_QTargetCollisionGroup {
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
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    unsigned char pad190;
    unsigned char pad191;
    unsigned char pad192;
    unsigned char pad193;
    unsigned int unk194;
};

unsigned int PathingRequestFlyAction_QTargetCollisionGroup(C* self)
{
    return self->unk194;
}
}   // namespace ns_PathingRequestFlyAction_QTargetCollisionGroup

// @f4 0x140df03b0
namespace ns_RefrInteraction_QTargetHandle {
// RefrInteraction_QTargetHandle: returns the 32-bit handle at +0x14 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint32_t unk10;  // 10
    uint32_t handle;  // 14

    Handle RefrInteraction_QTargetHandle();
};

Handle Object::RefrInteraction_QTargetHandle()
{
    return Handle(handle);
}
}   // namespace ns_RefrInteraction_QTargetHandle

// @f4 0x140df03c0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTFreeListElem {
extern char BSTScatterTableKernel_deadbeef_BSTFreeListElem;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSTFreeListElem() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSTFreeListElem() const
{
    return &BSTScatterTableKernel_deadbeef_BSTFreeListElem;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTFreeListElem

// @f4 0x140df03d0
namespace ns_BGSBodyPart_QTessellationFactor {
float BGSBodyPart_QTessellationFactor(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xe0);
}
}   // namespace ns_BGSBodyPart_QTessellationFactor

// @f4 0x140df03e0
namespace ns_bhkCharacterStateChangeEvent_QTo {
struct UnknownRecord
{
    int unk00;
    int unk04;
};
int bhkCharacterStateChangeEvent_QTo(const UnknownRecord* record)
{
    return record->unk04;
}
}   // namespace ns_bhkCharacterStateChangeEvent_QTo

// @f4 0x140df03f0
namespace ns_CalcEquippedWeightFunctor_QTotal {
// src: reasoned name - the owner of the float this accessor returns.
class FirstFieldHolder
{
public:
    uint64_t unk00;
    float unk08;
};

float CalcEquippedWeightFunctor_QTotal(FirstFieldHolder* object)
{
    return object->unk08;
}
}   // namespace ns_CalcEquippedWeightFunctor_QTotal

// @f4 0x140df0400
namespace ns_GetClothingValueVisitor_QTotal {
struct UnkObject {
    float unk00;
};

float GetClothingValueVisitor_QTotal(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_GetClothingValueVisitor_QTotal

// @f4 0x140df0410
namespace ns_AIProcess_QTrackedDamage {
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
    void* f50; void* f58; void* f60; void* f68; void* f70;
    void* f78; void* f80; void* f88; void* f90; void* f98;
    float value;
};

// src: reasoned — float getter at offset 0xa0
float AIProcess_QTrackedDamage(Self* self)
{
    return self->value;
}
}   // namespace ns_AIProcess_QTrackedDamage

// @f4 0x140df0420
namespace ns_PlayerCharacter_QTravelUseDoor {
// src: reasoned name (a flag test: bit 2 of the uint8_t at offset 0xDFC; its real name is not known yet).
uint8_t PlayerCharacter_QTravelUseDoor(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0xDFC) & 0x4) != 0;
}
}   // namespace ns_PlayerCharacter_QTravelUseDoor

// @f4 0x140df0430
namespace ns_TESFaction_QTrespassCrimeGold {
// TESFaction_QTrespassCrimeGold: returns the 16-bit value at +0x96.
// src: reasoned (name unknown)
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
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint32_t unk90;  // 90
    uint16_t unk94;  // 94
    uint16_t value;  // 96

    uint16_t TESFaction_QTrespassCrimeGold();
};

uint16_t Object::TESFaction_QTrespassCrimeGold()
{
    return value;
}
}   // namespace ns_TESFaction_QTrespassCrimeGold

// @f4 0x140df0440
namespace ns_FixedStrings_QTweenPosition {
extern char FixedStrings_strTweenPosition;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QTweenPosition() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QTweenPosition() const
{
    return &FixedStrings_strTweenPosition;
}
}   // namespace ns_FixedStrings_QTweenPosition

// @f4 0x140df0450
namespace ns_FixedStrings_QTweenRotation {
extern char FixedStrings_strTweenRotation;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QTweenRotation() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QTweenRotation() const
{
    return &FixedStrings_strTweenRotation;
}
}   // namespace ns_FixedStrings_QTweenRotation

// @f4 0x140df0460
namespace ns_TESRace_QUseLowPriorityPushable {
struct Obj {
    char m_pad_0x0[0x1d8];
    unsigned m_value;
};

unsigned TESRace_QUseLowPriorityPushable(Obj* self) { return (self->m_value >> 21) & 1; }
}   // namespace ns_TESRace_QUseLowPriorityPushable

// @f4 0x140df0470
namespace ns_TESRace_QUseOptimalSpeeds {
struct Obj {
    char m_pad_0x0[0x1d8];
    unsigned m_value;
};

unsigned TESRace_QUseOptimalSpeeds(Obj* self) { return (self->m_value >> 17) & 1; }
}   // namespace ns_TESRace_QUseOptimalSpeeds

// @f4 0x140df0480
namespace ns_TESRace_QUseVelocityObstacles {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt1D8By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[118]) & 0x1;
}
}   // namespace ns_TESRace_QUseVelocityObstacles

// @f4 0x140df0490
namespace ns_TESForm_QUsedAsMovingPlatform {
// An object with a 32-bit flag word at +0x10 (its earlier fields are not known here).
struct FlagMaskObject
{
	void* unk00;
	void* unk08;
	unsigned int m_flags;  // 10

	bool TESForm_QUsedAsMovingPlatform() const;
};

// Tests flag bit 11.
bool FlagMaskObject::TESForm_QUsedAsMovingPlatform() const
{
	return (m_flags & 0x800) > 0;
}
}   // namespace ns_TESForm_QUsedAsMovingPlatform

// @f4 0x140df04a0
namespace ns_TESRace_QUsesLargeActorPathing {
struct Obj {
    char m_pad_0x0[0x1d8];
    unsigned m_value;
};

unsigned TESRace_QUsesLargeActorPathing(Obj* self) { return (self->m_value >> 11) & 1; }
}   // namespace ns_TESRace_QUsesLargeActorPathing

// @f4 0x140df04b0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSTFreeListElem {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSTFreeListElem(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSTFreeListElem

// @f4 0x140df04c0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_bhkNPCollisionObject {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_bhkNPCollisionObject(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_bhkNPCollisionObject

// @f4 0x140df04d0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSResponse {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSResponse(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSResponse

// @f4 0x140df04e0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_IHandlerFunctor {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_IHandlerFunctor(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_IHandlerFunctor

// @f4 0x140df04f0
namespace ns_BSTScatterTableEntry_QValue_BSTFreeListElem {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSTFreeListElem(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSTFreeListElem

// @f4 0x140df0500
namespace ns_BSTScatterTableEntry_QValue_bhkNPCollisionObject {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_bhkNPCollisionObject(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_bhkNPCollisionObject

// @f4 0x140df0510
namespace ns_BSTScatterTableEntry_QValue_BSResponse {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSResponse(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSResponse

// @f4 0x140df0520
namespace ns_BSTScatterTableEntry_QValue_IHandlerFunctor {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_IHandlerFunctor(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_IHandlerFunctor

// @f4 0x140df0530
namespace ns_TargetEntry_QVelocityAtHit {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* TargetEntry_QVelocityAtHit(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_TargetEntry_QVelocityAtHit

// @f4 0x140df0540
namespace ns_bhkCharacterController_QVelocityTime {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8; void* f200; void* f208; void* f210; void* f218; void* f220; void* f228; void* f230; void* f238; void* f240; void* f248; void* f250; void* f258; void* f260; void* f268; void* f270; void* f278; void* f280; void* f288; void* f290; void* f298; void* f2a0; void* f2a8; void* f2b0; void* f2b8; void* f2c0; void* f2c8; void* f2d0; void* f2d8; void* f2e0; void* f2e8; void* f2f0; void* f2f8; void* f300;
    float value;
};

// src: reasoned - field accessor at offset 0x308
float bhkCharacterController_QVelocityTime(Self* self)
{
    return self->value;
}
}   // namespace ns_bhkCharacterController_QVelocityTime

// @f4 0x140df0550
namespace ns_FixedStrings_QVelocityZ {
extern char FixedStrings_strVelocityZ;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QVelocityZ() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QVelocityZ() const
{
    return &FixedStrings_strVelocityZ;
}
}   // namespace ns_FixedStrings_QVelocityZ

// @f4 0x140df0560
namespace ns_TESFaction_QVendorBuysNonStolen {
// movzx eax, byte ptr [rcx + 0xb2]. // src: reasoned name

unsigned char TESFaction_QVendorBuysNonStolen(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xb2);
}
}   // namespace ns_TESFaction_QVendorBuysNonStolen

// @f4 0x140df0570
namespace ns_TESFaction_QVendorBuysStolen {
// movzx eax, byte ptr [rcx + 0xb0]. // src: reasoned name

unsigned char TESFaction_QVendorBuysStolen(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xb0);
}
}   // namespace ns_TESFaction_QVendorBuysStolen

// @f4 0x140df0580
namespace ns_TESFaction_QVendorNotBuySell {
// movzx eax, byte ptr [rcx + 0xb1]. // src: reasoned name

unsigned char TESFaction_QVendorNotBuySell(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xb1);
}
}   // namespace ns_TESFaction_QVendorNotBuySell

// @f4 0x140df0590
namespace ns_ActorValue_QWATER_WALKING {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot288() {
    return BSTSingletonImplicit_ActorValue_QInstance()[81];
}
}   // namespace ns_ActorValue_QWATER_WALKING

// @f4 0x140df05b0
namespace ns_ActorValue_QWEAP_RELOAD_SPEED_MULT {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot298() {
    return BSTSingletonImplicit_ActorValue_QInstance()[83];
}
}   // namespace ns_ActorValue_QWEAP_RELOAD_SPEED_MULT

// @f4 0x140df0630
namespace ns_BSTEventSource_BSMovementDataChangedEvent_RegisterSink {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_BSMovementDataChangedEvent_RegisterSink(EntryQueue* queue, void* item)
{
    if (!item)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == item)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSMovementDataChangedEvent_RegisterSink

// @f4 0x140df07e0
namespace ns_BSTEventSource_BSSubGraphActivationUpdate_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BSSubGraphActivationUpdate_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSSubGraphActivationUpdate_RegisterSink

// @f4 0x140df0990
namespace ns_BSTEventSource_ActorItemEquipped_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ActorItemEquipped_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_RegisterSink

// @f4 0x140df0b40
namespace ns_BSTEventSource_ActorKill_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ActorKill_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorKill_Event_RegisterSink

// @f4 0x140df0cf0
namespace ns_BSTEventSource_AssaultCrime_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_AssaultCrime_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_RegisterSink

// @f4 0x140df0ea0
namespace ns_BSTEventSource_AttachReference_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_AttachReference_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_AttachReference_Event_RegisterSink

// @f4 0x140df1050
namespace ns_BSTEventSource_DisarmedEvent_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_DisarmedEvent_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_RegisterSink

// @f4 0x140df1200
namespace ns_BSTEventSource_FactionRankChange_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_FactionRankChange_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_RegisterSink

// @f4 0x140df13b0
namespace ns_BSTEventSource_GrandTheftHorse_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_GrandTheftHorse_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_RegisterSink

// @f4 0x140df1560
namespace ns_BSTEventSource_MurderCrime_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_MurderCrime_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_RegisterSink

// @f4 0x140df1710
namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_bhkCharacterMoveFinishEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_RegisterSink

// @f4 0x140df18c0
namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_bhkCharacterStateChangeEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_RegisterSink

// @f4 0x140df1a70
namespace ns_BSTScatterTableBase_Rehash_BSTFreeListElem {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_Actor_3(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_BSTFreeListElem(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x198);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x10;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x198) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_Actor_3(self, *reinterpret_cast<void**>(base + 0x198), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTFreeListElem

// @f4 0x140df1b20
namespace ns_BSTScatterTableBase_Rehash_BSResponse {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_Actor_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BSResponse();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSResponse() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_Actor_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSResponse

// @f4 0x140df1c90
namespace ns_BSTSmartPointerIntrusiveRefCount_IMovementPlayIdleResult_Release {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_IMovementPlayIdleResult_Release(char* arg0)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*)>(arg0))[3](arg0);
        if (result2 == 0) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(arg0))[0](arg0, 1);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_IMovementPlayIdleResult_Release

// @f4 0x140df1ce0
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Remove {
void BSTArray_Actor_BSScrapArrayAllocator_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x8);
        base->size -= count;
    }
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Remove

// @f4 0x140df1d50
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_Remove {
void BSTArray_TESPackage_BSScrapArrayAllocator_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x8);
        base->size -= count;
    }
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_Remove

// @f4 0x140df1dc0
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Remove {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize10(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x10);
    entries->size -= count;
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Remove

// @f4 0x140df1e40
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveAt {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct LinkedRefChild
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BSTArrayIterator
{
    explicit BSTArrayIterator(LinkedRefChild* p) : ptr(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    LinkedRefChild* ptr;
};

struct SmallArray
{
    uint32_t flags;
    uint32_t pad04;
    LinkedRefChild* heapData;
    uint64_t inlineSlot1;
    BSTArrayBase base;

    LinkedRefChild* Data()
    {
        if (flags & 0x80000000)
            return (LinkedRefChild*)&heapData;
        return heapData;
    }
    BSTArrayIterator BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveAt(BSTArrayIterator aWhere);
};

void BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Remove(SmallArray* self, uint32_t index, uint32_t count);

BSTArrayIterator SmallArray::BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveAt(BSTArrayIterator aWhere)
{
    BSTArrayIterator where(aWhere);
    uint32_t index = (uint32_t)(where.ptr - Data());
    BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Remove(this, index, 1);
    if (base.size == 0)
        return BSTArrayIterator(0);
    return BSTArrayIterator(Data() + index);
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveAt

// @f4 0x140df1ed0
namespace ns_BSTHashMapBase_RemoveAt_BSTFreeListElem {
extern "C" void BSCRC32_GenerateCRC_2(void* out, uint32_t value, uint32_t zero);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem(void* self, void* a, uint32_t b, void* c, void* d);

struct Cls {
    uint8_t unk00[0x8];
    uint8_t unk08[0x198];
    void* ptr1a0;
};

extern "C" void BSTHashMapBase_RemoveAt_BSTFreeListElem(Cls* self, uint32_t* a, void* b)
{
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 8;
    uint32_t local40;
    BSCRC32_GenerateCRC_2(&local40, *a, 0);
    void* local50 = b;
    BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem(rsi, *reinterpret_cast<void**>(rsi + 0x198), local40, a, &local50);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSTFreeListElem

// @f4 0x140df1f30
namespace ns_BSTScatterTableKernel_RemoveAt_BSTFreeListElem {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSTFreeListElem(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSTFreeListElem

// @f4 0x140df1f60
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSTFreeListElem {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem(void* table, void* entries, uint32_t hash, const uint32_t* key, void** value);

bool BSTScatterTableBase_RemoveAtImpl_BSTFreeListElem(void* table, const uint32_t* key, void* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    void* entries = *reinterpret_cast<void**>(static_cast<uint8_t*>(table) + 0x198);
    void* tmp = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem(table, entries, hash, key, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSTFreeListElem

// @f4 0x140df1fc0
namespace ns_BSTArray_RemoveFast_BSMovementDataChangedEvent {
void BSTArray_RemoveFast_BSMovementDataChangedEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BSMovementDataChangedEvent

// @f4 0x140df2020
namespace ns_BSTArray_RemoveFast_BSSubGraphActivationUpdate {
void BSTArray_RemoveFast_BSSubGraphActivationUpdate(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BSSubGraphActivationUpdate

// @f4 0x140df2080
namespace ns_BSTArray_RemoveFast_ActorItemEquipped {
void BSTArray_RemoveFast_ActorItemEquipped(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_ActorItemEquipped

// @f4 0x140df20e0
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140df2140
namespace ns_BSTArray_RemoveFast_AssaultCrime {
void BSTArray_RemoveFast_AssaultCrime(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_AssaultCrime

// @f4 0x140df21a0
namespace ns_BSTArray_RemoveFast_AttachReference {
void BSTArray_RemoveFast_AttachReference(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_AttachReference

// @f4 0x140df2200
namespace ns_BSTArray_RemoveFast_DisarmedEvent {
void BSTArray_RemoveFast_DisarmedEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_DisarmedEvent

// @f4 0x140df2260
namespace ns_BSTArray_RemoveFast_FactionRankChange {
void BSTArray_RemoveFast_FactionRankChange(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_FactionRankChange

// @f4 0x140df22c0
namespace ns_BSTArray_RemoveFast_GrandTheftHorse {
void BSTArray_RemoveFast_GrandTheftHorse(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_GrandTheftHorse

// @f4 0x140df2320
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140df2380
namespace ns_BSTArray_RemoveFast_bhkCharacterMoveFinishEvent {
void BSTArray_RemoveFast_bhkCharacterMoveFinishEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_bhkCharacterMoveFinishEvent

// @f4 0x140df23e0
namespace ns_BSTArray_RemoveFast_bhkCharacterStateChangeEvent {
void BSTArray_RemoveFast_bhkCharacterStateChangeEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_bhkCharacterStateChangeEvent

// @f4 0x140df2440
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveFast_BSTArrayIterator {
struct IDLE_REPLAY_DELAY {
    unsigned char storage[16];
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>> DelayArray;
typedef BSTArrayIterator<IDLE_REPLAY_DELAY> DelayIterator;

template<>
// src: PC_PDB_2019 0x140df2440
DelayIterator DelayArray::RemoveFast(DelayIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(IDLE_REPLAY_DELAY));
    --size;
    return DelayIterator(*this, index);
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveFast_BSTArrayIterator

// @f4 0x140df2500
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveFast_uint {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize10(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x10);
    entries->size -= count;
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveFast_uint

// @f4 0x140df2560
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x140df25e0
namespace ns_BSTObjectArena_RemoveHeadPage_BSFixedString_float {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BSFixedString_float(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSFixedString_float

// @f4 0x140df2660
namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_Actor {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_NiPointer_Actor(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_Actor

// @f4 0x140df26e0
namespace ns_BSTObjectArena_RemoveHeadPage_BGSBodyPartDefs {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BGSBodyPartDefs::LIMB_ENUM (4 bytes, read from the page size).  src: reasoned
struct BGSBodyPartDefs_LIMB_ENUMItem {
    uint8_t bytes[0x4];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BGSBodyPartDefs_LIMB_ENUMItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSBodyPartDefs

// @f4 0x140df2780
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140df2810
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140df2960
namespace ns_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ResetImpl {
class Actor;

class ActorWantBlockChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, int, ActorWantBlockChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, int, ActorWantBlockChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ResetImpl

// @f4 0x140df2970
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorCCNormDotUpChannel {
class Actor;

class ActorCCNormDotUpChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorCCNormDotUpChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_ActorCCNormDotUpChannel(BSTAnimationGraphDataChannel<Actor, float, ActorCCNormDotUpChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorCCNormDotUpChannel

// @f4 0x140df2980
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ResetImpl {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ResetImpl();
};

void ActorDirectionChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ResetImpl()
{
    ActorDirectionChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ResetImpl

// @f4 0x140df2990
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorDirectionDegreesChannel {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_ActorDirectionDegreesChannel();
};

void ActorDirectionDegreesChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_ActorDirectionDegreesChannel()
{
    ActorDirectionDegreesChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorDirectionDegreesChannel

// @f4 0x140df29a0
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorLeftWeaponSpeedChannel {
class Actor;

class ActorLeftWeaponSpeedChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_ActorLeftWeaponSpeedChannel(BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorLeftWeaponSpeedChannel

// @f4 0x140df29b0
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ResetImpl {
class Actor;

class ActorPitchChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorPitchChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, float, ActorPitchChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ResetImpl

// @f4 0x140df29c0
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorPitchDeltaChannel {
class Actor;

class ActorPitchDeltaChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorPitchDeltaChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_ActorPitchDeltaChannel(BSTAnimationGraphDataChannel<Actor, float, ActorPitchDeltaChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorPitchDeltaChannel

// @f4 0x140df29d0
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ResetImpl {
class Actor;

class ActorRollChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorRollChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, float, ActorRollChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ResetImpl

// @f4 0x140df29e0
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel_ResetImpl {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel_ResetImpl();
};

void ActorSpeedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel_ResetImpl()
{
    ActorSpeedChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel_ResetImpl

// @f4 0x140df29f0
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorSpeedSmoothedChannel {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x48.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x27];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_ActorSpeedSmoothedChannel();
};

void ActorSpeedSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_ActorSpeedSmoothedChannel()
{
    ActorSpeedSmoothedChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorSpeedSmoothedChannel

// @f4 0x140df2a00
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ResetImpl {
class Actor;

class ActorTimeDeltaChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorTimeDeltaChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, float, ActorTimeDeltaChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ResetImpl

// @f4 0x140df2a10
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ResetImpl {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ResetImpl();
};

void ActorTurnDeltaChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ResetImpl()
{
    ActorTurnDeltaChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ResetImpl

// @f4 0x140df2a20
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorTurnDeltaSmoothedChannel {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_ActorTurnDeltaSmoothedChannel();
};

void ActorMovementDeltaSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_ActorTurnDeltaSmoothedChannel()
{
    ActorMovementDeltaSmoothedChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorTurnDeltaSmoothedChannel

// @f4 0x140df2a30
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorWeaponSpeedChannel {
class Actor;

class ActorWeaponSpeedChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorWeaponSpeedChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_ActorWeaponSpeedChannel(BSTAnimationGraphDataChannel<Actor, float, ActorWeaponSpeedChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorWeaponSpeedChannel

// @f4 0x140df2a40
namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ResetImpl {
class Actor;

class ActorCCOnStairsChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, bool, ActorCCOnStairsChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, bool, ActorCCOnStairsChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ResetImpl

// @f4 0x140df2a50
namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ResetImpl {
class Actor;

class ActorCCSuportChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, bool, ActorCCSuportChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, bool, ActorCCSuportChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ResetImpl

// @f4 0x140df2a60
namespace ns_CombatQueuedEventT_CombatAnimationEvent_SendEvent {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void CombatEventSource_NotifyInternal_CombatAnimationEvent_Actor_2(unsigned __int64, void*);
void CombatQueuedEventT_CombatAnimationEvent_SendEvent(Obj* self, unsigned __int64 a) { CombatEventSource_NotifyInternal_CombatAnimationEvent_Actor_2(a, self->m_arr); }
}   // namespace ns_CombatQueuedEventT_CombatAnimationEvent_SendEvent

// @f4 0x140df2a70
namespace ns_Actor_ServePrisonTime {
class Actor;

// src: RTTI (slot 219 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_ServePrisonTime(Actor* object)
{
}
}   // namespace ns_Actor_ServePrisonTime

// @f4 0x140df2a80
namespace ns_bhkCharacterControllerCinfo_SetAcrobatics {
struct Self {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - field accessor at offset 0x20
void bhkCharacterControllerCinfo_SetAcrobatics(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_bhkCharacterControllerCinfo_SetAcrobatics

// @f4 0x140df2a90
namespace ns_BSPathingRequest_SetActorFloatHeight {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0;
    float value;
};

// src: reasoned - field accessor at offset 0xc8
void BSPathingRequest_SetActorFloatHeight(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BSPathingRequest_SetActorFloatHeight

// @f4 0x140df2aa0
namespace ns_Actor_SetActorGuard {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask40000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x40000000;
    } else {
        fields[180] &= ~0x40000000;
    }
}
}   // namespace ns_Actor_SetActorGuard

// @f4 0x140df2ac0
namespace ns_BSPathingRequest_SetActorHeight {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; int f0c0;
    float value;
};

// src: reasoned - field accessor at offset 0xc4
void BSPathingRequest_SetActorHeight(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BSPathingRequest_SetActorHeight

// @f4 0x140df2ad0
namespace ns_HitData_SetAggressor {
// Stores the 32-bit value pointed at by src into the object's field at offset 0x40.
void HitData_SetAggressor(int* dest, const int* src)
{
    dest[16] = *src;
}
}   // namespace ns_HitData_SetAggressor

// @f4 0x140df2ae0
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_SetAllocSize {
struct SpellItem;  // SpellItem

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>
struct SpellItemPtrArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SpellItemPtrArraySmall8::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, sizeof(SpellItem*));
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_SetAllocSize

// @f4 0x140df2b20
namespace ns_BSTArray_SetAllocSize_BSAnimationGraphChannel {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSAnimationGraphChannel(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSAnimationGraphChannel(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSAnimationGraphChannel

// @f4 0x140df2bb0
namespace ns_TESIdleForm_SetAnimEventName {
// The engine's interned string type; the constructor owns one reference.
// src: reasoned name
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
};

// The object that stores an interned name at +0x50.  src: reasoned name
struct NamedObject {
    char pad00[0x50];
    BSFixedString name;   // +0x50
};

extern "C" void BSFixedString_operator_assign_2(BSFixedString* target, const BSFixedString& source);

// Interns the caller's text and stores it into the object's name slot.
// src: reasoned name
void TESIdleForm_SetAnimEventName(NamedObject* self, const char* text)
{
    BSFixedString_operator_assign_2(&self->name, BSFixedString(text));
}
}   // namespace ns_TESIdleForm_SetAnimEventName

// @f4 0x140df2be0
namespace ns_TESIdleForm_SetAnimFileName {
char* BSFixedString_ctor_char(uint64_t*);
void BSFixedString_operator_assign_2(char*, char*);
void BSFixedString_dtor(uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TESIdleForm_SetAnimFileName(char* arg0)
{
    uint64_t out1;
    char* result1 = BSFixedString_ctor_char(&out1);
    BSFixedString_operator_assign_2((arg0 + 0x58), result1);
    BSFixedString_dtor(&out1);
}
}   // namespace ns_TESIdleForm_SetAnimFileName

// @f4 0x140df2c30
namespace ns_BSTScatterTableKernel_SetAt_Actor_3 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTFreeListElem(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_Actor_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTFreeListElem(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Actor_3

// @f4 0x140df2d80
namespace ns_BSTScatterTableKernel_SetAt_Actor_4 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSResponse(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_Actor_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSResponse(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Actor_4

// @f4 0x140df2ed0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTFreeListElem_Actor_2 {
// addr: 0x140df2ed0
// src: public symbol PC_PDB_2019 0x140df2ed0
// BSTScatterTableBase<...ActorMovementMessageMap<16>...>::SetAtImpl(aKey, aValue)

struct RawMessageHandlerElem;
struct BSTScatterTableEntry;
struct NoOpPreviousValueFunctor {};

class LocalBSTScatterTableBase;

// BSCRC32::GenerateCRC
extern void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t value, uint32_t seed);

inline uint32_t CalculateHash(const uint32_t& aKey)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(result, aKey, 0);
    return result;
}

// BSTScatterTableKernel::SetAt, BSTScatterTableBase::Rehash
extern bool BSTScatterTableKernel_SetAt_Actor(LocalBSTScatterTableBase* self, BSTScatterTableEntry* entries, uint32_t hash, const uint32_t& key, RawMessageHandlerElem* const& value, NoOpPreviousValueFunctor& functor);
extern void BSTScatterTableBase_Rehash_BSTFreeListElem(LocalBSTScatterTableBase* self);

class LocalBSTScatterTableBase {
public:
    void BSTScatterTableBase_SetAtImpl_BSTFreeListElem(const uint32_t& aKey, RawMessageHandlerElem* const& aValue);

    char pad000[0x198];
    BSTScatterTableEntry* entries;
};

void LocalBSTScatterTableBase::BSTScatterTableBase_SetAtImpl_BSTFreeListElem(const uint32_t& aKey, RawMessageHandlerElem* const& aValue)
{
    const uint32_t hash = CalculateHash(aKey);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_Actor(this, entries, hash, aKey, aValue, functor)) {
        BSTScatterTableBase_Rehash_BSTFreeListElem(this);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTFreeListElem_Actor_2

// @f4 0x140df2f60
namespace ns_BSTScatterTableBase_SetAtImpl_Actor_2 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_Actor_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSResponse(HashMap* map);

void BSTScatterTableBase_SetAtImpl_Actor_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_Actor_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSResponse(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Actor_2

// @f4 0x140df3170
namespace ns_Actor_SetCannibal {
class Actor;

// src: RTTI (slot 224 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_SetCannibal(Actor* object)
{
}
}   // namespace ns_Actor_SetCannibal

// @f4 0x140df3180
namespace ns_FleePackage_SetCombatMode {
struct Obj {
    char m_pad[0xf9];
    unsigned char m_value;
};

void FleePackage_SetCombatMode(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_FleePackage_SetCombatMode

// @f4 0x140df3190
namespace ns_PlayerCharacter_SetCommandActorShouldRespond {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PlayerCharacter_SetCommandActorShouldRespond(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0xE02)) &= 0xF7;
    uint8_t value1 = arg1 & 1;
    uint8_t value2 = value1 << 3;
    *reinterpret_cast<uint8_t*>((arg0 + 0xE02)) |= value2;
}
}   // namespace ns_PlayerCharacter_SetCommandActorShouldRespond

// @f4 0x140df31b0
namespace ns_PlayerCharacter_SetCommandTimer {
// src: reasoned - float setter at 0xcd8
void PlayerCharacter_SetCommandTimer(void* self, float v)
{
    *(float*)((char*)self + 0xcd8) = v;
}
}   // namespace ns_PlayerCharacter_SetCommandTimer

// @f4 0x140df31c0
namespace ns_Crime_SetCrimeFaction {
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
    void* unk60;
};

void Crime_SetCrimeFaction(UnkObject* self, void* value) {
    self->unk60 = value;
}
}   // namespace ns_Crime_SetCrimeFaction

// @f4 0x140df31d0
namespace ns_Crime_SetCrimeGoldAdded {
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
};
void Crime_SetCrimeGoldAdded(UnknownRecord* record, int value)
{
    record->unk58 = value;
}
}   // namespace ns_Crime_SetCrimeGoldAdded

// @f4 0x140df31e0
namespace ns_TrespassPackage_SetCrimeNumber {
struct Obj {
    char m_pad[0xd8];
    int m_value;
};

void TrespassPackage_SetCrimeNumber(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_TrespassPackage_SetCrimeNumber

// @f4 0x140df31f0
namespace ns_Script_SetCrimeVictim {
extern __declspec(thread) uint64_t Script_pCrimeVictim;

void Script_SetCrimeVictim(uint64_t arg1)
{
    Script_pCrimeVictim = arg1;
}
}   // namespace ns_Script_SetCrimeVictim

// @f4 0x140df3210
namespace ns_Actor_SetDeadFlag {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask800(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x800;
    } else {
        fields[180] &= ~0x800;
    }
}
}   // namespace ns_Actor_SetDeadFlag

// @f4 0x140df3230
namespace ns_Actor_SetDelayUpdateScenegraph {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask1(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x1;
    } else {
        fields[180] &= ~0x1;
    }
}
}   // namespace ns_Actor_SetDelayUpdateScenegraph

// @f4 0x140df3250
namespace ns_DetectionLevels_SetDetectionLevels {
struct Self {
    short f00;
    short f02;
};

// src: reasoned — writes two 16-bit fields
void DetectionLevels_SetDetectionLevels(Self* self, short a, short b)
{
    self->f00 = a;
    self->f02 = b;
}
}   // namespace ns_DetectionLevels_SetDetectionLevels

// @f4 0x140df3260
namespace ns_DetectionState_SetDetectionTime {
// A float kept as a one-member struct.
struct DetectionState_SetDetectionTime_Value
{
    float value;
};

// Reasoned: stores the value at 0x48.
struct DetectionState_SetDetectionTime_Object
{
    void DetectionState_SetDetectionTime(float value);

    uint8_t             unk00[0x48];
    DetectionState_SetDetectionTime_Value stored; // 0x48
};

void DetectionState_SetDetectionTime_Object::DetectionState_SetDetectionTime(float value)
{
    DetectionState_SetDetectionTime_Value v = { value };
    stored = v;
}
}   // namespace ns_DetectionState_SetDetectionTime

// @f4 0x140df3270
namespace ns_TESPackage_SetDialogueWait {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt20Mask20(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[8] |= 0x20;
    } else {
        fields[8] &= ~0x20;
    }
}
}   // namespace ns_TESPackage_SetDialogueWait

// @f4 0x140df3280
namespace ns_CachedValues_SetDirty {
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    int f28;
    unsigned int value;
};

// src: reasoned — clears the given bits in the field at 0x2c
void CachedValues_SetDirty(Self* self, unsigned int mask)
{
    self->value &= ~mask;
}
}   // namespace ns_CachedValues_SetDirty

// @f4 0x140df3290
namespace ns_Actor_SetDoNotPadDuration {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask1000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x1000000;
    } else {
        fields[180] &= ~0x1000000;
    }
}
}   // namespace ns_Actor_SetDoNotPadDuration

// @f4 0x140df32b0
namespace ns_Actor_SetDoNotRunSayToCallBack {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask400(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x400;
    } else {
        fields[180] &= ~0x400;
    }
}
}   // namespace ns_Actor_SetDoNotRunSayToCallBack

// @f4 0x140df32d0
namespace ns_Actor_SetEVPBuffered {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask10000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x10000;
    } else {
        fields[180] &= ~0x10000;
    }
}
}   // namespace ns_Actor_SetEVPBuffered

// @f4 0x140df32f0
namespace ns_ExtraDismemberedLimbs_SetEaten {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    unsigned char unk1c;
};
void ExtraDismemberedLimbs_SetEaten(UnknownRecord* record, unsigned char value)
{
    record->unk1c = value;
}
}   // namespace ns_ExtraDismemberedLimbs_SetEaten

// @f4 0x140df3300
namespace ns_BSSimpleScaleController_SetEndScale {
struct ObjectWithFloat4c {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  uint32_t unk48;
  float value4c;
};

void BSSimpleScaleController_SetEndScale(ObjectWithFloat4c *object, float value) {
  object->value4c = value;
}
}   // namespace ns_BSSimpleScaleController_SetEndScale

// @f4 0x140df3310
namespace ns_BSSimpleScaleController_SetEndTime {
// Stores value into the object's float slot at offset 0x50, its twenty-first float field.
void BSSimpleScaleController_SetEndTime(float* fields, float value)
{
    fields[20] = value;
}
}   // namespace ns_BSSimpleScaleController_SetEndTime

// @f4 0x140df3320
namespace ns_Actor_SetEquippedWeight {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8; void* f200; void* f208; void* f210; void* f218; void* f220; void* f228; void* f230; void* f238; void* f240; void* f248; void* f250; void* f258; void* f260; void* f268; void* f270; void* f278; void* f280; void* f288; void* f290; void* f298; void* f2a0; void* f2a8; void* f2b0; void* f2b8; void* f2c0; void* f2c8; void* f2d0; void* f2d8; void* f2e0; void* f2e8; void* f2f0; void* f2f8; void* f300; void* f308; void* f310; void* f318; void* f320; void* f328; void* f330; void* f338; void* f340; void* f348; void* f350; void* f358; void* f360; void* f368; void* f370; void* f378; void* f380; void* f388; void* f390; void* f398; void* f3a0; int f3a8;
    float value;
};

// src: reasoned - field accessor at offset 0x3ac
void Actor_SetEquippedWeight(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_Actor_SetEquippedWeight

// @f4 0x140df3330
namespace ns_PlayerCharacter_SetEquippingAmmoCount {
struct Obj {
    char m_pad[0xd88];
    int m_value;
};

void PlayerCharacter_SetEquippingAmmoCount(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_PlayerCharacter_SetEquippingAmmoCount

// @f4 0x140df3340
namespace ns_Actor_SetEvalSceneStopCombat {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask4000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x4000;
    } else {
        fields[272] &= ~0x4000;
    }
}
}   // namespace ns_Actor_SetEvalSceneStopCombat

// @f4 0x140df3360
namespace ns_Actor_SetExclusiveBranch {
struct Obj {
    char m_pad_0x0[0x370];
    void* m_value;
};

void Actor_SetExclusiveBranch(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_Actor_SetExclusiveBranch

// @f4 0x140df3370
namespace ns_ActorPackage_SetFOEnableAggroRadiusBehavior {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void ActorPackage_SetFOEnableAggroRadiusBehavior(bool on);
};

// Turns flag 0x40 on or off.
void Flags::ActorPackage_SetFOEnableAggroRadiusBehavior(bool on)
{
    if (on)
        bits |= 0x40;
    else
        bits &= ~0x40;
}
}   // namespace ns_ActorPackage_SetFOEnableAggroRadiusBehavior

// @f4 0x140df3390
namespace ns_ActorPackage_SetFOEnableAvoidRadiationBehavior {
// ActorPackage_SetFOEnableAvoidRadiationBehavior: sets or clears flag 0x100 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void ActorPackage_SetFOEnableAvoidRadiationBehavior(bool a_set);
};

void Object::ActorPackage_SetFOEnableAvoidRadiationBehavior(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}
}   // namespace ns_ActorPackage_SetFOEnableAvoidRadiationBehavior

// @f4 0x140df33b0
namespace ns_ActorPackage_SetFOEnableFriendlyFireComments {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void ActorPackage_SetFOEnableFriendlyFireComments(bool on);
};

// Turns flag 0x20 on or off.
void Flags::ActorPackage_SetFOEnableFriendlyFireComments(bool on)
{
    if (on)
        bits |= 0x20;
    else
        bits &= ~0x20;
}
}   // namespace ns_ActorPackage_SetFOEnableFriendlyFireComments

// @f4 0x140df33d0
namespace ns_ActorPackage_SetFOEnableGreetCorpseBehavior {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void ActorPackage_SetFOEnableGreetCorpseBehavior(bool on);
};

// Turns flag 0x8 on or off.
void Flags::ActorPackage_SetFOEnableGreetCorpseBehavior(bool on)
{
    if (on)
        bits |= 0x8;
    else
        bits &= ~0x8;
}
}   // namespace ns_ActorPackage_SetFOEnableGreetCorpseBehavior

// @f4 0x140df33f0
namespace ns_ActorPackage_SetFOEnableHellosToPlayer {
void ActorPackage_SetFOEnableHellosToPlayer(void* alphaProperty, bool enabled)
{
    char* property = static_cast<char*>(alphaProperty);
    uint16_t& flags = *reinterpret_cast<uint16_t*>(property + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1;
}
}   // namespace ns_ActorPackage_SetFOEnableHellosToPlayer

// @f4 0x140df3410
namespace ns_ActorPackage_SetFOEnableObserveCombatBehavior {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void ActorPackage_SetFOEnableObserveCombatBehavior(bool on);
};

// Turns flag 0x4 on or off.
void Flags::ActorPackage_SetFOEnableObserveCombatBehavior(bool on)
{
    if (on)
        bits |= 0x4;
    else
        bits &= ~0x4;
}
}   // namespace ns_ActorPackage_SetFOEnableObserveCombatBehavior

// @f4 0x140df3430
namespace ns_ActorPackage_SetFOEnableReactionToPlayerActions {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void ActorPackage_SetFOEnableReactionToPlayerActions(bool on);
};

// Turns flag 0x10 on or off.
void Flags::ActorPackage_SetFOEnableReactionToPlayerActions(bool on)
{
    if (on)
        bits |= 0x10;
    else
        bits &= ~0x10;
}
}   // namespace ns_ActorPackage_SetFOEnableReactionToPlayerActions

// @f4 0x140df3450
namespace ns_ActorPackage_SetFOEnableWorldInteractions {
extern "C" void ActorPackage_SetFOEnableWorldInteractions(void* rcx, uint8_t r8)
{
    uint16_t* target = (uint16_t*)((uint8_t*)rcx + 0x28);

    if (r8 != 0)
    {
        *target |= 0x200;
    }
    else
    {
        *target &= 0xfdff;
    }
}
}   // namespace ns_ActorPackage_SetFOEnableWorldInteractions

// @f4 0x140df3470
namespace ns_Actor_SetFadingVoice {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask80(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x80;
    } else {
        fields[272] &= ~0x80;
    }
}
}   // namespace ns_Actor_SetFadingVoice

// @f4 0x140df3490
namespace ns_EquippedWeaponData_SetFireNode {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void EquippedWeaponData_SetFireNode(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace ns_EquippedWeaponData_SetFireNode

// @f4 0x140df34a0
namespace ns_ActorKnowledge_SetFlag {
// An object with 32-bit flags at +0x48.  src: reasoned name
struct Flags {
    char unknown000[0x48];
    uint32_t bits;

    void ActorKnowledge_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::ActorKnowledge_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace ns_ActorKnowledge_SetFlag

// @f4 0x140df34b0
namespace ns_CachedValues_SetFlag {
// An object with 32-bit flags at +0x2c.  src: reasoned name
struct Flags {
    char unknown000[0x2c];
    uint32_t bits;

    void CachedValues_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::CachedValues_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace ns_CachedValues_SetFlag

// @f4 0x140df34c0
namespace ns_bhkCharacterControllerCinfo_SetFlag {
// An object with 32-bit flags at +0x64.  src: reasoned name
struct Flags {
    char unknown000[0x64];
    uint32_t bits;

    void bhkCharacterControllerCinfo_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::bhkCharacterControllerCinfo_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace ns_bhkCharacterControllerCinfo_SetFlag

// @f4 0x140df34d0
namespace ns_FleePackage_SetFleeSucceeded {
struct Obj {
    char m_pad[0xfa];
    unsigned char m_value;
};

void FleePackage_SetFleeSucceeded(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_FleePackage_SetFleeSucceeded

// @f4 0x140df34e0
namespace ns_BSPathingActorAttributes_SetFloatHeight {
// The object whose float at 8 is written.
struct ScalarHolder
{
    uint64_t unk00;
    float value;
};

void BSPathingActorAttributes_SetFloatHeight(ScalarHolder* self, float value)
{
    self->value = value;
}
}   // namespace ns_BSPathingActorAttributes_SetFloatHeight

// @f4 0x140df34f0
namespace ns_TESPackage_SetFlyProceduralCrashLand {
// TESPackage_SetFlyProceduralCrashLand: sets or clears flag 0x2000 of the 16-bit flags at +0x2A.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t unk28;  // 28
    uint16_t flags;  // 2A

    void TESPackage_SetFlyProceduralCrashLand(bool a_set);
};

void Object::TESPackage_SetFlyProceduralCrashLand(bool a_set)
{
    if (a_set) {
        flags |= 0x2000;
    } else {
        flags &= ~0x2000;
    }
}
}   // namespace ns_TESPackage_SetFlyProceduralCrashLand

// @f4 0x140df3510
namespace ns_ActorState_SetFlyState {
// A flags word with a three-bit field at bit 14.  src: reasoned name
struct Flags
{
    char pad0[8];
    unsigned int m_uiLow : 14;   // bits 0..13
    unsigned int m_uiValue : 3;  // bits 14..16
    unsigned int m_uiHigh : 15;  // bits 17..31
};

// Stores the three-bit field.  src: reasoned name
bool ActorState_SetFlyState(Flags* self, unsigned int aValue)
{
    self->m_uiValue = aValue;
    return true;
}
}   // namespace ns_ActorState_SetFlyState

// @f4 0x140df3530
namespace ns_Crime_SetGuardResponding {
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
    unsigned char unk4c;
};
void Crime_SetGuardResponding(UnknownRecord* record, unsigned char value)
{
    record->unk4c = value;
}
}   // namespace ns_Crime_SetGuardResponding

// @f4 0x140df3540
namespace ns_Actor_SetHasSceneExtra {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x8;
    } else {
        fields[180] &= ~0x8;
    }
}
}   // namespace ns_Actor_SetHasSceneExtra

// @f4 0x140df3560
namespace ns_Actor_SetHeadingFixed {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask10(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x10;
    } else {
        fields[180] &= ~0x10;
    }
}
}   // namespace ns_Actor_SetHeadingFixed

// @f4 0x140df3580
namespace ns_BSPathingActorAttributes_SetHeight {
struct Self {
    int f000;
    float value;
};

// src: reasoned - field accessor at offset 0x4
void BSPathingActorAttributes_SetHeight(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BSPathingActorAttributes_SetHeight

// @f4 0x140df3590
namespace ns_TargetEntry_SetHit {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt8Mask1(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[2] |= 0x1;
    } else {
        fields[2] &= ~0x1;
    }
}
}   // namespace ns_TargetEntry_SetHit

// @f4 0x140df35a0
namespace ns_HitData_SetHitDirection {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void HitData_SetHitDirection(TargetStruct* dest, SourceStruct* src)
{
    dest->unk10 = src->unk00;
    dest->unk14 = src->unk04;
    dest->unk18 = src->unk08;
}
}   // namespace ns_HitData_SetHitDirection

// @f4 0x140df35c0
namespace ns_HitData_SetHitLocation {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}
}   // namespace ns_HitData_SetHitLocation

// @f4 0x140df35e0
namespace ns_bhkCharacterControllerCinfo_SetImmobile {
struct Obj {
    char m_pad[0x98];
    unsigned char m_value;
};

void bhkCharacterControllerCinfo_SetImmobile(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_bhkCharacterControllerCinfo_SetImmobile

// @f4 0x140df35f0
namespace ns_Actor_SetInDialoguewithPlayer {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x8;
    } else {
        fields[272] &= ~0x8;
    }
}
}   // namespace ns_Actor_SetInDialoguewithPlayer

// @f4 0x140df3610
namespace ns_Actor_SetInWater {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask40000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x40000;
    } else {
        fields[180] &= ~0x40000;
    }
}
}   // namespace ns_Actor_SetInWater

// @f4 0x140df3630
namespace ns_ActorState_SetInWrongProcessLevel {
struct Flags {
    char pad[0xc];
    uint32_t flags;
};

bool ActorState_SetInWrongProcessLevel(Flags* self, bool value)
{
    self->flags &= ~0x400u;
    self->flags |= (uint32_t)(value & 1) << 10;
    return true;
}
}   // namespace ns_ActorState_SetInWrongProcessLevel

// @f4 0x140df3650
namespace ns_ActorState_SetInteractingState {
struct Object;

struct Object
{
	char pad00[0xc];
	unsigned int uc;
};

void ActorState_SetInteractingState(Object* apThis, unsigned int auiArg1)
{
	apThis->uc = apThis->uc & 0xfff3ffff;
	apThis->uc = apThis->uc | (((unsigned int)auiArg1 & 3) << 0x12);
}
}   // namespace ns_ActorState_SetInteractingState

// @f4 0x140df3670
namespace ns_GuardActorPackageData_SetInterruptMode {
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
    unsigned char unk40;
};
void GuardActorPackageData_SetInterruptMode(UnknownRecord* record, unsigned char value)
{
    record->unk40 = value;
}
}   // namespace ns_GuardActorPackageData_SetInterruptMode

// @f4 0x140df3680
namespace ns_MagicTarget_SetInvisible {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt10Mask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[16] |= 0x2;
    } else {
        fields[16] &= ~0x2;
    }
}
}   // namespace ns_MagicTarget_SetInvisible

// @f4 0x140df3690
namespace ns_Actor_SetIsMount {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask2(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x2;
    } else {
        fields[271] &= ~0x2;
    }
}
}   // namespace ns_Actor_SetIsMount

// @f4 0x140df36b0
namespace ns_bhkCharacterControllerCinfo_SetKeepScaledCharacterStep {
struct Obj {
    char m_pad[0x94];
    unsigned char m_value;
};

void bhkCharacterControllerCinfo_SetKeepScaledCharacterStep(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_bhkCharacterControllerCinfo_SetKeepScaledCharacterStep

// @f4 0x140df36c0
namespace ns_FleePackage_SetKnowsTarget {
struct Obj {
    char m_pad[0xfb];
    unsigned char m_value;
};

void FleePackage_SetKnowsTarget(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_FleePackage_SetKnowsTarget

// @f4 0x140df36d0
namespace ns_Actor_SetLastRiddenMount {
// Does nothing (an empty override or callback).
void Actor_SetLastRiddenMount()
{
}
}   // namespace ns_Actor_SetLastRiddenMount

// @f4 0x140df36e0
namespace ns_bhkCharacterController_SetLinearVelocity {
extern "C" float fBS2HkScaleSC_Actor;

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Cls {
    void** vtable;
};

extern "C" void bhkCharacterController_SetLinearVelocity(Cls* self, Vec4* in)
{
    float s = fBS2HkScaleSC_Actor;
    Vec4 out;
    out.x = s * in->x;
    out.y = s * in->y;
    out.z = s * in->z;
    out.w = 0.0f;
    void** vt = self->vtable;
    typedef void (*Fn)(Cls*, Vec4*);
    Fn fn = reinterpret_cast<Fn>(vt[0x1d0 / 8]);
    fn(self, &out);
}
}   // namespace ns_bhkCharacterController_SetLinearVelocity

// @f4 0x140df38a0
namespace ns_bhkCharacterControllerCinfo_SetOrientation {
struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

extern "C" void bhkCharacterControllerCinfo_SetOrientation(void* self, Vec4* src)
{
    Vec4 tmp;
    tmp.x = src->y;
    tmp.y = src->z;
    tmp.z = src->w;
    tmp.w = src->x;
    void** vtable = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, Vec4*)>(vtable[2])(self, &tmp);
}
}   // namespace ns_bhkCharacterControllerCinfo_SetOrientation

// @f4 0x140df3950
namespace ns_bhkCharacterControllerCinfo_SetPosition {
extern __m128 vBS2HkScaleSC_Actor;

// Reasoned: passes the scaled vector to the virtual at 0x08.
class bhkCharacterControllerCinfo_SetPosition_Target
{
public:
    virtual void Unk000();
    virtual void Set(const __m128* value); // 0x08

    void bhkCharacterControllerCinfo_SetPosition(const __m128* value);
};

void bhkCharacterControllerCinfo_SetPosition_Target::bhkCharacterControllerCinfo_SetPosition(const __m128* value)
{
    __m128 scaled = _mm_mul_ps(*value, vBS2HkScaleSC_Actor);
    Set(&scaled);
}
}   // namespace ns_bhkCharacterControllerCinfo_SetPosition

// @f4 0x140df3c00
namespace ns_Actor_SetSpeakingDone {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask20(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x20;
    } else {
        fields[180] &= ~0x20;
    }
}
}   // namespace ns_Actor_SetSpeakingDone

// @f4 0x140df3c20
namespace ns_ActorState_SetSprinting {
void ActorState_DoClearMoveModeBits(char*, uint32_t);
void ActorState_DoSetMoveModeBits(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ActorState_SetSprinting(char* arg0, uint8_t arg1)
{
    if (arg1 != 0) {
        ActorState_DoSetMoveModeBits(arg0, 0x100);
        return true;
    }
    ActorState_DoClearMoveModeBits(arg0, 0x100);
    return true;
}
}   // namespace ns_ActorState_SetSprinting

// @f4 0x140df3d30
namespace ns_ActorState_SetSwimming {
void ActorState_DoClearMoveModeBits(char*, uint32_t);
void ActorState_DoSetMoveModeBits(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ActorState_SetSwimming(char* arg0, uint8_t arg1)
{
    if (arg1 != 0) {
        ActorState_DoSetMoveModeBits(arg0, 0x400);
        return true;
    }
    ActorState_DoClearMoveModeBits(arg0, 0x400);
    return true;
}
}   // namespace ns_ActorState_SetSwimming

// @f4 0x140df3f60
namespace ns_Actor_SetVampireFeed {
class Actor;

// src: RTTI (slot 226 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_SetVampireFeed(Actor* object)
{
}
}   // namespace ns_Actor_SetVampireFeed

// @f4 0x140df3f70
namespace ns_Actor_SetVoiceFileDone {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask100(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x100;
    } else {
        fields[180] &= ~0x100;
    }
}
}   // namespace ns_Actor_SetVoiceFileDone

// @f4 0x140df3f90
namespace ns_Actor_SetWasInFrustum {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask200000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x200000;
    } else {
        fields[180] &= ~0x200000;
    }
}
}   // namespace ns_Actor_SetWasInFrustum

// @f4 0x140df3fb0
namespace ns_bhkCharacterControllerCinfo_SetWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void bhkCharacterControllerCinfo_SetWorld(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace ns_bhkCharacterControllerCinfo_SetWorld

// @f4 0x140df3fc0
namespace ns_FindTriangleForLocationFilterCheckDeltaZ_Setup {
// An object holding a pair of floats at +0x8/+0xC (its first field is not known here).
struct FloatPairHolder
{
	void* unk00;
	float m_first;   // 08
	float m_second;  // 0C

	void FindTriangleForLocationFilterCheckDeltaZ_Setup(float a_first, float a_second);
};

// Sets both floats of the pair.
void FloatPairHolder::FindTriangleForLocationFilterCheckDeltaZ_Setup(float a_first, float a_second)
{
	m_first = a_first;
	m_second = a_second;
}
}   // namespace ns_FindTriangleForLocationFilterCheckDeltaZ_Setup

// @f4 0x140df3fd0
namespace ns_IMovementState_ShouldDecelerateToStop {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
};


void IMovementState_ShouldDecelerateToStop(Object* apArg1)
{
    apArg1->vf28();
}
}   // namespace ns_IMovementState_ShouldDecelerateToStop

// @f4 0x140df3fe0
namespace ns_Actor_ShouldDoCharacterUpdate {
class Actor;

bool Actor_ShouldDoCharacterUpdate(const Actor*)
{
    return true;
}
}   // namespace ns_Actor_ShouldDoCharacterUpdate

// @f4 0x140df3ff0
namespace ns_PlayerCharacter_ShouldFollowerSupressIdleChatter {
// Reasoned: the top bit of the flag byte at 0xe01.
struct PlayerCharacter_ShouldFollowerSupressIdleChatter_Object
{
    uint8_t PlayerCharacter_ShouldFollowerSupressIdleChatter() const;

    uint8_t unk000[0xe01];
    uint8_t unkLow : 7; // 0xe01
    uint8_t top : 1;    // bit 7
};

uint8_t PlayerCharacter_ShouldFollowerSupressIdleChatter_Object::PlayerCharacter_ShouldFollowerSupressIdleChatter() const
{
    return top;
}
}   // namespace ns_PlayerCharacter_ShouldFollowerSupressIdleChatter

// @f4 0x140df4000
namespace ns_Actor_ShouldHandleEquipNow {
void Actor_IsEquipReady();

void Actor_ShouldHandleEquipNow(void)
{
    Actor_IsEquipReady();
    return;
}
}   // namespace ns_Actor_ShouldHandleEquipNow

// @f4 0x140df4010
namespace ns_ActorUtils_ArmorRatingVisitor_ShouldProcess {
struct Cls {
    uint8_t unk00[0x28];
    void** data;
    uint8_t unk30[0x8];
    uint32_t count;
};

extern "C" bool ActorUtils_ArmorRatingVisitor_ShouldProcess(Cls* self, void* value)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            if (*(void**)((uint8_t*)self->data + offset) == value) {
                idx = i;
            }
            ++i;
            offset += 8;
        } while (i < count);
    }
    return idx == 0xFFFFFFFF;
}
}   // namespace ns_ActorUtils_ArmorRatingVisitor_ShouldProcess

// @f4 0x140df4090
namespace ns_NiPoint3_UnitizeVector {
extern unsigned* NiPoint3_ms_pSqrtTable;
static float ReciprocalLength(float f){unsigned* bits=reinterpret_cast<unsigned*>(&f);float reciprocal;if(*bits==0)reciprocal=0;else{short exponent=(short)((*bits>>23)-0x7f);*bits&=0x7fffff;if(exponent&1)*bits|=0x800000;exponent>>=1;*bits=NiPoint3_ms_pSqrtTable[*bits>>16]|((exponent+0x7f)<<23);reciprocal=1.0f/f;}return reciprocal;}
void NiPoint3_UnitizeVector(float* v){float reciprocal=ReciprocalLength(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]);v[0]*=reciprocal;v[1]*=reciprocal;v[2]*=reciprocal;}
}   // namespace ns_NiPoint3_UnitizeVector

// @f4 0x140df4140
namespace ns_Calendar_UnpackDay {
// src: reasoned — masks a value to its low 9 bits
unsigned int Calendar_UnpackDay(unsigned int value)
{
    return value & 0x1ff;
}
}   // namespace ns_Calendar_UnpackDay

// @f4 0x140df4150
namespace ns_BSTEventSource_BSMovementDataChangedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSMovementDataChangedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSMovementDataChangedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSMovementDataChangedEvent_UnregisterSink

// @f4 0x140df42f0
namespace ns_BSTEventSource_BSSubGraphActivationUpdate_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSSubGraphActivationUpdate(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSSubGraphActivationUpdate(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSSubGraphActivationUpdate_UnregisterSink

// @f4 0x140df4490
namespace ns_BSTEventSource_ActorItemEquipped_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ActorItemEquipped(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_ActorItemEquipped(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_UnregisterSink

// @f4 0x140df4630
namespace ns_BSTEventSource_ActorKill_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ActorKill_Event_UnregisterSink

// @f4 0x140df47d0
namespace ns_BSTEventSource_AssaultCrime_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_AssaultCrime(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_AssaultCrime(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_UnregisterSink

// @f4 0x140df4970
namespace ns_BSTEventSource_AttachReference_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_AttachReference(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_AttachReference(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_AttachReference_Event_UnregisterSink

// @f4 0x140df4b10
namespace ns_BSTEventSource_DisarmedEvent_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_DisarmedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_DisarmedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_UnregisterSink

// @f4 0x140df4cb0
namespace ns_BSTEventSource_FactionRankChange_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_FactionRankChange(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_FactionRankChange(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_UnregisterSink

// @f4 0x140df4e50
namespace ns_BSTEventSource_GrandTheftHorse_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_GrandTheftHorse(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_GrandTheftHorse(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_UnregisterSink

// @f4 0x140df4ff0
namespace ns_BSTEventSource_MurderCrime_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_UnregisterSink

// @f4 0x140df5190
namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_bhkCharacterMoveFinishEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_bhkCharacterMoveFinishEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_UnregisterSink

// @f4 0x140df5330
namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_bhkCharacterStateChangeEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_bhkCharacterStateChangeEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_UnregisterSink

// @f4 0x140df54f0
namespace ns_AddPackagesToListFunc_VisitPackage {
struct Container
{
    uint8_t unknown000[8];
    void* unknown008;
};

void AddUnique_TESPackage_BSScrapArrayAllocator(void* object, void** value);

int AddPackagesToListFunc_VisitPackage(Container* object, void* value)
{
    if (value != nullptr)
    {
        AddUnique_TESPackage_BSScrapArrayAllocator(object->unknown008, &value);
    }
    return 1;
}
}   // namespace ns_AddPackagesToListFunc_VisitPackage

// @f4 0x140df5520
namespace ns_QualifyAsCurrentPackage_VisitPackage {
extern "C" bool TESPackage_QualifyAsCurrentPackage(void* self, void* arg);

struct QualifyAsCurrentPackage_VisitPackage_Struct {
    uint64_t unk00;
    void* unk08;
    void* unk10;
};

extern "C" int32_t QualifyAsCurrentPackage_VisitPackage(QualifyAsCurrentPackage_VisitPackage_Struct* self, void* arg)
{
    if (arg != nullptr && TESPackage_QualifyAsCurrentPackage(arg, self->unk08)) {
        self->unk10 = arg;
        return 0;
    }
    return 1;
}
}   // namespace ns_QualifyAsCurrentPackage_VisitPackage

// @f4 0x140df57f0
namespace ns_BSTObjectArena_begin_BGSBodyPartDefs {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_begin_BGSBodyPartDefs

// @f4 0x140df5bf0
namespace ns_BSTObjectDictionary_getObjectDefinition_BSResponse {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t data, uint32_t seed) throw();    // CRC32 of a 64-bit value

class Registry
{
public:
    bool BSTObjectDictionary_getObjectDefinition_BSResponse(const uint64_t* key, void* value);
    bool ResponseDefinitionMissPolicy_OnMiss(const uint64_t* key, void* value) throw();

    char pad00[0x20];
    struct Map
    {
        bool BSTScatterTableKernel_GetAt_Actor_3(void* entries, uint32_t hash, const uint64_t* key, void* value) throw();
        void BSTScatterTableBase_SetAtImpl_Actor_2(const uint64_t* key, void* value) throw();

        char pad00[0x20];
        void* entries;      // 0x20
    } map;                  // 0x20
    BSSpinLock lock;        // 0x48
};

// Adds the key's value under the lock: an existing entry is updated in place; otherwise ResponseDefinitionMissPolicy_OnMiss decides whether to insert.
bool Registry::BSTObjectDictionary_getObjectDefinition_BSResponse(const uint64_t* key, void* value)
{
    bool result = true;
    BSAutoLock guard(&lock);
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, *key, 0);
    Map& table = map;
    if (!table.BSTScatterTableKernel_GetAt_Actor_3(table.entries, hash, key, value))
    {
        if (ResponseDefinitionMissPolicy_OnMiss(key, value))
            table.BSTScatterTableBase_SetAtImpl_Actor_2(key, value);
        else
            result = false;
    }
    return result;
}
}   // namespace ns_BSTObjectDictionary_getObjectDefinition_BSResponse

// @f4 0x140df5ce0
namespace ns_BSResponse_handleEvent {
uint64_t BSResponse_handleEventHelper(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSResponse_handleEvent(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint8_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = BSResponse_handleEventHelper(arg1, arg2, arg3, arg4, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_BSResponse_handleEvent

// @f4 0x140df5e20
namespace ns_hkQuaternionf_mul {
void hkQuaternionf_mul(__m128* a, const __m128* b)
{
    __m128 va = *a;
    __m128 vb = *b;
    __m128 cross = _mm_shuffle_ps(
        _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(vb, vb, 0xc9), va),
                   _mm_mul_ps(_mm_shuffle_ps(va, va, 0xc9), vb)),
        _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(vb, vb, 0xc9), va),
                   _mm_mul_ps(_mm_shuffle_ps(va, va, 0xc9), vb)),
        0xc9);
    __m128 aw = _mm_shuffle_ps(va, va, 0xff);
    __m128 bw = _mm_shuffle_ps(vb, vb, 0xff);
    __m128 r = _mm_add_ps(_mm_add_ps(cross, _mm_mul_ps(aw, vb)), _mm_mul_ps(bw, va));
    __m128 d = _mm_mul_ps(vb, va);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(d, d, 0x55), _mm_shuffle_ps(d, d, 0)),
                            _mm_shuffle_ps(d, d, 0xaa));
    __m128 w = _mm_sub_ps(_mm_mul_ps(bw, aw), sum);
    *a = _mm_shuffle_ps(r, _mm_unpackhi_ps(r, w), 0xc4);
}
}   // namespace ns_hkQuaternionf_mul

// @f4 0x142aa4bb0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor

// @f4 0x142aa4be0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor

// @f4 0x142aa4bf0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Actor {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Actor

// @f4 0x142aa4c40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor

// @f4 0x142aa4c50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor

// @f4 0x142aa4c60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor

// @f4 0x142aa4c70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Actor

// @f4 0x142aa4c80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor

// @f4 0x142aa4c90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor

// @f4 0x142aa4ca0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Actor

// @f4 0x142aa4cb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Actor

// @f4 0x142aa4cc0
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor {
extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor();

void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor

// @f4 0x142aa4d40
namespace ns_init_BSAttachTechniques_AttachTechniqueM_Actor {
void atexit_BSAttachTechniques_AttachTechniqueM_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_Actor()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_Actor);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_Actor

// @f4 0x142aa4d50
namespace ns_init_AttachReference_BGSAttachReferenceEventSource {
// src: PC_PDB_2019 0x142aa4d50
// AttachReference::`dynamic initializer for 'BGSAttachReferenceEventSource''

extern volatile unsigned long long AttachReference_BGSAttachReferenceEventSource;
extern volatile unsigned int AttachReference_BGSAttachReferenceEventSource_mLock_uiLockCount;
extern char AttachReference_BGSAttachReferenceEventSource_pSinksA_pBuffer[];
extern char AttachReference_BGSAttachReferenceEventSource_pSinksA_iSize[];
extern char AttachReference_BGSAttachReferenceEventSource_pPendingRegistersA_pBuffer[];
extern char AttachReference_BGSAttachReferenceEventSource_pPendingRegistersA_iSize[];
extern char AttachReference_BGSAttachReferenceEventSource_pPendingUnregistersA_pBuffer[];
extern char AttachReference_BGSAttachReferenceEventSource_pPendingUnregistersA_iSize[];
extern char AttachReference_BGSAttachReferenceEventSource_cNotifying[];
extern void atexit_AttachReference_BGSAttachReferenceEventSource();

extern "C" {
    void BSTArrayHeapAllocator_ctor(void*);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
    void BSTArrayBase_ctor(void*);   // BSTArrayBase::BSTArrayBase
}

// src: PC_PDB_2019 0x142aa4d50
namespace AttachReference {
void dynamic_initializer_for_BGSAttachReferenceEventSource() {
    AttachReference_BGSAttachReferenceEventSource_mLock_uiLockCount = 0;
    unsigned long long guard = AttachReference_BGSAttachReferenceEventSource;
    (void)guard;
    BSTArrayHeapAllocator_ctor(AttachReference_BGSAttachReferenceEventSource_pSinksA_pBuffer);
    BSTArrayBase_ctor(AttachReference_BGSAttachReferenceEventSource_pSinksA_iSize);
    BSTArrayHeapAllocator_ctor(AttachReference_BGSAttachReferenceEventSource_pPendingRegistersA_pBuffer);
    BSTArrayBase_ctor(AttachReference_BGSAttachReferenceEventSource_pPendingRegistersA_iSize);
    BSTArrayHeapAllocator_ctor(AttachReference_BGSAttachReferenceEventSource_pPendingUnregistersA_pBuffer);
    BSTArrayBase_ctor(AttachReference_BGSAttachReferenceEventSource_pPendingUnregistersA_iSize);
    *(char*)AttachReference_BGSAttachReferenceEventSource_cNotifying = 0;
    atexit(atexit_AttachReference_BGSAttachReferenceEventSource);
}
}
}   // namespace ns_init_AttachReference_BGSAttachReferenceEventSource

// @f4 0x142aa4dd0
namespace ns_init_ChangeProcessLock {
extern int ChangeProcessLock_uiLockCount;

void init_ChangeProcessLock()
{
    ChangeProcessLock_uiLockCount = 0;
}
}   // namespace ns_init_ChangeProcessLock

// @f4 0x142aa4de0
namespace ns_init_DEG_15_Actor {
extern float DEG_1_Actor;
extern float real_41700000;
extern float DEG_15_Actor;

void init_DEG_15_Actor()
{
	DEG_15_Actor = real_41700000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_15_Actor

// @f4 0x142aa4e00
namespace ns_init_DEG_180_Actor {
extern float DEG_1_Actor;
extern float real_43340000;
extern float DEG_180_Actor;

void init_DEG_180_Actor()
{
	DEG_180_Actor = real_43340000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_180_Actor

// @f4 0x142aa4e20
namespace ns_init_DEG_1_Actor {
extern float DEG_TO_RAD_Actor;
extern float DEG_1_Actor;

void init_DEG_1_Actor()
{
    DEG_1_Actor = DEG_TO_RAD_Actor;
}
}   // namespace ns_init_DEG_1_Actor
