// Functions of shared/formcomponents/BGSModelMaterialSwap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include <ctype.h>
#include <intrin.h>

// @f4 0x140052c50
namespace ns_BGSModelMaterialSwap_ctor {
extern "C" {
    void TESModel_ctor(void* self);
    void TESModel_InitializeDataComponent(void* self);
    extern void* BGSModelMaterialSwap_vftable;
}

struct S { void* vtbl; char pad[0x28]; uint64_t ptr; uint32_t bits; };

S* BGSModelMaterialSwap_ctor(S* self)
{
    TESModel_ctor(self);
    self->vtbl = &BGSModelMaterialSwap_vftable;
    TESModel_InitializeDataComponent(self);
    self->ptr = 0;
    self->bits = 0x7f7fffff;
    return self;
}
}   // namespace ns_BGSModelMaterialSwap_ctor

// @f4 0x140052c90
namespace ns_BGSModelMaterialSwap_dtor {
uint64_t TESModel_ClearDataComponent();
uint64_t TESModel_dtor(uint64_t);
class DispatchInterface_51 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char BGSModelMaterialSwap_vftable[];
extern __declspec(thread) uint8_t TESDataHandler_bSaveLoad;

uint64_t BGSModelMaterialSwap_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BGSModelMaterialSwap_vftable);
    TESModel_ClearDataComponent();
    const uint8_t value481 = TESDataHandler_bSaveLoad;
    if (!(value481 != 0)) {
        const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value541 == 0)) {
            const uint32_t value631 = *reinterpret_cast<const uint32_t*>(value541 + 0x10);
            if (!((static_cast<uint8_t>((value631 >> 14)) & 1) == 0)) {
                const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value541);
                reinterpret_cast<DispatchInterface_51*>(value541)->Invoke(1);
            }
        }
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
    return TESModel_dtor(arg1);
}
}   // namespace ns_BGSModelMaterialSwap_dtor

// @f4 0x140052d00
namespace ns_BGSModelMaterialSwap_InitializeDataComponent {
extern "C" {
    void TESModel_InitializeDataComponent(void* self);
}

struct S { char pad[0x30]; uint64_t ptr; uint32_t bits; };

void BGSModelMaterialSwap_InitializeDataComponent(S* self)
{
    TESModel_InitializeDataComponent(self);
    self->ptr = 0;
    self->bits = 0x7f7fffff;
}
}   // namespace ns_BGSModelMaterialSwap_InitializeDataComponent

// @f4 0x140052d30
namespace ns_BGSModelMaterialSwap_ClearDataComponent {
uint64_t TESModel_ClearDataComponent();
class DispatchInterface_47 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern __declspec(thread) uint8_t TESDataHandler_bSaveLoad;

void BGSModelMaterialSwap_ClearDataComponent(uint64_t arg1)
{
    TESModel_ClearDataComponent();
    const uint8_t value381 = TESDataHandler_bSaveLoad;
    if (!(value381 != 0)) {
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value441 == 0)) {
            const uint32_t value531 = *reinterpret_cast<const uint32_t*>(value441 + 0x10);
            if (!((static_cast<uint8_t>((value531 >> 14)) & 1) == 0)) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value441);
                reinterpret_cast<DispatchInterface_47*>(value441)->Invoke(1);
            }
        }
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
}
}   // namespace ns_BGSModelMaterialSwap_ClearDataComponent

// @f4 0x140052d90
namespace ns_BGSModelMaterialSwap_LoadModelMaterialSwapChunk {
// src: PC_PDB_2019 0x140052d90

class TESFile
{
public:
    bool GetChunkData(void* pData, unsigned int size); // 0x1401317f0
};

class BGSMaterialSwap;

// Base of a model component; the derived class adds the material swap below it.
class TESModel
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm; // 0x30
    float fColorRemappingIndex; // 0x38

    static void LoadModelMaterialSwapChunk(BGSModelMaterialSwap* apModel, TESFile* apFile);
};

// The file reader's per-thread current chunk marker.
extern __declspec(thread) unsigned int etMemContextS_2;

