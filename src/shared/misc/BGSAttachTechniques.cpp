// Functions of shared/misc/BGSAttachTechniques in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstring>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include "BSFixedString.h"
#include "NiExtraData.h"

// @f4 0x140171220
namespace ns_BGSAttachTechniques_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAttachTechniques_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSAttachTechniques_lambda_3917b636_operator_call

// @f4 0x140171270
namespace ns_BGSAttachTechniques_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAttachTechniques_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSAttachTechniques_lambda_4b841932_operator_call

// @f4 0x1401712e0
namespace ns_BGSAttachTechniques_lambda_b4f61d57_operator_call {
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

int BGSAttachTechniques_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace ns_BGSAttachTechniques_lambda_b4f61d57_operator_call

// @f4 0x140171340
namespace ns_BGSAttachTechniques_lambda_8070c6ed_operator_call {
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
int BGSAttachTechniques_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace ns_BGSAttachTechniques_lambda_8070c6ed_operator_call

// @f4 0x140171380
namespace ns_RefAttachTechniqueInput_Clear {
struct SceneObject;

struct FixedString
{
    const char* text;
};

struct RefAttachTechniqueInput
{
    const void* methods;
    SceneObject* source;
    SceneObject* target;
    uint32_t state;
    void* attachment;
    void* attachmentNode;
    void* attachmentState;
    uint32_t attachmentFlags;
    FixedString attachPoint;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(FixedString* target, const char* text);
void BSFixedString_operator_assign(FixedString* target, const FixedString* source);
void BSAttachTechniques_AttachTechniqueInput_Clear(RefAttachTechniqueInput* input);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());

void RefAttachTechniqueInput_Clear(RefAttachTechniqueInput* input)
{
    input->attachment = 0;
    input->attachmentNode = 0;
    input->attachmentState = 0;
    input->attachmentFlags = 0;

    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    BSFixedString_operator_assign(&input->attachPoint, &BSFixedString_QEmptyString_empty);
    BSAttachTechniques_AttachTechniqueInput_Clear(input);
}
}   // namespace ns_RefAttachTechniqueInput_Clear

// @f4 0x1401713f0
namespace ns_BGSAttachTechniques_InitSDM {
// The thread-local dword at TLS offset 0x9C0; the slot the guard swaps.
// src: reasoned name (etMemContextS is the .tls template slot)
extern "C" __declspec(thread) uint32_t etMemContextS;

// Saves the thread marker and replaces it for the object's lifetime.
// src: reasoned name (the engine's scoped thread value)
struct ScopedThreadValue {
    uint32_t saved;  // 0x00

    explicit ScopedThreadValue(uint32_t value)
    {
        uint32_t* address = &etMemContextS;
        saved = *address;
        *address = value;
    }

    ~ScopedThreadValue()
    {
        etMemContextS = saved;
    }
};

// The four class-family registrations, bound by address.
// src: traced callees (each installs a vtable and a factory)
extern "C" void BGSParticleArrayAttach_Instantiate();
extern "C" void BGSHavokGeometryAttach_Instantiate();
extern "C" void BGSNamedNodeAttach_Instantiate();
extern "C" void BGSMultiTechniqueAttach_Instantiate();

// Runs the four registrations under thread marker 0x5C.
// src: reasoned name (bootstrap of the particle/geometry/node/technique classes)
void BGSAttachTechniques_InitSDM()
{
    ScopedThreadValue guard(0x5c);

    BGSParticleArrayAttach_Instantiate();
    BGSHavokGeometryAttach_Instantiate();
    BGSNamedNodeAttach_Instantiate();
    BGSMultiTechniqueAttach_Instantiate();
}
}   // namespace ns_BGSAttachTechniques_InitSDM

// @f4 0x140171450
namespace ns_BGSAttachTechniques_KillSDM {
// src: reasoned name

void BGSMultiTechniqueAttach_Shutdown();
void* BSAttachTechniques_KillAll();

void* BGSAttachTechniques_KillSDM()
{
    BGSMultiTechniqueAttach_Shutdown();
    return BSAttachTechniques_KillAll();
}
}   // namespace ns_BGSAttachTechniques_KillSDM

// @f4 0x140171550
namespace ns_BGSAttachTechniques_DetachItem {
extern "C" bool BGSAttachTechniquesUtil_ProcessAttachTechniques(void* input, void* functor);
extern "C" void ShadowSceneNode_RemoveObject(void* scene, void* node, bool b1, bool b2);
extern "C" bool BSFadeNode_AtomicUpdateGeomArray(void* node, bool force);

extern "C" char BGSAttachTechniquesUtil_DetachTechniquesFunctor_vftable;
extern "C" void* BSShaderManager_St;

struct Node
{
    void* vptr;
    char gap08[0x20];
    void* f28;
    char gap30[0xd4];
    unsigned __int64 flags108;
};

struct Holder
{
    char gap00[8];
    Node* f08;
    Node* f10;
};

struct IObj
{
    void** vptr;
};

inline void Call1e8(IObj* obj, void* arg)
{
    typedef void (__cdecl* Fn)(IObj*, void*);
    ((Fn)obj->vptr[0x1e8 / 8])(obj, arg);
}

inline void* Call30(IObj* obj)
{
    typedef void* (__cdecl* Fn)(IObj*);
    return ((Fn)obj->vptr[0x30 / 8])(obj);
}

inline bool Beam(Node* node)
{
    unsigned char low = (unsigned char)(node->flags108 >> 0xe);
    return (low & 1) != 0;
}

bool BGSAttachTechniques_DetachItem(Holder* holder)
{
    struct Functor { void* vptr; } functor;
    functor.vptr = &BGSAttachTechniquesUtil_DetachTechniquesFunctor_vftable;
    BGSAttachTechniquesUtil_ProcessAttachTechniques(holder, &functor);

    if (holder->f08 && holder->f10 && holder->f10->f28)
        Call1e8((IObj*)holder->f08, holder->f10);

    void* fade = (holder->f10 && Beam(holder->f10)) ? Call30((IObj*)holder->f10) : 0;

    void* scene = BSShaderManager_St;
    if (scene && fade)
        ShadowSceneNode_RemoveObject(scene, fade, true, true);

    if (holder->f08 && Beam(holder->f08))
    {
        void* node = Call30((IObj*)holder->f08);
        if (node)
            BSFadeNode_AtomicUpdateGeomArray(node, false);
    }
    return true;
}
}   // namespace ns_BGSAttachTechniques_DetachItem

// @f4 0x140171610
namespace ns_BGSAttachTechniques_AddLightsAndAddonNodes {
extern unsigned __int64 BSShaderManager_St;

struct BSXFlags;
struct NiNode;
struct ShadowSceneNode;

extern "C" BSXFlags* BSXFlags_Find(void* apObject);
extern "C" bool TESObjectREFR_ShouldAttachLightsFor3D(void* apObject);
extern "C" void BSVisit_TraverseScenegraphAVObjects_lambda_588fdbb5(void* apObject, void* apVisitor);
extern "C" void TESObjectREFR_AddAddonNodes(NiNode* apNode);
extern "C" void TESObjectREFR_AddMasterParticleAddonNodes(NiNode* apNode, bool aMaster);

// NiAVObject vtable: IsNode_2 is the fifth virtual (src: reasoned).
struct NiAVObject {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual NiNode* IsNode_2() { return nullptr; }
};

struct BSXFlags {
    char pad0[0x18];
    int m_iValue;
};

struct AttachLightsVisitor {
    ShadowSceneNode** ppssn;
};

// BGSAttachTechniques::AddLightsAndAddonNodes  // src: PDB 1.10.155
void BGSAttachTechniques_AddLightsAndAddonNodes(NiAVObject* apAttaching)
{
    if (apAttaching == nullptr)
        return;

    bool bAddNodes = true;
    bool bAttachLights = true;
    BSXFlags* pFlags = BSXFlags_Find(apAttaching);
    if (pFlags != nullptr)
    {
        unsigned int value = (unsigned int)pFlags->m_iValue;
        bAttachLights = ((unsigned char)(value >> 0xb) & 1) != 0;
        bAddNodes = ((unsigned char)(value >> 4) & 1) != 0;
    }
    if (bAttachLights)
    {
        if (TESObjectREFR_ShouldAttachLightsFor3D(apAttaching))
        {
            ShadowSceneNode* pssn = (ShadowSceneNode*)BSShaderManager_St;
            if (pssn != nullptr)
            {
                AttachLightsVisitor visitor;
                visitor.ppssn = &pssn;
                BSVisit_TraverseScenegraphAVObjects_lambda_588fdbb5(apAttaching, &visitor);
            }
        }
    }
    if (bAddNodes)
    {
        NiNode* pNode = apAttaching->IsNode_2();
        if (pNode != nullptr)
        {
            TESObjectREFR_AddAddonNodes(pNode);
            TESObjectREFR_AddMasterParticleAddonNodes(pNode, false);
        }
    }
}
}   // namespace ns_BGSAttachTechniques_AddLightsAndAddonNodes

// @f4 0x1401716c0
namespace ns_BGSAttachTechniquesUtil_ConvertSpecialCharacters {
// src: PC_PDB_2019 0x1401716c0
namespace BGSAttachTechniquesUtil
{
void ConvertSpecialCharacters(const char* apInput, char* apOutput)
{
    size_t len = strlen(apInput);
    unsigned int outIdx = 0;
    for (unsigned int i = 0; i < len; ++i)
    {
        switch (apInput[i])
        {
        case ' ':
            apOutput[outIdx++] = '%';
            apOutput[outIdx++] = 'S';
            apOutput[outIdx++] = 'P';
            apOutput[outIdx++] = 'C';
            apOutput[outIdx++] = '%';
            break;
        case '[':
            apOutput[outIdx++] = '%';
            apOutput[outIdx++] = 'L';
            apOutput[outIdx++] = 'B';
            apOutput[outIdx++] = 'R';
            apOutput[outIdx++] = '%';
            break;
        case ']':
            apOutput[outIdx++] = '%';
            apOutput[outIdx++] = 'R';
            apOutput[outIdx++] = 'B';
            apOutput[outIdx++] = 'R';
            apOutput[outIdx++] = '%';
            break;
        default:
            apOutput[outIdx++] = apInput[i];
            break;
        }
    }
    apOutput[outIdx] = '\0';
}
}
}   // namespace ns_BGSAttachTechniquesUtil_ConvertSpecialCharacters

// @f4 0x140171d20
namespace ns_BGSParticleArrayAttach_Detach {
// src: RTTI
class BGSParticleArrayAttach {
public:
    class ClearEmitterPolicy {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Finish();
    };
};

struct ParticleAttachmentContext {
    char base[0x10];
    void* emitterArray;
};

extern void BSVisit_TraverseScenegraphAVObjects_EmitterVisitor(void*, BGSParticleArrayAttach::ClearEmitterPolicy**);

bool BGSParticleArrayAttach_Detach(BGSParticleArrayAttach*, ParticleAttachmentContext* context)
{
    BGSParticleArrayAttach::ClearEmitterPolicy policy;
    BGSParticleArrayAttach::ClearEmitterPolicy* active = &policy;
    BSVisit_TraverseScenegraphAVObjects_EmitterVisitor(context->emitterArray, &active);
    active->Finish();
    return true;
}
}   // namespace ns_BGSParticleArrayAttach_Detach

// @f4 0x140171f30
namespace ns_BGSParticleArrayAttach_Instantiate {
extern "C" void atexit_atonexit(void* self);
extern "C" void BSFixedString_ctor_char(void* self, const char* str);
extern "C" void BSAttachTechniques_Register(void* a, void* b);

extern "C" uint32_t S19_BGSAttachTechniques;
extern "C" void* technique_BGSAttachTechniques;
extern "C" uint8_t tag_BGSAttachTechniques;
extern "C" uint8_t atexit_BGSParticleArrayAttach_Instantiate_technique;
extern "C" uint8_t atexit_BGSParticleArrayAttach_Instantiate_tag;
extern "C" uint8_t BGSParticleArrayAttach_vftable;

extern "C" void BGSParticleArrayAttach_Instantiate()
{
    uint32_t flags = S19_BGSAttachTechniques;
    if ((flags & 1) == 0) {
        S19_BGSAttachTechniques = flags | 1;
        technique_BGSAttachTechniques = &BGSParticleArrayAttach_vftable;
        atexit_atonexit(&atexit_BGSParticleArrayAttach_Instantiate_technique);
        flags = S19_BGSAttachTechniques;
    }
    if ((flags & 2) == 0) {
        S19_BGSAttachTechniques = flags | 2;
        BSFixedString_ctor_char(&tag_BGSAttachTechniques, "PArrayOnHand");
        atexit_atonexit(&atexit_BGSParticleArrayAttach_Instantiate_tag);
    }
    BSAttachTechniques_Register(&tag_BGSAttachTechniques, &technique_BGSAttachTechniques);
}
}   // namespace ns_BGSParticleArrayAttach_Instantiate

// @f4 0x140171fb0
namespace ns_BGSHavokGeometryAttach_Attach {
namespace BGSHavokGeometryAttach
{
    struct AttachPolicy
    {
        virtual void unknown000();
    };
}

extern "C" void (*BGSHavokGeometryAttach_Attach_data)(BGSHavokGeometryAttach::AttachPolicy* object);

void BGSHavokGeometryAttach_Attach(void* context)
{
    BGSHavokGeometryAttach::AttachPolicy policy;
    BGSHavokGeometryAttach_Attach_data(&policy);
}
}   // namespace ns_BGSHavokGeometryAttach_Attach

// @f4 0x140171fe0
namespace ns_BGSHavokGeometryAttach_Detach {
extern const void* const BGSHavokGeometryAttach_DetachPolicy_vftable[];
struct DetachPolicy { const void* const* vtable; };
extern void (*BGSHavokGeometryAttach_Detach_data)(DetachPolicy* p);
void RunDetachPolicy(void* self) { DetachPolicy p; p.vtable = BGSHavokGeometryAttach_DetachPolicy_vftable; BGSHavokGeometryAttach_Detach_data(&p); }
}   // namespace ns_BGSHavokGeometryAttach_Detach

// @f4 0x140172010
namespace ns_BGSHavokGeometryAttach_Instantiate {
extern int S20_BGSAttachTechniques;
extern unsigned char BGSHavokGeometryAttach_vftable[];
extern unsigned char tag_BGSAttachTechniques_2[];
extern void* technique_BGSAttachTechniques_2;
void* BSFixedString_ctor_char(void*, const char*);
void BSAttachTechniques_Register(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BGSHavokGeometryAttach_Instantiate_tag();
void atexit_BGSHavokGeometryAttach_Instantiate_technique();

void BGSHavokGeometryAttach_Instantiate()
{
    if ((S20_BGSAttachTechniques & 1) == 0)
    {
        S20_BGSAttachTechniques = S20_BGSAttachTechniques | 1;
        technique_BGSAttachTechniques_2 = BGSHavokGeometryAttach_vftable;
        atexit_atonexit(atexit_BGSHavokGeometryAttach_Instantiate_technique);
    }
    if ((S20_BGSAttachTechniques & 2) == 0)
    {
        S20_BGSAttachTechniques = S20_BGSAttachTechniques | 2;
        BSFixedString_ctor_char(tag_BGSAttachTechniques_2, "HavokGeometry");
        atexit_atonexit(atexit_BGSHavokGeometryAttach_Instantiate_tag);
    }
    BSAttachTechniques_Register(tag_BGSAttachTechniques_2, &technique_BGSAttachTechniques_2);
}
}   // namespace ns_BGSHavokGeometryAttach_Instantiate

// @f4 0x1401720a0
namespace ns_BGSNamedNodeAttach_Attach {
// src: RTTI
class BGSNamedNodeAttach
{
public:
    // src: RTTI
    class AttachPolicy
    {
    public:
        AttachPolicy() {}
        virtual void Unk00();
    };

