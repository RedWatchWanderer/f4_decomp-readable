// Functions of game/interface/menus/HUDTypes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b37b50
namespace ns_nsHUDTypes_ObjectiveData_ctor_HUDNotificationEvent {
extern "C" void BSFixedStringCS_ctor_BSFixedString(void* self, void* other);
extern "C" void* HUDCRC32_HDT_OBJECTIVE_ADDED;

struct Cls {
    uint8_t unk00[8];
    bool field_08;
    bool field_09;
};

extern "C" Cls* nsHUDTypes_ObjectiveData_ctor_HUDNotificationEvent(Cls* self, void* other)
{
    BSFixedStringCS_ctor_BSFixedString(self, static_cast<uint8_t*>(other) + 8);
    self->field_08 = *static_cast<void**>(other) != HUDCRC32_HDT_OBJECTIVE_ADDED;
    if (*static_cast<void**>(other) == HUDCRC32_HDT_OBJECTIVE_ADDED &&
        (static_cast<uint8_t*>(*reinterpret_cast<void**>(static_cast<uint8_t*>(other) + 0x18))[0x20] & 1) > 0) {
        self->field_09 = true;
        return self;
    }
    self->field_09 = false;
    return self;
}
}   // namespace ns_nsHUDTypes_ObjectiveData_ctor_HUDNotificationEvent

// @f4 0x140b37eb0
namespace ns_lambda_825a184f_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_825a184f_operator_call: notify the optional object, then report success.
int lambda_825a184f_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_lambda_825a184f_operator_call

// @f4 0x140b37ee0
namespace ns_lambda_825a184f_helper_func_cdecl {
// src: PDB 1.10.155  (BGSBaseAlias_vtbl)
struct BGSBaseAlias
{
    virtual void Destroy() {}
    virtual bool Load(void*) { return false; }
    virtual void InitItem(void*) {}
    virtual void* QType() { return nullptr; }
    virtual void* QExternalQuest() { return nullptr; }
    virtual void ClearExternalQuest() {}
    virtual void UpdateFromExternalAlias() {}
    virtual void* GetLinkedAlias() { return nullptr; }
};

// Callback that refreshes an alias from its external source; result is a ForEachRes.
// src: PDB 1.10.155
__int64 lambda_825a184f_helper_func_cdecl(BGSBaseAlias* apAlias)
{
    if (apAlias != nullptr)
        apAlias->UpdateFromExternalAlias();
    return 1;
}
}   // namespace ns_lambda_825a184f_helper_func_cdecl

// @f4 0x140b37f10
namespace ns_BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_ctor

// @f4 0x142a843f0
namespace ns_init_strCompleteQuestSound {
class BSFixedString;

extern BSFixedString strCompleteQuestSound_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strCompleteQuestSound();

// src: The initializer's string literal supplies the name.
void InitializeUIQuestCompleteFixedString()
{
    BSFixedString_ctor_char(&strCompleteQuestSound_HUDTypes, "UIQuestComplete");
    atexit_atonexit(atexit_strCompleteQuestSound);
}
}   // namespace ns_init_strCompleteQuestSound

// @f4 0x142a84420
namespace ns_init_strMUSQuestComplete_BoS {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_BoS_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMUSQuestComplete_BoS();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteBrotherhoodFixedString()
{
    BSFixedString_ctor_char(&strMUSQuestComplete_BoS_HUDTypes, "MUSQuestCompleteBrotherhood");
    atexit_atonexit(atexit_strMUSQuestComplete_BoS);
}
}   // namespace ns_init_strMUSQuestComplete_BoS

// @f4 0x142a84450
namespace ns_init_strMUSQuestComplete_Inst {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_Inst_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMUSQuestComplete_Inst();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteInstituteFixedString()
{
    BSFixedString_ctor_char(&strMUSQuestComplete_Inst_HUDTypes, "MUSQuestCompleteInstitute");
    atexit_atonexit(atexit_strMUSQuestComplete_Inst);
}
}   // namespace ns_init_strMUSQuestComplete_Inst