void BGSModelMaterialSwap::LoadModelMaterialSwapChunk(BGSModelMaterialSwap* apModel, TESFile* apFile)
{
    unsigned int savedChunk[1];
    savedChunk[0] = etMemContextS_2;
    etMemContextS_2 = 0x62;

    if (apFile && apModel)
    {
        unsigned int uiid = 0;
        apFile->GetChunkData(&uiid, 4);
        apModel->pSwapForm = (BGSMaterialSwap*)uiid;
    }

    etMemContextS_2 = savedChunk[0];
}
}   // namespace ns_BGSModelMaterialSwap_LoadModelMaterialSwapChunk

// @f4 0x140053010
namespace ns_BGSModelMaterialSwap_HasMaterialSwap {
extern void* TESBipedModelForm_GetWorldTESModel_TESForm_TESObjectREFR(void*);
extern char TESForm_RTTI_Type_Descriptor;
extern char BGSModelMaterialSwap_RTTI_Type_Descriptor;

bool BGSModelMaterialSwap_HasMaterialSwap(void* self)
{
    bool found = false;
    void* p = TESBipedModelForm_GetWorldTESModel_TESForm_TESObjectREFR(self);
    if (!p)
        p = __RTDynamicCast(self, 0, &TESForm_RTTI_Type_Descriptor, &BGSModelMaterialSwap_RTTI_Type_Descriptor, 0);
    if (p && *(void**)((char*)p + 0x30) != nullptr)
        found = true;
    return found;
}
}   // namespace ns_BGSModelMaterialSwap_HasMaterialSwap

// @f4 0x140053080
namespace ns_BGSModelMaterialSwap_SwapMaterials_BGSModelMaterialSwap {
extern float real_7f7fffff;

class BGSMaterialSwap;
class BGSModelMaterialSwap;

namespace BSTextureDB
{
    class QueuedHandles;
}

class NiNode;

class NiAVObject
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual NiNode* IsNode();

    uint64_t unk008, unk010, unk018, unk020;
    uint64_t unk028, unk030, unk038, unk040;
    uint64_t unk048, unk050, unk058, unk060;
    uint64_t unk068, unk070, unk078, unk080;
    uint64_t unk088, unk090, unk098, unk0a0;
    uint64_t unk0a8, unk0b0, unk0b8, unk0c0;
    uint64_t unk0c8, unk0d0, unk0d8, unk0e0;
    uint64_t unk0e8, unk0f0, unk0f8, unk100;
    uint64_t m_uFlags;

    bool GetAppCulledOrFlag() const
    {
        return ((m_uFlags >> 23) & 1) != 0;
    }
};

struct MaterialSwapArray;

class TBO_InstanceData
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual const MaterialSwapArray* GetMaterialSwaps() const;
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual float GetColorRemappingIndex() const;
};

struct MaterialSwapManager
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void RestoreDefaultMaterials(NiAVObject* ap3D);
};

extern MaterialSwapManager* IRendererResourceManager_pInstance;

struct SwapMaterialsFunctor
{
    NiAVObject* ap3D;
    float fBaseColorRemap;
    float fOverrideColorRemap;
    BSTextureDB::QueuedHandles* apRequestOnlyTask;
};

void BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ForEach_lambda_56e6984b(const MaterialSwapArray* apSwaps, const SwapMaterialsFunctor& arFunctor);

class BGSModelMaterialSwap
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;

    static void Apply(NiAVObject* ap3D, const BGSMaterialSwap* apSwap, float afBaseColorRemap, float afOverrideColorRemap, BSTextureDB::QueuedHandles* apRequestOnlyTask);
    static void SwapMaterials(NiAVObject* ap3D, const BGSModelMaterialSwap* apBaseSwap, const BGSMaterialSwap* apOverrideSwap, const TBO_InstanceData* apInstData, BSTextureDB::QueuedHandles* apRequestOnlyTask);
};

