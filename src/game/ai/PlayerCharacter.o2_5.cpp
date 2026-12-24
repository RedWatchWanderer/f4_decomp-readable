// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <time.h>
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <string.h>
#include "Actor.h"
#include "BSSpinLock.h"
#include <new>
#include "NiRefObject.h"
#include "TESForm.h"
#include <atomic>

// @f4 0x140e958a0
namespace ns_time_PlayerCharacter {
// The linker folds every out-of-line copy of the VC++ 2012 CRT inline
// time() to this one thunk, a tail call on the CRT's _time64 entry.

__time64_t time_PlayerCharacter(__time64_t *timer)
{
    return _time64(timer);
}
}   // namespace ns_time_PlayerCharacter

// @f4 0x140e958b0
namespace ns_lambda_3763db3e_ctor_PlayerCharacter {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor_PlayerCharacter(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace ns_lambda_3763db3e_ctor_PlayerCharacter

// @f4 0x140e958d0
namespace ns_lambda_3763db3e_operator_call_PlayerCharacter {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_PlayerCharacter(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_PlayerCharacter(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_PlayerCharacter

// @f4 0x140e95910
namespace ns_hkMath_quadReciprocal_PlayerCharacter {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_PlayerCharacter(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_PlayerCharacter

// @f4 0x140e95930
namespace ns_hkMath_quadReciprocalSquareRoot_PlayerCharacter {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_PlayerCharacter(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_PlayerCharacter

// @f4 0x140e95960
namespace ns_lambda_3917b636_ctor_PlayerCharacter {
uint32_t *lambda_3917b636_ctor_PlayerCharacter(uint32_t *destination, const uint32_t *source) {
  *destination = *source;
  return destination;
}
}   // namespace ns_lambda_3917b636_ctor_PlayerCharacter

// @f4 0x140e95970
namespace ns_lambda_3917b636_operator_call_PlayerCharacter {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_PlayerCharacter(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_PlayerCharacter

// @f4 0x140e959c0
namespace ns_lambda_4b841932_operator_call_PlayerCharacter {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_PlayerCharacter(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_PlayerCharacter

// @f4 0x140e95a30
namespace ns_lambda_b4f61d57_operator_call_PlayerCharacter {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_operator_call_PlayerCharacter(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_lambda_b4f61d57_operator_call_PlayerCharacter

// @f4 0x140e95a90
namespace ns_lambda_8070c6ed_operator_call_PlayerCharacter {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_operator_call_PlayerCharacter(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_PlayerCharacter

// @f4 0x140e95ad0
namespace ns_CriticalHitEvent_RegisterSink {
struct Object;
struct Owner;
Owner* CriticalHitEvent_QEventSource(Object* object);
void BSTEventSource_CriticalHitEvent_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CriticalHitEvent_RegisterSink(Object* object)
{
    BSTEventSource_CriticalHitEvent_Event_RegisterSink(CriticalHitEvent_QEventSource(object), object);
}
}   // namespace ns_CriticalHitEvent_RegisterSink

// @f4 0x140e95b00
namespace ns_CriticalHitEvent_UnregisterSink {
struct Object;
struct Owner;
Owner* CriticalHitEvent_QEventSource(Object* object);
void BSTEventSource_CriticalHitEvent_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CriticalHitEvent_UnregisterSink(Object* object)
{
    BSTEventSource_CriticalHitEvent_Event_UnregisterSink(CriticalHitEvent_QEventSource(object), object);
}
}   // namespace ns_CriticalHitEvent_UnregisterSink

// @f4 0x140e95b30
namespace ns_BobbleheadCollected_RegisterSink {
struct Object;
struct Owner;
Owner* BobbleheadCollected_QEventSource(Object* object);
void BSTEventSource_BobbleheadCollected_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BobbleheadCollected_RegisterSink(Object* object)
{
    BSTEventSource_BobbleheadCollected_Event_RegisterSink(BobbleheadCollected_QEventSource(object), object);
}
}   // namespace ns_BobbleheadCollected_RegisterSink

// @f4 0x140e95b60
namespace ns_BobbleheadCollected_UnregisterSink {
struct Object;
struct Owner;
Owner* BobbleheadCollected_QEventSource(Object* object);
void BSTEventSource_BobbleheadCollected_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BobbleheadCollected_UnregisterSink(Object* object)
{
    BSTEventSource_BobbleheadCollected_Event_UnregisterSink(BobbleheadCollected_QEventSource(object), object);
}
}   // namespace ns_BobbleheadCollected_UnregisterSink

// @f4 0x140e95b90
namespace ns_BobbleheadCollected_NotifyOfBobbleheadCollected {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* BobbleheadCollected_QEventSource();
void BSTEventSource_BobbleheadCollected_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void BobbleheadCollected_NotifyOfBobbleheadCollected()
{
    Scratch scratch;
    BSTEventSource_BobbleheadCollected_Event_Notify(BobbleheadCollected_QEventSource(), &scratch);
}
}   // namespace ns_BobbleheadCollected_NotifyOfBobbleheadCollected

// @f4 0x140e95bc0
namespace ns_Bounty_RegisterSink {
struct Object;
struct Owner;
Owner* Bounty_QEventSource(Object* object);
void BSTEventSource_Bounty_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Bounty_RegisterSink(Object* object)
{
    BSTEventSource_Bounty_Event_RegisterSink(Bounty_QEventSource(object), object);
}
}   // namespace ns_Bounty_RegisterSink

// @f4 0x140e95bf0
namespace ns_Bounty_UnregisterSink {
struct Object;
struct Owner;
Owner* Bounty_QEventSource(Object* object);
void BSTEventSource_Bounty_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Bounty_UnregisterSink(Object* object)
{
    BSTEventSource_Bounty_Event_UnregisterSink(Bounty_QEventSource(object), object);
}
}   // namespace ns_Bounty_UnregisterSink

// @f4 0x140e95c20
namespace ns_Bounty_NotifyOfBounty {
// src: reasoned layout from this function: the record passed on
struct PointerIntsArgument {
    void* pointer;    // 00
    int32_t first;    // 08
    int32_t second;   // 0C
};

class TripleHandler;
TripleHandler* Bounty_QEventSource();                                              // the handler
void BSTEventSource_Bounty_Event_Notify(TripleHandler* handler, PointerIntsArgument* argument);   // takes the record

// src: the function's name is not known. Passes the three arguments, as one record, to the handler from Bounty_QEventSource.
void Bounty_NotifyOfBounty(void* pointer, int32_t first, int32_t second)
{
    PointerIntsArgument argument = { pointer, first, second };
    BSTEventSource_Bounty_Event_Notify(Bounty_QEventSource(), &argument);
}
}   // namespace ns_Bounty_NotifyOfBounty

// @f4 0x140e95c50
namespace ns_ChestLooted_RegisterSink {
struct Object;
struct Owner;
Owner* ChestLooted_QEventSource(Object* object);
void BSTEventSource_ChestLooted_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ChestLooted_RegisterSink(Object* object)
{
    BSTEventSource_ChestLooted_Event_RegisterSink(ChestLooted_QEventSource(object), object);
}
}   // namespace ns_ChestLooted_RegisterSink

// @f4 0x140e95c80
namespace ns_ChestLooted_UnregisterSink {
struct Object;
struct Owner;
Owner* ChestLooted_QEventSource(Object* object);
void BSTEventSource_ChestLooted_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ChestLooted_UnregisterSink(Object* object)
{
    BSTEventSource_ChestLooted_Event_UnregisterSink(ChestLooted_QEventSource(object), object);
}
}   // namespace ns_ChestLooted_UnregisterSink

// @f4 0x140e95cb0
namespace ns_ChestLooted_NotifyOfChestLooted {
uint64_t ChestLooted_QEventSource();
uint64_t BSTEventSource_ChestLooted_Event_Notify(uint64_t, uint64_t);

uint64_t ChestLooted_NotifyOfChestLooted(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    outputValue1 = value1;
    const uint64_t callResult1 = ChestLooted_QEventSource();
    const uint64_t callResult2 = BSTEventSource_ChestLooted_Event_Notify(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_ChestLooted_NotifyOfChestLooted

// @f4 0x140e95ce0
namespace ns_CorpseEaten_RegisterSink {
struct Object;
struct Owner;
Owner* CorpseEaten_QEventSource(Object* object);
void BSTEventSource_CorpseEaten_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CorpseEaten_RegisterSink(Object* object)
{
    BSTEventSource_CorpseEaten_Event_RegisterSink(CorpseEaten_QEventSource(object), object);
}
}   // namespace ns_CorpseEaten_RegisterSink

// @f4 0x140e95d10
namespace ns_CorpseEaten_UnregisterSink {
struct Object;
struct Owner;
Owner* CorpseEaten_QEventSource(Object* object);
void BSTEventSource_CorpseEaten_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CorpseEaten_UnregisterSink(Object* object)
{
    BSTEventSource_CorpseEaten_Event_UnregisterSink(CorpseEaten_QEventSource(object), object);
}
}   // namespace ns_CorpseEaten_UnregisterSink

// @f4 0x140e95d40
namespace ns_CorpseEaten_NotifyOfCorpseEaten {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* CorpseEaten_QEventSource();
void BSTEventSource_CorpseEaten_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void CorpseEaten_NotifyOfCorpseEaten()
{
    Scratch scratch;
    BSTEventSource_CorpseEaten_Event_Notify(CorpseEaten_QEventSource(), &scratch);
}
}   // namespace ns_CorpseEaten_NotifyOfCorpseEaten

// @f4 0x140e95d70
namespace ns_CustomMarkerUpdate_RegisterSink {
struct Object;
struct Owner;
Owner* CustomMarkerUpdate_QEventSource(Object* object);
void BSTEventSource_CustomMarkerUpdate_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CustomMarkerUpdate_RegisterSink(Object* object)
{
    BSTEventSource_CustomMarkerUpdate_Event_RegisterSink(CustomMarkerUpdate_QEventSource(object), object);
}
}   // namespace ns_CustomMarkerUpdate_RegisterSink

// @f4 0x140e95da0
namespace ns_CustomMarkerUpdate_UnregisterSink {
struct Object;
struct Owner;
Owner* CustomMarkerUpdate_QEventSource(Object* object);
void BSTEventSource_CustomMarkerUpdate_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CustomMarkerUpdate_UnregisterSink(Object* object)
{
    BSTEventSource_CustomMarkerUpdate_Event_UnregisterSink(CustomMarkerUpdate_QEventSource(object), object);
}
}   // namespace ns_CustomMarkerUpdate_UnregisterSink

// @f4 0x140e95dd0
namespace ns_CustomMarkerUpdate_NotifyOfCustomMarkerUpdate {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* CustomMarkerUpdate_QEventSource();
void BSTEventSource_CustomMarkerUpdate_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void CustomMarkerUpdate_NotifyOfCustomMarkerUpdate()
{
    Scratch scratch;
    BSTEventSource_CustomMarkerUpdate_Event_Notify(CustomMarkerUpdate_QEventSource(), &scratch);
}
}   // namespace ns_CustomMarkerUpdate_NotifyOfCustomMarkerUpdate

// @f4 0x140e95e00
namespace ns_DaysJailed_RegisterSink {
struct Object;
struct Owner;
Owner* DaysJailed_QEventSource(Object* object);
void BSTEventSource_DaysJailed_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DaysJailed_RegisterSink(Object* object)
{
    BSTEventSource_DaysJailed_Event_RegisterSink(DaysJailed_QEventSource(object), object);
}
}   // namespace ns_DaysJailed_RegisterSink

// @f4 0x140e95e30
namespace ns_DaysJailed_UnregisterSink {
struct Object;
struct Owner;
Owner* DaysJailed_QEventSource(Object* object);
void BSTEventSource_DaysJailed_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DaysJailed_UnregisterSink(Object* object)
{
    BSTEventSource_DaysJailed_Event_UnregisterSink(DaysJailed_QEventSource(object), object);
}
}   // namespace ns_DaysJailed_UnregisterSink

// @f4 0x140e95e60
namespace ns_DaysJailed_NotifyOfDaysJailed {
void* DaysJailed_QEventSource();
void BSTEventSource_DaysJailed_Event_Notify(void* apThis, int* apValue);

void DaysJailed_NotifyOfDaysJailed(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_DaysJailed_Event_Notify(DaysJailed_QEventSource(), &iValue);
}
}   // namespace ns_DaysJailed_NotifyOfDaysJailed

// @f4 0x140e95e90
namespace ns_FatmanDeaths_RegisterSink {
struct Object;
struct Owner;
Owner* FatmanDeaths_QEventSource(Object* object);
void BSTEventSource_FatmanDeaths_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FatmanDeaths_RegisterSink(Object* object)
{
    BSTEventSource_FatmanDeaths_Event_RegisterSink(FatmanDeaths_QEventSource(object), object);
}
}   // namespace ns_FatmanDeaths_RegisterSink

// @f4 0x140e95ec0
namespace ns_FatmanDeaths_UnregisterSink {
struct Object;
struct Owner;
Owner* FatmanDeaths_QEventSource(Object* object);
void BSTEventSource_FatmanDeaths_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FatmanDeaths_UnregisterSink(Object* object)
{
    BSTEventSource_FatmanDeaths_Event_UnregisterSink(FatmanDeaths_QEventSource(object), object);
}
}   // namespace ns_FatmanDeaths_UnregisterSink

// @f4 0x140e95ef0
namespace ns_FatmanDeaths_NotifyOfFatmanDeaths {
void* FatmanDeaths_QEventSource();
void BSTEventSource_FatmanDeaths_Event_Notify(void* apThis, void** apValue);

void FatmanDeaths_NotifyOfFatmanDeaths(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_FatmanDeaths_Event_Notify(FatmanDeaths_QEventSource(), &pValue);
}
}   // namespace ns_FatmanDeaths_NotifyOfFatmanDeaths

// @f4 0x140e95f20
namespace ns_FinePaid_RegisterSink {
struct Object;
struct Owner;
Owner* FinePaid_QEventSource(Object* object);
void BSTEventSource_FinePaid_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FinePaid_RegisterSink(Object* object)
{
    BSTEventSource_FinePaid_Event_RegisterSink(FinePaid_QEventSource(object), object);
}
}   // namespace ns_FinePaid_RegisterSink

// @f4 0x140e95f50
namespace ns_FinePaid_UnregisterSink {
struct Object;
struct Owner;
Owner* FinePaid_QEventSource(Object* object);
void BSTEventSource_FinePaid_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FinePaid_UnregisterSink(Object* object)
{
    BSTEventSource_FinePaid_Event_UnregisterSink(FinePaid_QEventSource(object), object);
}
}   // namespace ns_FinePaid_UnregisterSink

// @f4 0x140e95f80
namespace ns_FinePaid_NotifyOfFinePaid {
void* FinePaid_QEventSource();
void BSTEventSource_FinePaid_Event_Notify(void* apThis, int* apValue);

void FinePaid_NotifyOfFinePaid(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_FinePaid_Event_Notify(FinePaid_QEventSource(), &iValue);
}
}   // namespace ns_FinePaid_NotifyOfFinePaid

// @f4 0x140e95fb0
namespace ns_FusionCoreConsumed_RegisterSink {
struct Object;
struct Owner;
Owner* FusionCoreConsumed_QEventSource(Object* object);
void BSTEventSource_FusionCoreConsumed_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FusionCoreConsumed_RegisterSink(Object* object)
{
    BSTEventSource_FusionCoreConsumed_Event_RegisterSink(FusionCoreConsumed_QEventSource(object), object);
}
}   // namespace ns_FusionCoreConsumed_RegisterSink

// @f4 0x140e95fe0
namespace ns_FusionCoreConsumed_UnregisterSink {
struct Object;
struct Owner;
Owner* FusionCoreConsumed_QEventSource(Object* object);
void BSTEventSource_FusionCoreConsumed_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FusionCoreConsumed_UnregisterSink(Object* object)
{
    BSTEventSource_FusionCoreConsumed_Event_UnregisterSink(FusionCoreConsumed_QEventSource(object), object);
}
}   // namespace ns_FusionCoreConsumed_UnregisterSink

// @f4 0x140ea38b0
namespace ns_PlayerCharacter_StopDialogueCamera {
struct GameSettings;
extern GameSettings* BSTSingletonSDMBase_pinstanceS_6;
extern float fDialogueCameraResumeTime_uValue_str;
struct PlayerCharacter;
extern PlayerCharacter* pPlayer_2;

bool PlayerCamera_QCameraEquals(GameSettings* settings, uint32_t id);
void PlayerCamera_StopDialogueMode(GameSettings* settings, bool value);

struct ActorProcess;
void AIProcess_ClearDialogHeadTrackTarget(ActorProcess* process, PlayerCharacter* player, uint32_t flags);

struct Hud;
Hud* PlayerInDialogueChanged_QEventSource();
void BSTEventSource_PlayerInDialogueChanged_Event_Notify(Hud* hud, bool* flag);

struct PlayerControls {
    void PlayerCharacter_StopDialogueCamera(bool enable, bool silent);
    void Actor_ClearPath();

    uint8_t unk000[0x2d0];
    uint32_t flags;
    uint8_t unk2d4[0x2c];
    ActorProcess* process;
    uint8_t unk308[0xa84];
    float timer;
    uint8_t unkd90[0x64];
    uint8_t mode;
    uint8_t unkdf5[0xc];
    uint8_t unke01Low : 6;
    uint8_t enabled : 1;
    uint8_t unke01High : 1;
};

// Switches the control mode on or off.
void PlayerControls::PlayerCharacter_StopDialogueCamera(bool enable, bool silent) {
    if (!PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 0xc)) {
        return;
    }
    if (process) {
        AIProcess_ClearDialogHeadTrackTarget(process, pPlayer_2, 0);
    }
    if (enable && !silent) {
        timer = fDialogueCameraResumeTime_uValue_str;
    }
    this->enabled = enable;
    PlayerCamera_StopDialogueMode(BSTSingletonSDMBase_pinstanceS_6, silent);
    Actor_ClearPath();
    flags &= ~0x400000u;
    mode = 2;
    bool refresh = false;
    BSTEventSource_PlayerInDialogueChanged_Event_Notify(PlayerInDialogueChanged_QEventSource(), &refresh);
}
}   // namespace ns_PlayerCharacter_StopDialogueCamera

// @f4 0x140ea3990
namespace ns_PlayerCharacter_StartDialogueCameraOrCenterOnTarget {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class HandleManager;
template <unsigned int IndexBits, unsigned int GenerationBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    const uint32_t& GetNativeHandle() const { return value; }

private:
    uint32_t value;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

struct SmartPtr {
    TESObjectREFR* object;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& result);

static void ResolveDialogueTarget(const uint32_t& handle, SmartPtr& result)
{
    result.object = nullptr;
    ResolveHandle(&handle, result);
}

class MenuTopicManager {
public:
    char beforeDialogueActor[0x14];
    BSPointerHandle<TESObjectREFR> dialogueActorHandle;
    char beforeDialogueRotation[0x56 - 0x18];
    bool bCenterOnDialogueTarget;
};

class PlayerCharacter {
public:
    void StartDialogueCameraOrCenterOnTarget(TESObjectREFR* target);
    void StartDialogueRotation(TESObjectREFR* target, bool force);
};

extern "C" MenuTopicManager* BSTSingletonSDMBase_pinstanceS_7;
extern "C" PlayerCharacter* pPlayer_2;
extern "C" TESObjectREFR* pLastActivatedRef;

// src: PC_PDB_2019 0x140ea3990
void PlayerCharacter::StartDialogueCameraOrCenterOnTarget(TESObjectREFR* target)
{
    const uint32_t dialogueHandle = BSTSingletonSDMBase_pinstanceS_7->dialogueActorHandle.GetNativeHandle();
    SmartPtr dialogueTarget;
    ResolveDialogueTarget(dialogueHandle, dialogueTarget);
    if (target) {
        SmartPtr explicitTarget;
        ResolveDialogueTarget(target->GetHandle().GetNativeHandle(), explicitTarget);
        if (dialogueTarget.object != explicitTarget.object) {
            TESObjectREFR* oldTarget = dialogueTarget.object;
            if (explicitTarget.object)
                explicitTarget.object->IncRefCount();
            dialogueTarget.object = explicitTarget.object;
            if (oldTarget)
                oldTarget->DecRefCount();
        }
        if (explicitTarget.object)
            explicitTarget.object->DecRefCount();
    }
    if (TESObjectREFR* reference = dialogueTarget.object) {
        pLastActivatedRef = reference;
        BSTSingletonSDMBase_pinstanceS_7->bCenterOnDialogueTarget = true;
        pPlayer_2->StartDialogueRotation(reference, true);
        reference->DecRefCount();
    }
}
}   // namespace ns_PlayerCharacter_StartDialogueCameraOrCenterOnTarget

// @f4 0x140ea3ac0
namespace ns_PlayerCharacter_QUpdatingDialogueRotation {
extern uint8_t DialogueRotationInterp_bFinished;

bool PlayerCharacter_QUpdatingDialogueRotation()
{
    return DialogueRotationInterp_bFinished == 0;
}
}   // namespace ns_PlayerCharacter_QUpdatingDialogueRotation

// @f4 0x140ea3ae0
namespace ns_PlayerCharacter_StopRotation {
struct NiPoint2
{
    float x, y;
    NiPoint2(float ax, float ay) : x(ax), y(ay) {}
};

struct PlayerCamera
{
    char pad00[0x194];
    float fRotation;    // 0x194
};

class MenuTopicManager
{
public:
    void ResetInputLayer();
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_7;
extern uint64_t appTimer_uiLastTime;
extern NiPoint2 DialogueRotationInterp_Start_x;
extern NiPoint2 DialogueRotationInterp_Finish_x;
extern float DialogueRotationInterp_fStartTime;
extern bool DialogueRotationInterp_bFinished;
extern float DialogueRotationInterp_fDuration;

class Actor
{
public:
    float GetLooking() const;
};

class PlayerCharacter : public Actor
{
public:
    void StopRotation();
};

// src: PC_PDB_2019 0x140ea3ae0
void PlayerCharacter::StopRotation()
{
    float yaw = BSTSingletonSDMBase_pinstanceS_6->fRotation;
    NiPoint2 currRotation(yaw, GetLooking());
    DialogueRotationInterp_Start_x = currRotation;
    DialogueRotationInterp_Finish_x = currRotation;
    DialogueRotationInterp_fStartTime = (float)appTimer_uiLastTime;
    DialogueRotationInterp_bFinished = false;
    DialogueRotationInterp_fDuration = 0.0f;
    BSTSingletonSDMBase_pinstanceS_7->ResetInputLayer();
}
}   // namespace ns_PlayerCharacter_StopRotation

// @f4 0x140ea3b90
namespace ns_PlayerCharacter_SetGodMode {
// mov byte ptr [rip -> bGodMode], cl. // src: reasoned name

extern "C" { extern unsigned char bGodMode; }

void PlayerCharacter_SetGodMode(char v)
{
    bGodMode = v;
}
}   // namespace ns_PlayerCharacter_SetGodMode

// @f4 0x140ea3ba0
namespace ns_PlayerCharacter_IsGodMode {
struct DifficultyContext;

extern bool bGodMode;
extern DifficultyContext* pPlayer_2;
extern int32_t iDifficultySetting_G_uValue_str;
extern bool bStroud_uValue_str;

enum Difficulty
{
    VeryEasy = 0,
    DefaultSurvivalTier = 5,
    Survival = 6
};

inline int32_t EffectiveDifficulty(int32_t difficulty)
{
    if (!pPlayer_2)
    {
        return VeryEasy;
    }
    int32_t result = VeryEasy;
    if (difficulty > Survival)
    {
        result = Survival;
    }
    else if (difficulty >= VeryEasy)
    {
        result = difficulty;
    }
    if (result >= DefaultSurvivalTier)
    {
        result = DefaultSurvivalTier + (bStroud_uValue_str != false);
    }
    return result;
}

bool PlayerCharacter_IsGodMode()
{
    if (bGodMode && EffectiveDifficulty(iDifficultySetting_G_uValue_str) != Survival)
    {
        return true;
    }
    return false;
}
}   // namespace ns_PlayerCharacter_IsGodMode

// @f4 0x140ea3bf0
namespace ns_PlayerCharacter_SetImmortal {
// mov byte ptr [rip -> bImmortalMode], cl. // src: reasoned name

extern "C" { extern unsigned char bImmortalMode; }

void PlayerCharacter_SetImmortal(char v)
{
    bImmortalMode = v;
}
}   // namespace ns_PlayerCharacter_SetImmortal

// @f4 0x140ea3c00
namespace ns_PlayerCharacter_IsImmortal {
extern bool bImmortalMode;
extern void* pPlayer_2;
extern int iDifficultySetting_G_uValue_str;
extern bool bStroud_uValue_str;
bool PlayerCharacter_IsImmortal()
{
    if (!bImmortalMode) goto ret_false;
    if (!pPlayer_2) goto ret_true;
    int v = iDifficultySetting_G_uValue_str;
    int r = v;
    if (v > 6) goto compute_d;
    if (v < 0) goto ret_true;
    if (v < 5) goto compare_r;
compute_d:
    r = 5 + (bStroud_uValue_str != 0);
compare_r:
    if (r == 6) goto ret_false;
ret_true:
    return true;
ret_false:
    return false;
}
}   // namespace ns_PlayerCharacter_IsImmortal

// @f4 0x140ea3c50
namespace ns_PlayerCharacter_IsInvulnerable {
extern bool bGodMode; // God mode.
extern int iDifficultySetting_G_uValue_str; // Configured difficulty.
extern bool bStroud_uValue_str; // Survival difficulty enabled.
extern float AITimer_fTimer; // Current AI time.

class MagicTarget
{
public:
    virtual bool IsInvulnerable() const;

private:
    char magicTargetData[0x18 - 8];
};

class Actor : public TESObjectREFR, public MagicTarget
{
public:
    bool GetGhost() const;

private:
    char remainingActorData[0x490 - 0x128];
};

class PlayerCharacter;
extern PlayerCharacter* pPlayer_2;

class PlayerCharacter : public Actor
{
public:
    bool IsInvulnerable() const override;

private:
    static bool IsGodMode()
    {
        if (bGodMode) {
            if (!pPlayer_2)
                return true;
            int difficulty = iDifficultySetting_G_uValue_str;
            if (difficulty <= 6) {
                if (difficulty < 0)
                    return true;
                if (difficulty >= 5)
                    difficulty = 5 + static_cast<int>(bStroud_uValue_str != false);
            } else {
                difficulty = 5 + static_cast<int>(bStroud_uValue_str != false);
            }
            if (difficulty != 6)
                return true;
        }
        return false;
    }

    char beforeInvulnerabilityEnd[0xa1c - 0x490];
    float invulnerabilityEndTime;
};

// src: PC_PDB_2019 0x140ea3c50
bool PlayerCharacter::IsInvulnerable() const
{
    return IsGodMode() || GetGhost() || invulnerabilityEndTime - AITimer_fTimer > 0.0f;
}
}   // namespace ns_PlayerCharacter_IsInvulnerable

// @f4 0x140ea3cd0
namespace ns_PlayerCharacter_GetEyeHeading {
// src: RTTI
struct Actor;

class Base
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual bool unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual void unk5f0();
    virtual void unk5f8();
    virtual void unk600();
    virtual void unk608();
    virtual void unk610();
    virtual void unk618();
    virtual void unk620();
    virtual void unk628();
    virtual void unk630();
    virtual void unk638();
};

void Actor_GetEyeHeading(Base* actor);

void PlayerCharacter_GetEyeHeading(Base* actor)
{
    if (actor->unk470())
    {
        Actor_GetEyeHeading(actor);
        return;
    }
    actor->unk638();
}
}   // namespace ns_PlayerCharacter_GetEyeHeading

// @f4 0x140ea3d10
namespace ns_PlayerCharacter_GetEyeAngles {
class PlayerCharacter230View;
void Actor_GetEyeAngles(PlayerCharacter230View* actor, float* first, float* second);  // the other way of getting both values
float Actor_GetLooking(PlayerCharacter230View* actor);                              // the second value

// src: RTTI (.?AVPlayerCharacter@@, an Actor); slots 142 and 199 used here
class PlayerCharacter230View {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual bool Slot142();   // slot 142
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual float Slot199();  // slot 199
};

// src: RTTI (slot 230 of PlayerCharacter's vtable); the function's name is not known. Fills the two values either
// through Actor_GetEyeAngles (when slot 142 says so) or from slot 199 and Actor_GetLooking.
void PlayerCharacter_GetEyeAngles(PlayerCharacter230View* player, float* first, float* second)
{
    if (player->Slot142()) {
        Actor_GetEyeAngles(player, first, second);
    } else {
        *first = player->Slot199();
        *second = Actor_GetLooking(player);
    }
}
}   // namespace ns_PlayerCharacter_GetEyeAngles

// @f4 0x140ea3d90
namespace ns_PlayerCharacter_GetEyeVector {
extern void DirectX_XMScalarSinCos(float *sine, float *cosine, float radians);
extern const __m128 DirectX_g_XMIdentityR2, DirectX_g_XMIdentityR0, DirectX_g_XMNegateX, DirectX_g_XMNegateY;
struct RotationMatrix {
  __m128 x, y, z, w;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = _mm_unpacklo_ps(c, s);
    matrix.y =
        _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DirectX_g_XMNegateX);
    matrix.z = DirectX_g_XMIdentityR2;
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
  static RotationMatrix aroundX(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = DirectX_g_XMIdentityR0;
    matrix.y = _mm_shuffle_ps(c, s, 0xc3);
    matrix.z =
        _mm_mul_ps(_mm_shuffle_ps(matrix.y, matrix.y, 0xd8), DirectX_g_XMNegateY);
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};

struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
};

struct NiMatrix3 {
  __declspec(align(16)) float rows[3][4];
};
struct CameraMatrix {
  PackedRow x, y, z;
  void set(const RotationMatrix &basis) {
    x = basis.x;
    y = basis.y;
    z = basis.z;
  }
  __m128 transform(PackedRow v) const {
    __m128 a[3] = {_mm_mul_ps(v.splat<0>().lanes, x.lanes),
                   _mm_mul_ps(v.splat<1>().lanes, y.lanes),
                   _mm_mul_ps(v.splat<2>().lanes, z.lanes)};
    return _mm_add_ps(_mm_add_ps(a[0], a[1]), a[2]);
  }
  NiMatrix3 operator*(const CameraMatrix &right) const {
    NiMatrix3 r;
    __m128 vx = right.transform(x);
    _mm_store_ps(r.rows[0], vx);
    __m128 vy = right.transform(y);
    _mm_store_ps(r.rows[1], vy);
    __m128 vz = right.transform(z);
    _mm_store_ps(r.rows[2], vz);
    return r;
  }
};

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  void set(__m128 row) {
    x = row.m128_f32[0];
    y = row.m128_f32[1];
    z = row.m128_f32[2];
  }
  float Unitize();
};
struct PlayerCharacter;
struct PlayerMethods {
  void *operations[199];
  float (*heading)(PlayerCharacter *);
};
struct PlayerCharacter {
  PlayerMethods *methods;
  char formState[0xd0 - 8];
  NiPoint3 position;
  float Actor_GetLooking();
};
struct CameraState {
  char cameraState[32];
  unsigned id;
};
struct PlayerCamera {
  char cameraData[0x28];
  CameraState *state;
  bool offsetState() const { return state ? state->id >= 8 : false; }
  void Get1stPersonCameraPosition(NiPoint3 &result);
  void Get3rdPersonShoulderOffset(NiPoint3 &result, bool option);
};
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_6;
// src: REASONED, player camera origin and normalized forward direction.
void PlayerCharacter_GetEyeVector(PlayerCharacter *actor, NiPoint3 &origin,
                   NiPoint3 &direction, bool includeOffset) {
  BSTSingletonSDMBase_pinstanceS_6->Get1stPersonCameraPosition(origin);
  origin += actor->position;
  if (includeOffset) {
    PlayerCamera *cam = BSTSingletonSDMBase_pinstanceS_6;
    if (cam->offsetState()) {
      NiPoint3 offset;
      cam->Get3rdPersonShoulderOffset(offset, false);
      origin += offset;
    }
  }
  CameraMatrix yaw;
  yaw.set(RotationMatrix::aroundZ(-actor->methods->heading(actor)));
  CameraMatrix pitch;
  pitch.set(RotationMatrix::aroundX(-actor->Actor_GetLooking()));
  NiMatrix3 rotation;
  rotation = pitch * yaw;
  __m128 f = _mm_load_ps(rotation.rows[1]);
  direction.set(f);
  direction.Unitize();
}
}   // namespace ns_PlayerCharacter_GetEyeVector

// @f4 0x140ea3fe0
namespace ns_PlayerCharacter_AllowHitEffects {
struct GlobalSettings
{
    uint8_t unk00[0x1e0];
    uint32_t count1e0;
};

struct Owner
{
    uint8_t unk00[0x58];
    void* target58;
};

void* MagicTarget_GetTargetAsActor(void* object);

extern void* TESObjectREFR_pPlayerRefr;
extern GlobalSettings* BSTSingletonSDMBase_pinstanceS_26;
extern int32_t iDeferredHitEffectCount;

bool PlayerCharacter_AllowHitEffects(Owner* owner)
{
    void* target = MagicTarget_GetTargetAsActor(owner->target58);
    if (target == 0 || target != TESObjectREFR_pPlayerRefr)
        return true;
    if (BSTSingletonSDMBase_pinstanceS_26->count1e0 <= 0)
        return true;
    if (iDeferredHitEffectCount < 0)
        return true;
    bool result = iDeferredHitEffectCount == 0;
    iDeferredHitEffectCount++;
    return result;
}
}   // namespace ns_PlayerCharacter_AllowHitEffects

// @f4 0x140eb7140
namespace ns_PlayerCharacter_ObjectCloseEnoughToPickUp {
// src: PC_PDB_2019 0x140eb7140

enum
{
    kFormType_ACHR = 0x41
};

// A 16-byte aligned point, the way the engine stores world positions.
struct __declspec(align(16)) NiPoint3A
{
    float x, y, z, w;
};

struct TESObjectREFR
{
    uint8_t pad_formType[0x1a];
    uint8_t formType;                   // 0x1a
    uint8_t pad_position[0xd0 - 0x1b];
    NiPoint3A position;                 // 0xd0
};

// The value of an empty actor handle.
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
// The smallest reach used when picking an object up.
extern float fActivatePickLength_G_uValue_str;

struct PlayerCharacter
{
    uint8_t pad_position[0xd0];
    NiPoint3A position;                 // 0xd0
    uint8_t pad_command[0xb1c - 0xe0];
    uint32_t hActorDoingPlayerCommand;  // 0xb1c
    uint8_t pad_type[0xb28 - 0xb20];
    uint32_t eCommandType;              // 0xb28
    uint8_t pad_pickup[0xcd4 - 0xb2c];
    float fPickupDistance;              // 0xcd4

    bool ObjectCloseEnoughToPickUp(TESObjectREFR const* apRef) const;
};

bool PlayerCharacter::ObjectCloseEnoughToPickUp(TESObjectREFR const* apRef) const
{
    bool bCloseEnough = false;

    // Reachable when the actor is carrying out a pick-up command, or when the
    // target is a character reference.
    if (apRef && ((this->hActorDoingPlayerCommand != BSUntypedPointerHandle_21_5_hNull && this->eCommandType == 6)
                  || (apRef->formType == kFormType_ACHR ? apRef : (TESObjectREFR const*)0)))
    {
        // Offset of the target from the player, as a whole 16-byte vector.
        __m128 vDelta = _mm_sub_ps(_mm_load_ps(&apRef->position.x), _mm_load_ps(&this->position.x));
        NiPoint3A delta;
        _mm_store_ps(&delta.x, vDelta);

        // Reach is the larger of the player's pick-up distance and the base reach.
        float fMax = fActivatePickLength_G_uValue_str > this->fPickupDistance ? fActivatePickLength_G_uValue_str : this->fPickupDistance;

        float fSqrDist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (fSqrDist <= fMax * fMax)
            bCloseEnough = true;
    }

    return bCloseEnough;
}
}   // namespace ns_PlayerCharacter_ObjectCloseEnoughToPickUp

// @f4 0x140eb72d0
namespace ns_PlayerCharacter_AddOwnerFactionFriendship {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

// src: PC_PDB_2019
class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
    };
};

// src: PC_PDB_2019
class TESFaction
{
public:
    // FACTION_DATA flag 0x8000.  src: reasoned name
    bool IsOwnerFriendshipTracked() const { return (iFactionFlags >> 15) & 1; }

    uint8_t pad00[0x58];
    uint32_t iFactionFlags;     // 58 (FACTION_DATA)
};

// src: PC_PDB_2019 (layout from the code)
struct FriendshipFactionsStruct
{
    FriendshipFactionsStruct() { for (int i = 0; i < 4; ++i) usFriendCounts[i] = 0; }
    uint16_t usFriendCounts[4];     // 00 (by relationship level)
};

typedef BSTScatterTableTraits<const TESFaction*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, FriendshipFactionsStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FriendshipFactionsTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, FriendshipFactionsStruct, BSTDefaultScatterTable>; layout from the code)
struct FriendshipFactionsMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<FriendshipFactionsTraits> m_table;  // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void AddOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel);

    uint8_t pad000[0x6c8];
    FriendshipFactionsMapType FactionOwnerFriendsMap;   // 6c8
};

// src: PC_PDB_2019 0x140eb72d0
void PlayerCharacter::AddOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel)
{
    if (apFaction && apFaction->IsOwnerFriendshipTracked()) {
        FriendshipFactionsStruct pfriendfact;
        FactionOwnerFriendsMap.m_table.GetAt(apFaction, pfriendfact);
        ++pfriendfact.usFriendCounts[aeRelationshipLevel];
        FactionOwnerFriendsMap.m_table.SetAt(apFaction, pfriendfact);
    }
}
}   // namespace ns_PlayerCharacter_AddOwnerFactionFriendship

// @f4 0x140eb7400
namespace ns_PlayerCharacter_RemoveOwnerFactionFriendship {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

// src: PC_PDB_2019
class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
    };
};

// src: PC_PDB_2019
class TESFaction
{
public:
    // FACTION_DATA flag 0x8000.  src: reasoned name
    bool IsOwnerFriendshipTracked() const { return (iFactionFlags >> 15) & 1; }

    uint8_t pad00[0x58];
    uint32_t iFactionFlags;     // 58 (FACTION_DATA)
};

// src: PC_PDB_2019 (layout from the code)
struct FriendshipFactionsStruct
{
    FriendshipFactionsStruct() { for (int i = 0; i < 4; ++i) usFriendCounts[i] = 0; }
    uint16_t usFriendCounts[4];     // 00 (by relationship level)
};

typedef BSTScatterTableTraits<const TESFaction*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, FriendshipFactionsStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FriendshipFactionsTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, FriendshipFactionsStruct, BSTDefaultScatterTable>; layout from the code)
struct FriendshipFactionsMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<FriendshipFactionsTraits> m_table;  // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void RemoveOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel);

    uint8_t pad000[0x6c8];
    FriendshipFactionsMapType FactionOwnerFriendsMap;   // 6c8
};

// src: PC_PDB_2019 0x140eb7400
void PlayerCharacter::RemoveOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel)
{
    if (apFaction && apFaction->IsOwnerFriendshipTracked()) {
        FriendshipFactionsStruct pfriendfact;
        FactionOwnerFriendsMap.m_table.GetAt(apFaction, pfriendfact);
        if (pfriendfact.usFriendCounts[aeRelationshipLevel]) {
            --pfriendfact.usFriendCounts[aeRelationshipLevel];
            FactionOwnerFriendsMap.m_table.SetAt(apFaction, pfriendfact);
        }
    }
}
}   // namespace ns_PlayerCharacter_RemoveOwnerFactionFriendship

// @f4 0x140eb7540
namespace ns_PlayerCharacter_GetOwnerFactionFriendshipValue {
struct Form
{
    bool HasFlag15() const { return (flags >> 15) & 1; }

    char pad00[0x58];
    uint32_t flags;                     // 0x58
};

struct Counts
{
    uint16_t count[4];
};

struct HashEntry
{
    Form* key;                // 0x00
    Counts value;             // 0x08
    HashEntry* next;          // 0x10: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                  // 0x04: power of two
    uint32_t free;                      // 0x08
    uint32_t pad0c;
    HashEntry* sentinel;      // 0x10: end of a chain
    uint64_t pad18;
    HashEntry* entries;       // 0x20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, Form* key, uint32_t seed);
int BGSRelationship_GetFavorPointsValue(uint32_t index);

inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, Form* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct Owner
{
    char pad000[0x6d0];
    HashTable table;          // 0x6d0

    int PlayerCharacter_GetOwnerFactionFriendshipValue(Form* form);
};

int Owner::PlayerCharacter_GetOwnerFactionFriendshipValue(Form* form)
{
    int result = 0;
    if (form && form->HasFlag15())
    {
        Counts counts = {};
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, form, 0);
        HashEntry* found = Find(&table, table.entries, hash, form);
        if (found)
            counts = found->value;
        for (uint32_t i = 0; i < 4; ++i)
        {
            if (counts.count[i] > 0)
                result = BGSRelationship_GetFavorPointsValue(i);
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_GetOwnerFactionFriendshipValue

// @f4 0x140eb7620
namespace ns_PlayerCharacter_IsFriendAnOwner {
struct TESNPC;

struct TESForm
{
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct PlayerCharacter
{
    bool IsFriendAnOwner(TESForm* apOwner, int aiValue) const; // src: PC_PDB_2019 0x140eb7620
};

struct PlayerCharacterVTable
{
    uint8_t pad0[0x850];
    bool (*IsInFaction)(PlayerCharacter* apSelf, TESFaction* apFaction);
};

extern Actor* pPlayer_2;
TESNPC* Actor_GetNPC(Actor* apActor);
int PlayerCharacter_GetOwnerFactionFriendshipValue(const PlayerCharacter* apSelf, TESFaction* apFaction);
int BGSRelationship_GetRelationshipFavorPointsValue(const TESNPC* apFirst, const TESNPC* apSecond);

// src: PC_PDB_2019 0x140eb7620
bool PlayerCharacter::IsFriendAnOwner(TESForm* apOwner, int aiValue) const
{
    bool result = false;
    if (apOwner != nullptr)
    {
        if (apOwner == reinterpret_cast<TESForm*>(Actor_GetNPC(pPlayer_2)))
        {
            result = true;
        }
        else if (apOwner->formType == 14)
        {
            int value = PlayerCharacter_GetOwnerFactionFriendshipValue(this, reinterpret_cast<TESFaction*>(apOwner));
            if (value > 1 && aiValue <= value)
                result = true;
            else
                result = reinterpret_cast<PlayerCharacterVTable*>(*reinterpret_cast<void**>(const_cast<PlayerCharacter*>(this)))
                    ->IsInFaction(const_cast<PlayerCharacter*>(this), reinterpret_cast<TESFaction*>(apOwner));
        }
        else
        {
            int value = BGSRelationship_GetRelationshipFavorPointsValue(Actor_GetNPC(pPlayer_2), reinterpret_cast<TESNPC*>(apOwner));
            int cmpValue = value;
            if (value > 1)
            {
                if (aiValue <= cmpValue)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_IsFriendAnOwner

// @f4 0x140eb7830
namespace ns_PlayerCharacter_ClearMapMarkerArray {
// src: PC_PDB_2019 0x140eb7830 (the map-marker lock: BSSpinLock MapMarkerLock)
extern BSSpinLock MapMarkerLock_2;

// BSTArray<T, BSTArrayHeapAllocator>: only the part this function uses.
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() { if (data) { Deallocate(); size = 0; } }
};

// src: PC_PDB_2019 0x140eb7830 (class PlayerCharacter, 3,600 bytes; CurrentMapMarkers at +0x738)
class PlayerCharacter {
public:
    void ClearMapMarkerArray();

    char pad0[0x738];
    BSTArray<uint32_t> CurrentMapMarkers;  // BSPointerHandle<TESObjectREFR> elements
};

// src: PC_PDB_2019 0x140eb7830
void PlayerCharacter::ClearMapMarkerArray()
{
    MapMarkerLock_2.Lock();
    CurrentMapMarkers.Clear();
    MapMarkerLock_2.Unlock();
}
}   // namespace ns_PlayerCharacter_ClearMapMarkerArray

// @f4 0x140eb78b0
namespace ns_PlayerCharacter_GetMapMarkerArray {
extern "C" {
extern BSSpinLock MapMarkerLock_2;
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_CopyTo_PlayerCharacter(void* sub, void* arg);
}

struct _140eb78b0_AutoLock {
    BSSpinLock* lock;
    _140eb78b0_AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~_140eb78b0_AutoLock() {
        uint32_t old = lock->lockCount;
        uint32_t next = old - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
};

struct _LockedUpdater_140eb78b0 {
    uint8_t pad00[0x738];
    uint8_t sub[8];

    void UpdateLocked(void* arg);
};

// Acquires global spin-lock and updates member subobject via BSTArray_CopyTo_PlayerCharacter.
// src: reasoned name
void _LockedUpdater_140eb78b0::UpdateLocked(void* arg) {
    _140eb78b0_AutoLock guard(&MapMarkerLock_2);
    BSTArray_CopyTo_PlayerCharacter(sub, arg);
}
}   // namespace ns_PlayerCharacter_GetMapMarkerArray

// @f4 0x140eb7920
namespace ns_PlayerCharacter_TrackRune {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Projectile : public TESObjectREFR {
public:
  void Kill();
};
class GrenadeProjectile : public Projectile {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}

};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > ProjectileHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static ProjectileHandle CreateHandle(T *apObject);
  static bool GetSmartPointer(ProjectileHandle &arHandle, NiPointer<T> &arspPointer);
};
typedef BSPointerHandleManagerInterface<Projectile, HandleManager> ProjectileManager;
extern unsigned BSUntypedPointerHandle_21_5_hNull;

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  unsigned Add(const T &arItem) {
    unsigned uiCapacity = this->capacity;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (uiIndex != unsigned(-1))
      new (&static_cast<T *>(this->data)[uiIndex]) T(arItem);
    return uiIndex;
  }
  T &operator[](unsigned auiIndex) { return static_cast<T *>(this->data)[auiIndex]; }
  unsigned QSize() const { return this->size; }
};

extern float real_bf800000;
class FindReplacementSlotFunctor {
public:
  FindReplacementSlotFunctor() : uiSlot(0xffffffff), fValue(real_bf800000) {}
  unsigned uiSlot;
  float fValue;
};
static __forceinline ProjectileHandle GetHandle(Projectile *apRune) {
  if (!(apRune->refCount & 0x3ff))
    return ProjectileHandle(BSUntypedPointerHandle_21_5_hNull);
  return ProjectileManager::CreateHandle(apRune);
}
class PlayerCharacter {
public:
  void TrackRune(GrenadeProjectile *apRune);
  template <class F> void ForEachRune(F &aFunctor) const;
  char pad[0x768];
  BSTArray<ProjectileHandle, BSTArrayHeapAllocator> RunesCast;
};
class MagicFormulas {
public:
  static unsigned CalcMaxPlayerRunes();
};

// src: PC_PDB_2019 0x140eb7920
void PlayerCharacter::TrackRune(GrenadeProjectile *apRune) {
  if (apRune) {
    ProjectileHandle hnewRune;
    hnewRune = GetHandle(apRune);
    if (RunesCast.QSize() < MagicFormulas::CalcMaxPlayerRunes()) {
      RunesCast.Add(hnewRune);
    } else if (RunesCast.QSize()) {
      FindReplacementSlotFunctor findReplacementSlot;
      ForEachRune(findReplacementSlot);
      unsigned uiSlot = findReplacementSlot.uiSlot;
      ProjectileHandle &old = RunesCast[uiSlot];
      if (hnewRune.value != old.value) {
        NiPointer<Projectile> spoldRune;
        ProjectileManager::GetSmartPointer(old, spoldRune);
        Projectile *pOldRune = spoldRune.ptr;
        if (pOldRune)
          pOldRune->Kill();
        RunesCast[uiSlot] = hnewRune;
        if (pOldRune)
          pOldRune->Release();
      }
    }
  }
}
}   // namespace ns_PlayerCharacter_TrackRune

// @f4 0x140eb7b40
namespace ns_PlayerCharacter_ClearAssumedIdentity {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20)
class Actor
{
public:
    void ClearCachedFactionFightReaction(bool abAll) throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (PlayerCharacter, 3600 bytes: hAssumedIdentity at 0xcec)
class PlayerCharacter : public Actor
{
public:
    bool ClearAssumedIdentity(Actor* apActorMatch);

    Actor* GetAssumedIdentity() const
    {
        NiPointer<Actor> spIdentity;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hAssumedIdentity, spIdentity);
        return spIdentity;
    }

    char cPlayerData[0xcec - 0x30];
    BSPointerHandle<Actor> hAssumedIdentity;   // 0xcec
};

// Drops the identity the player assumed (only when it is the given actor, unless none is given).
// src: PC_PDB_2019 0x140eb7b40
bool PlayerCharacter::ClearAssumedIdentity(Actor* apActorMatch)
{
    bool bCleared = false;
    Actor* pIdentity = GetAssumedIdentity();
    if (pIdentity && (!apActorMatch || apActorMatch == pIdentity))
    {
        hAssumedIdentity = BSUntypedPointerHandle_21_5_hNull;
        ClearCachedFactionFightReaction(true);
        bCleared = true;
    }
    return bCleared;
}
}   // namespace ns_PlayerCharacter_ClearAssumedIdentity

// @f4 0x140eb7bf0
namespace ns_PlayerCharacter_GetAssumedIdentity {
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* self, void** out);

struct RefCountedSubobject {
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct RefCountedNode {
    unsigned char unk00[0x20];
    RefCountedSubobject subobject;
};

RefCountedNode* PlayerCharacter_GetAssumedIdentity(void* self)
{
    RefCountedNode* result = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2((char*)self + 0xcec, (void**)&result);
    if (result != 0) {
        RefCountedSubobject* subobject = &result->subobject;
        int remaining = _InterlockedDecrement(&subobject->refCount);
        if ((remaining & 0x3ff) == 0)
            subobject->unk08();
    }
    return result;
}
}   // namespace ns_PlayerCharacter_GetAssumedIdentity

// @f4 0x140eb7ce0
namespace ns_PlayerCharacter_CheckClampDamageModifier {
struct Actor;
struct ActorValues;

struct ActorValueDispatch
{
    void* destroy;
    float (*read)(ActorValues*, Actor*);
};

struct ActorValues
{
    const ActorValueDispatch* dispatch;
};

struct Actor
{
    unsigned char actorState[0x16c];
    uint32_t actorFlags;

    bool HasProtectedFlag() const
    {
        return (actorFlags >> 27) & 1;
    }
};

struct PlayerState
{
    unsigned char state[0xd8];
    Actor* player;
};

struct DifficultyContext;

struct ActorValueSystem
{
    unsigned char systemState[0x58];
    ActorValues values;

    void PlayerCharacter_CheckClampDamageModifier(Actor* actor, float change);
};

extern bool bImmortalMode;
extern bool bGodMode;
extern DifficultyContext* pPlayer_2;
extern int32_t iDifficultySetting_G_uValue_str;
extern bool bStroud_uValue_str;

PlayerState* BSTSingletonImplicit_ActorValue_QInstance();
void Actor_CheckClampDamageModifier(ActorValueSystem* system, Actor* actor, float change);

inline int32_t EffectiveDifficulty(int32_t difficulty)
{
    if (!pPlayer_2)
        return 0;

    int32_t result = 0;
    if (difficulty > 6)
        result = 6;
    else if (difficulty >= 0)
        result = difficulty;

    if (result >= 5)
        result = 5 + (bStroud_uValue_str != false);

    return result;
}

void ActorValueSystem::PlayerCharacter_CheckClampDamageModifier(Actor* actor, float change)
{
    const float noChange = 0.0f;
    if (bImmortalMode && EffectiveDifficulty(iDifficultySetting_G_uValue_str) != 6 &&
        actor == BSTSingletonImplicit_ActorValue_QInstance()->player && !(change >= noChange) &&
        !(values.dispatch->read(&values, actor) + change > noChange))
    {
        change = noChange;
    }
    const int32_t difficulty = iDifficultySetting_G_uValue_str;
    if (bGodMode && EffectiveDifficulty(difficulty) != 6 && actor->HasProtectedFlag() && !(change >= noChange))
        change = noChange;

    return Actor_CheckClampDamageModifier(this, actor, change);
}
}   // namespace ns_PlayerCharacter_CheckClampDamageModifier

// @f4 0x140eb7de0
namespace ns_PlayerCharacter_HandleAttributeDamaged {
// src: PC_PDB_2019 0x140eb7de0 (declaration types; members are read and written at byte offsets)

extern float fLowHealthTutorialPercentage_uValue_str;
extern float fLowStaminaTutorialPercentage_uValue_str;
extern uint64_t pSaveLoadGame_2;
bool HandleShowTutorialMenu_ActorValueInfo_float_float_DEFAULT_OBJECT(uint8_t*, float, float, int32_t);
uint8_t* BSTSingletonImplicit_ActorValue_QInstance();

void PlayerCharacter_HandleAttributeDamaged(uint8_t* self, uint8_t* a1, float a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* r0;
    bool r1;
    uint8_t* r2;
    bool r3;
    uint8_t* r4;
    bool r5;
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)pSaveLoadGame_2 + 0x360) >> (uint8_t)0x1) & (uint8_t)0x1) == (uint8_t)0x0)) {
        r0 = BSTSingletonImplicit_ActorValue_QInstance();
        if (((uint64_t)a1 == *(uint64_t*)(r0 + 0xd8))) {
            if (((uint8_t)(*(uint8_t*)(self + 0xdff) & (uint8_t)0x40) == (uint8_t)0x0)) {
                r1 = HandleShowTutorialMenu_ActorValueInfo_float_float_DEFAULT_OBJECT(a1, a2, fLowHealthTutorialPercentage_uValue_str, 0x127);
                *(uint8_t*)(self + 0xdff) = (uint8_t)(*(uint8_t*)(self + 0xdff) & (uint8_t)0xbf);
                *(uint8_t*)(self + 0xdff) = (uint8_t)(*(uint8_t*)(self + 0xdff) | (uint8_t)((uint8_t)((uint8_t)r1 & (uint8_t)0x1) << (uint8_t)0x6));
                return;
            } else {
                r2 = BSTSingletonImplicit_ActorValue_QInstance();
                if (((uint64_t)a1 == *(uint64_t*)(r2 + 0x240))) {
                    if (((uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0x1) == (uint8_t)0x0)) {
                        r3 = HandleShowTutorialMenu_ActorValueInfo_float_float_DEFAULT_OBJECT(a1, a2, fLowStaminaTutorialPercentage_uValue_str, 0x129);
                        *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0xfe);
                        *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) | (uint8_t)((uint8_t)r3 & (uint8_t)0x1));
                        v0 = (uint8_t*)(uint8_t)((uint8_t)r3 & (uint8_t)0x1);
                    } else {
                        v0 = r2;
                    }
                    v1 = v0;
                } else {
                    v1 = r2;
                }
                return;
            }
        } else {
            r4 = BSTSingletonImplicit_ActorValue_QInstance();
            if (((uint64_t)a1 == *(uint64_t*)(r4 + 0x240))) {
                if (((uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0x1) == (uint8_t)0x0)) {
                    r5 = HandleShowTutorialMenu_ActorValueInfo_float_float_DEFAULT_OBJECT(a1, a2, fLowStaminaTutorialPercentage_uValue_str, 0x129);
                    *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0xfe);
                    *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) | (uint8_t)((uint8_t)r5 & (uint8_t)0x1));
                    v2 = (uint8_t*)(uint8_t)((uint8_t)r5 & (uint8_t)0x1);
                } else {
                    v2 = r4;
                }
                v3 = v2;
            } else {
                v3 = r4;
            }
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_PlayerCharacter_HandleAttributeDamaged

// @f4 0x140eb7ec0
namespace ns_PlayerCharacter_DrinkPotion {
// src: PC_PDB_2019 0x140eb7ec0

enum REMOVE_TYPE {
    REMOVE_TYPE_NONE = 0,
    REMOVE_TYPE_CONSUME = 2
};

class MagicItem {
public:
    virtual ~MagicItem();
};

class TESObject {
public:
    virtual ~TESObject();
};

class TESObjectREFR;

class AlchemyItem : public MagicItem {
public:
    operator TESObject*() { return reinterpret_cast<TESObject*>(this); }
};

class MagicTarget {
public:
    void StartSpell(MagicItem* apSpell);
};

class Actor {
public:
    uint8_t pad_00[0x108];
    MagicTarget magicTarget;

    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);
};

class UI {
public:
    uint8_t pad_00[0x1e0];
    uint32_t uiMenuMode;
};

extern UI* BSTSingletonSDMBase_pinstanceS_26;
extern TESObjectREFR* pPlayer_2;
extern __declspec(thread) int32_t PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;

class PlayerCharacter : public Actor {
public:
    void AddPlayerRemoveItemEvent(TESObject* apItem, TESObjectREFR* apDestContainer, TESObjectREFR* apSourceContainer, REMOVE_TYPE aeType);
    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);
};

bool PlayerCharacter::DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID) {
    ++PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
    bool result = Actor::DrinkPotion(apPotion, auiStackID);
    if (result) {
        if (BSTSingletonSDMBase_pinstanceS_26->uiMenuMode > 0) {
            magicTarget.StartSpell(apPotion);
        }
        AddPlayerRemoveItemEvent(*apPotion, 0, pPlayer_2, REMOVE_TYPE_CONSUME);
    }
    --PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
    return result;
}
}   // namespace ns_PlayerCharacter_DrinkPotion

// @f4 0x140eb7f70
namespace ns_PlayerCharacter_GetIsPlayerOwner {
class PlayerCharacter;

// src: RTTI (slot 10 of PlayerCharacter's vtable); the function's name is not known. It returns true.
bool PlayerCharacter_GetIsPlayerOwner(PlayerCharacter* object)
{
    return true;
}
}   // namespace ns_PlayerCharacter_GetIsPlayerOwner

// @f4 0x140eb7f80
namespace ns_PlayerCharacter_AddSayOnceTopicInfo {
struct Object;
struct PlayerCharacter;
struct Object3;

struct Object
{
    uint8_t pad0[0x14];
    int m14;
};

struct PlayerCharacter
{
    uint8_t pad0[0x828];
    unsigned char m828;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* __restrict m20;
};

struct StackObj30
{
    unsigned int m0;
    float m4;
};

extern float AIProcess_fCurrentGameHour;
extern int CurrentSayOnceInfosMapLock;
int AIProcess_GetPackedDate();
unsigned char BSTScatterTableKernel_SetAt_PlayerCharacter(Object3*, void*, int, void*, void*, void*);
void* BSTScatterTableBase_Rehash_PlayerCharacter(Object3*);
void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int) throw();
void PlayerCharacter_AddSayOnceTopicInfo(PlayerCharacter* apThis, Object* apTopicInfo)
{
    int tmp2;
    StackObj30 timestamp;
    int tmp3;
    char tmp4;
    if (apTopicInfo != 0)
    {
        BSSpinLock* __restrict lock = (BSSpinLock*)&CurrentSayOnceInfosMapLock;
        lock->Lock();
        int result2 = AIProcess_GetPackedDate();
        int value3 = apTopicInfo->m14;
        tmp3 = value3;
        timestamp.m4 = AIProcess_fCurrentGameHour;
        timestamp.m0 = result2;
        Object3* sub = (Object3*)&apThis->m828;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, value3, 0);
        int value6 = tmp2;
        auto t2 = sub->m20;
        unsigned char result4 = BSTScatterTableKernel_SetAt_PlayerCharacter(sub, t2, tmp2, &tmp3, &timestamp, &tmp4);
        if (result4 == 0)
        {
            unsigned char result6;
            do
            {
                BSTScatterTableBase_Rehash_PlayerCharacter(sub);
                auto t1 = sub->m20;
                result6 = BSTScatterTableKernel_SetAt_PlayerCharacter(sub, t1, value6, &tmp3, &timestamp, &tmp4);
            } while (result6 == 0);
        }
        lock->Unlock();
    }
}
}   // namespace ns_PlayerCharacter_AddSayOnceTopicInfo