// @f4 0x142a84480
namespace ns_init_strMUSQuestComplete_MM {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_MM_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMUSQuestComplete_MM();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteMinutemenFixedString()
{
    BSFixedString_ctor_char(&strMUSQuestComplete_MM_HUDTypes, "MUSQuestCompleteMinutemen");
    atexit_atonexit(atexit_strMUSQuestComplete_MM);
}
}   // namespace ns_init_strMUSQuestComplete_MM

// @f4 0x142a844b0
namespace ns_init_strMUSQuestComplete_MQ {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_MQ_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMUSQuestComplete_MQ();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteMainQuestFixedString()
{
    BSFixedString_ctor_char(&strMUSQuestComplete_MQ_HUDTypes, "MUSQuestCompleteMainQuest");
    atexit_atonexit(atexit_strMUSQuestComplete_MQ);
}
}   // namespace ns_init_strMUSQuestComplete_MQ

// @f4 0x142a844e0
namespace ns_init_strMUSQuestComplete_RR {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_RR_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMUSQuestComplete_RR();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteRailroadFixedString()
{
    BSFixedString_ctor_char(&strMUSQuestComplete_RR_HUDTypes, "MUSQuestCompleteRailroad");
    atexit_atonexit(atexit_strMUSQuestComplete_RR);
}
}   // namespace ns_init_strMUSQuestComplete_RR

// @f4 0x142a84510
namespace ns_init_strMarkerSoundBoS {
class BSFixedString;

extern BSFixedString strMarkerSoundBoS_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundBoS();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryBrotherhoodFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundBoS_HUDTypes, "MUSDiscoveryBrotherhood");
    atexit_atonexit(atexit_strMarkerSoundBoS);
}
}   // namespace ns_init_strMarkerSoundBoS

// @f4 0x142a84540
namespace ns_init_strMarkerSoundCity {
class BSFixedString;

extern BSFixedString strMarkerSoundCity_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundCity();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryCityFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundCity_HUDTypes, "MUSDiscoveryCity");
    atexit_atonexit(atexit_strMarkerSoundCity);
}
}   // namespace ns_init_strMarkerSoundCity

// @f4 0x142a84570
namespace ns_init_strMarkerSoundDungeon {
class BSFixedString;

extern BSFixedString strMarkerSoundDungeon_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundDungeon();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryDungeonFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundDungeon_HUDTypes, "MUSDiscoveryDungeon");
    atexit_atonexit(atexit_strMarkerSoundDungeon);
}
}   // namespace ns_init_strMarkerSoundDungeon

// @f4 0x142a845a0
namespace ns_init_strMarkerSoundGeneric {
class BSFixedString;

extern BSFixedString strMarkerSoundGeneric_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundGeneric();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryGenericFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundGeneric_HUDTypes, "MUSDiscoveryGeneric");
    atexit_atonexit(atexit_strMarkerSoundGeneric);
}
}   // namespace ns_init_strMarkerSoundGeneric

// @f4 0x142a845d0
namespace ns_init_strMarkerSoundInstitute {
class BSFixedString;

extern BSFixedString strMarkerSoundInstitute_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundInstitute();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryInstituteFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundInstitute_HUDTypes, "MUSDiscoveryInstitute");
    atexit_atonexit(atexit_strMarkerSoundInstitute);
}
}   // namespace ns_init_strMarkerSoundInstitute

// @f4 0x142a84600
namespace ns_init_strMarkerSoundMinutemen {
class BSFixedString;

extern BSFixedString strMarkerSoundMinutemen_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundMinutemen();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryMinutemenFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundMinutemen_HUDTypes, "MUSDiscoveryMinutemen");
    atexit_atonexit(atexit_strMarkerSoundMinutemen);
}
}   // namespace ns_init_strMarkerSoundMinutemen

