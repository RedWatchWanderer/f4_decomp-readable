// Functions of game/ai/animation/BSPassByTargetTriggerModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140f9b590
namespace ns_lambda_3917b636_operator_call_BSPassByTargetTriggerModifierInterface {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_BSPassByTargetTriggerModifierInterface(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BSPassByTargetTriggerModifierInterface

// @f4 0x140f9b5e0
namespace ns_lambda_4b841932_operator_call_BSPassByTargetTriggerModifierInterface {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BSPassByTargetTriggerModifierInterface(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BSPassByTargetTriggerModifierInterface

// @f4 0x140f9b630
namespace ns_BSPassByTargetTriggerModifierInterface_ctor {
class BSPassByTargetTriggerModifierInterface;

extern BSPassByTargetTriggerModifierInterface* BSTSingletonSDMBase_pinstanceS_299;
extern const void* BSPassByTargetTriggerModifierInterface_vftable[];

struct BSIPassByTargetTriggerModifierSingleton
{
    const void* const* vtable;  // 00
};

BSIPassByTargetTriggerModifierSingleton* BSIPassByTargetTriggerModifierSingleton_ctor(BSIPassByTargetTriggerModifierSingleton* self);

template <class T>
struct BSTSingletonSDM
{
    void Register() { BSTSingletonSDMBase_pinstanceS_299 = static_cast<T*>(this); }
};

class BSPassByTargetTriggerModifierInterface :
    public BSIPassByTargetTriggerModifierSingleton,
    public BSTSingletonSDM<BSPassByTargetTriggerModifierInterface>
{
public:
    BSPassByTargetTriggerModifierInterface* BSPassByTargetTriggerModifierInterface_ctor();
};

// Constructs the interface: base singleton, registers the instance, then installs the vtable.
BSPassByTargetTriggerModifierInterface* BSPassByTargetTriggerModifierInterface::BSPassByTargetTriggerModifierInterface_ctor()
{
    BSIPassByTargetTriggerModifierSingleton_ctor(this);
    Register();
    vtable = BSPassByTargetTriggerModifierInterface_vftable;
    return this;
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_ctor

// @f4 0x140f9b6b0
namespace ns_BSPassByTargetTriggerModifierInterface_GetEnabledImpl {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class PassByHandleRefObject {
public:
    virtual ~PassByHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct PassByReference {
    uint8_t unk00[0x20];
    PassByHandleRefObject handleRef;  // 20
};

extern PassByReference* pPlayer_2;  // the player's reference

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct PassByReferencePointer {
    PassByReference* object;

    PassByReferencePointer() : object(0) {}
    ~PassByReferencePointer()
    {
        if (object) {
            PassByHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: reasoned layout from this function: a form whose type byte (+0x1A) is 0x41
struct PassByForm {
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

// src: reasoned layout from this function
struct PassByObjectData {
    uint8_t unk000[0x380];
    PassByForm* form;  // 380
};

// src: reasoned layout from this function
struct PassByTriggerObject {
    uint8_t unk00[0x30];
    PassByObjectData* data;  // 30
};

// src: reasoned layout from this function
struct PassByTriggerOwner {
    uint8_t unk00[0x80];
    PassByTriggerObject* object;  // 80
};

// src: reasoned layout from this function: the trigger arguments (an owner, and the object that passed by)
struct PassByTriggerArguments {
    PassByTriggerOwner* owner;    // 00
    PassByTriggerObject* object;  // 08
};

bool Actor_GetRider(PassByForm* form, PassByReferencePointer& reference) throw();  // the reference the form stands for

class BSPassByTargetTriggerModifierInterface;

// src: RTTI (slot 1 of BSPassByTargetTriggerModifierInterface's vtable); the function's name is not known. True
// unless the passing object (or else the owner's) is backed by a type-0x41 form whose reference is the player.
bool BSPassByTargetTriggerModifierInterface_GetEnabledImpl(BSPassByTargetTriggerModifierInterface* modifier, PassByTriggerArguments* arguments)
{
    bool result = true;
    PassByTriggerObject* object = arguments->object ? arguments->object : arguments->owner->object;
    if (object && object->data) {
        PassByForm* form = object->data->form;
        form = form->formType == 0x41 ? form : 0;
        if (form) {
            PassByReferencePointer reference;
            if (Actor_GetRider(form, reference)) {
                result = reference.object != pPlayer_2;
            }
        }
    }
    return result;
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_GetEnabledImpl

// @f4 0x140f9b750
namespace ns_BSPassByTargetTriggerModifierInterface_GetInfoImpl {
// Callees and data bound by address in the shared symbol map.
void  PlayerCamera_GetCameraPosition(void* context, void* out, bool flag);
extern void* BSTSingletonSDMBase_pinstanceS_6;
extern __m128 DirectX_g_XMMask3;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct OutVec {
    float x;
    float y;
    float z;
    int   unused;
};

struct TriggerNode {
    char     pad0[0x1a];
    uint8_t  kind;
    char     pad1[0xd0 - 0x1b];
    float    bounds[4];
};

struct MidNode {
    char         pad0[0x30];
    MidNode*     child;
    char         pad1[0x380 - 0x38];
    TriggerNode* trigger;
};

struct Owner {
    char     pad0[0x30];
    MidNode* child;
};

struct IndirectRef {
    char     pad0[0x80];
    Owner*   owner;
};

struct SourceRef {
    IndirectRef* direct;
    Owner*       indirect;
};

// BSPassByTargetTriggerModifierInterface, virtual function slot 2.  src: RTTI
void BSPassByTargetTriggerModifierInterface_GetInfoImpl(void* self, SourceRef* source, __m128* result, OutVec* out)
{
    TriggerNode* found = 0;
    Vec3 tmp;
    PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_6, &tmp, true);

    out->unused = 0;
    out->x = tmp.x;
    out->y = tmp.y;
    out->z = tmp.z;

    Owner* owner = source->indirect ? source->indirect : source->direct->owner;
    if (!owner)
        return;
    MidNode* node = owner->child;
    if (!node)
        return;
    TriggerNode* trigger = node->trigger;
    found = trigger->kind == 0x41 ? trigger : 0;
    if (!found)
        return;

    __m128 v = _mm_load_ps(found->bounds);
    _mm_store_ps((float*)result, _mm_and_ps(v, DirectX_g_XMMask3));
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_GetInfoImpl

// @f4 0x140f9b800
namespace ns_BSPassByTargetTriggerModifierInterface_GetMovementDirectionImpl {
class hkVector4f
{
public:
	__m128 m_quad;
};

class IMovementState
{
public:
	virtual ~IMovementState();

	void GetDirectionVector(NiPoint3& arDirection, bool abIncludePitch) const;
};

enum
{
	FORM_TYPE_ACHR = 0x41
};

// Stand-in for TESObjectREFR and the other bases that precede IMovementState in Actor.
class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	char pad08[0x1a - 0x8];
	uint8_t formType;
	char pad1b[0x128 - 0x1b];
};

class Actor : public TESObjectREFR, public IMovementState
{
};

class BShkbAnimationGraph
{
public:
	char pad00[0x380];
	TESObjectREFR* pHolder;
};

class hkbBehaviorGraph
{
public:
	char pad00[0x30];
	BShkbAnimationGraph* m_userData;
};

class hkbCharacter
{
public:
	char pad00[0x80];
	hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
	hkbCharacter* m_character;
	hkbBehaviorGraph* m_rootBehavior;
};

class BSPassByTargetTriggerModifierInterface
{
public:
	virtual void GetMovementDirectionImpl(const hkbContext& arContext, hkVector4f& arMovementDirection);
};

// src: PC_PDB_2019 0x140f9b800
void BSPassByTargetTriggerModifierInterface::GetMovementDirectionImpl(const hkbContext& arContext, hkVector4f& arMovementDirection)
{
	hkbBehaviorGraph* pGraph = arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behaviorGraph;
	if (!pGraph)
		return;
	BShkbAnimationGraph* pAnimGraph = pGraph->m_userData;
	if (!pAnimGraph)
		return;
	TESObjectREFR* pHolder = pAnimGraph->pHolder;
	Actor* pActor = pHolder->formType == FORM_TYPE_ACHR ? static_cast<Actor*>(pHolder) : 0;
	if (pActor)
	{
		NiPoint3 directionVec;
		pActor->GetDirectionVector(directionVec, false);
		arMovementDirection.m_quad.m128_f32[3] = 0.0f;
		arMovementDirection.m_quad.m128_f32[0] = directionVec.x;
		arMovementDirection.m_quad.m128_f32[1] = directionVec.y;
		arMovementDirection.m_quad.m128_f32[2] = directionVec.z;
	}
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_GetMovementDirectionImpl

// @f4 0x140f9b8e0
namespace ns_lambda_a67e05a2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a67e05a2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_a67e05a2_operator_call

// @f4 0x140f9b960
namespace ns_lambda_6a1fcb24_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6a1fcb24_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_6a1fcb24_operator_call

// @f4 0x140f9b9f0
namespace ns_lambda_ef322c1d_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ef322c1d_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_ef322c1d_operator_call

// @f4 0x140f9ba40
namespace ns_lambda_ef322c1d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ef322c1d_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_ef322c1d_helper_func_cdecl

// @f4 0x140f9bac0
namespace ns_lambda_b2a7e7ab_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_b2a7e7ab_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_b2a7e7ab_operator_call

// @f4 0x140f9bae0
namespace ns_lambda_b2a7e7ab_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_b2a7e7ab_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_b2a7e7ab_helper_func_cdecl

// @f4 0x140f9bbb0
namespace ns_BSPassByTargetTriggerModifierInterface_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_299;
extern const void* const BSPassByTargetTriggerModifierInterface_vftable[];
void BSIPassByTargetTriggerModifierSingleton_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSPassByTargetTriggerModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSPassByTargetTriggerModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSPassByTargetTriggerModifierInterface_vftable;
    BSTSingletonSDMBase_pinstanceS_299 = nullptr;
    BSIPassByTargetTriggerModifierSingleton_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_scalar_deleting_dtor