    bool Attach();
};

extern bool (*BGSNamedNodeAttach_Attach_data)(BGSNamedNodeAttach::AttachPolicy* policy); // runs the attach with the policy

// Virtual slot 1: runs the attach with the default policy.
bool BGSNamedNodeAttach::Attach()
{
    AttachPolicy policy;
    return BGSNamedNodeAttach_Attach_data(&policy);
}
}   // namespace ns_BGSNamedNodeAttach_Attach

// @f4 0x1401720d0
namespace ns_BGSNamedNodeAttach_Detach {
extern const void* const BGSNamedNodeAttach_DetachPolicy_vftable[];
struct DetachPolicy { const void* const* vtable; };
extern void (*BGSNamedNodeAttach_Detach_data)(DetachPolicy* p);
void RunDetachPolicy(void* self) { DetachPolicy p; p.vtable = BGSNamedNodeAttach_DetachPolicy_vftable; BGSNamedNodeAttach_Detach_data(&p); }
}   // namespace ns_BGSNamedNodeAttach_Detach

// @f4 0x140172100
namespace ns_BGSNamedNodeAttach_Instantiate {
struct FixedString
{
    const char* data;
};

class BGSNamedNodeAttach
{
public:
    BGSNamedNodeAttach() {}
    virtual ~BGSNamedNodeAttach();
};

extern unsigned int S21_BGSAttachTechniques;
extern BGSNamedNodeAttach technique_BGSAttachTechniques_3;
extern FixedString tag_BGSAttachTechniques_3;

void atexit_BGSNamedNodeAttach_Instantiate_technique();
void atexit_BGSNamedNodeAttach_Instantiate_tag();
int atexit_atonexit(void (*cleanup)());
void BSFixedString_ctor_char(FixedString* string, const char* text);
bool BSAttachTechniques_Register(const FixedString* name, BGSNamedNodeAttach* attachment);

bool BGSNamedNodeAttach_Instantiate()
{
    const unsigned int attachmentInitialized = 1;
    const unsigned int nameInitialized = 2;
    if (!(S21_BGSAttachTechniques & attachmentInitialized))
    {
        S21_BGSAttachTechniques |= attachmentInitialized;
        new (&technique_BGSAttachTechniques_3) BGSNamedNodeAttach;
        atexit_atonexit(atexit_BGSNamedNodeAttach_Instantiate_technique);
    }

    if (!(S21_BGSAttachTechniques & nameInitialized))
    {
        S21_BGSAttachTechniques |= nameInitialized;
        BSFixedString_ctor_char(&tag_BGSAttachTechniques_3, "NamedNode");
        atexit_atonexit(atexit_BGSNamedNodeAttach_Instantiate_tag);
    }

    return BSAttachTechniques_Register(&tag_BGSAttachTechniques_3, &technique_BGSAttachTechniques_3);
}
}   // namespace ns_BGSNamedNodeAttach_Instantiate

// @f4 0x140172190
namespace ns_BGSMultiTechniqueAttach_Attach {
// Attach: BGSMultiTechniqueAttach, virtual function slot 1.
// Looks up the attach target through a policy object; when one is found, keeps stepping the
// technique list until BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_NoOpPreviousValueFunctor accepts the target.

struct AttachArgs
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct AttachKey
{
    unsigned int value;
};

class BGSMultiTechniqueAttach
{
public:
    class AttachPolicy
    {
    public:
        virtual void Unk_00();

        void* unk08;
    };

    virtual void Unk_00();
    virtual bool Attach(AttachArgs* a_args);

    void* unk08;
    struct TechniqueList
    {
        unsigned char pad00[0x20];
        void* unk20;
    } techniques;
};

extern void (*BGSMultiTechniqueAttach_Attach_data)(BGSMultiTechniqueAttach::AttachPolicy* a_policy, void** a_result, AttachArgs* a_args);
void BSCRC32_GenerateCRC_uint64(AttachKey* a_out, void* a_source, int a_flags);
bool BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_NoOpPreviousValueFunctor(BGSMultiTechniqueAttach::TechniqueList* a_list, void* a_entry, unsigned int a_key,
                   void** a_source, void** a_result, bool* a_found);
void BSTScatterTableBase_Rehash_NiAVObject_BSTArray(BGSMultiTechniqueAttach::TechniqueList* a_list);

bool BGSMultiTechniqueAttach::Attach(AttachArgs* a_args)
{
    AttachArgs* args = a_args;
    AttachPolicy policy;
    void* result = 0;
    BGSMultiTechniqueAttach_Attach_data(&policy, &result, args);
    if (result != 0) {
        TechniqueList* list = &techniques;
        AttachKey key;
        BSCRC32_GenerateCRC_uint64(&key, args->unk10, 0);
        unsigned int keyValue = key.value;
        bool found;
        while (!BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_NoOpPreviousValueFunctor(list, list->unk20, keyValue, &args->unk10, &result, &found)) {
            BSTScatterTableBase_Rehash_NiAVObject_BSTArray(list);
        }
    }
    return result != 0;
}
}   // namespace ns_BGSMultiTechniqueAttach_Attach

// @f4 0x140172270
namespace ns_BGSMultiTechniqueAttach_Detach {
class NiAVObject {
public:
  void **methods;
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    long count = _InterlockedDecrement(&m_uiRefCount);
    if (count == 0) {
      typedef void (*DeleteFn)(NiAVObject *);
      reinterpret_cast<DeleteFn>(methods[1])(this);
    }
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray();
  static void operator delete(void *apMem) {
    MemoryManager::Instance().Deallocate(apMem, false);
  }
};

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

namespace BSAttachTechniques {
struct AttachTechniqueInput {
  virtual ~AttachTechniqueInput();
  virtual void Clear();
  void *spRoot;
  NiPointer<NiAVObject> spAttaching;
  unsigned int uiAttachPoint;
};
class BSAttachTechnique {
public:
  virtual ~BSAttachTechnique();
};
} // namespace BSAttachTechniques

struct RefAttachTechniqueInput : public BSAttachTechniques::AttachTechniqueInput {
  virtual ~RefAttachTechniqueInput();
  virtual void Clear();
  void *pObject;
};

typedef BSTArray<NiPointer<NiAVObject> > AttachObjArray;

struct AttachObjKernel {
  struct Entry {
    NiPointer<NiAVObject> key;
    AttachObjArray *value;
    Entry *next;
  };
  struct AlwaysMatchFunctor {};
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  bool GetAt(const NiPointer<NiAVObject> &key, AttachObjArray *&value) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.m_pObject), 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.m_pObject == key.m_pObject) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
struct AttachObjMapType {
  void *pad;
  AttachObjKernel kernel;
};
extern bool BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTArray(AttachObjKernel *self, AttachObjKernel::Entry *apTable, unsigned int auiHashValue,
                          const NiPointer<NiAVObject> &arKey, AttachObjKernel::AlwaysMatchFunctor &arFunctor);

class BGSMultiTechniqueAttach : public BSAttachTechniques::BSAttachTechnique {
public:
  struct __declspec(novtable) ActionPolicy {
    virtual ~ActionPolicy() {}
    virtual bool Process(AttachObjArray *&arpAttachObjsA, RefAttachTechniqueInput &arData) = 0;
  };
  struct DetachPolicy : ActionPolicy {
    virtual bool Process(AttachObjArray *&arpAttachObjsA, RefAttachTechniqueInput &arData);
  };
  virtual bool Detach(const BSAttachTechniques::AttachTechniqueInput &arData);
  AttachObjMapType AttachObjMap;
};

// src: PC_PDB_2019 0x140172270
bool BGSMultiTechniqueAttach::Detach(const BSAttachTechniques::AttachTechniqueInput &arData) {
  DetachPolicy policy;
  AttachObjArray *pattachObjsA = 0;
  AttachObjKernel &kernel = AttachObjMap.kernel;
  if (!kernel.GetAt(arData.spAttaching, pattachObjsA))
    return false;
  ActionPolicy &rPolicy = policy;
  bool bResult = rPolicy.Process(pattachObjsA, const_cast<RefAttachTechniqueInput &>(static_cast<const RefAttachTechniqueInput &>(arData)));
  if (bResult) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(arData.spAttaching.m_pObject), 0);
    AttachObjKernel::AlwaysMatchFunctor kFunctor;
    BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTArray(&kernel, kernel.entries, hash, arData.spAttaching, kFunctor);
  }
  delete pattachObjsA;
  return bResult;
}
}   // namespace ns_BGSMultiTechniqueAttach_Detach

// @f4 0x140172550
namespace ns_BGSAttachTechniques_lambda_216db81f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAttachTechniques_lambda_216db81f_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSAttachTechniques_lambda_216db81f_operator_call

// @f4 0x1401725d0
namespace ns_BGSAttachTechniques_lambda_08eebf0a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAttachTechniques_lambda_08eebf0a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSAttachTechniques_lambda_08eebf0a_operator_call

// @f4 0x140172660
namespace ns_BGSAttachTechniques_lambda_337daa46_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAttachTechniques_lambda_337daa46_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSAttachTechniques_lambda_337daa46_operator_call

// @f4 0x1401726b0
namespace ns_BGSAttachTechniques_lambda_337daa46_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAttachTechniques_lambda_337daa46_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSAttachTechniques_lambda_337daa46_helper_func_cdecl

// @f4 0x140172730
namespace ns_BGSAttachTechniques_lambda_e5f51dd1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAttachTechniques_lambda_e5f51dd1_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSAttachTechniques_lambda_e5f51dd1_operator_call

// @f4 0x140172750
namespace ns_BGSAttachTechniques_lambda_e5f51dd1_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAttachTechniques_lambda_e5f51dd1_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSAttachTechniques_lambda_e5f51dd1_helper_func_cdecl

