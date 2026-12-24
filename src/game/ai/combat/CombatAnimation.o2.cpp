// Functions of game/ai/combat/CombatAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"

// @f4 0x140ffa070
namespace ns_CombatAnimation_FindAnimation_void {
void CombatAnimation_FindAnimation_lambda_0dd91ace(__int64, __int64);

void CombatAnimation_FindAnimation_void(__int64 a0)
{
    __int64 v1001;
    {
      __int64 v_lh1;
      v1001 = (__int64)((__int64)&v_lh1);
    }
    CombatAnimation_FindAnimation_lambda_0dd91ace((__int64)((__int64)(a0)), (__int64)(v1001));
    return;
}
}   // namespace ns_CombatAnimation_FindAnimation_void

// @f4 0x140ffa080
namespace ns_CombatAnimation_FindAnimation_float_float_float_float {
struct SearchState;

struct SearchBounds
{
    const float* centerX;
    const float* centerY;
    const float* centerZ;
    const float* radius;
};

bool CombatAnimation_FindAnimation_lambda_a537aee3(SearchState* search, const SearchBounds& bounds);

bool CombatAnimation_FindAnimation_float_float_float_float(SearchState* search, float centerX, float centerY, float centerZ, float radius)
{
    const SearchBounds bounds = { &centerX, &centerY, &centerZ, &radius };
    return CombatAnimation_FindAnimation_lambda_a537aee3(search, bounds);
}
}   // namespace ns_CombatAnimation_FindAnimation_float_float_float_float

// @f4 0x140ffa0d0
namespace ns_CombatAnimation_Execute_Actor_CombatAnimation_ANIM_ActionInput_Data {
struct String {
    void* data;
};

struct ClipData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ScrapAllocator {
    uint32_t capacity;
    uint32_t unk04;
    ClipData* data;
    uint32_t unk10;
    uint32_t unk14;
};

struct Anim {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* reference;
    uint64_t unk20;
    String name1;
    String name2;
    uint32_t flags;
    uint32_t unk3c;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    ScrapAllocator allocator;
    BSTArrayBase arrayBase;
    uint32_t unk7c;
    uint32_t unk80;
};

struct Object2 {
    uint8_t unk00[0x20];
    void* objects[1];
};

extern void* BGSActionData_vftable[];
extern void* TESActionData_vftable[];
extern int32_t pCombatAnimationActionArray[];

void ActionInput_ctor(Anim* self, uint32_t priority, void* actor, void* action, void* target, uint32_t data);
void BSFixedString_ctor_void(String* self);
void BSFixedString_dtor(String* self);
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* self);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* self);
void AnimationSystemUtils_UtilsClipData_dtor(ClipData* self);
Object2* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void ActionInput_dtor(Anim* self);

typedef bool (*ExecuteFn)(Anim* self);

// src: PC_PDB_2019 0x140ffa0d0
bool CombatAnimation_Execute_Actor_CombatAnimation_ANIM_ActionInput_Data(void* apActor, int aeAnim, uint32_t aActionData)
{
    Anim anim;
    ActionInput_ctor(&anim, 2, apActor, 0, 0, aActionData);
    BSFixedString_ctor_void(&anim.name1);
    BSFixedString_ctor_void(&anim.name2);

    __m128 zeroVector = _mm_setzero_ps();
    anim.flags = 0;
    _mm_store_si128((__m128i*)&anim.unk40, _mm_castps_si128(zeroVector));
    _mm_store_si128((__m128i*)&anim.allocator, _mm_castps_si128(zeroVector));
    anim.unk50 = 0;
    anim.unk58 = 0;
    anim.allocator.unk10 = 0;
    anim.vtable = TESActionData_vftable;
    BSTArrayBase_ctor(&anim.arrayBase);

    int32_t index = pCombatAnimationActionArray[aeAnim];
    anim.unk80 = 0;
    Object2* manager = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    anim.reference = manager->objects[index];

    bool executed = ((ExecuteFn)anim.vtable[5])(&anim);

    ClipData* clip = anim.allocator.data;
    if (clip != 0) {
        uint32_t count = anim.arrayBase.size;
        if (count != 0) {
            size_t remaining = count;
            do {
                AnimationSystemUtils_UtilsClipData_dtor(clip);
                ++clip;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(&anim.allocator);
        anim.arrayBase.size = 0;
    }

    BSTArrayBase_dtor(&anim.arrayBase);
    anim.vtable = BGSActionData_vftable;
    BSFixedString_dtor(&anim.name2);
    BSFixedString_dtor(&anim.name1);
    ActionInput_dtor(&anim);
    return executed;
}
}   // namespace ns_CombatAnimation_Execute_Actor_CombatAnimation_ANIM_ActionInput_Data

// @f4 0x140ffa210
namespace ns_CombatAnimation_Execute_Actor_TESObjectREFR_CombatAnimation_ANIM_ActionInput_Data {
// src: PC_PDB_2019 0x140ffa210
// CombatAnimation::Execute (Game/AI/Combat/CombatAnimation.cpp): builds a combat animation for the actor and runs its
// action once.

class TESObjectREFR;
class Actor;
class BGSAction;
class TESForm;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;    // 00
};

// src: PC_PDB_2019 (ActionInput)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_TRY_NOW = 2
    };

    // src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };

    virtual ~ActionInput();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

public:
    TESObjectREFR* pSource;         // 08
    TESObjectREFR* pTarget;         // 10
    BGSAction* pAction;             // 18
    ACTIONPRIORITY ePriority;       // 20
    Data kData;                     // 24
};

// Reasoned: the animation events and sequence an action resolved to, as a second base without a vtable.
class ActionOutput
{
public:
    ActionOutput() : uiResult(0), pSequence(0), pAnimData(0), uiSequenceIndex(0) {}

    BSFixedString strAnimEvent;         // 00
    BSFixedString strTargetAnimEvent;   // 08
    unsigned int uiResult;              // 10
    void* pSequence;                    // 18
    void* pAnimData;                    // 20
    unsigned int uiSequenceIndex;       // 28
};

// src: RTTI (BGSActionData)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) :
        ActionInput(aePriority, apSource, apAction, apTarget, aData)
    {
    }
    virtual ~BGSActionData() {}
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) :
        BGSActionData(aePriority, apSource, apAction, apTarget, aData),
        uiFlags(0)
    {
    }
    virtual ~TESActionData() {}
    virtual bool DoIt();

    unsigned int uiFlags;   // 58
};

// src: PC_PDB_2019 (BGSDefaultObjectManager, reduced)
class BGSDefaultObjectManager
{
public:
    void* unk00[4];                 // 00
    TESForm* pDefaultObjectA[1];    // 20 (one per default object)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 (AnimationSystemUtils::UtilsClipData, 32 bytes)
    struct UtilsClipData
    {
        ~UtilsClipData();

        void* pClip;        // 00
        void* pBinding;     // 08
        void* pAnimation;   // 10
        float fDuration;    // 18
    };
}

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiBufferSize(0) {}
    void Deallocate();

    void* pScrapHeap;           // 00
    void* pBuffer;              // 08
    unsigned int uiBufferSize;  // 10
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);   // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apArray);   // BSTArrayBase::~BSTArrayBase

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    ~BSScrapArray()
    {
        T* pData = static_cast<T*>(pBuffer);
        if (pData)
        {
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i, ++pData)
                pData->~T();
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

extern const int pCombatAnimationActionArray[16];   // default object per CombatAnimation::ANIM

// src: PC_PDB_2019 (CombatAnimation)
class CombatAnimation
{
public:
    enum ANIM
    {
    };

    enum STATE
    {
        STATE_NONE = 0
    };

    __forceinline CombatAnimation(Actor* apActor, TESObjectREFR* apTarget, ANIM aeAnim, ActionInput::Data aActionData) :
        ActionData(ActionInput::ACTIONPRIORITY_TRY_NOW, (TESObjectREFR*)apActor, 0, apTarget, aActionData),
        eState(STATE_NONE)
    {
        const int iDefaultObject = pCombatAnimationActionArray[aeAnim];
        ActionData.pAction = (BGSAction*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pDefaultObjectA[iDefaultObject];
    }

    bool Start() { return ActionData.DoIt(); }

    static bool Execute(Actor* apActor, TESObjectREFR* apTarget, ANIM aeAnim, ActionInput::Data aActionData) throw();

    TESActionData ActionData;                                       // 00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;     // 60
    STATE eState;                                                   // 80
};

bool CombatAnimation::Execute(Actor* apActor, TESObjectREFR* apTarget, ANIM aeAnim, ActionInput::Data aActionData) throw()
{
    CombatAnimation anim(apActor, apTarget, aeAnim, aActionData);
    return anim.Start();
}
}   // namespace ns_CombatAnimation_Execute_Actor_TESObjectREFR_CombatAnimation_ANIM_ActionInput_Data

// @f4 0x140ffa940
namespace ns_CombatMovementAnimation_FindAnimation {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

class NiPoint3A {
public:
    NiPoint3A(const NiPoint3& point)
    {
        vector.m128_f32[0] = point.x;
        vector.m128_f32[1] = point.y;
        vector.m128_f32[2] = point.z;
    }

    NiPoint3 operator+(const NiPoint3& offset) const
    {
        const NiPoint3A delta(offset);
        __m128 sum = _mm_add_ps(vector, delta.vector);
        NiPoint3 point;
        _mm_store_ss(&point.x, sum);
        const __m128 y = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(1, 1, 1, 1));
        _mm_store_ss(&point.y, y);
        sum = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 2, 2, 2));
        _mm_store_ss(&point.z, sum);
        return point;
    }

