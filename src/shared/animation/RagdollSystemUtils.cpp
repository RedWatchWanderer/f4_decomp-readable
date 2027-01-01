// Functions of shared/animation/RagdollSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <atomic>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "enums/BSContainer.h"

// @f4 0x140821070  shared/animation/RagdollSystemUtils.cpp:17
// src: reasoned name. An object tested through virtual slot 1.
class SlotOneTested {
public:
    virtual void Unk00();
    virtual bool HasRagdollImpl();  // 01 (reasoned name)
};

// src: reasoned name. A visitor remembering whether an object passed.
struct FirstPassedVisitor {
    bool bSuccess;  // 00
};

// src: reasoned name (one instance of a visitor template). Remembers whether an object passes the test; asks for the
// next one until one has.
uint32_t RagdollSystemUtils_HasRagdollFunctor_operator_call(FirstPassedVisitor* visitor, SlotOneTested** aspGraph)
{
    if (*aspGraph) {
        visitor->bSuccess = visitor->bSuccess || (*aspGraph)->HasRagdollImpl();
    }
    return visitor->bSuccess == false;
}

// @f4 0x1408210c0  shared/animation/RagdollSystemUtils.cpp:26
struct Object
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual bool RemoveRagdollFromPhysicsWorldImpl();
};

struct Visitor
{
    bool bSuccess;

    int RagdollSystemUtils_RemoveRagdollFromWorldFunctor_operator_call(Object** aspGraph);
};

int Visitor::RagdollSystemUtils_RemoveRagdollFromWorldFunctor_operator_call(Object** aspGraph)
{
    Object* object = *aspGraph;
    if (object)
        bSuccess = bSuccess || object->RemoveRagdollFromPhysicsWorldImpl();
    return BSContainer::Continue;
}

// @f4 0x140821110  shared/animation/RagdollSystemUtils.cpp:35
// src: reasoned name. An object tested through virtual slot 3.
class SlotThreeTested {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool AddRagdollToPhysicsWorldImpl();  // 03 (reasoned name)
};

// src: reasoned name. A visitor remembering whether any object passed.
struct AnyPassedVisitor {
    bool bSuccess;  // 00
};

// src: reasoned name (one instance of a visitor template). Remembers whether any object passes the test; always
// asks for the next one.
uint32_t RagdollSystemUtils_AddRagdollToWorldFunctor_operator_call(AnyPassedVisitor* visitor, SlotThreeTested** aspGraph)
{
    if (*aspGraph) {
        visitor->bSuccess = visitor->bSuccess || (*aspGraph)->AddRagdollToPhysicsWorldImpl();
    }
    return BSContainer::Continue;
}

