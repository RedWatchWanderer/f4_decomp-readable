// Functions of shared/animation/RagdollSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <atomic>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140821070
namespace ns_RagdollSystemUtils_HasRagdollFunctor_operator_call {
// src: reasoned name. An object tested through virtual slot 1.
class SlotOneTested {
public:
    virtual void Unk00();
    virtual bool Test();  // 01 (reasoned name)
};

// src: reasoned name. A visitor remembering whether an object passed.
struct FirstPassedVisitor {
    bool found;  // 00
};

// src: reasoned name (one instance of a visitor template). Remembers whether an object passes the test; asks for the
// next one until one has.
uint32_t RagdollSystemUtils_HasRagdollFunctor_operator_call(FirstPassedVisitor* visitor, SlotOneTested** object)
{
    if (*object) {
        visitor->found = visitor->found || (*object)->Test();
    }
    return visitor->found == false;
}
}   // namespace ns_RagdollSystemUtils_HasRagdollFunctor_operator_call

// @f4 0x1408210c0
namespace ns_RagdollSystemUtils_RemoveRagdollFromWorldFunctor_operator_call {
struct Object
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual bool Check();
};

struct Visitor
{
    bool found;

    int RagdollSystemUtils_RemoveRagdollFromWorldFunctor_operator_call(Object** entry);
};

int Visitor::RagdollSystemUtils_RemoveRagdollFromWorldFunctor_operator_call(Object** entry)
{
    Object* object = *entry;
    if (object)
        found = found || object->Check();
    return 1;
}
}   // namespace ns_RagdollSystemUtils_RemoveRagdollFromWorldFunctor_operator_call

