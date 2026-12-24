// Functions of game/ai/combat/CombatBehaviorAvoidThreat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1410f1680
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorAvoidThreat {
// CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorAvoidThreat: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorAvoidThreat(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorAvoidThreat

// @f4 0x1410f1690
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorAvoidThreat {
class NextChildSelector;

template <class T> class CombatBehaviorImmediateFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorNode_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorAvoidThreat(CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorNode_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorAvoidThreat

// @f4 0x1410f16a0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorAvoidThreat_2 {
class CombatNewThreatEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorAvoidThreat_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorAvoidThreat_2

// @f4 0x1410f16b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Validate {
class CombatBehaviorAvoidThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Validate

// @f4 0x1410f16c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Validate {
class CombatBehaviorAvoidThreatCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Validate

// @f4 0x1410f16d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Validate {
class CombatBehaviorDodgeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Validate

// @f4 0x1410f16e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Validate {
class CombatBehaviorEvadeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Validate

// @f4 0x1410f16f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Validate {
class CombatBehaviorResetResource;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Validate

// @f4 0x1410f1700
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_begin

// @f4 0x1410f1720
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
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
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_end

// @f4 0x142abca50
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat

// @f4 0x142abca80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorAvoidThreat {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorAvoidThreat()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorAvoidThreat

// @f4 0x142abca90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat

// @f4 0x142abcaa0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_2

// @f4 0x142abcab0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_3

// @f4 0x142abcac0
namespace ns_init_CombatEventT_CombatNewThreatEvent_uiEventID_CombatBehaviorAvoidThreat {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatNewThreatEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatNewThreatEvent_uiEventID_CombatBehaviorAvoidThreat()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatNewThreatEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatNewThreatEvent_uiEventID_CombatBehaviorAvoidThreat

// @f4 0x142abcae0
namespace ns_init_AvoidThreatTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAvoidThreat {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeAvoidThreat AvoidThreatTree;
// vtable of CombatBehaviorTreeAvoidThreat (src: RTTI)
extern const void* const CombatBehaviorTreeAvoidThreat_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_AvoidThreatTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "AvoidThreat": dynamic initializer of the global CombatBehaviorTreeAvoidThreat
void InitCombatBehaviorTreeAvoidThreat()
{
    CombatBehaviorTree_ctor(&AvoidThreatTree, "AvoidThreat");
    AvoidThreatTree.vtable = CombatBehaviorTreeAvoidThreat_vftable;
    atexit_atonexit(atexit_AvoidThreatTree);
}
}   // namespace ns_init_AvoidThreatTree

// @f4 0x142abcb20
namespace ns_init_DEG_15_CombatBehaviorAvoidThreat {
extern float DEG_1_CombatBehaviorAvoidThreat;
extern float DEG_15_CombatBehaviorAvoidThreat;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorAvoidThreat()
{
    DEG_15_CombatBehaviorAvoidThreat = DEG_1_CombatBehaviorAvoidThreat * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorAvoidThreat

// @f4 0x142abcb40
namespace ns_init_DEG_1_CombatBehaviorAvoidThreat {
extern float DEG_TO_RAD_CombatBehaviorAvoidThreat;
extern float DEG_1_CombatBehaviorAvoidThreat;

void init_DEG_1_CombatBehaviorAvoidThreat()
{
    DEG_1_CombatBehaviorAvoidThreat = DEG_TO_RAD_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_DEG_1_CombatBehaviorAvoidThreat

// @f4 0x142abcb60
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorAvoidThreat {
extern unsigned char EmptyIdentifierSC_CombatBehaviorAvoidThreat[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorAvoidThreat()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatBehaviorAvoidThreat, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorAvoidThreat

// @f4 0x142abcb70
namespace ns_init_autoRegisterCombatPathingGoalPolicyAvoidThreat {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatBehaviorAvoidThreat();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorAvoidThreat(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatBehaviorAvoidThreat(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorAvoidThreat(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingGoalPolicyAvoidThreat();

extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat;
extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat_at_8;
extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat_at_10;
extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat_at_18;
extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat_at_20;
extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_25;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_26;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_27;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_29;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_30;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingGoalPolicyAvoidThreat() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorAvoidThreat(&autoRegisterCombatPathingGoalPolicyAvoidThreat, CombatPathingRequestGeneric_GetClassType_CombatBehaviorAvoidThreat());
    AutoRegisterPathBuilderFactory_ctor_CombatBehaviorAvoidThreat(&autoRegisterCombatPathingGoalPolicyAvoidThreat_at_8, CombatPathingRequestGeneric_GetClassType_CombatBehaviorAvoidThreat());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorAvoidThreat(&autoRegisterCombatPathingGoalPolicyAvoidThreat_at_10);
    autoRegisterCombatPathingGoalPolicyAvoidThreat.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_25;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_26;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_27;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_28;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_29;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_30;
    atexit_atonexit(atexit_autoRegisterCombatPathingGoalPolicyAvoidThreat);
}
}   // namespace ns_init_autoRegisterCombatPathingGoalPolicyAvoidThreat

// @f4 0x142abcc10
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorAvoidThreat {
extern float fHk2BSScaleSC_CombatBehaviorAvoidThreat;
extern float fBS2HkScaleSC_CombatBehaviorAvoidThreat;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorAvoidThreat()
{
    fBS2HkScaleSC_CombatBehaviorAvoidThreat = 1.0f / fHk2BSScaleSC_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorAvoidThreat

// @f4 0x142abcc30
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorAvoidThreat {
extern float DEG_15_CombatBehaviorAvoidThreat;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorAvoidThreat;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorAvoidThreat()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorAvoidThreat = DEG_15_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorAvoidThreat

// @f4 0x142abcc50
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorAvoidThreat {
extern float DEG_1_CombatBehaviorAvoidThreat;
extern float fSmallAngleS_CombatBehaviorAvoidThreat;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorAvoidThreat()
{
    fSmallAngleS_CombatBehaviorAvoidThreat = DEG_1_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorAvoidThreat

// @f4 0x142abcc70
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorAvoidThreat {
extern float DEG_1_CombatBehaviorAvoidThreat;
extern float fSmallAngleSpeedS_CombatBehaviorAvoidThreat;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorAvoidThreat()
{
    fSmallAngleSpeedS_CombatBehaviorAvoidThreat = DEG_1_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorAvoidThreat

// @f4 0x142abcc90
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorAvoidThreat {
extern float fBS2HkScaleSC_CombatBehaviorAvoidThreat;
extern float vBS2HkScaleSC_CombatBehaviorAvoidThreat;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorAvoidThreat;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorAvoidThreat;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorAvoidThreat()
{
	vBS2HkScaleSC_CombatBehaviorAvoidThreat = fBS2HkScaleSC_CombatBehaviorAvoidThreat;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorAvoidThreat = fBS2HkScaleSC_CombatBehaviorAvoidThreat;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorAvoidThreat = fBS2HkScaleSC_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorAvoidThreat

// @f4 0x142abccc0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorAvoidThreat {
extern float fHk2BSScaleSC_CombatBehaviorAvoidThreat;
extern float vHk2BSScaleSC_CombatBehaviorAvoidThreat;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorAvoidThreat;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorAvoidThreat;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorAvoidThreat()
{
	vHk2BSScaleSC_CombatBehaviorAvoidThreat = fHk2BSScaleSC_CombatBehaviorAvoidThreat;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorAvoidThreat = fHk2BSScaleSC_CombatBehaviorAvoidThreat;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorAvoidThreat = fHk2BSScaleSC_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorAvoidThreat

// @f4 0x142bebb00
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat

// @f4 0x142bebb60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat

// @f4 0x142bebb70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_2

// @f4 0x142bebb80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorAvoidThreat_3

// @f4 0x142bebb90
namespace ns_atexit_AvoidThreatTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AvoidThreatTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_AvoidThreatTree() { CombatBehaviorTree_dtor(&AvoidThreatTree); }
}   // namespace ns_atexit_AvoidThreatTree

// @f4 0x142bebba0
namespace ns_atexit_autoRegisterCombatPathingGoalPolicyAvoidThreat {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IPathBuilderFactoryBase_vftable[];
extern unsigned char IBSTCreator_BSPathingRequest_vftable[];
extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat;
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat_at_8;
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat_at_10;
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat_at_18;
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat_at_20;
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat_at_28;

void* atexit_autoRegisterCombatPathingGoalPolicyAvoidThreat()
{
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_28 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_20 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_18 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_10 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_8 = IPathBuilderFactoryBase_vftable;
    autoRegisterCombatPathingGoalPolicyAvoidThreat = IBSTCreator_BSPathingRequest_vftable;
    return IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathingGoalPolicyAvoidThreat

// @f4 0x142bebbe0
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorAvoidThreat {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_32;
void BSTArray_DestructItems_CombatBehaviorChargingMovement_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorAvoidThreat()
{
    if (BSTSingletonImplicit_instance_32.heap.data) {
        BSTArray_DestructItems_CombatBehaviorChargingMovement_2(&BSTSingletonImplicit_instance_32, 0, BSTSingletonImplicit_instance_32.base.size);
        BSTSingletonImplicit_instance_32.heap.Deallocate();
        BSTSingletonImplicit_instance_32.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_32.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_32.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorAvoidThreat

// @f4 0x142bebc40
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorAvoidThreat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_14;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorAvoidThreat() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_14); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorAvoidThreat

// @f4 0x142bebc50
namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorAvoidThreat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeEvaluateFunction_type_3;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorAvoidThreat() { BSFixedString_dtor(&CombatBehaviorTreeNodeEvaluateFunction_type_3); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorAvoidThreat

// @f4 0x142bebc60
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_44;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_44); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat

// @f4 0x142bebc70
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_43;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_2() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_43); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_2

// @f4 0x142bebc80
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_48;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_3() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_48); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_3

// @f4 0x142bebc90
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_47;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_4() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_47); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_4

// @f4 0x142bebca0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_5 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_46;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_5() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_46); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_5

// @f4 0x142bebcb0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_6 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_45;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_6() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_45); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_6

// @f4 0x142bebcc0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_7 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_49;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_7() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_49); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat_7