// @f4 0x142a84630
namespace ns_init_strMarkerSoundRailroad {
class BSFixedString;

extern BSFixedString strMarkerSoundRailroad_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundRailroad();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryRailroadFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundRailroad_HUDTypes, "MUSDiscoveryRailroad");
    atexit_atonexit(atexit_strMarkerSoundRailroad);
}
}   // namespace ns_init_strMarkerSoundRailroad

// @f4 0x142a84660
namespace ns_init_strMarkerSoundSanctuary {
class BSFixedString;

extern BSFixedString strMarkerSoundSanctuary_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundSanctuary();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryTownSanctuaryReturnFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundSanctuary_HUDTypes, "MUSDiscoveryTownSanctuaryReturn");
    atexit_atonexit(atexit_strMarkerSoundSanctuary);
}
}   // namespace ns_init_strMarkerSoundSanctuary

// @f4 0x142a84690
namespace ns_init_strMarkerSoundTown {
class BSFixedString;

extern BSFixedString strMarkerSoundTown_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundTown();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryTownFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundTown_HUDTypes, "MUSDiscoveryTown");
    atexit_atonexit(atexit_strMarkerSoundTown);
}
}   // namespace ns_init_strMarkerSoundTown

// @f4 0x142a846c0
namespace ns_init_strNewQuestSound {
class BSFixedString;

extern BSFixedString strNewQuestSound_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strNewQuestSound();

// src: The initializer's string literal supplies the name.
void InitializeUIQuestNewFixedString()
{
    BSFixedString_ctor_char(&strNewQuestSound_HUDTypes, "UIQuestNew");
    atexit_atonexit(atexit_strNewQuestSound);
}
}   // namespace ns_init_strNewQuestSound

// @f4 0x142a846f0
namespace ns_init_strUpdateQuestSound {
class BSFixedString;

extern BSFixedString strUpdateQuestSound_HUDTypes;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strUpdateQuestSound();

// src: The initializer's string literal supplies the name.
void InitializeUIQuestUpdateFixedString()
{
    BSFixedString_ctor_char(&strUpdateQuestSound_HUDTypes, "UIQuestUpdate");
    atexit_atonexit(atexit_strUpdateQuestSound);
}
}   // namespace ns_init_strUpdateQuestSound

// @f4 0x142a84720
namespace ns_init_strUpdateSkillSound {
class BSFixedString;

extern BSFixedString strUpdateSkillSound;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strUpdateSkillSound();

// src: The initializer's string literal supplies the name.
void InitializeUISkillIncreaseFixedString()
{
    BSFixedString_ctor_char(&strUpdateSkillSound, "UISkillIncrease");
    atexit_atonexit(atexit_strUpdateSkillSound);
}
}   // namespace ns_init_strUpdateSkillSound

// @f4 0x142bcc610
namespace ns_atexit_strCompleteQuestSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCompleteQuestSound_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strCompleteQuestSound() { BSFixedString_dtor(&strCompleteQuestSound_HUDTypes); }
}   // namespace ns_atexit_strCompleteQuestSound

// @f4 0x142bcc620
namespace ns_atexit_strMUSQuestComplete_BoS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_BoS_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMUSQuestComplete_BoS() { BSFixedString_dtor(&strMUSQuestComplete_BoS_HUDTypes); }
}   // namespace ns_atexit_strMUSQuestComplete_BoS

// @f4 0x142bcc630
namespace ns_atexit_strMUSQuestComplete_Inst {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_Inst_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMUSQuestComplete_Inst() { BSFixedString_dtor(&strMUSQuestComplete_Inst_HUDTypes); }
}   // namespace ns_atexit_strMUSQuestComplete_Inst

// @f4 0x142bcc640
namespace ns_atexit_strMUSQuestComplete_MM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_MM_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMUSQuestComplete_MM() { BSFixedString_dtor(&strMUSQuestComplete_MM_HUDTypes); }
}   // namespace ns_atexit_strMUSQuestComplete_MM