// src: PC_PDB_2019 0x140053080
void BGSModelMaterialSwap::SwapMaterials(
    NiAVObject* ap3D,
    const BGSModelMaterialSwap* apBaseSwap,
    const BGSMaterialSwap* apOverrideSwap,
    const TBO_InstanceData* apInstData,
    BSTextureDB::QueuedHandles* apRequestOnlyTask)
{
    if (!ap3D)
        return;

    float fOverrideColorRemap = real_7f7fffff;
    float fBaseColorRemap = apBaseSwap ? apBaseSwap->fColorRemappingIndex : fOverrideColorRemap;

    if (apInstData)
        fOverrideColorRemap = apInstData->GetColorRemappingIndex();

    const BGSMaterialSwap* pSwap = apOverrideSwap;
    if (!pSwap && apBaseSwap)
        pSwap = apBaseSwap->pSwapForm;

    if (!pSwap && !ap3D->GetAppCulledOrFlag() && ap3D->IsNode() && !apRequestOnlyTask)
        IRendererResourceManager_pInstance->RestoreDefaultMaterials(ap3D);

    BGSModelMaterialSwap::Apply(ap3D, pSwap, fBaseColorRemap, fOverrideColorRemap, apRequestOnlyTask);

    if (apInstData)
    {
        const MaterialSwapArray* pSwaps = apInstData->GetMaterialSwaps();
        if (pSwaps)
        {
            SwapMaterialsFunctor functor;
            functor.fBaseColorRemap = fBaseColorRemap;
            functor.fOverrideColorRemap = fOverrideColorRemap;
            functor.ap3D = ap3D;
            functor.apRequestOnlyTask = apRequestOnlyTask;
            BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ForEach_lambda_56e6984b(pSwaps, functor);
        }
    }
}
}   // namespace ns_BGSModelMaterialSwap_SwapMaterials_BGSModelMaterialSwap

// @f4 0x140053240
namespace ns_BGSModelMaterialSwap_CountMaterials {
struct CountVisitContext { uint32_t* count; };
extern void BSVisit_TraverseScenegraphGeometries_lambda_1124bcae(void* source, CountVisitContext* context);

// src: reasoned name; accumulates the count produced by the source visitor.
uint32_t CountVisitedObjects(void* source)
{
    uint32_t count = 0;
    CountVisitContext context = { &count };
    BSVisit_TraverseScenegraphGeometries_lambda_1124bcae(source, &context);
    return count;
}
}   // namespace ns_BGSModelMaterialSwap_CountMaterials

// @f4 0x140053740
namespace ns_lambda_56e6984b_operator_call {
struct FloatOperationContext {
    void* target;
    float firstValue;
    float secondValue;
    void* state;
};
extern void BGSModelMaterialSwap_Apply(void* target, const void* object, float firstValue, float secondValue, void* state);

// src: reasoned name; applies the stored floating-point values to a present object.
int ApplyObjectFloatValues(FloatOperationContext* context, const void* object)
{
    if (object)
        BGSModelMaterialSwap_Apply(context->target, object, context->firstValue, context->secondValue, context->state);
    return 1;
}
}   // namespace ns_lambda_56e6984b_operator_call

// @f4 0x140053790
namespace ns_lambda_1124bcae_operator_call {
// lambda_1124bcae_operator_call: counts objects whose runtime type derives from one of two classes
// and that pass a check on their member at +0x10.

class NiRTTI
{
public:
	const char* name;
	const NiRTTI* baseRTTI;
};

extern NiRTTI BSLightingShaderProperty_ms_RTTI;
extern NiRTTI BSEffectShaderProperty_ms_RTTI;

class NiObject
{
public:
	virtual ~NiObject();
	virtual void DeleteThis();
	virtual const NiRTTI* GetRTTI() const;

	bool IsKindOf(const NiRTTI* a_rtti) const
	{
		for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->baseRTTI) {
			if (rtti == a_rtti)
				return true;
		}
		return false;
	}

	uint8_t pad08[8];
	uint8_t state[8];
};

int32_t BSFixedString_QLength(void* state);