// @f4 0x140821110
namespace ns_RagdollSystemUtils_AddRagdollToWorldFunctor_operator_call {
// src: reasoned name. An object tested through virtual slot 3.
class SlotThreeTested {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool Test();  // 03 (reasoned name)
};

// src: reasoned name. A visitor remembering whether any object passed.
struct AnyPassedVisitor {
    bool any;  // 00
};

// src: reasoned name (one instance of a visitor template). Remembers whether any object passes the test; always
// asks for the next one.
uint32_t RagdollSystemUtils_AddRagdollToWorldFunctor_operator_call(AnyPassedVisitor* visitor, SlotThreeTested** object)
{
    if (*object) {
        visitor->any = visitor->any || (*object)->Test();
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_AddRagdollToWorldFunctor_operator_call

// @f4 0x140821160
namespace ns_RagdollSystemUtils_SetPhysicsWorldFunctor_operator_call {
// src: reasoned name. The items visited (virtual slot 5).
class VisitedSlot5 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Visit(void* argument);  // 05 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor {
    void* argument;  // 00
    bool visited;  // 08
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_SetPhysicsWorldFunctor_operator_call(VisitFunctor* functor, VisitedSlot5* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_SetPhysicsWorldFunctor_operator_call

// @f4 0x140821190
namespace ns_RagdollSystemUtils_ResetRagdollFunctor_operator_call {
// src: reasoned name. An item whose virtual slot 6 is run by the visitor.
class FlaggedVisitItem {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Run();  // 06 (reasoned name)
};

// src: reasoned name. A visitor that runs each item and records that it saw one.
struct FlaggedRunVisitor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a visitor template). Runs the item when there is one, marks the visitor as
// having seen an item, and asks for the next.
uint32_t RagdollSystemUtils_ResetRagdollFunctor_operator_call(FlaggedRunVisitor* visitor, FlaggedVisitItem** item)
{
    if (*item) {
        (*item)->Run();
        visitor->visited = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_ResetRagdollFunctor_operator_call

// @f4 0x1408211c0
namespace ns_RagdollSystemUtils_InitRagdollFunctor_operator_call {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 7.
class VisitedObjectSlot7 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Visit();  // 07 (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_InitRagdollFunctor_operator_call(VisitAnyFunctor* functor, VisitedObjectSlot7** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_InitRagdollFunctor_operator_call

// @f4 0x1408211f0
namespace ns_RagdollSystemUtils_UpdateRagdollConstraints_operator_call {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 8.
class VisitedObjectSlot8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Visit();  // 08 (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_UpdateRagdollConstraints_operator_call(VisitAnyFunctor* functor, VisitedObjectSlot8** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_UpdateRagdollConstraints_operator_call

// @f4 0x140821220
namespace ns_RagdollSystemUtils_SetRagdollGraphSyncFunctor_operator_call {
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
    uint32_t RagdollSystemUtils_SetRagdollGraphSyncFunctor_operator_call(ModeTarget* const& target);

    bool applied;  // 00
    uint8_t mode;  // 01
};

// Applies the mode to a non-null object, notes it, and asks for the next one.
uint32_t ApplyModeVisitor::RagdollSystemUtils_SetRagdollGraphSyncFunctor_operator_call(ModeTarget* const& target)
{
    ModeTarget* object = target;
    if (object) {
        object->SetMode(mode);
        applied = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_SetRagdollGraphSyncFunctor_operator_call

// @f4 0x140821250
namespace ns_RagdollSystemUtils_ChangeMotionOnAttachments_operator_call {
// src: reasoned name. The items visited (virtual slot 9).
class VisitedSlot9 {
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
    virtual void Visit(uint32_t argument);  // 09 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor {
    uint32_t argument;  // 00
    bool visited;  // 04
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_ChangeMotionOnAttachments_operator_call(VisitFunctor* functor, VisitedSlot9* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_ChangeMotionOnAttachments_operator_call

// @f4 0x140821280
namespace ns_RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor_operator_call {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 10.
class VisitedObjectSlot10 {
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
    virtual void Visit();  // 0A (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor_operator_call(VisitAnyFunctor* functor, VisitedObjectSlot10** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor_operator_call

// @f4 0x1408212b0
namespace ns_RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor_operator_call {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 11.
class VisitedObjectSlot11 {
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
    virtual void Visit();  // 0B (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor_operator_call(VisitAnyFunctor* functor, VisitedObjectSlot11** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor_operator_call

// @f4 0x1408212e0
namespace ns_RagdollSystemUtils_EaseInRagdollConstraints_operator_call {
// src: reasoned name. The items visited (virtual slot 13).
class VisitedSlot13 {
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
    virtual void Visit(float argument);  // 0D (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor {
    float argument;  // 00
    bool visited;  // 04
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_EaseInRagdollConstraints_operator_call(VisitFunctor* functor, VisitedSlot13* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_EaseInRagdollConstraints_operator_call

// @f4 0x140821310
namespace ns_RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_operator_call {
// src: reasoned name. The items visited (virtual slot 14).
class VisitedSlot14 {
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
    virtual void Visit(uint8_t argument);  // 0E (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor {
    bool visited;     // 00
    uint8_t argument; // 01
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_operator_call(VisitFunctor* functor, VisitedSlot14* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_operator_call

// @f4 0x140821340
namespace ns_RagdollSystemUtils_UpdateRagdollConstraintStateFunctor_operator_call {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 15.
class VisitedObjectSlot15 {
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
    virtual void Visit();  // 0F (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_UpdateRagdollConstraintStateFunctor_operator_call(VisitAnyFunctor* functor, VisitedObjectSlot15** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_UpdateRagdollConstraintStateFunctor_operator_call

// @f4 0x140821370
namespace ns_RagdollSystemUtils_GetRagdollPoseAABBFunctor_operator_call {
// src: reasoned name. The items visited (virtual slot 16).
class VisitedSlot16 {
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
    virtual void Visit(void* argument);  // 10 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor {
    void* argument;  // 00
    bool visited;   // 08
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_GetRagdollPoseAABBFunctor_operator_call(VisitFunctor* functor, VisitedSlot16* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_GetRagdollPoseAABBFunctor_operator_call

// @f4 0x1408213b0
namespace ns_RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_operator_call {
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
    bool RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_operator_call(QueriedObject* const& object);

    void* result;  // 00
    void* extra;   // 08
    bool asked;    // 10
};

// Lets a non-null object fill in the result and the extra field, notes that it asked, and returns whether there is
// still no result.
bool QueryVisitor::RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_operator_call(QueriedObject* const& object)
{
    QueriedObject* target = object;
    if (target) {
        target->Fill(this, &extra);
        asked = true;
    }
    return result == 0;
}
}   // namespace ns_RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_operator_call

// @f4 0x1408213f0
namespace ns_RagdollSystemUtils_RagdollInstanceCreated_operator_call {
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
    virtual void Offer(OfferedValue* value);  // slot 0x12
};

// src: reasoned name. A visitor that offers its value to each object and remembers that it did.
struct OfferVisitor {
    uint32_t RagdollSystemUtils_RagdollInstanceCreated_operator_call(OfferTarget* const& target);

    OfferedValue* value;  // 00
    bool offered;         // 08
};

// Offers the value to a non-null object, notes it, and asks for the next one.
uint32_t OfferVisitor::RagdollSystemUtils_RagdollInstanceCreated_operator_call(OfferTarget* const& target)
{
    OfferTarget* object = target;
    if (object) {
        object->Offer(value);
        offered = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_RagdollInstanceCreated_operator_call

// @f4 0x140821430
namespace ns_RagdollSystemUtils_SetRagdollInWorldCacheValue_operator_call {
// src: reasoned name. The items visited (virtual slot 21).
class VisitedSlot21 {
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
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Visit(uint8_t argument);  // 15 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor {
    uint8_t argument;  // 00
    bool visited;   // 01
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_SetRagdollInWorldCacheValue_operator_call(VisitFunctor* functor, VisitedSlot21* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace ns_RagdollSystemUtils_SetRagdollInWorldCacheValue_operator_call

// @f4 0x140821480
namespace ns_RagdollSystemUtils_lambda_c8dd2d1f_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool RagdollSystemUtils_lambda_c8dd2d1f_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_RagdollSystemUtils_lambda_c8dd2d1f_operator_call

// @f4 0x140821510
namespace ns_RagdollSystemUtils_lambda_17628846_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool RagdollSystemUtils_lambda_17628846_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_RagdollSystemUtils_lambda_17628846_operator_call

// @f4 0x140821560
namespace ns_RagdollSystemUtils_lambda_17628846_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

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
}   // namespace ns_RagdollSystemUtils_lambda_17628846_helper_func_cdecl

// @f4 0x142a6ca80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils

// @f4 0x142a6ca90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_RagdollSystemUtils {
extern unsigned char EmptyIdentifierSC_RagdollSystemUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_RagdollSystemUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_RagdollSystemUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_RagdollSystemUtils

// @f4 0x142bc2b10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RagdollSystemUtils