// @f4 0x140ec6040
namespace ns_SetMapMarkerHelper {
class MemoryManager;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class TeleportPath;
void SetMapMarkerHelper_PlayerCharacter(uint32_t *a1,uint8_t *a2, uint8_t *a3, uint64_t *a4);
class MemoryManager {
    friend void SetMapMarkerHelper_PlayerCharacter(uint32_t *a1,uint8_t *a2, uint8_t *a3, uint64_t *a4);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESForm {
public:
    void SetTemporary();
};
class TESObjectREFR {
public:
    bool BuildPathToTarget(TESObjectREFR *, TeleportPath *, bool, bool);
};
class TESWorldSpace {
public:
    TESObjectCELL * GetPersistentCell() const;
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint64_t pXMarkerHeading;
extern uint8_t * pPlayer_2;
uint8_t * BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint8_t *, uint8_t *);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint8_t *, uint8_t *);

uint64_t TESObjectREFR_ctor(uint8_t *);

uint64_t CustomMarkerUpdate_QEventSource();
void BSTEventSource_CustomMarkerUpdate_Event_Notify(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

void SetMapMarkerHelper_PlayerCharacter(uint32_t *a1,uint8_t *a2, uint8_t *a3, uint64_t *a4)
{
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *v4;
    uint8_t *v5;
    uint8_t *self;
    uint8_t *this_00;
    bool v6;
    uint32_t home_8;
    uint64_t home_10;
    uint8_t *s38 [2];

    s38[0] = (uint8_t *)0x0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(a3,(uint8_t *)s38);
    this_00 = s38[0];
    v6 = false;
    if (s38[0] == (uint8_t *)0x0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x110, 0x10, true)));
        if (v2 != (uint8_t *)0x0) {
            v3 = (uint8_t *)TESObjectREFR_ctor(v2);
            if (v3 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 0x28));
                this_00 = v3;
                s38[0] = v3;
            }
        }
        v4 = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle((uint8_t *)(&home_10),(uint8_t *)this_00);
        *(uint32_t *)a3 = *(uint32_t *)v4;
        (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)this_00 + 0x550))(this_00,pXMarkerHeading);
        ((TESForm *)(this_00))->SetTemporary();
    }
    *(uint32_t *)(this_00 + 0xd0) = *a1;
    *(uint32_t *)(this_00 + 0xd4) = a1[1];
    *(uint32_t *)(this_00 + 0xd8) = a1[2];
    if (a2 != (uint8_t *)0x0) {
        if (a2[0x1a] == (uint8_t)0x3f) {
            *(uint8_t **)(this_00 + 0xb8) = a2;
            v6 = true;
        }
        else if (a2[0x1a] == (uint8_t)0x4a) {
            v5 = ((uint8_t *)(((TESWorldSpace *)(a2))->GetPersistentCell()));
            if (v5 != (uint8_t *)0x0) {
                *(uint8_t **)(this_00 + 0xb8) = v5;
            }
        }
    }
    ((TESObjectREFR *)(pPlayer_2))->BuildPathToTarget((TESObjectREFR *)((uint8_t *)this_00), (TeleportPath *)((uint8_t *)*a4), false, v6);
    self = (uint8_t *)CustomMarkerUpdate_QEventSource();
    BSTEventSource_CustomMarkerUpdate_Event_Notify(self,(uint8_t *)(&home_8));
    if (this_00 > 0) {
        DecRefCount(this_00 + 0x20);
    }
    return;
}
}   // namespace ns_SetMapMarkerHelper