struct CountTarget
{
	uint8_t pad00[0x138];
	NiObject* object;
};

struct KindCounter
{
	uint32_t* count;

	int32_t lambda_1124bcae_operator_call(CountTarget* a_target);
};

int32_t KindCounter::lambda_1124bcae_operator_call(CountTarget* a_target)
{
	NiObject* object = a_target->object;
	if (object && (object->IsKindOf(&BSLightingShaderProperty_ms_RTTI) || object->IsKindOf(&BSEffectShaderProperty_ms_RTTI))) {
		if (BSFixedString_QLength(object->state))
			++*count;
	}
	return 0;
}
}   // namespace ns_lambda_1124bcae_operator_call

// @f4 0x140053840
namespace ns_lambda_684d543f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_684d543f_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_684d543f_operator_call

// @f4 0x1400538c0
namespace ns_lambda_d3f6a713_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d3f6a713_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_d3f6a713_operator_call

// @f4 0x140053950
namespace ns_lambda_464b474c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_464b474c_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_464b474c_operator_call

// @f4 0x140053970
namespace ns_lambda_464b474c_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_464b474c_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_464b474c_helper_func_cdecl

// @f4 0x1400539c0
namespace ns_lambda_d1d776fa_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1d776fa_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_d1d776fa_operator_call

// @f4 0x140053a10
namespace ns_lambda_d1d776fa_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1d776fa_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_d1d776fa_helper_func_cdecl