// @f4 0x140172780
namespace ns_AddUnique_NiPointer_NiAVObject_BSTArrayHeapAllocator {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

class NiAVObject;

// A BSTArray of NiPointer<NiAVObject>: data, capacity, then the array base holding the size.
class NiAVObjectNiPtrArray
{
public:
	struct Allocator
	{
		NiPointer<NiAVObject>* m_data;    // 00
		unsigned int m_capacity;    // 08
	};

	Allocator m_allocator;          // 00 (the heap allocator: data and capacity, padded to 16 bytes)
	unsigned int m_size;        // 10

	unsigned int Find(const NiPointer<NiAVObject>& a_object) const
	{
		unsigned int result = 0xFFFFFFFF;
		for (unsigned int i = 0; i < m_size && result == 0xFFFFFFFF; ++i) {
			if (m_allocator.m_data[i].m_object == a_object.m_object) {
				result = i;
			}
		}
		return result;
	}

	unsigned int Add(const NiPointer<NiAVObject>& a_object);
	unsigned int AddUnique_NiPointer_NiAVObject_BSTArrayHeapAllocator(const NiPointer<NiAVObject>& a_object);
};

// Adds the pointer unless the array already holds it; returns its index either way.
unsigned int NiAVObjectNiPtrArray::AddUnique_NiPointer_NiAVObject_BSTArrayHeapAllocator(const NiPointer<NiAVObject>& a_object)
{
	unsigned int index = Find(a_object);
	if (index == 0xFFFFFFFF) {
		index = Add(a_object);
	}
	return index;
}
}   // namespace ns_AddUnique_NiPointer_NiAVObject_BSTArrayHeapAllocator

