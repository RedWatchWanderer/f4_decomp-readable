// Functions of shared/formcomponents/BGSIdleCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>

// @f4 0x14013fdb0
namespace ns_lambda_3917b636_operator_call_BGSIdleCollection {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_BGSIdleCollection(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSIdleCollection

// @f4 0x14013fe00
namespace ns_lambda_4b841932_operator_call_BGSIdleCollection {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSIdleCollection(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BGSIdleCollection

// @f4 0x14013fe50
namespace ns_BGSIdleCollection_ctor {
// Constructs an empty idle collection.
// Written after the matched Skyrim SE source of the same constructor (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESForm;
class TESIdleForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (BGSIdleCollection), members after CommonLibF4 FormComponents.h
class BGSIdleCollection : public BaseFormComponent
{
public:
    BGSIdleCollection();

    void InitializeDataComponent();
    void ClearDataComponent();

    int8_t idleFlags;             // 08
    int8_t idleCount;             // 09
    TESIdleForm** idleArray;      // 10
    float timerCheckForIdle;      // 18
};

BGSIdleCollection::BGSIdleCollection() :
    idleFlags(0),
    idleCount(0),
    idleArray(NULL),
    timerCheckForIdle(0.0f)
{
}
}   // namespace ns_BGSIdleCollection_ctor

// @f4 0x14013fe80
namespace ns_BGSIdleCollection_dtor {
// BGSIdleCollection destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BaseFormComponent's vtable. The shared
// headers do not define either class yet, so only what this function
// needs is declared here.

struct BGSIdleCollection;

void BGSIdleCollection_ClearDataComponent(BGSIdleCollection* self) throw();

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
};

struct BGSIdleCollection : BaseFormComponent
{
    ~BGSIdleCollection();
};

BGSIdleCollection::~BGSIdleCollection()
{
    BGSIdleCollection_ClearDataComponent(this);
}
}   // namespace ns_BGSIdleCollection_dtor

// @f4 0x14013feb0
namespace ns_BGSIdleCollection_InitializeDataComponent {
// BGSIdleCollection virtual slot 2: resets the collection to empty. // src: RTTI

struct BGSIdleCollection {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();

    unsigned short unk08 : 8;
    unsigned short unk09 : 8;
    void* entries;
    unsigned int extra;
};

void BGSIdleCollection::Unk10()
{
    unk08 = 0;
    unk09 = 0;
    entries = 0;
    extra = 0;
}
}   // namespace ns_BGSIdleCollection_InitializeDataComponent
