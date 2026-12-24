// Functions of game/ai/animation/BGSAnimationSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x140f93170
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern "C" const __m128 DirectX_g_XMMask3;  // Mask for the three translation components.

class NiMatrix3
{
public:
    float entry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 rotate;
    float translate[3];
    float scale;
};

class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& rotation);

    float w;
    float x;
    float y;
    float z;
};

class TESObjectREFR
{
public:
    enum FormType : unsigned char { kActor = 0x41 };

    struct VirtualFunctions
    {
        void (*precedingSlots[0x490 / sizeof(void*)])();
        void (*getPhysicsTransform)(const TESObjectREFR*, NiTransform&);
    };

    const VirtualFunctions* vtable;
    unsigned char precedingFormFields[0x12];
    FormType formType;
};

class Actor : public TESObjectREFR
{
public:
    void GetActorTransform(NiTransform& transform) const;
};

class BShkbAnimationGraph
{
public:
    unsigned char graphState[0x380];
    const TESObjectREFR* holder;
};

class hkbBehaviorGraph
{
public:
    unsigned char generatorState[0x30];
    BShkbAnimationGraph* m_userData;
};

class hkbGeneratorOutput
{
public:
    struct Tracks
    {
        unsigned char header[0x14];
        short m_worldFromModelOffset;
    };

    const hkQsTransformf& getWorldFromModel() const
    {
        return *reinterpret_cast<const hkQsTransformf*>(
            reinterpret_cast<const char*>(m_tracks) + m_tracks->m_worldFromModelOffset);
    }

    Tracks* m_tracks;
};

class hkbCharacter
{
public:
    unsigned char characterState[0x30];
    hkbGeneratorOutput* m_generatorOutput;
    unsigned char animationState[0x48];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

namespace BGSAnimationSystemUtils
{
// src: PC_PDB_2019 0x140f93170
void TransformCharacterWorldSpacePoseToWorldSpace(const hkbContext& context, hkQsTransformf* pose, unsigned int boneCount)
{
    if (!context.m_character) {
        return;
    }
    const hkbBehaviorGraph* behavior = context.m_behavior ? context.m_behavior : context.m_character->m_behaviorGraph;
    if (!behavior) {
        return;
    }
    const BShkbAnimationGraph* graph = behavior->m_userData;
    if (!graph) {
        return;
    }
    const TESObjectREFR* holder = graph->holder;
    if (!holder) {
        return;
    }

    hkQsTransformf worldFromReference;
    {
        __declspec(align(16)) NiTransform referenceTransform;
        referenceTransform.scale = 1.0f;
        const Actor* actor = holder->formType == TESObjectREFR::kActor ? static_cast<const Actor*>(holder) : nullptr;
        if (actor) {
            actor->GetActorTransform(referenceTransform);
        } else {
            holder->vtable->getPhysicsTransform(holder, referenceTransform);
        }

        NiQuaternion referenceRotation;
        referenceRotation.FromRotation(referenceTransform.rotate);
        worldFromReference.m_rotation.m_vec(0) = referenceRotation.x;
        worldFromReference.m_rotation.m_vec(1) = referenceRotation.y;
        worldFromReference.m_rotation.m_vec(2) = referenceRotation.z;
        worldFromReference.m_rotation.m_vec(3) = referenceRotation.w;
        worldFromReference.m_rotation.normalize();
        hkVector4f translationAndScale;
        translationAndScale.load<4>(referenceTransform.translate);
        worldFromReference.m_translation.m_quad = _mm_and_ps(DirectX_g_XMMask3, translationAndScale.m_quad);
        worldFromReference.m_scale.setAll(translationAndScale.getComponent<3>());
    }

    const hkQsTransformf& characterWorldFromModel = context.m_character->m_generatorOutput->getWorldFromModel();
    for (unsigned int bone = 0; bone < boneCount; ++bone) {
        pose[bone].setMulInverseMul(characterWorldFromModel, pose[bone]);
        pose[bone].setMul(worldFromReference, pose[bone]);
    }
}
}
}   // namespace ns_BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140f93610
namespace ns_lambda_27d4e7fb_operator_call {
struct TaskContext;
struct TaskOwner;
struct TaskQueue;
struct TaskEntry;
struct TaskPayload;

TaskOwner* BShkbAnimationGraph_GetProjectNameImpl(TaskContext* context);
void BSFixedString_operator_assign_BSFixedString(TaskEntry* entry, TaskOwner* owner);
void BShkbUtils_GetActiveDynamicIdlesForCharacter(TaskQueue* queue, TaskPayload* payload);

struct TaskContext
{
    struct
    {
        void* owner;
        void* state;
    } taskSlots[28];
    void* queueOwner;
    TaskQueue* queueHead;
};

struct TaskCallback
{
    TaskEntry* entry;
    TaskPayload* payload;