// @f4 0x140ec61d0
namespace ns_lambda_81847629_operator_call {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_71;
unsigned char TESObjectREFR_CanUnequipObject(unsigned __int64, Arg1*, unsigned __int64);
void ActorEquipManager_UnequipObject(unsigned __int64, unsigned __int64, Arg1*, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

unsigned int lambda_81847629_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = TESObjectREFR_CanUnequipObject(apThis->u0, apArg1, apArg1->u10);
	if ((unsigned char)r0)
	{
	ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_71, apThis->u0, apArg1, 1, apArg1->u10, 0xffffffff, 1, 0, 1, 0, 0);
	}
	return 1;
}
}   // namespace ns_lambda_81847629_operator_call

// @f4 0x140ec6260
namespace ns_lambda_6b9492dc_operator_call {
void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(uint64_t, uint64_t, uint64_t);
void BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t lambda_6b9492dc_operator_call(uint64_t *arg1,uint64_t *arg2,uint32_t *arg3)
{
  uint32_t value1;
  int64_t value2;
  uint32_t value3;

  BGSSaveGameBuffer_SaveFormID_TESForm_u_int((uint64_t)(*(uint64_t *)*arg1), (uint64_t)(*arg2), (uint64_t)(0));
  value1 = *arg3;
  value2 = *(int64_t *)*arg1;
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    BGSSaveGameBuffer_ExpandBuffer((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  value2 = *(int64_t *)*arg1;
  value1 = arg3[1];
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    BGSSaveGameBuffer_ExpandBuffer((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  value2 = *(int64_t *)*arg1;
  value1 = arg3[2];
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    BGSSaveGameBuffer_ExpandBuffer((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  value2 = *(int64_t *)*arg1;
  value1 = arg3[3];
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    BGSSaveGameBuffer_ExpandBuffer((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  return 1;
}
}   // namespace ns_lambda_6b9492dc_operator_call

// @f4 0x140ec6380
namespace ns_lambda_b978f028_operator_call {
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(void* a, void* b, void* c);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Buf {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct Holder {
    Buf* buf;
};

struct Pair {
    uint32_t first;
    uint32_t second;
};

extern "C" uint32_t lambda_b978f028_operator_call(Holder** self, void** arg2, Pair* arg3)
{
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int((*self)->buf, *arg2, nullptr);
    Buf* buf = (*self)->buf;
    uint32_t v0 = arg3->first;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    uint32_t off = buf->size;
    *reinterpret_cast<uint32_t*>(buf->data + off) = v0;
    buf->size = newSize;
    Buf* buf2 = (*self)->buf;
    uint32_t v1 = arg3->second;
    uint32_t newSize2 = buf2->size + 4;
    if (newSize2 > buf2->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf2, newSize2);
    }
    uint32_t off2 = buf2->size;
    *reinterpret_cast<uint32_t*>(buf2->data + off2) = v1;
    buf2->size = newSize2;
    return true;
}
}   // namespace ns_lambda_b978f028_operator_call

// @f4 0x140ec6440
namespace ns_lambda_5584a889_operator_call {
// BGSSaveGameBuffer has vtable at +0x0, then fields at +0x8, +0x10, +0x14
struct BGSSaveGameBuffer {
    void*       _vtable;        // +0x00
    void*       pBuffer;        // +0x08
    uint32_t    iBufferSize;    // +0x10
    uint32_t    iBufferPosition;// +0x14
};

void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(BGSSaveGameBuffer* buffer, const TESForm* form, int32_t a3); // BGSSaveGameBuffer::SaveFormID
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t newSize);                // BGSSaveGameBuffer::ExpandBuffer

int64_t lambda_5584a889_operator_call(BGSSaveGameBuffer*** buffer, const TESForm** ownerFactionData, int16_t* a3) {
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(**buffer, *ownerFactionData, 0);
    for (int64_t i = 4; i != 0; --i) {
        BGSSaveGameBuffer* saveBuffer = **buffer;
        int16_t val = *a3;
        uint32_t newPos = saveBuffer->iBufferPosition + 2;
        if (newPos > saveBuffer->iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(saveBuffer, newPos);
        }
        ++a3;
        *(int16_t*)((uint8_t*)saveBuffer->pBuffer + saveBuffer->iBufferPosition) = val;
        saveBuffer->iBufferPosition = newPos;
    }
    return 1;
}
}   // namespace ns_lambda_5584a889_operator_call

// @f4 0x140ec64f0
namespace ns_lambda_093ec977_operator_call {
extern "C" void BGSSaveGameBuffer_SaveFormID_u_int_u_int(void* self, uint32_t a, uint32_t b);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Buf {
    uint8_t unk00[8];
    void* data;
    uint32_t unk10;
    uint32_t unk14;
};

struct Cls {
    Buf** unk00;
};

extern "C" int lambda_093ec977_operator_call(Cls* self, uint32_t* a, uint32_t* b)
{
    uint32_t edx = *a;
    Buf* buf = *self->unk00;
    BGSSaveGameBuffer_SaveFormID_u_int_u_int(buf, edx, 0);

    Buf* buf2 = *self->unk00;
    uint32_t ebp = *b;
    uint32_t edi = buf2->unk14 + 4;
    if (edi > buf2->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(buf2, edi);
    }
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(buf2->data) + buf2->unk14) = ebp;
    buf2->unk14 = edi;

    Buf* buf3 = *self->unk00;
    float xmm6 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 4);
    uint32_t edi2 = buf3->unk14 + 4;
    if (edi2 > buf3->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(buf3, edi2);
    }
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(buf3->data) + buf3->unk14) = xmm6;
    buf3->unk14 = edi2;

    return 1;
}
}   // namespace ns_lambda_093ec977_operator_call

// @f4 0x140ec65c0
namespace ns_lambda_4ea82291_operator_call {
class ByteWriter
{
public:
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

struct Saver
{
    ByteWriter* writer;
};

struct Entry
{
    uint32_t id;
    float value;
};

void BGSSaveGameBuffer_SaveFormID_u_int_u_int(ByteWriter* writer, uint32_t key, uint32_t flag);
void BGSSaveGameBuffer_ExpandBuffer(ByteWriter* writer, uint32_t newCapacity);

int lambda_4ea82291_operator_call(Saver** self, const uint32_t* key, const Entry* entry)
{
    BGSSaveGameBuffer_SaveFormID_u_int_u_int((*self)->writer, *key, 0);

    ByteWriter* writer = (*self)->writer;
    uint32_t id = entry->id;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    *(uint32_t*)&writer->data[writer->size] = id;
    writer->size = newSize;

    writer = (*self)->writer;
    float value = entry->value;
    newSize = writer->size + 4;
    if (newSize > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    *(float*)&writer->data[writer->size] = value;
    writer->size = newSize;
    return 1;
}
}   // namespace ns_lambda_4ea82291_operator_call

// @f4 0x140ec6690
namespace ns_lambda_9c36b870_operator_call {
struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08
};

struct Reference
{
    char pad000[0x20];
    HandleRefObject handleRef;   // 0x20
};

class ByteWriter
{
public:
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

struct Saver
{
    ByteWriter* writer;
};

struct Entry
{
    uint32_t handle;
    float value;
};

struct ReferenceHolder
{
    Reference* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* handle, Reference** reference);
void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(ByteWriter* writer, Reference* reference, uint32_t flag);
void BGSSaveGameBuffer_ExpandBuffer(ByteWriter* writer, uint32_t newCapacity);

int lambda_9c36b870_operator_call(Saver** self, const Entry* entry)
{
    uint32_t handle = entry->handle;
    ByteWriter* first = (*self)->writer;
    Reference* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &found);
    ReferenceHolder holder;
    holder.pointer = found;
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(first, holder.pointer, 0);
    if (holder.pointer)
    {
        HandleRefObject* ref = &holder.pointer->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    ByteWriter* writer = (*self)->writer;
    float value = entry->value;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    *(float*)&writer->data[writer->size] = value;
    writer->size = newSize;
    return 1;
}
}   // namespace ns_lambda_9c36b870_operator_call

// @f4 0x140ec6750
namespace ns_lambda_f7a89a05_operator_call {
class NegatedResultSource;
bool BGSInstancedQuestObjective_IsValid(NegatedResultSource* source);   // the check

// src: the function's name is not known. Stores the inverse of BGSInstancedQuestObjective_IsValid(second argument) through the third and
// returns 1.
uint32_t lambda_f7a89a05_operator_call(void* owner, NegatedResultSource* source, bool* result)
{
    *result = !BGSInstancedQuestObjective_IsValid(source);
    return 1;
}
}   // namespace ns_lambda_f7a89a05_operator_call

// @f4 0x140ec6780
namespace ns_lambda_f7a89a05_helper_func_cdecl {
class NegatedResultSource;
bool BGSInstancedQuestObjective_IsValid(NegatedResultSource* source, bool* result);   // the check

// src: the function's name is not known. Stores the inverse of BGSInstancedQuestObjective_IsValid through the second argument and returns 1.
uint32_t lambda_f7a89a05_helper_func_cdecl(NegatedResultSource* source, bool* result)
{
    *result = !BGSInstancedQuestObjective_IsValid(source, result);
    return 1;
}
}   // namespace ns_lambda_f7a89a05_helper_func_cdecl

// @f4 0x140ec67e0
namespace ns_lambda_4d534566_operator_call {
class hkVector4f
{
public:
    void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
public:
    char pad00[0x60];
    hknpBodyId m_id;                // 0x60
    char pad64[0x90 - 0x64];
};

class hknpWorld
{
public:
    const hkVector4f& getBodyLinearVelocity(hknpBodyId bodyId) const;

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[(int)bodyId.m_serialAndIndex];
    }

    char pad00[0x20];
    hknpBody* m_bodies;             // 0x20
    char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& velocity);
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
};

namespace TESHavokUtilities
{
    void SetPlayerGrabThrownObject(bhkNPCollisionObject* apObject);
}

class hknpSpringAction
{
public:
    char pad00[0x18];
    hknpBodyId m_bodyIdA;           // 0x18
};

// Captures of the PlayerCharacter.cpp spring-action lambda (by reference).
struct Lambda
{
    hknpBSWorld*& pWorld;
    const hkVector4f& velocityChange;

    int lambda_4d534566_operator_call(hknpSpringAction* const& arSpringAction) const;
};

// src: PC_PDB_2019 0x140ec67e0 (<lambda_4d5345662a5b0e5d5dff408d36a7a15d>::operator())
int Lambda::lambda_4d534566_operator_call(hknpSpringAction* const& arSpringAction) const
{
    const hknpBody& body = pWorld->getBody(arSpringAction->m_bodyIdA);
    TESHavokUtilities::SetPlayerGrabThrownObject(bhkNPCollisionObject::Getbhk(body));
    hkVector4f newLinVel;
    newLinVel.setAdd(velocityChange, pWorld->getBodyLinearVelocity(body.m_id));
    pWorld->setBodyLinearVelocity(body.m_id, newLinVel);
    return 1;
}
}   // namespace ns_lambda_4d534566_operator_call

// @f4 0x140ec68b0
namespace ns_lambda_505fc073_operator_call {
extern "C" float bhkNPCollisionObject_GetMass(void* self);

struct Obj {
    void** unk00;
    float* unk08;
};

extern "C" int lambda_505fc073_operator_call(Obj* self, void* arg)
{
    if (arg != nullptr) {
        float f = bhkNPCollisionObject_GetMass(arg);
        float* p = self->unk08;
        if (f > *p) {
            *p = f;
            *self->unk00 = arg;
        }
    }
    return 0;
}
}   // namespace ns_lambda_505fc073_operator_call

// @f4 0x140ec6920
namespace ns_lambda_91616393_operator_call {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

int BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(__int64, __int64);
int Actor_IsFollowing_Actor(__int64, __int64);

int lambda_91616393_operator_call(__int64 obj, __int64 value, __int64 obj2)
{
    __int64 value2;
    __int64 value3;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 value5;
    __int64 ptr4;
    unsigned int value6;
    unsigned int result;
    __int64 ptr5;
    unsigned int value7;
    value2 = (__int64)&ptr;
    value3 = value;
    ptr = 0;
    ptr2 = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(value3, value2);
    ptr3 = ptr;
    if (ptr3 != 0) {
        value4 = *(__int64*)obj;
        value5 = ptr3;
        ptr2 = Actor_IsFollowing_Actor(value5, value4);
        if ((unsigned char)ptr2 != 0) {
            ptr2 = *(__int64*)((char*)obj + 8);
            *(int*)ptr2 += 1;
            goto done;
        }
    }
    *(unsigned char*)obj2 = 1;
    done:
    if (ptr3 != 0) {
        ptr4 = ptr3 + 32;
        ptr5 = (__int64)(int*)((char*)ptr4 + 8);
        value6 = (int)_InterlockedDecrement((long*)ptr5);
        value7 = value6 & 1023;
        if (value7 == 0) {
            *(__int64*)ptr4;
            ((VObject*)ptr4)->Unk_01();
        }
    }
    result = 1;
    return result;
}
}   // namespace ns_lambda_91616393_operator_call

// @f4 0x140ec69b0
namespace ns_FireConcussionIMod {
void ImageSpaceModifierInstanceForm_Trigger(void*, float, int);
void* TESImageSpaceModifier_GetConcussion();

void FireConcussionIMod()
{
    ImageSpaceModifierInstanceForm_Trigger(TESImageSpaceModifier_GetConcussion(), 1.5f, 0);
}
}   // namespace ns_FireConcussionIMod

// @f4 0x140ec6b00
namespace ns_lambda_e76a39da_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
    uint8_t padc[0x94];
    float ma0; // +0xa0
    float ma4; // +0xa4
    float ma8; // +0xa8
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

int lambda_e76a39da_operator_call(Object3* apArg1, Object* apArg2)
{
    Object2* value = apArg2->m20;
    if (value)
    {
        _InterlockedIncrement((long*)&value->m8);
        float f0 = value->ma0;
        float f1 = value->ma4;
        float f2 = value->ma8;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        Object4* p = apArg1->m0;
        float d0 = f0 - p->m0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        float d1 = f1 - p->m4;
        float d2 = f2 - p->m8;
        value->ma0 = d0;
        value->ma4 = d1;
        value->ma8 = d2;
        if (_InterlockedDecrement((long*)&value->m8) == 0)
        {
            value->vf1();
        }
    }
    return 1;
}
}   // namespace ns_lambda_e76a39da_operator_call

// @f4 0x140ec6ff0
namespace ns_lambda_50357a28_operator_call {
// The shared state pointer.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_31;

// Reports whether the argument carries a live reference.  src: traced callee
extern "C" bool TESObjectCELL_HasAttachedCombinedObjects(void* argument);
// Reports whether the shared state owns the given id.  src: traced callee
extern "C" bool BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(void* state, uint32_t id);

// The state object; the flag byte sits at +0xe00.  src: reasoned name
struct State {
    uint8_t m_pad00[0xe00];
    uint8_t m_bit0 : 1;
    uint8_t m_bit1 : 1;
    uint8_t m_bit2 : 1;
    uint8_t m_bit3 : 1;
    uint8_t m_bit4 : 1;
    uint8_t m_bit5 : 1;
    uint8_t m_bit6 : 1;
    uint8_t m_bit7 : 1;
};

// The owner: a pointer to the state.  src: reasoned name
struct Owner {
    State* m_state00;  // +0x00
};

// The argument passed by the caller.  src: reasoned name
struct Argument {
    uint8_t m_pad00[0x14];
    uint32_t m_field14;        // +0x14
    uint8_t m_pad18[0xee - 0x18];
    uint16_t m_wordEE;         // +0xee
};

// src: reasoned name — updates and returns the state's third flag.
bool lambda_50357a28_operator_call(Owner* owner, Argument* argument)
{
    owner->m_state00->m_bit3 = (argument->m_wordEE == 0)
        || (TESObjectCELL_HasAttachedCombinedObjects(argument)
            && BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(BSTSingletonSDMBase_pinstanceS_31, argument->m_field14));

    return owner->m_state00->m_bit3 != 0;
}
}   // namespace ns_lambda_50357a28_operator_call

// @f4 0x140efa010
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa030
namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_begin {
// A value that is only valid while its guard is nonzero.
struct GuardedValue
{
    __int64 value;      // 0x00
    char pad[0x08];     // 0x08
    int guard;          // 0x10
};

// Copies the guarded value into *out (or zero when the guard is clear) and returns out.
__int64* BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_begin(GuardedValue* obj, __int64* out)
{
    if (obj->guard == 0)
    {
        *out = 0;
    }
    else
    {
        *out = obj->value;
    }
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa050
namespace ns_BSTArray_begin_PlayerCharacter_2 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_2(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_2

// @f4 0x140efa070
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa090
namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa0b0
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa0d0
namespace ns_BSTArray_begin_PlayerCharacter_3 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_3(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_3

// @f4 0x140efa0f0
namespace ns_BSTArray_begin_PlayerCharacter_4 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_4(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_4

// @f4 0x140efa110
namespace ns_BSTArray_begin_PlayerCharacter_5 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_5(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_5

// @f4 0x140efa130
namespace ns_BSTArray_begin_PlayerCharacter_6 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_6(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_6

// @f4 0x140efa150
namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa170
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa190
namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa1b0
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa1d0
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa1f0
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa210
namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa230
namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa250
namespace ns_BSTArray_begin_PlayerCharacter_7 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_7(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_7

// @f4 0x140efa270
namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa290
namespace ns_BSTArray_begin_PlayerCharacter_8 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_8(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_8

// @f4 0x140efa2b0
namespace ns_BSTArray_begin_PlayerCharacter_9 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_9(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_9

// @f4 0x140efa2d0
namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa2f0
namespace ns_BSTArray_begin_PlayerCharacter_10 {
struct Obj { void* p0; uint8_t unknown8[8]; uint32_t f10; };
// Writes the held pointer to out when the count is nonzero, else null.
void** BSTArray_begin_PlayerCharacter_10(Obj* a, void** out)
{
    if (a->f10 == 0) {
        *out = 0;
        return out;
    }
    *out = a->p0;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_10

// @f4 0x140efa310
namespace ns_BSTArray_begin_PlayerCharacter_11 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_11(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_11

// @f4 0x140efa330
namespace ns_BSTArray_begin_PlayerCharacter_12 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_12(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_12

// @f4 0x140efa350
namespace ns_BSTArray_begin_PlayerCharacter_13 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_13(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_13

// @f4 0x140efa370
namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa390
namespace ns_BSTArray_begin_PlayerCharacter_14 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_14(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_14

// @f4 0x140efa3b0
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa3d0
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa3f0
namespace ns_BSTArray_begin_PlayerCharacter_15 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_15(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_15

// @f4 0x140efa410
namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa430
namespace ns_BSTArray_begin_PlayerCharacter_16 {
struct Entry;

struct Iterator
{
    Entry* current;

    explicit Iterator(Entry* entry) : current(entry) {}
};

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    Iterator BSTArray_begin_PlayerCharacter_16() const;
};

Iterator EntryArray::BSTArray_begin_PlayerCharacter_16() const
{
    if (count == 0)
        return Iterator(0);
    return Iterator(entries);
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_16

// @f4 0x140efa450
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa470
namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_begin

// @f4 0x140efa490
namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_begin

// @f4 0x140efa4b0
namespace ns_BSTArray_begin_PlayerCharacter_17 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_17(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_17

// @f4 0x140efa4d0
namespace ns_BSTArray_begin_PlayerCharacter_18 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_18(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_18

// @f4 0x140efa4f0
namespace ns_BSTArray_begin_PlayerCharacter_19 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_19(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_19

// @f4 0x140efa510
namespace ns_BSTArray_begin_PlayerCharacter_20 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_20(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_20

// @f4 0x140efa530
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_begin {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* BSTArray_Actor_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_begin

// @f4 0x140efa550
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_begin {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x18];
    uint32_t unknown028;
};

uint64_t* BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_begin(TaggedPointer* object, uint64_t* result)
{
    if (object->unknown028 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_begin

// @f4 0x140efa580
namespace ns_BSTArray_begin_PlayerCharacter_21 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter_21(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter_21

// @f4 0x140efa5a0
namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_begin

// @f4 0x140efa5c0
namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_begin

// @f4 0x140efa5e0
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_end {
// A pointer into the array, returned by value.
struct Iterator
{
    Iterator(uint32_t* p) : current(p) {}
    uint32_t* current;
};

// A small array: inline storage while bit 31 of the header is set.
struct Array
{
    Iterator BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_end() const; // end()

    uint32_t* Data() const { return (header & 0x80000000) ? (uint32_t*)&heap : heap; }

    uint32_t  header; // 0x00
    uint32_t* heap;   // 0x08
    uint8_t   unk10[8];
    uint32_t  size;   // 0x18
};

Iterator Array::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_end() const
{
    if (!size)
    {
        return Iterator(NULL);
    }
    return Iterator(Data() + size);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_end

// @f4 0x140efa620
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_end

// @f4 0x140efa650
namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_end

// @f4 0x140efa680
namespace ns_BSTArray_end_PlayerCharacter {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter

// @f4 0x140efa6b0
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa6e0
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa710
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa740
namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa770
namespace ns_BSTArray_BSTEventSink_CustomMarkerUpdate_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_CustomMarkerUpdate_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_CustomMarkerUpdate_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa7a0
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa7d0
namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa800
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa830
namespace ns_BSTArray_end_PlayerCharacter_2 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_2(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_2

// @f4 0x140efa860
namespace ns_BSTArray_BSTEventSink_FusionCoreConsumed_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_FusionCoreConsumed_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_FusionCoreConsumed_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa890
namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa8c0
namespace ns_BSTArray_end_PlayerCharacter_3 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_3(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_3

// @f4 0x140efa8f0
namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa920
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa950
namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa980
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa9b0
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa9e0
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_end

// @f4 0x140efaa10
namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_end

// @f4 0x140efaa40
namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_end

// @f4 0x140efaa70
namespace ns_BSTArray_end_PlayerCharacter_4 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_4(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_4

// @f4 0x140efaaa0
namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_end

// @f4 0x140efaad0
namespace ns_BSTArray_end_PlayerCharacter_5 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_5(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_5

// @f4 0x140efab00
namespace ns_BSTArray_end_PlayerCharacter_6 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_6(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_6

// @f4 0x140efab30
namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_end

// @f4 0x140efab60
namespace ns_BSTArray_end_PlayerCharacter_7 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_7(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_7

// @f4 0x140efab90
namespace ns_BSTArray_end_PlayerCharacter_8 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_8(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_8

// @f4 0x140efabc0
namespace ns_BSTArray_end_PlayerCharacter_9 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_9(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_9

// @f4 0x140efabf0
namespace ns_BSTArray_end_PlayerCharacter_10 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_10(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_10

// @f4 0x140efac20
namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_end

// @f4 0x140efac50
namespace ns_BSTArray_BSTEventSink_RelationshipChange_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_RelationshipChange_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_RelationshipChange_Event_BSTArrayHeapAllocator_end

// @f4 0x140efac80
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_end

// @f4 0x140efacb0
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_end

// @f4 0x140eface0
namespace ns_BSTArray_end_PlayerCharacter_11 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_11(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_11

// @f4 0x140efad10
namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_end

// @f4 0x140efad40
namespace ns_BSTArray_end_PlayerCharacter_12 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_12(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_12

// @f4 0x140efad70
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_end

// @f4 0x140efada0
namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_end

// @f4 0x140efadd0
namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_end

// @f4 0x140efae00
namespace ns_BSTArray_end_PlayerCharacter_13 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_13(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_13

// @f4 0x140efae30
namespace ns_BSTArray_end_PlayerCharacter_14 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_14(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_14

// @f4 0x140efae60
namespace ns_BSTArray_BSTEventSink_HUDExperienceUpdateEvent_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_HUDExperienceUpdateEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDExperienceUpdateEvent_BSTArrayHeapAllocator_end

// @f4 0x140efae90
namespace ns_BSTArray_BSTEventSink_PlayerAutoAimActorEvent_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTEventSink_PlayerAutoAimActorEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAutoAimActorEvent_BSTArrayHeapAllocator_end

// @f4 0x140efaec0
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    void* field_0x08;
    uint32_t unk_0x10;
    uint32_t field_0x14;
    uint32_t field_0x18;
};

extern "C" void* BSTArray_Actor_BSScrapArrayAllocator_end(SourceStruct* self, void* dest) {
    uint32_t count = self->field_0x18;

    if (count == 0) {
        *(void**)dest = nullptr;
    } else {
        void* base = self->field_0x08;
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *(void**)dest = static_cast<void*>(static_cast<uint8_t*>(base) + offset);
    }

    return dest;
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_end

// @f4 0x140efaef0
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_end {
struct SmallBufferArray {
    uint32_t flags;
    uint32_t unk04;
    char* data;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t index;
};

void** BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_end(SmallBufferArray* a1, void** out) {
    uint32_t n = a1->index;
    if (n == 0) {
        *out = nullptr;
        return out;
    }
    char* p;
    if (a1->flags & 0x80000000u) {
        p = reinterpret_cast<char*>(&a1->data);
    } else {
        p = a1->data;
    }
    size_t idx = n;
    p += idx * 8;
    *out = p;
    return out;
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_end

// @f4 0x140efaf30
namespace ns_BSTArray_end_PlayerCharacter_15 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_PlayerCharacter_15(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerCharacter_15

// @f4 0x140efaf60
namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_end

// @f4 0x140efaf80
namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_end

// @f4 0x140efafa0
namespace ns_hkbCharacter_getFootIkDriver {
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
    void* unk58;
};

void* hkbCharacter_getFootIkDriver(UnkObject* self) {
    return self->unk58;
}
}   // namespace ns_hkbCharacter_getFootIkDriver

// @f4 0x140efafb0
namespace ns_hkVector4f_sub3clobberW {
// src: reasoned - subtracts corresponding vector lanes from the destination.
void SubtractVectorInPlace(__m128* destination, const __m128* value)
{
    *destination = _mm_sub_ps(*destination, *value);
}
}   // namespace ns_hkVector4f_sub3clobberW

// @f4 0x140efafc0
namespace ns_hkVector4f_subXYZ {
// src: reasoned - subtracts corresponding vector lanes from the destination.
void SubtractVectorInPlace(__m128* destination, const __m128* value)
{
    *destination = _mm_sub_ps(*destination, *value);
}
}   // namespace ns_hkVector4f_subXYZ

// @f4 0x140efafd0
namespace ns_hkRefPtr_hkbFootIkDriver_val {
__int64 hkRefPtr_hkbFootIkDriver_val(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkbFootIkDriver_val

// @f4 0x140efafe0
namespace ns_hkRefPtr_hknpBSMouseSpringAction_val {
__int64 hkRefPtr_hknpBSMouseSpringAction_val(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hknpBSMouseSpringAction_val