// @f4 0x142bcc650
namespace ns_atexit_strMUSQuestComplete_MQ {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_MQ_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMUSQuestComplete_MQ() { BSFixedString_dtor(&strMUSQuestComplete_MQ_HUDTypes); }
}   // namespace ns_atexit_strMUSQuestComplete_MQ

// @f4 0x142bcc660
namespace ns_atexit_strMUSQuestComplete_RR {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_RR_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMUSQuestComplete_RR() { BSFixedString_dtor(&strMUSQuestComplete_RR_HUDTypes); }
}   // namespace ns_atexit_strMUSQuestComplete_RR

// @f4 0x142bcc670
namespace ns_atexit_strMarkerSoundBoS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundBoS_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundBoS() { BSFixedString_dtor(&strMarkerSoundBoS_HUDTypes); }
}   // namespace ns_atexit_strMarkerSoundBoS

// @f4 0x142bcc680
namespace ns_atexit_strMarkerSoundCity {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundCity_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundCity() { BSFixedString_dtor(&strMarkerSoundCity_HUDTypes); }
}   // namespace ns_atexit_strMarkerSoundCity

// @f4 0x142bcc690
namespace ns_atexit_strMarkerSoundDungeon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundDungeon_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundDungeon() { BSFixedString_dtor(&strMarkerSoundDungeon_HUDTypes); }
}   // namespace ns_atexit_strMarkerSoundDungeon

// @f4 0x142bcc6a0
namespace ns_atexit_strMarkerSoundGeneric {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundGeneric_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundGeneric() { BSFixedString_dtor(&strMarkerSoundGeneric_HUDTypes); }
}   // namespace ns_atexit_strMarkerSoundGeneric

// @f4 0x142bcc6b0
namespace ns_atexit_strMarkerSoundInstitute {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundInstitute_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundInstitute() { BSFixedString_dtor(&strMarkerSoundInstitute_HUDTypes); }
}   // namespace ns_atexit_strMarkerSoundInstitute

// @f4 0x142bcc6c0
namespace ns_atexit_strMarkerSoundMinutemen {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundMinutemen_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundMinutemen() { BSFixedString_dtor(&strMarkerSoundMinutemen_HUDTypes); }
}   // namespace ns_atexit_strMarkerSoundMinutemen

// @f4 0x142bcc6d0
namespace ns_atexit_strMarkerSoundRailroad {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundRailroad_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundRailroad() { BSFixedString_dtor(&strMarkerSoundRailroad_HUDTypes); }
}   // namespace ns_atexit_strMarkerSoundRailroad

// @f4 0x142bcc6e0
namespace ns_atexit_strMarkerSoundSanctuary {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundSanctuary_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundSanctuary() { BSFixedString_dtor(&strMarkerSoundSanctuary_HUDTypes); }
}   // namespace ns_atexit_strMarkerSoundSanctuary

// @f4 0x142bcc6f0
namespace ns_atexit_strMarkerSoundTown {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundTown_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundTown() { BSFixedString_dtor(&strMarkerSoundTown_HUDTypes); }
}   // namespace ns_atexit_strMarkerSoundTown

// @f4 0x142bcc700
namespace ns_atexit_strNewQuestSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strNewQuestSound_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strNewQuestSound() { BSFixedString_dtor(&strNewQuestSound_HUDTypes); }
}   // namespace ns_atexit_strNewQuestSound

// @f4 0x142bcc710
namespace ns_atexit_strUpdateQuestSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strUpdateQuestSound_HUDTypes;
void BSFixedString_dtor(void *object);

void atexit_strUpdateQuestSound() { BSFixedString_dtor(&strUpdateQuestSound_HUDTypes); }
}   // namespace ns_atexit_strUpdateQuestSound

// @f4 0x142bcc720
namespace ns_atexit_strUpdateSkillSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strUpdateSkillSound;
void BSFixedString_dtor(void *object);

void atexit_strUpdateSkillSound() { BSFixedString_dtor(&strUpdateSkillSound); }
}   // namespace ns_atexit_strUpdateSkillSound