    int lambda_27d4e7fb_operator_call(TaskContext* context);
};

int TaskCallback::lambda_27d4e7fb_operator_call(TaskContext* context)
{
    TaskOwner* owner = BShkbAnimationGraph_GetProjectNameImpl(context);
    BSFixedString_operator_assign_BSFixedString(entry, owner);
    BShkbUtils_GetActiveDynamicIdlesForCharacter(reinterpret_cast<TaskQueue*>(&context->queueHead), payload);
    return 0;
}
}   // namespace ns_lambda_27d4e7fb_operator_call

// @f4 0x140f93680
namespace ns_lambda_c2acaa92_operator_call {
class ScrapHeap;
struct BSTObjectArenaScrapAlloc { ScrapHeap *pScrapHeap; };

template<class T, class Allocator, unsigned PageSize>
class BSTObjectArena : private Allocator {
    struct Page { T entries[PageSize]; Page *pNext; };
    Page *pHead, **ppNext, *pTail, *pFree;
    T *pEnd, *pBegin;
    unsigned uiSize;

public:
    struct const_iterator {
        const T *pPos;
        const Page *pPage;
        const_iterator(const T *pos, const Page *page) : pPos(pos), pPage(page) {}
        const_iterator(const const_iterator &other) : pPos(other.pPos), pPage(other.pPage) {}
        const T &operator*() const { return *pPos; }
        bool operator!=(const const_iterator &other) const { return pPos != other.pPos; }
        const_iterator &operator++() {
            ++pPos;
            if (pPos >= pPage->entries + PageSize) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->entries;
            }
            return *this;
        }
    };

    const_iterator end() const {
        const T *pos = pEnd;
        if (pTail && pos >= pTail->entries + PageSize && pTail->pNext)
            pos = pTail->pNext->entries;
        return const_iterator(pos, 0);
    }
    const_iterator begin() const {
        return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
    }
};

class BShkbAnimationGraph;
class AnimationFileManagerSingleton;
extern BSFixedString const &BShkbAnimationGraph_GetProjectNameImpl(BShkbAnimationGraph const *self);
extern bool AnimationFileManagerSingleton_LoadSavedIdle(AnimationFileManagerSingleton const *self, BSFixedString const &arAnimationFilename,
                   unsigned __int64 auiAnimationGraph);
extern AnimationFileManagerSingleton *BSTSingletonSDMBase_pinstanceS_89;

struct LoadSavedIdleCaptures {
    const BSFixedString &arProjectNameC;
    const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arSavedIdleFilenameAC;
};

// The closure arrives as the first argument and the animation graph as the second.
// src: PC_PDB_2019 0x140f93680
int lambda_c2acaa92_operator_call(const LoadSavedIdleCaptures *captures, const BShkbAnimationGraph &arhkbAnimationGraphC) {
    int result = 1;
    if (BShkbAnimationGraph_GetProjectNameImpl(&arhkbAnimationGraphC).pData == captures->arProjectNameC.pData) {
        for (const BSFixedString &filename : captures->arSavedIdleFilenameAC)
            AnimationFileManagerSingleton_LoadSavedIdle(BSTSingletonSDMBase_pinstanceS_89, filename, reinterpret_cast<unsigned __int64>(&arhkbAnimationGraphC));
        result = 0;
    }
    return result;
}
}   // namespace ns_lambda_c2acaa92_operator_call