// @f4 0x140821160  shared/animation/RagdollSystemUtils.cpp:44
namespace ns_RagdollSystemUtils_SetPhysicsWorldFunctor_operator_call {
// src: reasoned name. The items visited (virtual slot 5).
class BSIRagdollDriver {
public:
    virtual void Unk00();
    virtual void HasRagdollImpl();
    virtual void GetWroteTransformToCharacterImpl();
    virtual void AddRagdollToPhysicsWorldImpl();
    virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl(void* argument);  // 05 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct RagdollSystemUtils_SetPhysicsWorldFunctor {
    void* pWorld;  // 00
    bool bSuccess;  // 08
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_SetPhysicsWorldFunctor_operator_call(RagdollSystemUtils_SetPhysicsWorldFunctor* functor, BSIRagdollDriver* const* aspGraph)
{
    if (*aspGraph) {
        (*aspGraph)->SetPhysicsWorldImpl(functor->pWorld);
        functor->bSuccess = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RagdollSystemUtils_SetPhysicsWorldFunctor_operator_call

// @f4 0x140821190  shared/animation/RagdollSystemUtils.cpp:56
// src: reasoned name. An item whose virtual slot 6 is run by the visitor.
class FlaggedVisitItem {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void ResetRagdollImpl();  // 06 (reasoned name)
};

// src: reasoned name. A visitor that runs each item and records that it saw one.
struct FlaggedRunVisitor {
    bool bSuccess;  // 00
};

// src: reasoned name (one instance of a visitor template). Runs the item when there is one, marks the visitor as
// having seen an item, and asks for the next.
uint32_t RagdollSystemUtils_ResetRagdollFunctor_operator_call(FlaggedRunVisitor* visitor, FlaggedVisitItem** aspGraph)
{
    if (*aspGraph) {
        (*aspGraph)->ResetRagdollImpl();
        visitor->bSuccess = true;
    }
    return BSContainer::Continue;
}

// @f4 0x1408211c0  shared/animation/RagdollSystemUtils.cpp:68
namespace ns_RagdollSystemUtils_InitRagdollFunctor_operator_call {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 7.
class BSIRagdollDriver {
public:
    virtual void Unk00();
    virtual void HasRagdollImpl();
    virtual void GetWroteTransformToCharacterImpl();
    virtual void AddRagdollToPhysicsWorldImpl();
    virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl();
    virtual void ResetRagdollImpl();
    virtual void InitRagdollImpl();  // 07 (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct RagdollSystemUtils_InitRagdollFunctor {
    bool bSuccess;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_InitRagdollFunctor_operator_call(RagdollSystemUtils_InitRagdollFunctor* functor, BSIRagdollDriver** aspGraph)
{
    if (*aspGraph) {
        (*aspGraph)->InitRagdollImpl();
        functor->bSuccess = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RagdollSystemUtils_InitRagdollFunctor_operator_call

// @f4 0x1408211f0  shared/animation/RagdollSystemUtils.cpp:80
namespace ns_RagdollSystemUtils_UpdateRagdollConstraints_operator_call {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 8.
class BSIRagdollDriver {
public:
    virtual void Unk00();
    virtual void HasRagdollImpl();
    virtual void GetWroteTransformToCharacterImpl();
    virtual void AddRagdollToPhysicsWorldImpl();
    virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl();
    virtual void ResetRagdollImpl();
    virtual void InitRagdollImpl();
    virtual void UpdateRagdollConstraintsImpl();  // 08 (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct RagdollSystemUtils_UpdateRagdollConstraints {
    bool bSuccess;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_UpdateRagdollConstraints_operator_call(RagdollSystemUtils_UpdateRagdollConstraints* functor, BSIRagdollDriver** aspGraph)
{
    if (*aspGraph) {
        (*aspGraph)->UpdateRagdollConstraintsImpl();
        functor->bSuccess = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RagdollSystemUtils_UpdateRagdollConstraints_operator_call

// @f4 0x140821220  shared/animation/RagdollSystemUtils.cpp:104
// src: reasoned name. An object whose virtual at slot 0xc (+0x60) takes a mode byte.
class ModeTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void SetMode(uint8_t mode);  // slot 0xc
};

// src: reasoned name. A visitor that applies its mode to each object and remembers that it did.
struct ApplyModeVisitor {
    uint32_t RagdollSystemUtils_SetRagdollGraphSyncFunctor_operator_call(ModeTarget* const& aspGraph);

    bool bSuccess;  // 00
    uint8_t bGraphSync;  // 01
};

// Applies the mode to a non-null object, notes it, and asks for the next one.
uint32_t ApplyModeVisitor::RagdollSystemUtils_SetRagdollGraphSyncFunctor_operator_call(ModeTarget* const& aspGraph)
{
    ModeTarget* object = aspGraph;
    if (object) {
        object->SetMode(bGraphSync);
        bSuccess = true;
    }
    return BSContainer::Continue;
}

// @f4 0x140821250  shared/animation/RagdollSystemUtils.cpp:92
namespace ns_RagdollSystemUtils_ChangeMotionOnAttachments_operator_call {
// src: reasoned name. The items visited (virtual slot 9).
class BSIRagdollDriver {
public:
    virtual void Unk00();
    virtual void HasRagdollImpl();
    virtual void GetWroteTransformToCharacterImpl();
    virtual void AddRagdollToPhysicsWorldImpl();
    virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl();
    virtual void ResetRagdollImpl();
    virtual void InitRagdollImpl();
    virtual void UpdateRagdollConstraintsImpl();
    virtual void ChangeMotionOnAttachmentsImpl(uint32_t argument);  // 09 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct RagdollSystemUtils_ChangeMotionOnAttachments {
    uint32_t eType;  // 00
    bool bSuccess;  // 04
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_ChangeMotionOnAttachments_operator_call(RagdollSystemUtils_ChangeMotionOnAttachments* functor, BSIRagdollDriver* const* aspGraph)
{
    if (*aspGraph) {
        (*aspGraph)->ChangeMotionOnAttachmentsImpl(functor->eType);
        functor->bSuccess = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RagdollSystemUtils_ChangeMotionOnAttachments_operator_call

// @f4 0x140821280  shared/animation/RagdollSystemUtils.cpp:152
namespace ns_RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor_operator_call {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 10.
class BSIRagdollDriver {
public:
    virtual void Unk00();
    virtual void HasRagdollImpl();
    virtual void GetWroteTransformToCharacterImpl();
    virtual void AddRagdollToPhysicsWorldImpl();
    virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl();
    virtual void ResetRagdollImpl();
    virtual void InitRagdollImpl();
    virtual void UpdateRagdollConstraintsImpl();
    virtual void ChangeMotionOnAttachmentsImpl();
    virtual void RemoveAttachmentsFromWorldImpl();  // 0A (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor {
    bool bSuccess;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor_operator_call(RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor* functor, BSIRagdollDriver** aspGraph)
{
    if (*aspGraph) {
        (*aspGraph)->RemoveAttachmentsFromWorldImpl();
        functor->bSuccess = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor_operator_call

// @f4 0x1408212b0  shared/animation/RagdollSystemUtils.cpp:164
namespace ns_RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor_operator_call {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 11.
class BSIRagdollDriver {
public:
    virtual void Unk00();
    virtual void HasRagdollImpl();
    virtual void GetWroteTransformToCharacterImpl();
    virtual void AddRagdollToPhysicsWorldImpl();
    virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl();
    virtual void ResetRagdollImpl();
    virtual void InitRagdollImpl();
    virtual void UpdateRagdollConstraintsImpl();
    virtual void ChangeMotionOnAttachmentsImpl();
    virtual void RemoveAttachmentsFromWorldImpl();
    virtual void RestoreOriginalMassInRagdollImpl();  // 0B (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor {
    bool bSuccess;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor_operator_call(RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor* functor, BSIRagdollDriver** aspGraph)
{
    if (*aspGraph) {
        (*aspGraph)->RestoreOriginalMassInRagdollImpl();
        functor->bSuccess = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor_operator_call

// @f4 0x1408212e0  shared/animation/RagdollSystemUtils.cpp:116
namespace ns_RagdollSystemUtils_EaseInRagdollConstraints_operator_call {
// src: reasoned name. The items visited (virtual slot 13).
class BSIRagdollDriver {
public:
    virtual void Unk00();
    virtual void HasRagdollImpl();
    virtual void GetWroteTransformToCharacterImpl();
    virtual void AddRagdollToPhysicsWorldImpl();
    virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl();
    virtual void ResetRagdollImpl();
    virtual void InitRagdollImpl();
    virtual void UpdateRagdollConstraintsImpl();
    virtual void ChangeMotionOnAttachmentsImpl();
    virtual void RemoveAttachmentsFromWorldImpl();
    virtual void RestoreOriginalMassInRagdollImpl();
    virtual void SetRagdollTargetSyncImpl();
    virtual void EaseInConstraintsImpl(float argument);  // 0D (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct RagdollSystemUtils_EaseInRagdollConstraints {
    float fDuration;  // 00
    bool bSuccess;  // 04
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_EaseInRagdollConstraints_operator_call(RagdollSystemUtils_EaseInRagdollConstraints* functor, BSIRagdollDriver* const* aspGraph)
{
    if (*aspGraph) {
        (*aspGraph)->EaseInConstraintsImpl(functor->fDuration);
        functor->bSuccess = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RagdollSystemUtils_EaseInRagdollConstraints_operator_call

// @f4 0x140821310  shared/animation/RagdollSystemUtils.cpp:128
namespace ns_RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_operator_call {
// src: reasoned name. The items visited (virtual slot 14).
class BSIRagdollDriver {
public:
    virtual void Unk00();
    virtual void HasRagdollImpl();
    virtual void GetWroteTransformToCharacterImpl();
    virtual void AddRagdollToPhysicsWorldImpl();
    virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl();
    virtual void ResetRagdollImpl();
    virtual void InitRagdollImpl();
    virtual void UpdateRagdollConstraintsImpl();
    virtual void ChangeMotionOnAttachmentsImpl();
    virtual void RemoveAttachmentsFromWorldImpl();
    virtual void RestoreOriginalMassInRagdollImpl();
    virtual void SetRagdollTargetSyncImpl();
    virtual void EaseInConstraintsImpl();
    virtual void SetConstraintsEnabledForUnlockedBonesImpl(uint8_t argument);  // 0E (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor {
    bool bSuccess;     // 00
    uint8_t bEnabled; // 01
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_operator_call(RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor* functor, BSIRagdollDriver* const* aspGraph)
{
    if (*aspGraph) {
        (*aspGraph)->SetConstraintsEnabledForUnlockedBonesImpl(functor->bEnabled);
        functor->bSuccess = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_operator_call

// @f4 0x140821340  shared/animation/RagdollSystemUtils.cpp:140
namespace ns_RagdollSystemUtils_UpdateRagdollConstraintStateFunctor_operator_call {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 15.
class BSIRagdollDriver {
public:
    virtual void Unk00();
    virtual void HasRagdollImpl();
    virtual void GetWroteTransformToCharacterImpl();
    virtual void AddRagdollToPhysicsWorldImpl();
    virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl();
    virtual void ResetRagdollImpl();
    virtual void InitRagdollImpl();
    virtual void UpdateRagdollConstraintsImpl();
    virtual void ChangeMotionOnAttachmentsImpl();
    virtual void RemoveAttachmentsFromWorldImpl();
    virtual void RestoreOriginalMassInRagdollImpl();
    virtual void SetRagdollTargetSyncImpl();
    virtual void EaseInConstraintsImpl();
    virtual void SetConstraintsEnabledForUnlockedBonesImpl();
    virtual void UpdateRagdollConstraintStateImpl();  // 0F (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct RagdollSystemUtils_UpdateRagdollConstraintStateFunctor {
    bool bSuccess;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_UpdateRagdollConstraintStateFunctor_operator_call(RagdollSystemUtils_UpdateRagdollConstraintStateFunctor* functor, BSIRagdollDriver** aspGraph)
{
    if (*aspGraph) {
        (*aspGraph)->UpdateRagdollConstraintStateImpl();
        functor->bSuccess = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RagdollSystemUtils_UpdateRagdollConstraintStateFunctor_operator_call

// @f4 0x140821370  shared/animation/RagdollSystemUtils.cpp:176
namespace ns_RagdollSystemUtils_GetRagdollPoseAABBFunctor_operator_call {
// src: reasoned name. The items visited (virtual slot 16).
class BSIRagdollDriver {
public:
    virtual void Unk00();
    virtual void HasRagdollImpl();
    virtual void GetWroteTransformToCharacterImpl();
    virtual void AddRagdollToPhysicsWorldImpl();
    virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl();
    virtual void ResetRagdollImpl();
    virtual void InitRagdollImpl();
    virtual void UpdateRagdollConstraintsImpl();
    virtual void ChangeMotionOnAttachmentsImpl();
    virtual void RemoveAttachmentsFromWorldImpl();
    virtual void RestoreOriginalMassInRagdollImpl();
    virtual void SetRagdollTargetSyncImpl();
    virtual void EaseInConstraintsImpl();
    virtual void SetConstraintsEnabledForUnlockedBonesImpl();
    virtual void UpdateRagdollConstraintStateImpl();
    virtual void GetRagdollPoseAABBImpl(void* argument);  // 10 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct RagdollSystemUtils_GetRagdollPoseAABBFunctor {
    void* rRagdollPoseAABB;  // 00
    bool bSuccess;   // 08
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_GetRagdollPoseAABBFunctor_operator_call(RagdollSystemUtils_GetRagdollPoseAABBFunctor* functor, BSIRagdollDriver* const* aspGraph)
{
    if (*aspGraph) {
        (*aspGraph)->GetRagdollPoseAABBImpl(functor->rRagdollPoseAABB);
        functor->bSuccess = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RagdollSystemUtils_GetRagdollPoseAABBFunctor_operator_call

// @f4 0x1408213b0  shared/animation/RagdollSystemUtils.cpp:188
class QueryVisitor;

// src: reasoned name. An object asked through its virtual at slot 0x11 (+0x88) to fill in the visitor's result.
class QueriedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Fill(QueryVisitor* visitor, void** extra);  // slot 0x11
};

// src: reasoned name. A visitor that asks each object to fill in a result and stops once it has one.
class QueryVisitor {
public:
    bool RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_operator_call(QueriedObject* const& aspGraph);

    void* pWorld;  // 00
    void* pbhkWorld;   // 08
    bool bSuccess;    // 10
};

// Lets a non-null object fill in the result and the extra field, notes that it asked, and returns whether there is
// still no result.
bool QueryVisitor::RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_operator_call(QueriedObject* const& aspGraph)
{
    QueriedObject* target = aspGraph;
    if (target) {
        target->Fill(this, &pbhkWorld);
        bSuccess = true;
    }
    return pWorld == 0;
}

// @f4 0x1408213f0  shared/animation/RagdollSystemUtils.cpp:200
class OfferedValue;

// src: reasoned name. An object whose virtual at slot 0x12 (+0x90) is offered the visitor's value.
class OfferTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void RagdollInstanceCreatedImpl(OfferedValue* value);  // slot 0x12
};

// src: reasoned name. A visitor that offers its value to each object and remembers that it did.
struct OfferVisitor {
    uint32_t RagdollSystemUtils_RagdollInstanceCreated_operator_call(OfferTarget* const& aspGraph);

    OfferedValue* pWorld;  // 00
    bool bSuccess;         // 08
};

// Offers the value to a non-null object, notes it, and asks for the next one.
uint32_t OfferVisitor::RagdollSystemUtils_RagdollInstanceCreated_operator_call(OfferTarget* const& aspGraph)
{
    OfferTarget* object = aspGraph;
    if (object) {
        object->RagdollInstanceCreatedImpl(pWorld);
        bSuccess = true;
    }
    return BSContainer::Continue;
}

// @f4 0x140821430  shared/animation/RagdollSystemUtils.cpp:214
namespace ns_RagdollSystemUtils_SetRagdollInWorldCacheValue_operator_call {
// src: reasoned name. The items visited (virtual slot 21).
class BSIRagdollDriver {
public:
    virtual void Unk00();
    virtual void HasRagdollImpl();
    virtual void GetWroteTransformToCharacterImpl();
    virtual void AddRagdollToPhysicsWorldImpl();
    virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl();
    virtual void ResetRagdollImpl();
    virtual void InitRagdollImpl();
    virtual void UpdateRagdollConstraintsImpl();
    virtual void ChangeMotionOnAttachmentsImpl();
    virtual void RemoveAttachmentsFromWorldImpl();
    virtual void RestoreOriginalMassInRagdollImpl();
    virtual void SetRagdollTargetSyncImpl();
    virtual void EaseInConstraintsImpl();
    virtual void SetConstraintsEnabledForUnlockedBonesImpl();
    virtual void UpdateRagdollConstraintStateImpl();
    virtual void GetRagdollPoseAABBImpl();
    virtual void GetRagdollPhysicsWorldImpl();
    virtual void RagdollInstanceCreatedImpl();
    virtual void IsPhysicsDrivenImpl();
    virtual void ReleaseRagdollImpl();
    virtual void SetRagdollInWorldCacheValueImpl(uint8_t argument);  // 15 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct RagdollSystemUtils_SetRagdollInWorldCacheValue {
    uint8_t InWorld;  // 00
    bool bSuccess;   // 01
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_SetRagdollInWorldCacheValue_operator_call(RagdollSystemUtils_SetRagdollInWorldCacheValue* functor, BSIRagdollDriver* const* aspGraph)
{
    if (*aspGraph) {
        (*aspGraph)->SetRagdollInWorldCacheValueImpl(functor->InWorld);
        functor->bSuccess = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RagdollSystemUtils_SetRagdollInWorldCacheValue_operator_call

// @f4 0x140821480  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RagdollSystemUtils_lambda_c8dd2d1f_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool RagdollSystemUtils_lambda_c8dd2d1f_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_RagdollSystemUtils_lambda_c8dd2d1f_operator_call

// @f4 0x140821510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RagdollSystemUtils_lambda_17628846_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool RagdollSystemUtils_lambda_17628846_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_RagdollSystemUtils_lambda_17628846_operator_call

// @f4 0x140821560  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RagdollSystemUtils_lambda_17628846_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x142a6ca80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils

// @f4 0x142a6ca90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_RagdollSystemUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_RagdollSystemUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_RagdollSystemUtils, 0);
}

// @f4 0x142bc2b10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils
