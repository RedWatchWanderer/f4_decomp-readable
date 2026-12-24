// Functions of shared/events/BGSCombatEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1407e6de0
namespace ns_BGSKillActorEvent_CreateMembers {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* unk08;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the event.
extern Unknown_Array BGSKillActorEvent_MemberArray;

// Second strings of the members.
extern const char string_494[];
extern const char string_495[];
extern const char string_496[];
extern const char string_497[];
extern const char string_498[];

// src: PC_PDB_2019 0x1407e6de0
class BGSKillActorEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the victim, the killer, the location, the crime status and the relationship rank.
// src: PC_PDB_2019 0x1407e6de0
void BGSKillActorEvent::CreateMembers()
{
    BGSKillActorEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Victim", string_494);
    BGSKillActorEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Killer", string_495);
    BGSKillActorEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(2), "Location", string_496);
    BGSKillActorEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Crime Status", string_497);
    BGSKillActorEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(3), "Relationship Rank to Killer Before Death", string_498);
}

}   // namespace ns_BGSKillActorEvent_CreateMembers

// @f4 0x1407e6ff0
namespace ns_BGSTriggerMineExplosionEvent_CreateMembers {
// One named member of a story manager event.  src: f4decomp_symbols.json (BGSStoryEventMember constructor)
class BGSStoryEventMember {
public:
    enum DATA_TYPE {};

    BGSStoryEventMember(DATA_TYPE type, const char* name, const char* shortName);

    const char* unk00;
    const char* unk08;
    uint32_t unk10;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BGSStoryEventMember> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Add(BGSStoryEventMember::DATA_TYPE type, const char* name, const char* shortName)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEventMember));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSStoryEventMember*>(data) + index) BGSStoryEventMember(type, name, shortName);
        }
    }
};

// The members of the mine explosion event.
extern Unknown_Array BGSTriggerMineExplosionEvent_MemberArray;

// Second strings of the members.
extern const char string_494[];
extern const char string_495[];

// The event raised when a mine is triggered.  src: PC_PDB_2019 0x1407e6ff0
class BGSTriggerMineExplosionEvent {
protected:
    static void CreateMembers();
};

// Lists the members of the event: the victim and the mine.
// src: PC_PDB_2019 0x1407e6ff0
void BGSTriggerMineExplosionEvent::CreateMembers()
{
    BGSTriggerMineExplosionEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Victim", string_494);
    BGSTriggerMineExplosionEvent_MemberArray.Add(static_cast<BGSStoryEventMember::DATA_TYPE>(0), "Mine", string_495);
}
}   // namespace ns_BGSTriggerMineExplosionEvent_CreateMembers