// @f4 0x140f93bf0
namespace ns_GetAnimationEventForAction {
extern const void* const TESActionData_vftable[];
extern const void* const BGSActionData_vftable[];

union DelayBits {
    float value;
    uint32_t bits;
};

struct ActionString {
    void* unk00;
};

struct ActionData {
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ActionString unk28;
    ActionString unk30;
    uint32_t unk38;
    __m128i unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
};

struct ActionTable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* firstItem;
};

ActionTable* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void* context, int32_t* indexPtr, void* target);
void ActionInput_ctor(ActionData* action, int32_t mode, void* context, void* element, uint64_t handle, uint32_t delayBits);
void BSFixedString_ctor_void(ActionString* str);
bool ActionInterpreter_InterpretAction(ActionData* action);
void BSFixedString_operator_assign_BSFixedString(void* target, ActionString* str);
void BSFixedString_dtor(ActionString* str);
void ActionInput_dtor(ActionData* action);

bool GetAnimationEventForAction(void* context, int32_t* indexPtr, void* target)
{
    int32_t index = *indexPtr;
    ActionTable* table = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(context, indexPtr, target);
    void* element = (&table->firstItem)[index];

    DelayBits delay;
    delay.value = 0.0f;
    ActionData action;
    ActionInput_ctor(&action, 2, context, element, 0, delay.bits);
    BSFixedString_ctor_void(&action.unk28);
    BSFixedString_ctor_void(&action.unk30);

    action.unk40 = _mm_castps_si128(_mm_setzero_ps());
    action.vtable = TESActionData_vftable;
    action.unk38 = 0;
    action.unk50 = 0;
    action.unk58 = 0;

    bool result = ActionInterpreter_InterpretAction(&action);
    BSFixedString_operator_assign_BSFixedString(target, &action.unk28);

    action.vtable = BGSActionData_vftable;
    BSFixedString_dtor(&action.unk30);
    BSFixedString_dtor(&action.unk28);
    ActionInput_dtor(&action);
    return result;
}
}   // namespace ns_GetAnimationEventForAction