// @f4 0x140053a70
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ForEach_lambda_56e6984b {
struct BGSMaterialSwap;

struct SwapArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct SwapFunctor {
    void* target;
    float scaleA;
    float scaleB;
    void* extra;
};

struct SwapVisitContext {
    float* scaleB;
    BGSMaterialSwap** swap;
    void** extra;
    void** target;
    float* scaleA;
};

void BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(void* target, SwapVisitContext* context);

// addr: 0x140053a70
// src: PC_PDB_2019 0x140053a70
// src: public symbol name, PC_PDB_2019 0x140053a70
uint32_t BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ForEach_lambda_56e6984b(SwapArray* array, const SwapFunctor& functor)
{
    BGSMaterialSwap** it = 0;
    if (array->size)
        it = static_cast<BGSMaterialSwap**>(array->data);
    BGSMaterialSwap** end = 0;
    if (array->size)
        end = static_cast<BGSMaterialSwap**>(array->data) + array->size;
    for (; it != end; ++it) {
        BGSMaterialSwap* item = *it;
        if (item) {
            void* extra = functor.extra;
            float scaleB = functor.scaleB;
            float scaleA = functor.scaleA;
            BGSMaterialSwap* swap = item;
            void* target = functor.target;
            if (target) {
                SwapVisitContext context;
                context.scaleB = &scaleB;
                context.swap = &swap;
                context.extra = &extra;
                context.target = &target;
                context.scaleA = &scaleA;
                BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(target, &context);
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ForEach_lambda_56e6984b

// @f4 0x140053b70
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED")
namespace ns_TESForm_InitItemTT_BGSMaterialSwap_u_int_TESForm {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED
#define F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED
class BGSMaterialSwap : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSMaterialSwap_u_int_TESForm(FormReference<BGSMaterialSwap>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSMaterialSwap*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSMaterialSwap_u_int_TESForm
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED")

// @f4 0x140053bf0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_1124bcae {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_1124bcae_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_1124bcae(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_1124bcae_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_1124bcae(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_1124bcae

// @f4 0x140053cb0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_c3b424f4_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_c3b424f4_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4

// @f4 0x140053dc0
namespace ns_BSResource_RHandleType_dtor_BGSModelMaterialSwap {
class BSShaderData;

namespace BSMaterialDB {
struct DBTraits;
}

namespace BSResource {

struct EntryBase {
    uint64_t unk00;
};

template <class TData, class TArgs>
class Entry : public EntryBase {
};

template <class TEntry>
class EntryQueue {
public:
    void Push(TEntry* apEntry);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

template <class TTraits>
class EntryDB;

template <class TTraits, class TDB>
class EntryDBTraits {
public:
    struct CArgs;
};

class EntryDBBaseUtil {
public:
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

struct Block256 {
    uint64_t w00, w08, w10, w18, w20, w28, w30, w38;
    uint64_t w40, w48, w50, w58, w60, w68, w70, w78;
    uint64_t w80, w88, w90, w98, wA0, wA8, wB0, wB8;
    uint64_t wC0, wC8, wD0, wD8, wE0, wE8, wF0, wF8;
};

struct Block4K {
    Block256 b[16];
};

struct Block64K {
    Block4K b[16];
};

template <class TTraits>
class EntryDB {
public:
    typedef Entry<BSShaderData*, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs> EntryType;

    EntryQueue<EntryType>& GetReleaseQueue(const uint32_t& arIndex) {
        return releaseQueues[arIndex & 31];
    }

    Block64K bucketPages[16];
    Block256 headerPages[7];
    EntryQueue<EntryType> releaseQueues[32];
    uint32_t currentQueue;
};

template <class TEntry, class TDB>
class RHandleType {
public:
    ~RHandleType();

    TEntry* pEntry;
};

} // namespace BSResource

typedef BSResource::EntryDB<BSMaterialDB::DBTraits> MaterialEntryDB;
extern MaterialEntryDB* BSTSingletonSDMBase_pinstanceS_16;

typedef BSResource::Entry<
    BSShaderData*,
    BSResource::EntryDBTraits<BSMaterialDB::DBTraits, MaterialEntryDB>::CArgs>
    MaterialEntry;

// src: PC_PDB_2019 0x140053dc0
BSResource::RHandleType<MaterialEntry, MaterialEntryDB>::~RHandleType() {
    MaterialEntry* pEntryLocal = pEntry;
    if (pEntryLocal) {
        MaterialEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_16;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntryLocal)) {
            uint32_t idx = pDB->currentQueue + 31u;
            const uint32_t* pIdx = &idx;
            pDB->releaseQueues[*pIdx & 31u].Push(pEntryLocal);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BGSModelMaterialSwap

// @f4 0x140053ea0
namespace ns_TESForm_DefaultFormIDResolver_BGSMaterialSwap_operator_call {
class BGSMaterialSwap : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSMaterialSwap; looks up a form and checks the requested type.
BGSMaterialSwap* LookupMaterialSwap(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSMaterialSwap*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSMaterialSwap_operator_call

// @f4 0x140053ed0
namespace ns_BGSModelMaterialSwap_scalar_deleting_dtor {
class BGSModelMaterialSwap {
public:
    void* BGSModelMaterialSwap_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSModelMaterialSwap_dtor(void* object);

void* BGSModelMaterialSwap::BGSModelMaterialSwap_scalar_deleting_dtor(unsigned int flags)
{
    BGSModelMaterialSwap_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSModelMaterialSwap_scalar_deleting_dtor

// @f4 0x140053f30
namespace ns_BSstristr_BGSModelMaterialSwap {
// src: PC_PDB_2019 0x140053f30

const char* BSstristr(const char* apString1, const char* apString2)
{
    int iLength = (int)strlen(apString1);
    int iSubLength = (int)strlen(apString2);
    for (int i = 0; i < iLength - iSubLength + 1; ++i)
    {
        int j = 0;
        while (j < iSubLength && tolower(apString1[i + j]) == tolower(apString2[j]))
            ++j;
        if (j == iSubLength)
            return &apString1[i];
    }
    return nullptr;
}
}   // namespace ns_BSstristr_BGSModelMaterialSwap

// @f4 0x1429a28f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap

// @f4 0x1429a2900
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap_2

// @f4 0x1429a2910
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSModelMaterialSwap {
extern unsigned char EmptyIdentifierSC_BGSModelMaterialSwap[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSModelMaterialSwap()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSModelMaterialSwap, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSModelMaterialSwap

// @f4 0x142b52870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap

// @f4 0x142b52880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSModelMaterialSwap_2