private:
    __m128 vector;
};

class Actor {
public:
    unsigned char referenceData[0xd0];
    NiPoint3A position;
};

class CombatAnimation;

struct AnimationLimits {
    const float& minDistance;
    const float& maxDistance;
    const float& directionAngle;
    const float& maxAngleDelta;
};

extern "C" bool CombatAnimation_FindAnimation_lambda_a537aee3(CombatAnimation*, const AnimationLimits&);

class CombatAnimation {
public:
    float GetDistance();

protected:
    bool SelectAnimation(float minDistance, float maxDistance, float directionAngle, float maxAngleDelta)
    {
        const AnimationLimits limits = {minDistance, maxDistance, directionAngle, maxAngleDelta};
        return CombatAnimation_FindAnimation_lambda_a537aee3(this, limits);
    }

    unsigned char actionData[8];
    Actor* actor;
    unsigned char animationData[0x78];
};

class CombatMovementAnimation : public CombatAnimation {
public:
    bool FindAnimation(float minDistance, float maxDistance, float directionAngle, float maxAngleDelta);

private:
    NiPoint3 direction;
    NiPoint3 destination;
};

extern "C" const NiPoint3 NiPoint3_ZERO_2;

// src: PC_PDB_2019 0x140ffa940
bool CombatMovementAnimation::FindAnimation(float minDistance, float maxDistance, float directionAngle, float maxAngleDelta)
{
    const bool found = SelectAnimation(minDistance, maxDistance, directionAngle, maxAngleDelta);
    destination = found ? actor->position + direction * GetDistance()
                        : NiPoint3(NiPoint3_ZERO_2.x, NiPoint3_ZERO_2.y, NiPoint3_ZERO_2.z);
    return found;
}
}   // namespace ns_CombatMovementAnimation_FindAnimation

// @f4 0x140ffaa50
namespace ns_CombatMovementAnimation_Execute {
struct Object;

struct Object
{
	char pad00[0xa0];
	float fa0;
};

void CombatAnimation_ExecuteTween_float(Object*, float);

void CombatMovementAnimation_Execute(Object* apThis)
{
	CombatAnimation_ExecuteTween_float(apThis, apThis->fa0);
}
}   // namespace ns_CombatMovementAnimation_Execute

// @f4 0x140ffaa70
namespace ns_lambda_0dd91ace_operator_call {
extern void CombatAnimation_LoadClipData(void* value);

void lambda_0dd91ace_operator_call(void*, void* value)
{
    CombatAnimation_LoadClipData(value);
}
}   // namespace ns_lambda_0dd91ace_operator_call

// @f4 0x140ffaa80
namespace ns_lambda_0dd91ace_helper_func_cdecl {
void CombatAnimation_LoadClipData();

void lambda_0dd91ace_helper_func_cdecl(void)
{
    CombatAnimation_LoadClipData();
    return;
}
}   // namespace ns_lambda_0dd91ace_helper_func_cdecl

// @f4 0x140ffaa90
namespace ns_lambda_0dd91ace_operator_cast_bool_cdecl_CombatAnimation {
// lambda_0dd91ace_operator_cast_bool_cdecl_CombatAnimation: returns the address of lambda_0dd91ace_helper_func_cdecl.
// src: reasoned â€” RIP-relative lea of a known function (L43).
extern "C" void lambda_0dd91ace_helper_func_cdecl();
void* lambda_0dd91ace_operator_cast_bool_cdecl_CombatAnimation(void* self) { return (void*)&lambda_0dd91ace_helper_func_cdecl; }
}   // namespace ns_lambda_0dd91ace_operator_cast_bool_cdecl_CombatAnimation

// @f4 0x140ffaaa0
namespace ns_lambda_a537aee3_ctor {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

Object* lambda_a537aee3_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u18 = auiArg4;
	apThis->u10 = auiArg3;
	return apThis;
}
}   // namespace ns_lambda_a537aee3_ctor

// @f4 0x140ffaac0
namespace ns_lambda_a537aee3_operator_call {
extern "C" void CombatAnimation_CheckAnimation(void* self, float a, float b, float c, float d);

extern "C" void lambda_a537aee3_operator_call(void* self, void* out)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float* f0 = *reinterpret_cast<float**>(p + 0x00);
    float* f1 = *reinterpret_cast<float**>(p + 0x08);
    float* f2 = *reinterpret_cast<float**>(p + 0x10);
    float* f3 = *reinterpret_cast<float**>(p + 0x18);
    float v3 = f3[0];
    float v2 = f2[0];
    float v1 = f1[0];
    float v0 = f0[0];
    CombatAnimation_CheckAnimation(out, v0, v1, v2, v3);
}
}   // namespace ns_lambda_a537aee3_operator_call