// @f4 0x140f93d30
namespace ns_lambda_c2df9635_operator_call {
// Array block with room for N bytes of items inside the object; bit 31 of the capacity word marks the local buffer.
// src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void* heapData;
        char localData[N];
    };  // 0x08

    uint32_t Capacity() const { return capacityAndFlags & 0x7fffffff; }
    void* Data() { return (capacityAndFlags & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

namespace BSContainer
{
    // Whether a container walk goes on.  src: RTTI
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

struct ObjectHandle
{
    void* value;
};

// BSTSmallArray<ObjectHandle, 16>.
struct HandleArray : BSTSmallArrayHeapAllocator<16>, BSTArrayBase
{
    // push_back: grows the array by one slot and stores the handle in it.
    void PushBack(const ObjectHandle& handle)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > allocator(this);
        uint32_t index = AddUninitialized(allocator, Capacity(), sizeof(ObjectHandle));
        if (index != (uint32_t)-1)
            new (&static_cast<ObjectHandle*>(Data())[index]) ObjectHandle(handle);
    }
};

struct TypeInfo
{
    uint8_t unk00[0x14];
    uint32_t typeID;  // 0x14
};

struct ResourceObject
{
    uint8_t unk000[0x3a0];
    void* resource;  // 0x3a0
};

struct ResourceOwner
{
    uint8_t unk00[0x50];
    uint8_t data[8];  // 0x50
};

struct ResourceManager;

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_12;

void SubgraphIdentifier_ctor_void(ObjectHandle* handle, ResourceObject* object);
bool BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(ResourceManager* manager, uint32_t typeID, void* context, void* ownerData, void* arg4, bool flag,
                   ObjectHandle* handle, void* arg7, void* arg8);

// Visitor state: what each object is checked against and where matches are collected.
struct ResourceCollector
{
    TypeInfo** type;        // 0x00
    void* context;          // 0x08
    ResourceOwner* owner;   // 0x10
    void* arg18;            // 0x18
    bool* visited;          // 0x20
    void* arg28;            // 0x28
    void* arg30;            // 0x30
    HandleArray* matches;   // 0x38

    BSContainer::ForEachResult lambda_c2df9635_operator_call(ResourceObject* object);
};

// Collects the object's handle when it has a resource the manager accepts; marks the visit and goes on.
BSContainer::ForEachResult ResourceCollector::lambda_c2df9635_operator_call(ResourceObject* object)
{
    ObjectHandle handle;
    SubgraphIdentifier_ctor_void(&handle, object);
    if (object->resource) {
        void* ownerData = owner ? owner->data : 0;
        uint32_t typeID = (*type)->typeID;
        if (BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(BSTSingletonSDMBase_pinstanceS_12, typeID, context, ownerData, arg18, *visited, &handle, arg28, arg30))
            matches->PushBack(handle);
    }
    *visited = true;
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_c2df9635_operator_call

// @f4 0x140f93e30
namespace ns_StripPrefix {
// src: PC_PDB_2019 0x140f93e30

struct BSFixedString
{
    void* pData;

    uint32_t QLength() const;
    const char* QString() const;
};

const char* BSstristr_BGSModelMaterialSwap(const char* string, const char* search);

extern const char string_2[];

struct BSStaticString260
{
    char buffer[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStaticString260() : pString(0), sLen(0), sMaxLen(0) {}

    const char* c_str() const { return pString ? pString : string_2; }
    uint32_t GetLength() const { return sLen == 0xffff ? static_cast<uint32_t>(strlen(pString)) : sLen; }

    bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(const char* string, size_t maxLength);
};

void StripPrefix_BSStaticStringT_260_BSFixedString(BSStaticString260& arFilePathString, const BSFixedString& arPrefixC)
{
    BSStaticString260 snewKeyword;
    const char* empty = string_2;
    if ((arPrefixC.QLength()) && (arFilePathString.GetLength() > arPrefixC.QLength())) {
            const char* prefix = arPrefixC.QString();
            const char* found = BSstristr_BGSModelMaterialSwap(arFilePathString.c_str(), prefix);
            if (found)
            {
                const char* path = arFilePathString.c_str();
                snewKeyword.BSStringT_char_260_FixedLengthMemoryManagementPol_Set(
                    path + (found - arFilePathString.c_str()) + arPrefixC.QLength(), 0);
            }
        }
    if (snewKeyword.GetLength())
        arFilePathString.BSStringT_char_260_FixedLengthMemoryManagementPol_Set(snewKeyword.c_str(), 0);
    (void)empty;
}
}   // namespace ns_StripPrefix

// @f4 0x140f980d0
namespace ns_BSStaticStringT_260_operator_add_assign_BSStaticStringT_260 {
uint64_t BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(uint64_t, uint64_t);

extern unsigned char string_2[];

uint64_t BSStaticStringT_260_operator_add_assign_BSStaticStringT_260(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x108);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(arg1, (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(string_2));
    return arg1;
}
}   // namespace ns_BSStaticStringT_260_operator_add_assign_BSStaticStringT_260

// @f4 0x140f98120
namespace ns_BSTObjectDictionary_scalar_deleting_dtor_BGSAnimationSystemUtils {
extern "C" void BSTScatterTableBase_KillTable_BGSAnimationSystemUtils(void* self, void* param, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* self, void* param);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* PreloadResponsesInitializationPolicy_vftable;
extern "C" void* ResponseDefinitionMissPolicy_vftable;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_294;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint8_t BSTScatterTableKernel_NoOpFunctor_BGSAnimationSystemUtils;

struct BSTObjectDictionary_scalar_deleting_dtor_BGSAnimationSystemUtils_Struct
{
    void* vtable0;
    void* vtable8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" BSTObjectDictionary_scalar_deleting_dtor_BGSAnimationSystemUtils_Struct* BSTObjectDictionary_scalar_deleting_dtor_BGSAnimationSystemUtils(BSTObjectDictionary_scalar_deleting_dtor_BGSAnimationSystemUtils_Struct* self, uint32_t flags)
{
    BSTScatterTableBase_KillTable_BGSAnimationSystemUtils(reinterpret_cast<uint8_t*>(self) + 0x20, &BSTScatterTableKernel_NoOpFunctor_BGSAnimationSystemUtils, 1);
    self->vtable8 = &PreloadResponsesInitializationPolicy_vftable;
    self->vtable0 = &ResponseDefinitionMissPolicy_vftable;
    BSTSingletonSDMBase_pinstanceS_294 = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTObjectDictionary_scalar_deleting_dtor_BGSAnimationSystemUtils

// @f4 0x140f981b0
namespace ns_BSTObjectDictionary_scalar_deleting_dtor_BGSAnimationSystemUtils_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char HandlerCreationMissPolicy_vftable[];
extern unsigned char NoInitializationPolicy_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_297;
void* BSTScatterTableBase_KillTable_ActorEventSystem_2(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor_ActorEventSystem_2();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSTObjectDictionary_scalar_deleting_dtor_BGSAnimationSystemUtils_2(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_KillTable_ActorEventSystem_2(&apArg1->m20, BSTScatterTableKernel_NoOpFunctor_ActorEventSystem_2, 1);
    apArg1->m8 = NoInitializationPolicy_vftable;
    apArg1->m0 = HandlerCreationMissPolicy_vftable;
    BSTSingletonSDMBase_pinstanceS_297 = 0;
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
}   // namespace ns_BSTObjectDictionary_scalar_deleting_dtor_BGSAnimationSystemUtils_2

// @f4 0x140f98240
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAnimationSystemUtils {
// A reference-counted object whose first vtable slot releases it.  src: reasoned name
struct IRefCounted {
    virtual void Release(int32_t mode) = 0;
    long refCount;      // 0x08
};

// The head of the owning object.  src: reasoned name
struct RefHolder {
    void* field00;         // 0x00
    IRefCounted* ref;      // 0x08
    void* field10;         // 0x10
};

extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern int32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* heapLock, int32_t* heapState);
extern "C" void MemoryManager_Deallocate(void* heapLock, void* block, int32_t mode);
extern "C" void BSFixedString_dtor(void* object);

// Scalar deleting destructor: drop the reference, destroy the base and free the
// object through the engine heap when the deleting flag is set.  src: reasoned name
RefHolder* RefHolder_dtor(RefHolder* holder, int32_t flags)
{
    holder->field10 = 0;
    IRefCounted* ref = holder->ref;
    if (ref != 0) {
        if (_InterlockedDecrement(&ref->refCount) == 0)
            ref->Release(1);
    }
    BSFixedString_dtor(holder);
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, holder, 0);
    }
    return holder;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAnimationSystemUtils

// @f4 0x140f982c0
namespace ns_HandlerCreationMissPolicy_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

struct BSTSmartPointerIntrusiveRefCount;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, class T1> class HandlerCreationMissPolicy;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AV?$HandlerCreationMissPolicy@V?$BSTSmartPointer@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@UBSTSmartPointerIntrusiveRefCount@@@@VBSFixedString@@@@)
template <>
class HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString> {
public:
    virtual ~HandlerCreationMissPolicy() {}
};

// src: RTTI (slot 0 of HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>* object, unsigned int flags)
{
    object->HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~HandlerCreationMissPolicy();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HandlerCreationMissPolicy_scalar_deleting_dtor

// @f4 0x140f98310
namespace ns_NoInitializationPolicy_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

struct BSTSmartPointerIntrusiveRefCount;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, class T1> class IHandlerFunctor;

template <class T0, class T1> class NoInitializationPolicy;

// src: RTTI (.?AV?$NoInitializationPolicy@V?$BSTSmartPointer@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@UBSTSmartPointerIntrusiveRefCount@@@@VBSFixedString@@@@)
template <>
class NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString> {
public:
    virtual ~NoInitializationPolicy() {}
};

// src: RTTI (slot 0 of NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>* object, unsigned int flags)
{
    object->NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~NoInitializationPolicy();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NoInitializationPolicy_scalar_deleting_dtor

// @f4 0x140f98360
namespace ns_PreloadResponsesInitializationPolicy_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

struct BSTSmartPointerIntrusiveRefCount;

class DoNothingUnhandledPolicy;

template <class T0, class T1, class T2, class T3> class BSResponse;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, class T1> class PreloadResponsesInitializationPolicy;

// src: RTTI (.?AV?$PreloadResponsesInitializationPolicy@V?$BSTSmartPointer@V?$BSResponse@VBSFixedString@@VActor@@V1@VDoNothingUnhandledPolicy@@@@UBSTSmartPointerIntrusiveRefCount@@@@VBSFixedString@@@@)
template <>
class PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString> {
public:
    virtual ~PreloadResponsesInitializationPolicy() {}
};

// src: RTTI (slot 0 of PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>* object, unsigned int flags)
{
    object->PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~PreloadResponsesInitializationPolicy();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PreloadResponsesInitializationPolicy_scalar_deleting_dtor

// @f4 0x140f983b0
namespace ns_ResponseDefinitionMissPolicy_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

struct BSTSmartPointerIntrusiveRefCount;

class DoNothingUnhandledPolicy;

template <class T0, class T1, class T2, class T3> class BSResponse;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, class T1> class ResponseDefinitionMissPolicy;

// src: RTTI (.?AV?$ResponseDefinitionMissPolicy@V?$BSTSmartPointer@V?$BSResponse@VBSFixedString@@VActor@@V1@VDoNothingUnhandledPolicy@@@@UBSTSmartPointerIntrusiveRefCount@@@@VBSFixedString@@@@)
template <>
class ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString> {
public:
    virtual ~ResponseDefinitionMissPolicy() {}
};

// src: RTTI (slot 0 of ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>* object, unsigned int flags)
{
    object->ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~ResponseDefinitionMissPolicy();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ResponseDefinitionMissPolicy_scalar_deleting_dtor

// @f4 0x140f98400
namespace ns_AnimationGraph_scalar_deleting_dtor {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void AnimationGraph_dtor(void* object);
extern void MemoryManager_UpdateInitState(void*, unsigned int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
// src: reasoned name; destructor clears a singleton and optionally frees its allocation.
void* DeleteSingletonOwner(void* object, unsigned int flags)
{
    AnimationGraph_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AnimationGraph_scalar_deleting_dtor

// @f4 0x140f98460
namespace ns_BSRagdollDriverInterface_scalar_deleting_dtor {
struct MemoryManager;

struct RagdollDriver
{
    const void* vtable;
};

extern const void* BSRagdollDriverInterface_vftable[];
extern RagdollDriver* BSTSingletonSDMBase_pinstanceS_300;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSIRagdollDriverSingleton_dtor(RagdollDriver* driver);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

RagdollDriver* BSRagdollDriverInterface_scalar_deleting_dtor(RagdollDriver* driver, uint32_t deleteFlags)
{
    driver->vtable = BSRagdollDriverInterface_vftable;
    BSTSingletonSDMBase_pinstanceS_300 = 0;
    BSIRagdollDriverSingleton_dtor(driver);

    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, driver, false);
    }
    return driver;
}
}   // namespace ns_BSRagdollDriverInterface_scalar_deleting_dtor

// @f4 0x140f984d0
namespace ns_BSTObjectArena_Add_BGSAnimationSystemUtils {
extern "C" void* BSTObjectArena_Reserve_BGSAnimationSystemUtils(void* self);
extern "C" void BSFixedString_ctor_BSFixedString(void* dst, void* src);

struct Cls {
    uint8_t unk00[0x30];
    uint32_t count;
};

struct Node {
    uint8_t unk00[8];
    uint8_t flag08;
    uint8_t unk09[7];
    void* ptr10;
};

extern "C" uint32_t BSTObjectArena_Add_BGSAnimationSystemUtils(Cls* self, Node* src)
{
    Node* node = static_cast<Node*>(BSTObjectArena_Reserve_BGSAnimationSystemUtils(self));
    if (node != nullptr) {
        BSFixedString_ctor_BSFixedString(node, src);
        node->flag08 = src->flag08;
        node->ptr10 = src->ptr10;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSAnimationSystemUtils

// @f4 0x140f98530
namespace ns_BSTObjectArena_Add_BGSAnimationSystemUtils_2 {
uint64_t BSTObjectArena_Reserve_BGSAnimationSystemUtils_2();
uint64_t BSFixedString_ctor_BSFixedString_2(uint64_t, uint64_t);

uint32_t BSTObjectArena_Add_BGSAnimationSystemUtils_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_BGSAnimationSystemUtils_2();
    if (!(callResult1 == 0)) {
        BSFixedString_ctor_BSFixedString_2(callResult1, arg2);
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
        *reinterpret_cast<uint8_t*>(callResult1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = value5;
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value7 - 1);
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value2 - 1);
}
}   // namespace ns_BSTObjectArena_Add_BGSAnimationSystemUtils_2

// @f4 0x140f98590
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Add {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140f985c0
namespace ns_BSTObjectArena_Begin_BGSAnimationSystemUtils {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BGSAnimationSystemUtils

// @f4 0x140f98630
namespace ns_BSTObjectArena_Clear_BGSAnimationSystemUtils {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr str; uint8_t pad[16]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) { curItem->~Item(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BGSAnimationSystemUtils

// @f4 0x140f98780
namespace ns_BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr a; FixedStr b; uint8_t pad[16]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining string-pair items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) { curItem->~Item(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace ns_BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140f988e0
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Clear {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140f98a30
namespace ns_BSTObjectArena_ClearFront_BGSAnimationSystemUtils {
struct BumpPool {
    uint64_t field_0x0;
    uint8_t* blockStart;
    uint64_t field_0x10;
    uint64_t field_0x18;
    uint64_t field_0x20;
    uint64_t field_0x28;
    uint8_t* cursor;
    int32_t nesting;
};

void BSFixedString_dtor(uint8_t* cursor);
void BSTObjectArena_RemoveHeadPage_BGSAnimationSystemUtils(BumpPool* object, bool flag);

void BSTObjectArena_ClearFront_BGSAnimationSystemUtils(BumpPool* object, bool flag)
{
    BSFixedString_dtor(object->cursor);
    object->cursor += 0x18;
    if (object->cursor >= object->blockStart + 0x300) {
        BSTObjectArena_RemoveHeadPage_BGSAnimationSystemUtils(object, flag);
    }
    --object->nesting;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSAnimationSystemUtils

// @f4 0x140f98a80
namespace ns_BSTObjectArena_ClearFront_BGSAnimationSystemUtils_2 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BGSAnimationSystemUtils_2(void* self, uint8_t flag);

struct BSTObjectArena_ClearFront_BGSAnimationSystemUtils_2_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_BGSAnimationSystemUtils_2(BSTObjectArena_ClearFront_BGSAnimationSystemUtils_2_Struct* self, uint8_t flag)
{
    uint64_t* entry = reinterpret_cast<uint64_t*>(self->unk30);
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(entry) + 8);
    BSFixedString_dtor(entry);
    self->unk30 += 0x20;
    if (self->unk30 >= self->unk08 + 0x400) {
        BSTObjectArena_RemoveHeadPage_BGSAnimationSystemUtils_2(self, flag);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSAnimationSystemUtils_2

// @f4 0x140f98ae0
namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x140f98b70
namespace ns_BSTArray_ConstructDefaultItems_BGSAnimationSystemUtils {
void BSFixedString_ctor_void(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructDefaultItems_BGSAnimationSystemUtils(ElementArray* object, uint32_t index, uint32_t count)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor_void(current);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BGSAnimationSystemUtils

// @f4 0x140f98cc0
namespace ns_BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_Create {
extern "C" void BSIRagdollDriverSingleton_ctor(void* self);
extern "C" void* BSRagdollDriverInterface_vftable;
extern "C" void* BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_300;

extern "C" void* BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_Create()
{
    void* obj = &BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
    BSIRagdollDriverSingleton_ctor(obj);
    BSTSingletonSDMBase_pinstanceS_300 = obj;
    BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer = &BSRagdollDriverInterface_vftable;
    return obj;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_Create

// @f4 0x140f98d80
namespace ns_BSTScatterTableKernel_DestructEntry_BGSAnimationSystemUtils {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableKernel_DestructEntry_BGSAnimationSystemUtils(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BGSAnimationSystemUtils

// @f4 0x140f98e60
namespace ns_BSTScatterTableBase_GetAtImpl_BGSAnimationSystemUtils {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct HashEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    HashEntry* next;
};

// The lookup side of the table.  src: reasoned from the target listing
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint16_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BGSAnimationSystemUtils(HashTable* table, uint16_t* key, uint16_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    HashEntry* result = 0;
    HashEntry* entry = 0;
    if (table->entries != 0)
        entry = &table->entries[hash & (table->capacity - 1)];

    if (entry != 0 && entry->next != 0) {
        do {
            if (entry->key == *key) {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry != 0 && entry != table->sentinel);
    }

    bool found = result != 0;
    if (found)
        *out = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSAnimationSystemUtils

// @f4 0x140f98ef0
namespace ns_BSRagdollDriverInterface_GetRagdollBoneIndexImpl {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, static_cast<unsigned short>(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140cfdbd0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class hkbnpRagdollSkeletonRemapData : public hkReferencedObject {
public:
    BSTHashMap<short, short, BSTDefaultScatterTable> RagdollSkeletonRemapper;
};

extern const hkClass hkbnpRagdollSkeletonRemapDataClass_sInstance;

class hknpRagdollData : public hkReferencedObject {
public:
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> unk60;
};

class hkbRagdollInterface;

class hkbnpRagdollInterface {
public:
    hknpRagdollData* getRagdollData() const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

namespace BSRagdollUtils {
hkbnpRagdollInterface* GetNPRagdollInterface(hkbRagdollInterface* apInterface);
}

class hkbCharacter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    hkbRagdollInterface* m_ragdollInterface;
};

class hkbContext {
public:
    hkbCharacter* m_character;
};

namespace {
class BSRagdollDriverInterface {
public:
    virtual short GetRagdollBoneIndexImpl(const hkbContext& arContext, short aBehaviorRagdollBoneIdx);
};
}

// src: PC_PDB_2019 0x140f98ef0
short BSRagdollDriverInterface::GetRagdollBoneIndexImpl(const hkbContext& arContext, short aBehaviorRagdollBoneIdx)
{
    short iindex = aBehaviorRagdollBoneIdx;
    hkbRagdollInterface* pinterface = arContext.m_character->m_ragdollInterface;
    hkbnpRagdollInterface* pragdoll = BSRagdollUtils::GetNPRagdollInterface(pinterface);
    if (pragdoll && pragdoll->unk18) {
        hkbnpRagdollSkeletonRemapData* premap = 0;
        const hkArray<hkReferencedObject*, hkContainerHeapAllocator>& objects = pragdoll->getRagdollData()->unk60;
        for (int i = 0; i < objects.getSize() && !premap; ++i) {
            hkReferencedObject* pobject = objects[i];
            if (pobject && pobject->getClassType() == &hkbnpRagdollSkeletonRemapDataClass_sInstance)
                premap = static_cast<hkbnpRagdollSkeletonRemapData*>(objects[i]);
        }
        if (premap)
            premap->RagdollSkeletonRemapper.GetAt(aBehaviorRagdollBoneIdx, iindex);
    }
    return iindex;
}
}   // namespace ns_BSRagdollDriverInterface_GetRagdollBoneIndexImpl