// @f4 0x1401727f0
namespace ns_BSCRC32_CRC_NiPointer_NiAVObject_BGSAttachTechniques {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_NiPointer_NiAVObject_BGSAttachTechniques: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_NiPointer_NiAVObject_BGSAttachTechniques(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_NiPointer_NiAVObject_BGSAttachTechniques

// @f4 0x140172810
namespace ns_BSCRC32_CRC_NiPointer_NiAVObject_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_NiPointer_NiAVObject_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_NiPointer_NiAVObject_BSIntToType

// @f4 0x140172830
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTArray {
// addr: 0x140172830
// src: public symbol name, PC_PDB_2019 0x140172830

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();

    void DecRefCount() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiPointer {
public:
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiAVObject* m_pObject;
};

struct LocalBSTArray;

struct ScatterEntry {
    NiPointer key;
    LocalBSTArray* value;
    ScatterEntry* next;
};

struct AlwaysMatchFunctor {
    bool operator()() { return true; }
};

struct ScatterKernel {
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;

    bool BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTArray(ScatterEntry* apTable, unsigned int auiHashValue,
                       const NiPointer& arKey, AlwaysMatchFunctor& arFunctor);
};

// src: PC_PDB_2019 0x140172830
bool ScatterKernel::BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTArray(ScatterEntry* apTable,
                                            unsigned int auiHashValue,
                                            const NiPointer& arKey,
                                            AlwaysMatchFunctor& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        ScatterEntry* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->next) {
            ScatterEntry* pPrev = 0;
            do {
                if (pEntry->key.m_pObject == arKey.m_pObject) {
                    bRemoved = arFunctor();
                    if (bRemoved) {
                        ScatterEntry* pNext = pEntry->next;
                        if (pNext == pTerminator) {
                            if (pPrev)
                                pPrev->next = pTerminator;
                            NiAVObject* pKeyObject = pEntry->key.m_pObject;
                            pEntry->next = 0;
                            if (pKeyObject) {
                                long count = _InterlockedDecrement(&pKeyObject->m_uiRefCount);
                                if (count == 0)
                                    pKeyObject->DeleteThis();
                            }
                        } else {
                            pEntry->next = 0;
                            pEntry->key.~NiPointer();
                            memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                            pNext->next = 0;
                        }
                        ++uiFree;
                    }
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->next;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTArray

// @f4 0x1401729c0
namespace ns_Find_BGSAttachTechniques {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSAttachTechniques(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSAttachTechniques

// @f4 0x140172a10
namespace ns_Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_NiPointer_NiAVObject {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_NiPointer_NiAVObject(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_NiAVObject_BSTArrayHeapAllocator_NiPointer_NiAVObject

// @f4 0x140172a60
namespace ns_BGSKeywordForm_ForEachKeyword {
extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, size_t);

struct Cls {
    uint8_t unk00[0x10];
    void** unk10;
    uint32_t unk18;
};

struct Arg {
    uint8_t unk00[0x100];
    void* unk100;
    uint32_t unk108;
};

extern "C" void BGSKeywordForm_ForEachKeyword(Cls* self, Arg* arg)
{
    uint32_t i = 0;
    if (self->unk18 > 0) {
        do {
            void* item = self->unk10[i];
            void** vtbl = *reinterpret_cast<void***>(item);
            void* name = reinterpret_cast<void*(*)(void*)>(vtbl[0x3a])(item);
            if (name != nullptr) {
                if (strncmp(reinterpret_cast<const char*>(name), reinterpret_cast<const char*>(arg), arg->unk108) == 0) {
                    arg->unk100 = name;
                    i = self->unk18;
                }
            }
            ++i;
        } while (i < self->unk18);
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    void* found = reinterpret_cast<void*(*)(void*)>(vtbl2[7])(self);
    if (found != nullptr) {
        void** vtbl3 = *reinterpret_cast<void***>(found);
        void* name2 = reinterpret_cast<void*(*)(void*)>(vtbl3[0x3a])(found);
        if (name2 != nullptr) {
            if (strncmp(reinterpret_cast<const char*>(name2), reinterpret_cast<const char*>(arg), arg->unk108) == 0) {
                arg->unk100 = name2;
            }
        }
    }
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword

// @f4 0x140172b20
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BGSAttachTechniques {
// Hash map bucket: key, value, then the chain link.
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

// Hash map header: bucket count and the end-of-chain sentinel.
struct MapHeader
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint8_t pad[8];
    MapEntry* sentinel;  // 0x10
};

// Walks the chain for hash looking for key; returns the entry or null.
inline MapEntry* FindEntry(const MapHeader* map, MapEntry* entries, uint32_t hash, const uint64_t* key)
{
    MapEntry* result = 0;
    if (entries)
    {
        MapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return result;
}

// Looks key up and copies its value out when present.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BGSAttachTechniques(const MapHeader* map, MapEntry* entries, uint32_t hash, const uint64_t* key, uint64_t* value)
{
    MapEntry* entry = FindEntry(map, entries, hash, key);
    bool found = entry != 0;
    if (found)
        *value = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BGSAttachTechniques

// @f4 0x140172b90
#pragma push_macro("LocalMemoryManager")
namespace ns_BSTScatterTableBase_KillTable_NiPointer_NiAVObject_BSTArray {
// addr: 0x140172b90
// src: reasoned from PC_PDB_2019 0x140172b90

#define LocalMemoryManager MemoryManager

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class LocalMemoryManager {
public:
    static LocalMemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<LocalMemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long DecRefCount() throw() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

class BSTArrayNiAVObject;

struct BSTScatterTableEntry {
    NiPointer<NiAVObject> key;
    BSTArrayNiAVObject* value;
    BSTScatterTableEntry* pNext;
};

class BSTScatterTableBase {
public:
    void BSTScatterTableBase_KillTable_NiPointer_NiAVObject_BSTArray(void (*aFunctor)(const NiPointer<NiAVObject>&, BSTArrayNiAVObject* const&), bool abFreeMemory);

    uint32_t pad00;                              // +0x00
    uint32_t uiSize;                             // +0x04
    uint32_t uiFree;                             // +0x08
    uint32_t uiLastFree;                         // +0x0c
    BSTScatterTableEntry* pSentinel;   // +0x10
    uint64_t pad18;                              // +0x18
    BSTScatterTableEntry* pTable;      // +0x20
};

// KillTable
void BSTScatterTableBase::BSTScatterTableBase_KillTable_NiPointer_NiAVObject_BSTArray(void (*aFunctor)(const NiPointer<NiAVObject>&, BSTArrayNiAVObject* const&), bool abFreeMemory)
{
    BSTScatterTableEntry* pEntry = pTable;
    if (pEntry) {
        uint32_t uiCount = uiSize;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                aFunctor(pEntry->key, pEntry->value);
                NiAVObject* pObject = pEntry->key.m_pObject;
                pEntry->pNext = nullptr;
                if (pObject)
                    pObject->DecRefCount();
            }
            ++pEntry;
        }
        if (abFreeMemory) {
            BSTScatterTableEntry* pOld = pTable;
            LocalMemoryManager::GetSingleton().Deallocate(pOld, false);
            uiSize = 0;
            pTable = nullptr;
        }
    } else {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiPointer_NiAVObject_BSTArray
#pragma pop_macro("LocalMemoryManager")

// @f4 0x140172c60
namespace ns_BSTScatterTableBase_KillTable_BSAttachTechniques {
struct FixedString
{
    const char* data;
};

struct StringEntry
{
    FixedString key;
    void* value;
    StringEntry* next;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSFixedString_dtor(FixedString* string);

typedef void (*ReleaseEntry)(const FixedString& key, void*& value);

struct StringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    StringEntry* chainEnd;
    void* allocator;
    StringEntry* entries;

    void BSTScatterTableBase_KillTable_BSAttachTechniques(ReleaseEntry releaseEntry, bool releaseStorage);
};

inline void FreeEntries(StringEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void StringTable::BSTScatterTableBase_KillTable_BSAttachTechniques(ReleaseEntry releaseEntry, bool releaseStorage)
{
    StringEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                releaseEntry(entry->key, entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
        }

        if (releaseStorage)
        {
            FreeEntries(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeCursor = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSAttachTechniques

// @f4 0x140172d20
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_NoOpPreviousValueFunctor {
struct RefTarget {
    void* vt;
    volatile long refCount;
};
struct ScatterKey {
    RefTarget* ptr;
    __forceinline ScatterKey(const ScatterKey& o) {
        ptr = o.ptr;
        RefTarget* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};
typedef void* ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ScatterKey& k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTArray(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140172d20
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key.ptr == key.ptr) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTArray(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_uint64(&homeHash, reinterpret_cast<uint64_t>(slot->key.ptr), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_NoOpPreviousValueFunctor

// @f4 0x140172ec0
namespace ns_BSTScatterTableBase_SetAtImpl_NiPointer_NiAVObject_BSTArray_BSTScatterTableKernel {
// BSTScatterTableBase_SetAtImpl_NiPointer_NiAVObject_BSTArray_BSTScatterTableKernel: inserts a key/value pair into a lazily allocated pointer-keyed hash map.
// The key's pointer value is hashed (BSCRC32_GenerateCRC_uint64, seed 0), then BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_NoOpPreviousValueFunctor stores the
// (ref-counted) key and the value cell into the bucket array at map+0x20; while the insert
// reports the table missing, BSTScatterTableBase_Rehash_NiAVObject_BSTArray (re)allocates and rehashes the table and the
// insert is retried. The sixth insert argument is reserved and never read by the callee.

// Hash map owner: bucket capacity/counts live below +0x20, the bucket array at +0x20.
struct HashMapOwner
{
    char reserved[0x20];
    void* entries; // bucket array, grown in place by BSTScatterTableBase_Rehash_NiAVObject_BSTArray
};

void BSCRC32_GenerateCRC_uint64(unsigned int* out, void* value, unsigned int seed);
bool BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_NoOpPreviousValueFunctor(HashMapOwner* map, void* entries, unsigned int hash, void** key, void** valueCell, void* reserved);
void BSTScatterTableBase_Rehash_NiAVObject_BSTArray(HashMapOwner* map);

bool BSTScatterTableBase_SetAtImpl_NiPointer_NiAVObject_BSTArray_BSTScatterTableKernel(HashMapOwner* map, void** key, void** valueCell, void* reserved)
{
    unsigned int hashRaw;
    BSCRC32_GenerateCRC_uint64(&hashRaw, *key, 0);
    unsigned int hash = hashRaw;
    bool ok = BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_NoOpPreviousValueFunctor(map, map->entries, hash, key, valueCell, reserved);
    while (!ok)
    {
        BSTScatterTableBase_Rehash_NiAVObject_BSTArray(map);
        ok = BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_NoOpPreviousValueFunctor(map, map->entries, hash, key, valueCell, reserved);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiPointer_NiAVObject_BSTArray_BSTScatterTableKernel

// @f4 0x140173200
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_588fdbb5 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int BGSAttachTechniques_lambda_588fdbb5_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_588fdbb5(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = BGSAttachTechniques_lambda_588fdbb5_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_588fdbb5(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_588fdbb5

// @f4 0x1401732d0
namespace ns_BSVisit_TraverseScenegraphAVObjects_AttachNodeVisitor {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int BGSParticleArrayAttach_AttachNodeVisitor_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_AttachNodeVisitor(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = BGSParticleArrayAttach_AttachNodeVisitor_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_AttachNodeVisitor(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_AttachNodeVisitor

// @f4 0x1401733a0
namespace ns_BSVisit_TraverseScenegraphAVObjects_EmitterVisitor {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int BGSParticleArrayAttach_EmitterVisitor_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_EmitterVisitor(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = BGSParticleArrayAttach_EmitterVisitor_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_EmitterVisitor(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_EmitterVisitor

// @f4 0x140173470
namespace ns_BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_ctor

// @f4 0x140173490
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_ctor_BGSAttachTechniques {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_ctor_BGSAttachTechniques(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_ctor_BGSAttachTechniques

// @f4 0x140173760
namespace ns_BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_ctor {
void BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_SetName(void* apThis);

void* BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_ctor(void* apThis)
{
	BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_SetName(apThis);
	return apThis;
}
}   // namespace ns_BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_ctor

// @f4 0x140173810
namespace ns_BGSParticleArrayAttach_CollectEmitterPolicy_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BGSParticleArrayAttach {
// Collects the particle emitters of an attached array.  src: RTTI (vtable name); layout src: reasoned
class CollectEmitterPolicy {
public:
    CollectEmitterPolicy();
    virtual ~CollectEmitterPolicy();

    BSTArray emitters;
};

// src: RTTI (vtable name)
CollectEmitterPolicy::CollectEmitterPolicy()
{
}
}
}   // namespace ns_BGSParticleArrayAttach_CollectEmitterPolicy_ctor

// @f4 0x1401738c0
namespace ns_BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_dtor {
struct BSPSysArrayEmitter;  // BSPSysArrayEmitter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator>
struct BSPSysArrayEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPSysArrayEmitterPtrArray::BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_dtor

// @f4 0x140173900
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor

// @f4 0x140173a10
namespace ns_BSTScatterTableBase_dtor_NiAVObject_BSTArray {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class RefCounted {
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long count;
};

struct Entry {
    RefCounted* owner;    // 0x00
    uint64_t data;                  // 0x08
    void* handle;                   // 0x10
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTArray(Entry*, uint64_t*) throw();

class Table {
public:
    uint32_t pad0;
    uint32_t count;     // 0x04
    uint32_t field8;    // 0x08
    uint32_t field0c;   // 0x0c
    unsigned char pad10[0x10];
    Entry* entries;   // 0x20

    void BSTScatterTableBase_dtor_NiAVObject_BSTArray();
};

void Table::BSTScatterTableBase_dtor_NiAVObject_BSTArray()
{
    Entry* e = entries;
    if (e) {
        uint32_t n = count;
        while (n) {
            --n;
            if (e->handle) {
                BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTArray(e, &e->data);
                RefCounted* owner = e->owner;
                e->handle = 0;
                if (owner && AtomicDecrement(&owner->count) == 0)
                    owner->DeleteThis();
            }
            ++e;
        }
        Entry* block = entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
        count = 0;
        field8 = 0;
        entries = 0;
        field0c = 0;
    } else {
        count = 0;
        field8 = 0;
        field0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_NiAVObject_BSTArray

// @f4 0x140173ae0
namespace ns_BSTScatterTableBase_dtor_BSAttachTechniques {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedString_dtor(const char** text);

struct NameEntry;
struct NameValue;
void BSTScatterTableKernel_NoOpFunctor_BSAttachTechniques(NameEntry* entry, NameValue** value);

struct NameEntry
{
    const char* name;
    NameValue* value;
    NameEntry* next;

    void Clear()
    {
        if (next)
        {
            BSTScatterTableKernel_NoOpFunctor_BSAttachTechniques(this, &value);
            next = 0;
            BSFixedString_dtor(&name);
        }
    }
};

struct NameTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    NameEntry* sentinel;
    void* allocator;
    NameEntry* entries;

    void BSTScatterTableBase_dtor_BSAttachTechniques();
};

void NameTable::BSTScatterTableBase_dtor_BSAttachTechniques()
{
    NameEntry* entry = entries;
    if (entry)
    {
        uint32_t count = capacity;
        while (count)
        {
            --count;
            entry->Clear();
            ++entry;
        }

        NameEntry* allocation = entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
        capacity = freeCount = 0;
        entries = 0;
        freeSearchIndex = 0;
    }
    else
    {
        capacity = freeCount = 0;
        freeSearchIndex = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSAttachTechniques

// @f4 0x140173d00
namespace ns_BGSMultiTechniqueAttach_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BGSMultiTechniqueAttach_dtor();
};

void BSTScatterTableBase_dtor_NiAVObject_BSTArray(Member* member);
void BSAttachTechniques_BSAttachTechnique_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BGSMultiTechniqueAttach_dtor()
{
    BSTScatterTableBase_dtor_NiAVObject_BSTArray(&member);
    BSAttachTechniques_BSAttachTechnique_dtor(this);
}
}   // namespace ns_BGSMultiTechniqueAttach_dtor

// @f4 0x140173f40
namespace ns_BGSParticleArrayAttach_AttachNodeVisitor_operator_call {
namespace BSVisit {
enum BSVisitControl {
    BSVisitControl_Continue = 0,
    BSVisitControl_Stop = 1
};
}

class NiAVObject {
public:
    uint64_t vtable;
    uint64_t unk08;
    uint64_t name;
};

class BSPSysArrayEmitter;
void* BSPSysArrayEmitter_Add(BSPSysArrayEmitter* emitter, NiAVObject* obj);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Find(const T& item) const {
        uint32_t count = size;
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFFu; ++i) {
            if (static_cast<const T*>(data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    T& operator[](uint32_t index) {
        return static_cast<T*>(data)[index];
    }
};

extern BSTArray<uint64_t, BSTArrayHeapAllocator> BGSParticleArrayAttach_ExcludeListA;

class BGSParticleArrayAttach {
public:
    struct CollectEmitterPolicy {
        uint64_t unk00;
        BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator> emitters;
    };

    class AttachNodeVisitor {
    public:
        CollectEmitterPolicy* pPolicy;

        BSVisit::BSVisitControl operator()(NiAVObject* apObject);
    };
};

// src: PC_PDB_2019 0x140173f40
BSVisit::BSVisitControl BGSParticleArrayAttach::AttachNodeVisitor::operator()(NiAVObject* apObject) {
    if (apObject) {
        uint32_t index = BGSParticleArrayAttach_ExcludeListA.Find(apObject->name);
        if (index >= BGSParticleArrayAttach_ExcludeListA.size) {
            for (uint32_t i = 0; i < pPolicy->emitters.size; ++i) {
                BSPSysArrayEmitter_Add(pPolicy->emitters[i], apObject);
            }
        }
    }
    return BSVisit::BSVisitControl_Continue;
}
}   // namespace ns_BGSParticleArrayAttach_AttachNodeVisitor_operator_call

// @f4 0x140173fe0
namespace ns_BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_operator_call {
typedef uint64_t (*MemberCallback_13)(uint64_t);

uint32_t BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult191 = (*reinterpret_cast<const MemberCallback_13*>(value101 + 0x1d0))(arg2);
    if (!(callResult191 == 0)) {
        const uint32_t value331 = *reinterpret_cast<const uint32_t*>(arg1 + 0x108);
        const uint32_t callResult461 = static_cast<uint32_t>(strncmp(reinterpret_cast<const char*>(callResult191), reinterpret_cast<const char*>(arg1), static_cast<size_t>(value331)));
        if (!(callResult461 != 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x100) = callResult191;
            return callResult461;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace ns_BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_operator_call

// @f4 0x140174040
namespace ns_BGSAttachTechniquesUtil_AttachTechniquesFunctor_operator_call {
// The object asked; only the slot called here is named.
class Target
{
public:
	virtual void Slot00();  // 00
	virtual bool Slot01();  // 08
};

// Stand-in for BGSAttachTechniquesUtil::AttachTechniquesFunctor (the pack names this function as its virtual slot 1).
class LocalAttachTechniquesFunctor
{
public:
	bool BGSAttachTechniquesUtil_AttachTechniquesFunctor_operator_call(void* a_first, Target* a_target);
};

// Asks the target's slot 1, false when there is none.
bool LocalAttachTechniquesFunctor::BGSAttachTechniquesUtil_AttachTechniquesFunctor_operator_call(void* a_first, Target* a_target)
{
	if (a_target)
		return a_target->Slot01();
	return false;
}
}   // namespace ns_BGSAttachTechniquesUtil_AttachTechniquesFunctor_operator_call

// @f4 0x140174060
namespace ns_BGSAttachTechniquesUtil_DetachTechniquesFunctor_operator_call {
// The object asked; only the slot called here is named.
class Target
{
public:
	virtual void Slot00();  // 00
	virtual void Slot01();  // 08
	virtual bool Slot02();  // 10
};

// Stand-in for BGSAttachTechniquesUtil::DetachTechniquesFunctor (the pack names this function as its virtual slot 1).
class LocalDetachTechniquesFunctor
{
public:
	bool BGSAttachTechniquesUtil_DetachTechniquesFunctor_operator_call(void* a_first, Target* a_target);
};

// Asks the target's slot 2, false when there is none.
bool LocalDetachTechniquesFunctor::BGSAttachTechniquesUtil_DetachTechniquesFunctor_operator_call(void* a_first, Target* a_target)
{
	if (a_target)
		return a_target->Slot02();
	return false;
}
}   // namespace ns_BGSAttachTechniquesUtil_DetachTechniquesFunctor_operator_call

// @f4 0x140174080
namespace ns_BGSParticleArrayAttach_EmitterVisitor_operator_call {
struct NiRTTI { const char* name; const NiRTTI* parent; };
extern NiRTTI NiParticleSystem_ms_RTTI;
extern NiRTTI BSPSysArrayEmitter_ms_RTTI;
struct NiAVObject
{
    virtual void v0();
    virtual void v1();
    virtual const NiRTTI* GetRTTI() const;
    char unk08[0x168];
    struct Node { Node* next; void* unk08; NiAVObject* obj; };
    Node* m_list;
};
struct EmitterPolicy
{
    virtual void v0();
    virtual void Attach(NiAVObject* o);
};
struct EmitterVisitor
{
    EmitterPolicy* pPolicy;
    int BGSParticleArrayAttach_EmitterVisitor_operator_call(NiAVObject* apObject);
};
// src: PC_PDB_2019 0x140174080
int EmitterVisitor::BGSParticleArrayAttach_EmitterVisitor_operator_call(NiAVObject* apObject)
{
    if (apObject)
    {
        for (const NiRTTI* r = apObject->GetRTTI(); r; r = r->parent)
        {
            if (r == &NiParticleSystem_ms_RTTI)
            {
                for (NiAVObject::Node* n = apObject->m_list; n;)
                {
                    NiAVObject** pp = &n->obj;
                    n = n->next;
                    NiAVObject* o = *pp;
                    if (o)
                    {
                        for (const NiRTTI* q = o->GetRTTI(); q; q = q->parent)
                        {
                            if (q == &BSPSysArrayEmitter_ms_RTTI)
                            {
                                pPolicy->Attach(o);
                                break;
                            }
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 0;
}
}   // namespace ns_BGSParticleArrayAttach_EmitterVisitor_operator_call

// @f4 0x140174150
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1401741b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_BSTArray {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	char pad08[0x8];
	unsigned __int64 u10;
};


Object* BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_BSTArray(Object* apThis, unsigned int auiFlags)
{
	apThis->u10 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiAVObject_BSTArray

// @f4 0x140174220
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAttachTechniques {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAttachTechniques(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAttachTechniques

// @f4 0x140174280
namespace ns_NiPointer_NiAVObject_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_NiAVObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_NiAVObject_scalar_deleting_dtor

// @f4 0x1401742f0
namespace ns_BGSHavokGeometryAttach_ActionPolicy_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSHavokGeometryAttach_ActionPolicy_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSHavokGeometryAttach_ActionPolicy_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSHavokGeometryAttach_ActionPolicy_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSHavokGeometryAttach_ActionPolicy_scalar_deleting_dtor

// @f4 0x140174340
namespace ns_BGSMultiTechniqueAttach_ActionPolicy_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSMultiTechniqueAttach_ActionPolicy_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSMultiTechniqueAttach_ActionPolicy_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSMultiTechniqueAttach_ActionPolicy_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSMultiTechniqueAttach_ActionPolicy_scalar_deleting_dtor

// @f4 0x140174390
namespace ns_BGSNamedNodeAttach_ActionPolicy_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSNamedNodeAttach_ActionPolicy_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSNamedNodeAttach_ActionPolicy_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSNamedNodeAttach_ActionPolicy_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSNamedNodeAttach_ActionPolicy_scalar_deleting_dtor

// @f4 0x1401743e0
namespace ns_BGSHavokGeometryAttach_AttachPolicy_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSHavokGeometryAttach_ActionPolicy_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSHavokGeometryAttach_AttachPolicy_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSHavokGeometryAttach_ActionPolicy_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSHavokGeometryAttach_AttachPolicy_scalar_deleting_dtor

// @f4 0x140174430
namespace ns_BGSMultiTechniqueAttach_AttachPolicy_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

namespace BGSMultiTechniqueAttach
{
    class ActionPolicy
    {
    public:
        virtual ~ActionPolicy() {}
        ActionPolicy* BGSMultiTechniqueAttach_AttachPolicy_scalar_deleting_dtor(uint32_t deleteFlags);
    };
}

BGSMultiTechniqueAttach::ActionPolicy* BGSMultiTechniqueAttach::ActionPolicy::BGSMultiTechniqueAttach_AttachPolicy_scalar_deleting_dtor(uint32_t deleteFlags)
{
    this->ActionPolicy::~ActionPolicy();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSMultiTechniqueAttach_AttachPolicy_scalar_deleting_dtor

// @f4 0x140174480
namespace ns_BGSNamedNodeAttach_AttachPolicy_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSNamedNodeAttach_ActionPolicy_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSNamedNodeAttach_AttachPolicy_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSNamedNodeAttach_ActionPolicy_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSNamedNodeAttach_AttachPolicy_scalar_deleting_dtor

// @f4 0x1401744d0
namespace ns_BGSAttachTechniquesUtil_AttachTechniquesFunctor_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class BGSAttachTechniquesUtil
{
public:
    class ProcessTechniquesFunctor
    {
    public:
        virtual ~ProcessTechniquesFunctor() {}
        virtual bool Process();
    };

    class AttachTechniquesFunctor : public ProcessTechniquesFunctor
    {
    };
};

BGSAttachTechniquesUtil::AttachTechniquesFunctor* BGSAttachTechniquesUtil_AttachTechniquesFunctor_scalar_deleting_dtor(
    BGSAttachTechniquesUtil::AttachTechniquesFunctor* functor, unsigned int flags)
{
    functor->BGSAttachTechniquesUtil::ProcessTechniquesFunctor::~ProcessTechniquesFunctor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, functor, false);
    }
    return functor;
}
}   // namespace ns_BGSAttachTechniquesUtil_AttachTechniquesFunctor_scalar_deleting_dtor

// @f4 0x140174520
namespace ns_BGSHavokGeometryAttach_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSAttachTechniques_BSAttachTechnique_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSHavokGeometryAttach_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSAttachTechniques_BSAttachTechnique_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSHavokGeometryAttach_scalar_deleting_dtor

// @f4 0x140174580
namespace ns_BGSMultiTechniqueAttach_scalar_deleting_dtor {
extern "C" void BSTScatterTableBase_dtor_NiAVObject_BSTArray(void *holder);
extern "C" void BSAttachTechniques_BSAttachTechnique_dtor(void *self);
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

// Stand-in for the object this unit builds: its two parts are set up by the calls below, so no table of its own here.
// src: reasoned name - it registers itself with the same pool and the same mode bit as BSExtraData does.
struct ExtraDataStub
{
    ExtraDataStub(unsigned int mode);
};

// Builds the object and its two parts; mode bit 0 also registers it with the pool.
ExtraDataStub::ExtraDataStub(unsigned int mode)
{
    BSTScatterTableBase_dtor_NiAVObject_BSTArray((char *)this + 0x10);
    BSAttachTechniques_BSAttachTechnique_dtor(this);

    if (mode & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_BGSMultiTechniqueAttach_scalar_deleting_dtor

// @f4 0x1401745f0
namespace ns_BGSNamedNodeAttach_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSAttachTechniques_BSAttachTechnique_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSNamedNodeAttach_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSAttachTechniques_BSAttachTechnique_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSNamedNodeAttach_scalar_deleting_dtor

// @f4 0x140174650
namespace ns_BGSParticleArrayAttach_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSAttachTechniques_BSAttachTechnique_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSParticleArrayAttach_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSAttachTechniques_BSAttachTechnique_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSParticleArrayAttach_scalar_deleting_dtor

// @f4 0x1401746b0
namespace ns_BSAttachTechniques_BSAttachTechnique_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSAttachTechniques_BSAttachTechnique_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSAttachTechniques_BSAttachTechnique_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSAttachTechniques_BSAttachTechnique_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSAttachTechniques_BSAttachTechnique_scalar_deleting_dtor

// @f4 0x140174710
namespace ns_BGSParticleArrayAttach_ClearEmitterPolicy_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSParticleArrayAttach_EmitterPolicy_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSParticleArrayAttach_ClearEmitterPolicy_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSParticleArrayAttach_EmitterPolicy_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSParticleArrayAttach_ClearEmitterPolicy_scalar_deleting_dtor

// @f4 0x140174760
namespace ns_BGSParticleArrayAttach_CollectEmitterPolicy_scalar_deleting_dtor {
namespace CollectEmitterPolicy
{
    class BGSParticleArrayAttach;
}

struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BGSParticleArrayAttach_CollectEmitterPolicy_dtor(CollectEmitterPolicy::BGSParticleArrayAttach* attachment);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CollectEmitterPolicy::BGSParticleArrayAttach* BGSParticleArrayAttach_CollectEmitterPolicy_scalar_deleting_dtor(
    CollectEmitterPolicy::BGSParticleArrayAttach* attachment, uint32_t deleteFlags)
{
    BGSParticleArrayAttach_CollectEmitterPolicy_dtor(attachment);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, attachment, false);
    }
    return attachment;
}
}   // namespace ns_BGSParticleArrayAttach_CollectEmitterPolicy_scalar_deleting_dtor

// @f4 0x1401747c0
namespace ns_BGSHavokGeometryAttach_DetachPolicy_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSHavokGeometryAttach_ActionPolicy_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSHavokGeometryAttach_DetachPolicy_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSHavokGeometryAttach_ActionPolicy_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSHavokGeometryAttach_DetachPolicy_scalar_deleting_dtor

// @f4 0x140174810
namespace ns_BGSMultiTechniqueAttach_DetachPolicy_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSMultiTechniqueAttach_ActionPolicy_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSMultiTechniqueAttach_DetachPolicy_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSMultiTechniqueAttach_ActionPolicy_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSMultiTechniqueAttach_DetachPolicy_scalar_deleting_dtor

// @f4 0x140174860
namespace ns_BGSNamedNodeAttach_DetachPolicy_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSNamedNodeAttach_ActionPolicy_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSNamedNodeAttach_DetachPolicy_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSNamedNodeAttach_ActionPolicy_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSNamedNodeAttach_DetachPolicy_scalar_deleting_dtor

// @f4 0x1401748b0
namespace ns_BGSAttachTechniquesUtil_DetachTechniquesFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSAttachTechniquesUtil_ProcessTechniquesFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSAttachTechniquesUtil_DetachTechniquesFunctor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSAttachTechniquesUtil_ProcessTechniquesFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSAttachTechniquesUtil_DetachTechniquesFunctor_scalar_deleting_dtor

// @f4 0x140174900
namespace ns_BGSParticleArrayAttach_EmitterPolicy_scalar_deleting_dtor {
struct MemoryManager;

struct EmitterPolicy
{
    const void* dispatch;
};

extern const void* const BGSParticleArrayAttach_EmitterPolicy_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

EmitterPolicy* BGSParticleArrayAttach_EmitterPolicy_scalar_deleting_dtor(EmitterPolicy* policy, uint32_t deletionFlags)
{
    policy->dispatch = BGSParticleArrayAttach_EmitterPolicy_vftable;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, policy, false);
    }
    return policy;
}
}   // namespace ns_BGSParticleArrayAttach_EmitterPolicy_scalar_deleting_dtor

// @f4 0x140174950
namespace ns_BGSAttachTechniquesUtil_ProcessTechniquesFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSAttachTechniquesUtil_ProcessTechniquesFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSAttachTechniquesUtil_ProcessTechniquesFunctor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSAttachTechniquesUtil_ProcessTechniquesFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSAttachTechniquesUtil_ProcessTechniquesFunctor_scalar_deleting_dtor

// @f4 0x1401749b0
namespace ns_BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_Add

// @f4 0x140174a10
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Add {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiAVObjectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<NiAVObject>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiAVObjectNiPtrArray::Add(const NiPointer<NiAVObject>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiAVObject>*>(data)[index]) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Add

// @f4 0x140174a80
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSAttachTechniques {
// Stores the item into an array element.  src: reasoned name
extern "C" void BSFixedString_ctor_3(void** element, void* item);

// The derived and base vtables of the allocator functor.
// src: RTTI (BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>)
extern "C" char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" char BSTArrayBase_IAllocatorFunctor_vftable[];

// The stack functor handed to the array.  src: reasoned name
struct StackFunctor {
    void* vtable;                     // 0x00
    BSTArrayHeapAllocator* allocator; // 0x08
};

// The heap-backed array of object pointers.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Appends the item and returns its index.
// src: reasoned name
uint32_t ElementArray_Append(ElementArray* self, void* item)
{
    uint32_t capacity = self->allocator.capacity;

    StackFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &self->allocator;

    uint32_t index = self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, sizeof(void*));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;

    void** element = (void**)((char*)self->allocator.data + (uint64_t)index * sizeof(void*));
    if (element != NULL)
        BSFixedString_ctor_3(element, item);

    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSAttachTechniques

// @f4 0x140174b00
namespace ns_BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_AddUninitialized {
struct BSPSysArrayEmitter;  // BSPSysArrayEmitter

// BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator>
struct BSPSysArrayEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPSysArrayEmitterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPSysArrayEmitter*));
}
}   // namespace ns_BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140174b40
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerNiAVObject;  // NiPointer<NiAVObject>

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiPointerNiAVObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140174b80
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiAVObject_BSTArray {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>*>>
struct NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_NiAVObject_BSTArray(uint32_t count);
};

// Allocates the entry block for count entries.
void* NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntryAllocator::BSTScatterTableHeapAllocator_Allocate_NiAVObject_BSTArray(uint32_t count)
{
    return GetMemoryManager().Allocate(count * sizeof(NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiAVObject_BSTArray

// @f4 0x140174bd0
namespace ns_BGSMultiTechniqueAttach_AttachUnmoved {
struct Element
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
};

class VirtualObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0(Element* element, bool flag);
};

struct SearchContext
{
    uint8_t unknown000[0x8];
    VirtualObject* object;
    uint64_t unknown010;
};

struct ElementArray
{
    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BGSMultiTechniqueAttach_AttachUnmoved(ElementArray* object, SearchContext* context)
{
    Element** current = object->count == 0 ? 0 : object->items;
    Element** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
    {
        Element* element = *current;
        if (element != 0)
        {
            if (element->unknown028 == context->unknown010)
            {
                context->object->unknown1d0(element, true);
            }
        }
    }
}
}   // namespace ns_BGSMultiTechniqueAttach_AttachUnmoved

// @f4 0x140174c40
namespace ns_BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_Clear {
struct BSPSysArrayEmitter;  // BSPSysArrayEmitter

// BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator>
struct BSPSysArrayEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPSysArrayEmitterPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSPSysArrayEmitter_BSTArrayHeapAllocator_Clear

// @f4 0x140174c70
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Clear {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_Clear

// @f4 0x140174d50
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiAVObject_BSTArray {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiAVObject_BSTArray(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiAVObject_BSTArray

// @f4 0x140174d90
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSAttachTechniques {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSAttachTechniques(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSAttachTechniques

// @f4 0x140174e10
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_DestructItems {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_DestructItems

// @f4 0x140174e80
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BGSAttachTechniques_2 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint64_t& key) const
    {
        found = nullptr;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != endOfChain);
            }
        }
    }
};

HashEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BGSAttachTechniques_2(const HashTable* table, HashEntry* buckets, uint32_t hash, const uint64_t& key)
{
    HashEntry* entry;
    table->Find(entry, buckets, hash, key);
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiAVObject_BGSAttachTechniques_2

// @f4 0x140174ef0
namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_BSTArray {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t occupiedCount;
    uint32_t freeIndex;
    HashEntry* end;
    void* allocator;
    HashEntry* entries;

    void Find(HashEntry*& found, uint32_t hash, const uint64_t& key) const
    {
        HashEntry* buckets = entries;
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableBase_GetAtImpl_NiAVObject_BSTArray(const uint64_t& key, void*& value) const;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

bool HashTable::BSTScatterTableBase_GetAtImpl_NiAVObject_BSTArray(const uint64_t& key, void*& value) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    HashEntry* entry;
    Find(entry, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_BSTArray

// @f4 0x140174fe0
namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTArray {
// BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys NiPointer<NiAVObject> and values BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTArray(NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntryKernel::BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTArray(NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* entries)
{
    NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTArray

// @f4 0x140175060
namespace ns_BGSNamedNodeAttach_GetNodeFromSuffix {
// Tells whether the sub-object holds a resolvable resource.  src: reasoned name
extern "C" int32_t BSFixedString_QLength(void* resource);
// Finds the object for the resource.  src: reasoned name
extern "C" void* BSUtilities_GetObjectByName(void* owner, void* resource, bool lookup, bool create);

// The resource state carried at 0x40.  src: reasoned name
struct ResourceState {
    uint8_t bytes[0x10];
};

struct Object;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVTable {
    void* pad000[0x20 / 8];
    void* (*acquire)(Object*);  // 0x20
};

// The object returned by the lookup.  src: reasoned name
struct Object {
    ObjectVTable* vtable;  // 0x00
};

// The owner of the resource.  src: reasoned name
struct Owner {
    uint8_t pad000[0x08];
    void* resourceOwner;  // 0x08
    uint8_t pad010[0x30];
    ResourceState state;  // 0x40
};

// Resolves the object for the owner's state and acquires it.  src: reasoned name
void* BGSNamedNodeAttach_GetNodeFromSuffix(Owner* self)
{
    if (BSFixedString_QLength(&self->state) != 0) {
        bool flag = true;
        Object* object = (Object*)BSUtilities_GetObjectByName(self->resourceOwner, &self->state, flag, flag);
        if (object != NULL)
            return object->vtable->acquire(object);
        return self->resourceOwner;
    }

    return NULL;
}
}   // namespace ns_BGSNamedNodeAttach_GetNodeFromSuffix

// @f4 0x1401750e0
namespace ns_BSFlattenedBoneRef_GetWorldTransform {
extern "C" char NiTransform_IDENTITY;

struct Entry
{
    char pad000[0x88];
    void* m_p88;
};

struct Owner
{
    char pad000[0x148];
    char* m_pTable;
};

struct Self
{
    Owner* m_p0;
    int m_iIndex;
};

char* BSFlattenedBoneRef_GetWorldTransform(Self* self)
{
    Owner* p = self->m_p0;
    if (p != NULL)
    {
        int index = self->m_iIndex;
        if (index >= 0)
        {
            Entry* e = (Entry*)(p->m_pTable + (long long)index * 0xA0);
            return e->m_p88 != NULL ? (char*)e->m_p88 + 0x70 : (char*)e + 0x40;
        }
        return (char*)p + 0x70;
    }
    return &NiTransform_IDENTITY;
}
}   // namespace ns_BSFlattenedBoneRef_GetWorldTransform

// @f4 0x140175130
namespace ns_BSTScatterTableDefaultHashPolicy_NiPointer_NiAVObject_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_NiPointer_NiAVObject_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_NiPointer_NiAVObject_Hash

// @f4 0x1401751c0
namespace ns_BGSMultiTechniqueAttach_Instantiate {
extern int technique_AttachObjMap_uiLastFree;
extern int BGSMultiTechniqueAttach_Instantiate_local_static_guard;
extern unsigned char BGSMultiTechniqueAttach_vftable[];
extern unsigned char BSTScatterTableKernel_deadbeef_NiAVObject_BSTArray[];
extern unsigned char kBGSMultiTechniqueAttachTag[];
extern void* BGSMultiTechniqueAttach_Instantiate_technique;
extern void* technique_AttachObjMap_uiSize;
extern void* technique_AttachObjMap_pTerminator;
extern void* technique_AttachObjMap_pTable;
void BSAttachTechniques_Register(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BGSMultiTechniqueAttach_Instantiate_technique();

void BGSMultiTechniqueAttach_Instantiate()
{
    if ((BGSMultiTechniqueAttach_Instantiate_local_static_guard & 1) == 0)
    {
        BGSMultiTechniqueAttach_Instantiate_local_static_guard = BGSMultiTechniqueAttach_Instantiate_local_static_guard | 1;
        technique_AttachObjMap_uiSize = 0;
        BGSMultiTechniqueAttach_Instantiate_technique = BGSMultiTechniqueAttach_vftable;
        technique_AttachObjMap_uiLastFree = 0;
        technique_AttachObjMap_pTable = 0;
        technique_AttachObjMap_pTerminator = BSTScatterTableKernel_deadbeef_NiAVObject_BSTArray;
        atexit_atonexit(atexit_BGSMultiTechniqueAttach_Instantiate_technique);
    }
    BSAttachTechniques_Register(kBGSMultiTechniqueAttachTag, &BGSMultiTechniqueAttach_Instantiate_technique);
}
}   // namespace ns_BGSMultiTechniqueAttach_Instantiate

// @f4 0x140175230
namespace ns_BGSMultiTechniqueAttach_IsValidMultiAttach {
// src: PC_PDB_2019 0x140175230
// BGSMultiTechniqueAttach::IsValidMultiAttach
//
// A multi attach is valid when the parent node of the object being attached
// carries the attach tag with value 1 and every child under that parent also
// carries the tag.

class BSFixedString;
class NiNode;

class NiObjectNET {
public:
    virtual void unk00();
    virtual void unk08();
    NiExtraData* GetExtraData(const BSFixedString& arName) const;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void unk10();
    virtual void unk18();
    virtual NiNode* GetNiNode();   // +0x20
};

class NiIntegerExtraData : public NiExtraData {
public:
    int value;   // +0x18
};

class NiNode : public NiAVObject {
public:
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    NiNode* parent;      // +0x28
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
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    NiAVObject** children;   // +0x128
    uint16_t maxChildren;    // +0x130
    uint16_t childCount;     // +0x132
};

struct RefAttachTechniqueInput {
    void* unk00;             // +0x00
    void* unk08;             // +0x08
    NiAVObject* object;      // +0x10
    uint32_t attach;         // +0x18
    uint32_t unk1c;          // +0x1c
};

extern BSFixedString attachTag;

class BGSMultiTechniqueAttach {
public:
    static bool IsValidMultiAttach(RefAttachTechniqueInput& arData);
};

bool BGSMultiTechniqueAttach::IsValidMultiAttach(RefAttachTechniqueInput& arData)
{
    NiAVObject* pObject = arData.object;
    NiNode* pParent = pObject ? pObject->GetNiNode() : nullptr;
    bool bValid = pParent != nullptr;
    if (pParent)
    {
        NiIntegerExtraData* pExtra = (NiIntegerExtraData*)pParent->GetExtraData(attachTag);
        if (pExtra->value != 1)
            bValid = false;
        for (uint32_t i = 0; bValid && i < pParent->childCount; ++i)
        {
            NiAVObject* pChild = pParent->children[i];
            if (pChild)
            {
                if (!pChild->GetExtraData(attachTag))
                    bValid = false;
            }
        }
    }
    return bValid;
}
}   // namespace ns_BGSMultiTechniqueAttach_IsValidMultiAttach

// @f4 0x140175300
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTArray {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTArray()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTArray

// @f4 0x140175310
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSAttachTechniques {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSAttachTechniques()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSAttachTechniques

// @f4 0x140175620
namespace ns_BGSHavokGeometryAttach_AttachPolicy_Process {
uint64_t bhkWorld_AddObjects(uint64_t, uint64_t, uint8_t, uint32_t, uint32_t, uint8_t, uint64_t);

uint8_t BGSHavokGeometryAttach_AttachPolicy_Process(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        bhkWorld_AddObjects(value1, value3, 1, 0, value2, 0, 0);
        return 1;
    }
    return 0;
}
}   // namespace ns_BGSHavokGeometryAttach_AttachPolicy_Process

// @f4 0x140175660
namespace ns_BGSMultiTechniqueAttach_AttachPolicy_Process {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct OwnerInfo;
struct OwnerObj {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual OwnerInfo* GetInfo();
};
struct SourceT { void* f0; void* f8; OwnerObj* owner; };

bool BGSMultiTechniqueAttach_IsValidMultiAttach(void* src);
void BSTArrayHeapAllocator_ctor(void* p);
void BSTArrayBase_ctor(void* p);
void BGSMultiTechniqueAttach_PerformMultiAttach(void* obj, void* src);
void BGSMultiTechniqueAttach_AttachUnmoved(void* obj, void* src);

bool BGSMultiTechniqueAttach_AttachPolicy_Process(void* ctx, void** out, SourceT* src)
{
    if (BGSMultiTechniqueAttach_IsValidMultiAttach(src)) {
        void* obj = HeapAllocate(0x18);
        if (obj) {
            BSTArrayHeapAllocator_ctor(obj);
            BSTArrayBase_ctor((char*)obj + 0x10);
        } else {
            obj = 0;
        }
        *out = obj;
        BGSMultiTechniqueAttach_PerformMultiAttach(obj, src);
        BGSMultiTechniqueAttach_AttachUnmoved(*out, src);
    }
    OwnerInfo* info = src->owner->GetInfo();
    return *(uint16_t*)((char*)info + 0x134) == 0;
}
}   // namespace ns_BGSMultiTechniqueAttach_AttachPolicy_Process

// @f4 0x140175720
namespace ns_BGSNamedNodeAttach_AttachPolicy_Process {
struct NiAVObject {  // src: RTTI
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual NiAVObject* IsNode() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void AttachChild(NiAVObject* child, bool firstAvail) = 0;
};

uint32_t BSFixedString_QLength(const BSFixedString* str);
NiAVObject* BSUtilities_GetObjectByName(NiAVObject* root, const BSFixedString* name, bool recursive, bool check);
void BSShaderUtil_InvalidateRenderPasses(NiAVObject* obj);

struct AttachContext {  // src: reasoned
    uint64_t unk00;
    NiAVObject* rootNode;
    NiAVObject* childNode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSFixedString nodeName;
};

namespace AttachPolicy {
    class BGSNamedNodeAttach {  // src: RTTI
    public:
        virtual void v00() {}
        virtual bool BGSNamedNodeAttach_AttachPolicy_Process(const AttachContext& ctx);  // src: RTTI
    };

    bool BGSNamedNodeAttach::BGSNamedNodeAttach_AttachPolicy_Process(const AttachContext& ctx) {
        if (BSFixedString_QLength(&ctx.nodeName)) {
            NiAVObject* found = BSUtilities_GetObjectByName(ctx.rootNode, &ctx.nodeName, true, true);
            NiAVObject* targetNode = found ? found->IsNode() : ctx.rootNode;
            if (targetNode) {
                NiAVObject* child = ctx.childNode;
                targetNode->AttachChild(child, true);
                BSShaderUtil_InvalidateRenderPasses(child);
                return true;
            }
        }
        return false;
    }
}
}   // namespace ns_BGSNamedNodeAttach_AttachPolicy_Process

// @f4 0x1401757a0
namespace ns_BGSParticleArrayAttach_ClearEmitterPolicy_Process {
void BSPSysArrayEmitter_ClearAll(void*, void*);

void BGSParticleArrayAttach_ClearEmitterPolicy_Process(void* first, void* second)
{
    BSPSysArrayEmitter_ClearAll(second, second);
}
}   // namespace ns_BGSParticleArrayAttach_ClearEmitterPolicy_Process

// @f4 0x1401757b0
namespace ns_BGSParticleArrayAttach_CollectEmitterPolicy_Process {
struct ParticleEmitter;

template <class T>
struct EmitterArray : public BSTArrayHeapAllocator
{
    uint32_t push_back(const T& value)
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xffffffff)
            new ((T*)data + index) T(value);
        return index;
    }

    BSTArrayBase base;      // 0x10
};

// BGSParticleArrayAttach::CollectEmitterPolicy, virtual function slot 1 (src: vtable).
struct LocalCollectEmitterPolicy
{
    void* vtable;                                       // 0x00
    EmitterArray<ParticleEmitter*> emitters;  // 0x08
};

void BGSParticleArrayAttach_CollectEmitterPolicy_Process(LocalCollectEmitterPolicy* policy, ParticleEmitter* emitter)
{
    policy->emitters.push_back(emitter);
}
}   // namespace ns_BGSParticleArrayAttach_CollectEmitterPolicy_Process

// @f4 0x140175810
namespace ns_BGSHavokGeometryAttach_DetachPolicy_Process {
struct Attached
{
    char pad00[0x10];
    void* node;             // 0x10
    char pad18[0x30 - 0x18];
    void* geometry;         // 0x30
};

void bhkWorld_RemoveObjects(void* node, bool flag, void* extra) throw();

namespace BGSHavokGeometryAttach
{
    class DetachPolicy
    {
    public:
        virtual void v0();
        virtual bool Process(Attached* object);
    };

    bool DetachPolicy::Process(Attached* object)
    {
        if (object->geometry)
        {
            bhkWorld_RemoveObjects(object->node, true, 0);
            return true;
        }
        return false;
    }
}
}   // namespace ns_BGSHavokGeometryAttach_DetachPolicy_Process

// @f4 0x140175a40
namespace ns_BGSNamedNodeAttach_DetachPolicy_Process {
class NiNode;
class BSFixedString
{
public:
    uint32_t QLength() const throw();
    const char* data;
};

class NiAVObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* GetAsNiNode();
};

class NiNode;

class AttachTarget
{
public:
    virtual void w00();
    virtual void w01();
    virtual void w02();
    virtual void w03();
    virtual void w04();
    virtual void w05();
    virtual void w06();
    virtual void w07();
    virtual void w08();
    virtual void w09();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void w23();
    virtual void w24();
    virtual void w25();
    virtual void w26();
    virtual void w27();
    virtual void w28();
    virtual void w29();
    virtual void w30();
    virtual void w31();
    virtual void w32();
    virtual void w33();
    virtual void w34();
    virtual void w35();
    virtual void w36();
    virtual void w37();
    virtual void w38();
    virtual void w39();
    virtual void w40();
    virtual void w41();
    virtual void w42();
    virtual void w43();
    virtual void w44();
    virtual void w45();
    virtual void w46();
    virtual void w47();
    virtual void w48();
    virtual void w49();
    virtual void w50();
    virtual void w51();
    virtual void w52();
    virtual void w53();
    virtual void w54();
    virtual void w55();
    virtual void w56();
    virtual void w57();
    virtual void w58();
    virtual void w59();
    virtual void w60();
    virtual void Attach(void* arg);       // slot 61
};

namespace BSUtilitiesNs {}
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool a, bool b) throw();
};

struct AttachTechniqueInput
{
    void* vptr;
    AttachTarget* pRoot;        // 0x08
    void* pArg;                 // 0x10
    char pad18[0x40 - 0x18];
};

struct RefAttachTechniqueInput : public AttachTechniqueInput
{
    BSFixedString TechniqueSuffix;      // 0x40
};

class ActionPolicy
{
public:
    virtual bool Process0(RefAttachTechniqueInput& arData);
    virtual bool Process(RefAttachTechniqueInput& arData);
};

class BGSNamedNodeAttach
{
public:
    class DetachPolicy : public ActionPolicy
    {
    public:
        virtual bool Process(RefAttachTechniqueInput& arData);
    };
};

// src: PC_PDB_2019 0x140175a40
bool BGSNamedNodeAttach::DetachPolicy::Process(RefAttachTechniqueInput& arData)
{
    bool result = false;
    if (arData.TechniqueSuffix.QLength() != 0)
    {
        NiAVObject* node = BSUtilities::GetObjectByName((NiAVObject*)arData.pRoot, arData.TechniqueSuffix, true, true);
        AttachTarget* target = node ? (AttachTarget*)node->GetAsNiNode() : arData.pRoot;
        if (target)
        {
            target->Attach(arData.pArg);
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BGSNamedNodeAttach_DetachPolicy_Process

// @f4 0x140175c20
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_NiAVObject_BSTArray {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_NiAVObject_BSTArray(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiAVObject_BSTArray
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140175d50
namespace ns_BSTHashMapBase_Remove_NiAVObject_BSTArray {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTArray(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_NiAVObject_BSTArray(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTArray(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_NiAVObject_BSTArray

// @f4 0x140175da0
namespace ns_BSTScatterTableKernel_Remove_NiAVObject_BSTArray {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTArray(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_NiAVObject_BSTArray(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTArray(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_NiAVObject_BSTArray

// @f4 0x140175dc0
namespace ns_BSTScatterTableBase_RemoveImpl_NiAVObject_BSTArray {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTArray(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_NiAVObject_BSTArray(table, table->buckets, hash, name, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_NiAVObject_BSTArray

// @f4 0x140175e10
namespace ns_BGSParticleArrayAttach_CollectEmitterPolicy_Reset {
// src: PC_PDB_2019 0x140175e10
// void BGSParticleArrayAttach::CollectEmitterPolicy::Reset() (Shared/Misc/BGSAttachTechniques.cpp), virtual slot 2:
// forgets every collected emitter and frees the list.

class BSPSysArrayEmitter;

// The collected emitters (BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator>).
struct EmitterArray : BSTArrayHeapAllocator, BSTArrayBase
{
    BSPSysArrayEmitter*& operator[](uint32_t auiIndex) { return ((BSPSysArrayEmitter**)data)[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        if (data) {
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (BGSParticleArrayAttach)
class BGSParticleArrayAttach
{
public:
    // src: PC_PDB_2019 (BGSParticleArrayAttach::EmitterPolicy)
    class EmitterPolicy
    {
    public:
        virtual ~EmitterPolicy();
        virtual void Collect(BSPSysArrayEmitter* apEmitter);
        virtual void Reset();   // slot 2
    };

    // src: PC_PDB_2019 (BGSParticleArrayAttach::CollectEmitterPolicy)
    class CollectEmitterPolicy : public EmitterPolicy
    {
    public:
        virtual void Reset();

        EmitterArray EmittersA;   // 08
    };
};

void BGSParticleArrayAttach::CollectEmitterPolicy::Reset()
{
    for (uint32_t i = 0; i < EmittersA.size; ++i)
        EmittersA[i] = 0;
    EmittersA.Clear(true);
}
}   // namespace ns_BGSParticleArrayAttach_CollectEmitterPolicy_Reset

// @f4 0x140175e70
namespace ns_BGSParticleArrayAttach_EmitterPolicy_Reset {
// Does nothing (an empty override or callback).
void BGSParticleArrayAttach_EmitterPolicy_Reset()
{
}
}   // namespace ns_BGSParticleArrayAttach_EmitterPolicy_Reset

// @f4 0x140175e80
namespace ns_BSTHashMapBase_SetAt_NiPointer {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_NiPointer_NiAVObject_BSTArray_BSTScatterTableHeapAllocator(void*);

void BSTHashMapBase_SetAt_NiPointer(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_NiPointer_NiAVObject_BSTArray_BSTScatterTableHeapAllocator(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_SetAt_NiPointer

// @f4 0x140175e90
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTArray(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTArray(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x140175fe0
namespace ns_BSTScatterTableBase_SetAtImpl_NiPointer_NiAVObject_BSTArray_BSTScatterTableHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiAVObject_BSTArray(HashMap* map);

void BSTScatterTableBase_SetAtImpl_NiPointer_NiAVObject_BSTArray_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_BSTArray_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_NiAVObject_BSTArray(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiPointer_NiAVObject_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x140176070
namespace ns_BSAttachTechniques_AttachTechniqueInput_SetAttaching {
// addr: 0x140176070
// src: reasoned
class RefObj
{
public:
    virtual ~RefObj();
    virtual void DeleteThis();

    volatile long refCount;
};

class Holder
{
public:
    void* unk00;
    void* unk08;
    RefObj* obj;
};

void BSAttachTechniques_AttachTechniqueInput_SetAttaching(Holder* self, RefObj* nextObj)
{
    if (nextObj != NULL)
        _InterlockedIncrement(&nextObj->refCount);

    RefObj* prevObj = self->obj;
    if (prevObj != nextObj)
    {
        if (nextObj != NULL)
            _InterlockedIncrement(&nextObj->refCount);
        self->obj = nextObj;
        if (prevObj != NULL)
        {
            uint32_t newCount = _InterlockedDecrement(&prevObj->refCount);
            if (newCount == 0)
                prevObj->DeleteThis();
        }
    }

    if (nextObj != NULL)
    {
        uint32_t newCount = _InterlockedDecrement(&nextObj->refCount);
        if (newCount == 0)
            nextObj->DeleteThis();
    }
}
}   // namespace ns_BSAttachTechniques_AttachTechniqueInput_SetAttaching

// @f4 0x140176110
namespace ns_BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_SetName {
struct FixedString;

struct NameBuffer
{
    char text[256];
    char* heapBuffer;
    uint32_t length;
};

extern FixedString AttachPrefix;
const char* BSFixedString_QString(const FixedString& text);
void BGSAttachTechniquesUtil_ConvertSpecialCharacters(const char* name, char* escapedName);

void BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_SetName(NameBuffer* buffer, const char* name)
{
    strcpy_s(buffer->text, sizeof(buffer->text), BSFixedString_QString(AttachPrefix));
    buffer->length = static_cast<uint32_t>(strlen(buffer->text));
    buffer->text[buffer->length] = '_';
    ++buffer->length;
    buffer->text[buffer->length] = '\0';

    char escapedName[256];
    BGSAttachTechniquesUtil_ConvertSpecialCharacters(name, escapedName);
    strcat_s(buffer->text, sizeof(buffer->text), escapedName);
    buffer->length = static_cast<uint32_t>(strlen(buffer->text));
    buffer->heapBuffer = 0;
}
}   // namespace ns_BGSAttachTechniquesUtil_AttachTechniqueKeywordFinder_SetName

// @f4 0x140176230
namespace ns_BGSMultiTechniqueAttach_Shutdown {
class BSFixedString;
extern BSFixedString kBGSMultiTechniqueAttachTag; // kBGSMultiTechniqueAttachTag

namespace BSAttachTechniques
{
    class BSAttachTechnique
    {
    public:
        virtual ~BSAttachTechnique();
    };

    BSAttachTechnique* GetTechnique(BSFixedString& arTag);
}

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

class NiAVObject : public NiRefObject {};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pOld = m_pObject;
        if (pOld)
            pOld->DecRefCount();
    }
    T* m_pObject;
};

template <class T, class Allocator> class BSTArray;

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

typedef NiPointer<NiAVObject> ObjectPtr;
typedef BSTArray<ObjectPtr, BSTArrayHeapAllocator>* ObjectArrayPtr;
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTArray(ObjectPtr& arKey, ObjectArrayPtr& arValue);

class BGSMultiTechniqueAttach : public BSAttachTechniques::BSAttachTechnique
{
public:
    static void Shutdown();
    BSTHashMap<ObjectPtr, ObjectArrayPtr> AttachObjMap;
};

// src: PC_PDB_2019 0x140176230
void BGSMultiTechniqueAttach::Shutdown()
{
    BGSMultiTechniqueAttach* pTechnique = static_cast<BGSMultiTechniqueAttach*>(
        BSAttachTechniques::GetTechnique(kBGSMultiTechniqueAttachTag));
    if (!pTechnique)
        return;

    BSTHashMap<ObjectPtr, ObjectArrayPtr>& table = pTechnique->AttachObjMap;
    BSTScatterTableEntry<ObjectPtr, ObjectArrayPtr>* pEntry = table.pTable;
    if (pEntry)
    {
        for (unsigned remaining = table.uiSize; remaining--; ++pEntry)
        {
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTArray(pEntry->key, pEntry->value);
                pEntry->pNext = 0;
                pEntry->~BSTScatterTableEntry();
            }
        }
        void* pMemory = table.pTable;
        MemoryManager::GetSingleton().Deallocate(pMemory, false);
        table.uiSize = 0;
        table.pTable = 0;
    }
    else
        table.uiSize = 0;
    table.uiFree = table.uiLastFree = 0;
}
}   // namespace ns_BGSMultiTechniqueAttach_Shutdown

// @f4 0x1429ad3d0
namespace ns_init_BGSParticleArrayAttach_ExcludeListA {
extern unsigned char BGSParticleArrayAttach_ExcludeListA[];
extern unsigned char BGSParticleArrayAttach_ExcludeListA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSParticleArrayAttach_ExcludeListA();

void init_BGSParticleArrayAttach_ExcludeListA()
{
    BSTArrayHeapAllocator_ctor(BGSParticleArrayAttach_ExcludeListA);
    BSTArrayBase_ctor(BGSParticleArrayAttach_ExcludeListA_iSize);
    atexit_atonexit(atexit_BGSParticleArrayAttach_ExcludeListA);
}
}   // namespace ns_init_BGSParticleArrayAttach_ExcludeListA

// @f4 0x1429ad430
namespace ns_init_BGSParticleArrayAttach_sParticleArrayAttachExcludeList {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char BGSParticleArrayAttach_sParticleArrayAttachExcludeList[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_BGSParticleArrayAttach_sParticleArrayAttachExcludeList();
int atexit_atonexit(void (*callback)());

// src: string sParticleArrayAttachExcludeList; registers the game setting and its exit handler.
int RegisterSParticleArrayAttachExcludeList() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(BGSParticleArrayAttach_sParticleArrayAttachExcludeList);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_BGSParticleArrayAttach_sParticleArrayAttachExcludeList);
}
}   // namespace ns_init_BGSParticleArrayAttach_sParticleArrayAttachExcludeList

// @f4 0x1429ad490
namespace ns_init_BGSAttachTechniquesUtil_AttachPrefix {
struct BSFixedString;
extern BSFixedString AttachPrefix;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BGSAttachTechniquesUtil_AttachPrefix();
int atexit_atonexit(void (*function)());

// Builds the global "AtT" string and schedules its release.  src: STRING "AtT"
int init_BGSAttachTechniquesUtil_AttachPrefix()
{
    BSFixedString_ctor_char(&AttachPrefix, "AtT");
    return atexit_atonexit(atexit_BGSAttachTechniquesUtil_AttachPrefix);
}
}   // namespace ns_init_BGSAttachTechniquesUtil_AttachPrefix

// @f4 0x1429ad4c0
namespace ns_init_BSAttachTechniques_AttachTechniqueM_BGSAttachTechniques {
extern uint8_t atexit_BSAttachTechniques_AttachTechniqueM_BGSAttachTechniques;
void* atexit_atonexit(void*);

void* init_BSAttachTechniques_AttachTechniqueM_BGSAttachTechniques(void) {
    return atexit_atonexit(&atexit_BSAttachTechniques_AttachTechniqueM_BGSAttachTechniques);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_BGSAttachTechniques

// @f4 0x1429ad4d0
namespace ns_init_DEG_15_BGSAttachTechniques {
extern float DEG_1_BGSAttachTechniques;
extern float DEG_15_BGSAttachTechniques;

// Derives one global setting from another at startup.
void init_DEG_15_BGSAttachTechniques()
{
    DEG_15_BGSAttachTechniques = DEG_1_BGSAttachTechniques * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSAttachTechniques

// @f4 0x1429ad4f0
namespace ns_init_DEG_1_BGSAttachTechniques {
extern float DEG_TO_RAD_BGSAttachTechniques;
extern float DEG_1_BGSAttachTechniques;

void init_DEG_1_BGSAttachTechniques()
{
    DEG_1_BGSAttachTechniques = DEG_TO_RAD_BGSAttachTechniques;
}
}   // namespace ns_init_DEG_1_BGSAttachTechniques

// @f4 0x1429ad510
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAttachTechniques {
extern unsigned char EmptyIdentifierSC_BGSAttachTechniques[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAttachTechniques()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAttachTechniques, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAttachTechniques

// @f4 0x1429ad520
namespace ns_init_BGSAttachTechniquesUtil_attachTag {
struct BSFixedString;
extern BSFixedString attachTag;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BGSAttachTechniquesUtil_attachTag();
int atexit_atonexit(void (*function)());

// Builds the global "AttachT" string and schedules its release.  src: STRING "AttachT"
int init_BGSAttachTechniquesUtil_attachTag()
{
    BSFixedString_ctor_char(&attachTag, "AttachT");
    return atexit_atonexit(atexit_BGSAttachTechniquesUtil_attachTag);
}
}   // namespace ns_init_BGSAttachTechniquesUtil_attachTag

// @f4 0x1429ad550
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSAttachTechniques {
extern float fHk2BSScaleSC_BGSAttachTechniques;
extern float fBS2HkScaleSC_BGSAttachTechniques;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSAttachTechniques()
{
    fBS2HkScaleSC_BGSAttachTechniques = 1.0f / fHk2BSScaleSC_BGSAttachTechniques;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSAttachTechniques

// @f4 0x1429ad570
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAttachTechniques {
extern float DEG_15_BGSAttachTechniques;
extern float fMaxAngleToConsiderForwardC_BGSAttachTechniques;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAttachTechniques()
{
    fMaxAngleToConsiderForwardC_BGSAttachTechniques = DEG_15_BGSAttachTechniques;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAttachTechniques

// @f4 0x1429ad590
namespace ns_init_Movement_Constants_fSmallAngleS_BGSAttachTechniques {
extern float DEG_1_BGSAttachTechniques;
extern float fSmallAngleS_BGSAttachTechniques;

void init_Movement_Constants_fSmallAngleS_BGSAttachTechniques()
{
    fSmallAngleS_BGSAttachTechniques = DEG_1_BGSAttachTechniques;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSAttachTechniques

// @f4 0x1429ad5b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAttachTechniques {
extern float DEG_1_BGSAttachTechniques;
extern float fSmallAngleSpeedS_BGSAttachTechniques;

void init_Movement_Constants_fSmallAngleSpeedS_BGSAttachTechniques()
{
    fSmallAngleSpeedS_BGSAttachTechniques = DEG_1_BGSAttachTechniques;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAttachTechniques

// @f4 0x1429ad5d0
namespace ns_init_kBGSMultiTechniqueAttachTag {
struct BSFixedString;
extern BSFixedString kBGSMultiTechniqueAttachTag;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_kBGSMultiTechniqueAttachTag();
int atexit_atonexit(void (*function)());

// Builds the global "MultiTechnique" string and schedules its release.  src: STRING "MultiTechnique"
int init_kBGSMultiTechniqueAttachTag()
{
    BSFixedString_ctor_char(&kBGSMultiTechniqueAttachTag, "MultiTechnique");
    return atexit_atonexit(atexit_kBGSMultiTechniqueAttachTag);
}
}   // namespace ns_init_kBGSMultiTechniqueAttachTag

// @f4 0x1429ad600
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSAttachTechniques {
extern "C" float fBS2HkScaleSC_BGSAttachTechniques;
extern "C" float vBS2HkScaleSC_BGSAttachTechniques;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSAttachTechniques;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSAttachTechniques;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSAttachTechniques()
{
    float v = fBS2HkScaleSC_BGSAttachTechniques;
    vBS2HkScaleSC_BGSAttachTechniques = v;
    vBS2HkScaleSC_m128_f32_1_BGSAttachTechniques = v;
    vBS2HkScaleSC_m128_f32_2_BGSAttachTechniques = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSAttachTechniques

// @f4 0x1429ad630
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAttachTechniques {
extern "C" float fHk2BSScaleSC_BGSAttachTechniques;
extern "C" float vHk2BSScaleSC_BGSAttachTechniques;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSAttachTechniques;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSAttachTechniques;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSAttachTechniques()
{
    float v = fHk2BSScaleSC_BGSAttachTechniques;
    vHk2BSScaleSC_BGSAttachTechniques = v;
    vHk2BSScaleSC_m128_f32_1_BGSAttachTechniques = v;
    vHk2BSScaleSC_m128_f32_2_BGSAttachTechniques = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAttachTechniques

// @f4 0x142b586e0
namespace ns_atexit_BGSParticleArrayAttach_ExcludeListA {
extern BSTArrayHeapAllocator BGSParticleArrayAttach_ExcludeListA;
extern BSTArrayBase BGSParticleArrayAttach_ExcludeListA_iSize;
void BSFixedString_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d44b0: its items (BSFixedString_dtor), its block, then the base and allocator.
void atexit_BGSParticleArrayAttach_ExcludeListA()
{
    char* item = static_cast<char*>(BGSParticleArrayAttach_ExcludeListA.data);
    if (item) {
        uint32_t count = BGSParticleArrayAttach_ExcludeListA_iSize.size;
        if (count) {
            size_t n = count;
            do {
                BSFixedString_dtor(item);
                item += 8;
            } while (--n);
        }
        BGSParticleArrayAttach_ExcludeListA.Deallocate();
        BGSParticleArrayAttach_ExcludeListA_iSize.size = 0;
    }
    BSTArrayBase_dtor(&BGSParticleArrayAttach_ExcludeListA_iSize);
    BSTArrayHeapAllocator_dtor(&BGSParticleArrayAttach_ExcludeListA);
}
}   // namespace ns_atexit_BGSParticleArrayAttach_ExcludeListA

// @f4 0x142b58780
namespace ns_atexit_BGSParticleArrayAttach_sParticleArrayAttachExcludeList {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "sParticleArrayAttachExcludeList".
extern SettingT<GameSettingCollection> BGSParticleArrayAttach_sParticleArrayAttachExcludeList;

// Exit-time destructor of the game setting "sParticleArrayAttachExcludeList".  src: STRING "sParticleArrayAttachExcludeList" (the setting's key)
void DestroyGameSetting_sParticleArrayAttachExcludeList()
{
    BGSParticleArrayAttach_sParticleArrayAttachExcludeList.~SettingT();
}
}   // namespace ns_atexit_BGSParticleArrayAttach_sParticleArrayAttachExcludeList

// @f4 0x142b587c0
namespace ns_atexit_BGSAttachTechniquesUtil_AttachPrefix {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachPrefix;
void BSFixedString_dtor(void *object);

void atexit_BGSAttachTechniquesUtil_AttachPrefix() { BSFixedString_dtor(&AttachPrefix); }
}   // namespace ns_atexit_BGSAttachTechniquesUtil_AttachPrefix

// @f4 0x142b587d0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_BGSAttachTechniques {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_BGSAttachTechniques;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_BGSAttachTechniques() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_BGSAttachTechniques); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_BGSAttachTechniques

// @f4 0x142b587e0
namespace ns_atexit_BGSAttachTechniquesUtil_attachTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char attachTag;
void BSFixedString_dtor(void *object);

void atexit_BGSAttachTechniquesUtil_attachTag() { BSFixedString_dtor(&attachTag); }
}   // namespace ns_atexit_BGSAttachTechniquesUtil_attachTag

// @f4 0x142b587f0
namespace ns_atexit_kBGSMultiTechniqueAttachTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kBGSMultiTechniqueAttachTag;
void BSFixedString_dtor(void *object);

void atexit_kBGSMultiTechniqueAttachTag() { BSFixedString_dtor(&kBGSMultiTechniqueAttachTag); }
}   // namespace ns_atexit_kBGSMultiTechniqueAttachTag

// @f4 0x142b58800
namespace ns_atexit_BGSHavokGeometryAttach_Instantiate_tag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tag_BGSAttachTechniques_2;
void BSFixedString_dtor(void *object);

void atexit_BGSHavokGeometryAttach_Instantiate_tag() { BSFixedString_dtor(&tag_BGSAttachTechniques_2); }
}   // namespace ns_atexit_BGSHavokGeometryAttach_Instantiate_tag

// @f4 0x142b58810
namespace ns_atexit_BGSNamedNodeAttach_Instantiate_tag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tag_BGSAttachTechniques_3;
void BSFixedString_dtor(void *object);

void atexit_BGSNamedNodeAttach_Instantiate_tag() { BSFixedString_dtor(&tag_BGSAttachTechniques_3); }
}   // namespace ns_atexit_BGSNamedNodeAttach_Instantiate_tag

// @f4 0x142b58820
namespace ns_atexit_BGSParticleArrayAttach_Instantiate_tag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tag_BGSAttachTechniques;
void BSFixedString_dtor(void *object);

void atexit_BGSParticleArrayAttach_Instantiate_tag() { BSFixedString_dtor(&tag_BGSAttachTechniques); }
}   // namespace ns_atexit_BGSParticleArrayAttach_Instantiate_tag

// @f4 0x142b58830
namespace ns_atexit_BGSHavokGeometryAttach_Instantiate_technique {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char technique_BGSAttachTechniques_2;
void BSAttachTechniques_BSAttachTechnique_dtor(void *object);

void atexit_BGSHavokGeometryAttach_Instantiate_technique() { BSAttachTechniques_BSAttachTechnique_dtor(&technique_BGSAttachTechniques_2); }
}   // namespace ns_atexit_BGSHavokGeometryAttach_Instantiate_technique

// @f4 0x142b58840
namespace ns_atexit_BGSMultiTechniqueAttach_Instantiate_technique {
struct GlobalObject;
extern GlobalObject technique_at_10;
void BSTScatterTableBase_dtor_NiAVObject_BSTArray(GlobalObject* object);
void BGSMultiTechniqueAttach_Instantiate_technique();
int BSAttachTechniques_BSAttachTechnique_dtor(void (*function)());

// Constructs a global object and schedules its destruction.
int atexit_BGSMultiTechniqueAttach_Instantiate_technique()
{
    BSTScatterTableBase_dtor_NiAVObject_BSTArray(&technique_at_10);
    return BSAttachTechniques_BSAttachTechnique_dtor(BGSMultiTechniqueAttach_Instantiate_technique);
}
}   // namespace ns_atexit_BGSMultiTechniqueAttach_Instantiate_technique

// @f4 0x142b58860
namespace ns_atexit_BGSNamedNodeAttach_Instantiate_technique {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char technique_BGSAttachTechniques_3;
void BSAttachTechniques_BSAttachTechnique_dtor(void *object);

void atexit_BGSNamedNodeAttach_Instantiate_technique() { BSAttachTechniques_BSAttachTechnique_dtor(&technique_BGSAttachTechniques_3); }
}   // namespace ns_atexit_BGSNamedNodeAttach_Instantiate_technique

// @f4 0x142b58870
namespace ns_atexit_BGSParticleArrayAttach_Instantiate_technique {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char technique_BGSAttachTechniques;
void BSAttachTechniques_BSAttachTechnique_dtor(void *object);

void atexit_BGSParticleArrayAttach_Instantiate_technique() { BSAttachTechniques_BSAttachTechnique_dtor(&technique_BGSAttachTechniques); }
}   // namespace ns_atexit_BGSParticleArrayAttach_Instantiate_technique