// @f4 0x140ffab10
namespace ns_lambda_628fd897_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_628fd897_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_628fd897_operator_call

// @f4 0x140ffab90
namespace ns_lambda_f7961602_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f7961602_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_f7961602_operator_call

// @f4 0x140ffac20
namespace ns_lambda_57eace99_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_57eace99_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_57eace99_operator_call

// @f4 0x140ffac40
namespace ns_lambda_57eace99_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_57eace99_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_57eace99_helper_func_cdecl

// @f4 0x140ffac90
namespace ns_lambda_316b6163_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_316b6163_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_316b6163_operator_call

// @f4 0x140fface0
namespace ns_lambda_316b6163_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_316b6163_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_316b6163_helper_func_cdecl

// @f4 0x140ffad40
namespace ns_BSTArray_ConstructItems_u_int_u_int_AnimationSystemUtils_UtilsClipData {
void AnimationSystemUtils_UtilsClipData_ctor_AnimationSystemUtils_UtilsClipData(void* entry, void* context);

struct Entry
{
    uint8_t unk00[0x20];
};

struct Owner
{
    void* unk00;
    Entry* entries;
};

void BSTArray_ConstructItems_u_int_u_int_AnimationSystemUtils_UtilsClipData(Owner* owner, uint32_t index, uint32_t count, void* context)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
            AnimationSystemUtils_UtilsClipData_ctor_AnimationSystemUtils_UtilsClipData(entry, context);
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_AnimationSystemUtils_UtilsClipData

// @f4 0x140ffaee0
namespace ns_CombatAnimation_FindAnimation_lambda_a537aee3 {
void BSTArrayBase_ctor(BSTArrayBase* self) throw();
void BSTArrayBase_dtor(BSTArrayBase* self) throw();

namespace BSRandom { unsigned int UnsignedInt(unsigned int auiMax) throw(); }

class BSStringPool { public: struct Entry; };

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arOther) throw();
    BSStringPool::Entry* pData;
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData() throw();
        uint8_t unk00[0x20];
    };
}

template <class T>
class BSScrapArray
{
public:
    BSScrapArray() throw()
    {
        alloc.heap = 0;
        alloc.data = 0;
        alloc.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray() throw()
    {
        T* items = (T*)alloc.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    items->~T();
                    ++items;
                }
            }
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void clear() throw()
    {
        T* items = (T*)alloc.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    items->~T();
                    ++items;
                }
            }
            base.size = 0;
        }
    }

    T& operator[](uint32_t i) const { return ((T*)alloc.data)[i]; }

    BSScrapArrayAllocator alloc;
    BSTArrayBase base;
};

class TESIdleForm
{
public:
    uint8_t unk00[0x50];
    BSFixedString name;
};

class BGSActionData
{
public:
    uint8_t unk00[0x28];
    BSFixedString idleName;
    uint8_t unk30[0x60 - 0x30];
};

class TESIdleManager
{
public:
    bool CollectIdles(BGSActionData& arActionData, BSScrapArray<const TESIdleForm*>& arIdles) throw();
};

extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_30;

class CombatAnimation
{
public:
    struct Finder
    {
        float* a;
        float* b;
        float* c;
        float* d;
    };

    bool CombatAnimation_FindAnimation_lambda_a537aee3(const Finder& arFunctor) throw();

protected:
    bool CheckAnimation(float a, float b, float c, float d) throw();

    BGSActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    uint32_t eState;
};

// CombatAnimation_FindAnimation_lambda_a537aee3 is CombatAnimation::FindAnimation over a lambda type, whose name cannot be spelled.
bool CombatAnimation::CombatAnimation_FindAnimation_lambda_a537aee3(const Finder& arFunctor) throw()
{
    bool bFound = false;
    BSScrapArray<const TESIdleForm*> idleArray;
    if (BSTSingletonSDMBase_pinstanceS_30->CollectIdles(ActionData, idleArray))
    {
        if (idleArray.base.size > 1)
        {
            for (uint32_t i = idleArray.base.size - 1; i > 0; --i)
            {
                uint32_t j = BSRandom::UnsignedInt(i + 1);
                const TESIdleForm*& rA = idleArray[i];
                const TESIdleForm*& rB = idleArray[j];
                const TESIdleForm* tmp = rA;
                rA = rB;
                rB = tmp;
            }
        }
        for (uint32_t i = 0; i < idleArray.base.size && !bFound; i++)
        {
            ActionData.idleName = idleArray[i]->name;
            ClipData.clear();
            eState = 0;
            bFound = CheckAnimation(*arFunctor.a, *arFunctor.b, *arFunctor.c, *arFunctor.d);
        }
    }
    return bFound;
}
}   // namespace ns_CombatAnimation_FindAnimation_lambda_a537aee3
