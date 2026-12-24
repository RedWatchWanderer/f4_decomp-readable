// Functions of game/magic/TelekinesisEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"

// @f4 0x140c89010
namespace ns_lambda_3917b636_operator_call_TelekinesisEffect {
struct ResourceEntry;

struct ResourceQueue
{
    std::aligned_storage<8, 8>::type queueState;
};

struct ResourceCache
{
    std::aligned_storage<0x200, 8>::type cacheState;
    ResourceQueue queue;
};

extern ResourceCache* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(ResourceQueue* queue, ResourceEntry* entry, uint32_t priority);

struct ResourceVisitor
{
    uint32_t priority;

    bool lambda_3917b636_operator_call_TelekinesisEffect(ResourceEntry* const& entry) const;
};

bool ResourceVisitor::lambda_3917b636_operator_call_TelekinesisEffect(ResourceEntry* const& entry) const
{
    if (entry)
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->queue, entry, priority);
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_TelekinesisEffect

// @f4 0x140c89060
namespace ns_lambda_4b841932_operator_call_TelekinesisEffect {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_TelekinesisEffect(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_TelekinesisEffect

// @f4 0x140c89170
namespace ns_lambda_7a00565e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7a00565e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_7a00565e_operator_call

// @f4 0x140c891f0
namespace ns_lambda_64621e2c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_64621e2c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_64621e2c_operator_call

// @f4 0x140c89270
namespace ns_lambda_71b33351_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_71b33351_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_71b33351_operator_call

// @f4 0x140c89300
namespace ns_lambda_8a65ab00_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_8a65ab00_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_8a65ab00_operator_call

// @f4 0x140c89320
namespace ns_lambda_8a65ab00_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_8a65ab00_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_8a65ab00_helper_func_cdecl

// @f4 0x140c89370
namespace ns_lambda_f237b3f5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f237b3f5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_f237b3f5_operator_call

// @f4 0x140c893c0
namespace ns_lambda_f237b3f5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f237b3f5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_f237b3f5_helper_func_cdecl

// @f4 0x140c89420
namespace ns_lambda_dee8ad7b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_dee8ad7b_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_dee8ad7b_operator_call

// @f4 0x140c89470
namespace ns_lambda_dee8ad7b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dee8ad7b_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_dee8ad7b_helper_func_cdecl

// @f4 0x140c89510
namespace ns_BSTArray_ForEach_lambda_0804e018 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_0804e018_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_0804e018(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_0804e018_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_0804e018

// @f4 0x140c895e0
namespace ns_BSTArray_ForEach_TelekinesisEffect_RemoveSpringFunctor {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int TelekinesisEffect_RemoveSpringFunctor_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_TelekinesisEffect_RemoveSpringFunctor(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = TelekinesisEffect_RemoveSpringFunctor_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_TelekinesisEffect_RemoveSpringFunctor

// @f4 0x140c896f0
namespace ns_TelekinesisEffect_ctor {
extern "C" void ActiveEffect_ctor(void* self);
extern "C" void* TelekinesisEffect_vftable;

struct TelekinesisEffect {
    void* vtable;
    uint8_t unk08[0x90];
    uint64_t unk98;
    uint64_t unka0;
    uint16_t unka8;
};

extern "C" TelekinesisEffect* TelekinesisEffect_ctor(TelekinesisEffect* self)
{
    ActiveEffect_ctor(self);
    self->vtable = &TelekinesisEffect_vftable;
    self->unk98 = 0;
    self->unka0 = 0;
    self->unka8 = 0;
    return self;
}
}   // namespace ns_TelekinesisEffect_ctor

// @f4 0x140c897b0
namespace ns_TelekinesisEffect_RemoveSpringFunctor_operator_call {
// src: PC_PDB_2019 0x140c897b0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class bhkWorld;
class BGSSoundDescriptorForm;

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpBody
{
public:
    char pad00[0x90];
};

class hknpWorld
{
public:
    const hknpBody& getBody(int aiBodyId)
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& rBody = m_bodies[aiBodyId];
        m_threadSafetyCheck.releaseReadAccess();
        return rBody;
    }

    char pad00[0x20];
    hknpBody* m_bodies;                          // +0x20
    char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // +0x690
};

class bhkWorld
{
public:
    char pad00[0x60];
    hknpWorld* pWorld;   // +0x60
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
    float GetMass() const;
    bool SetLinearVelocity(const hkVector4f& arVelocity);
    bool SetAngularVelocity(const hkVector4f& arVelocity);
    bool ApplyLinearImpulse(const hkVector4f& arImpulse);
};

class NiMatrix3
{
public:
    void FromEulerAnglesZXY(float afZ, float afX, float afY);
    float entry[3][4];
};

class BSSoundHandle
{
public:
    unsigned int uiID;
    bool bAssumeSuccess;
    unsigned short usState;
};

class Actor
{
public:
    BSSoundHandle PlayASound(const BGSSoundDescriptorForm& arSound, bool abFlag);
};

class PlayerCharacter : public Actor
{
public:
    char pad00[0xb8];
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    TESObjectCELL* pParentCell;   // +0xb8
    NiPoint3 kAngle;              // +0xc0
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace TESHavokUtilities
{
    void SetTelekinesisObject(bhkNPCollisionObject* apObject, float afValue);
    void PushTemporaryMass(bhkNPCollisionObject* apObject, float afMass);
}

class BGSDefaultObjectManager
{
public:
    char pad00[0x730];
    BGSSoundDescriptorForm* pTelekinesisReleaseSound;   // +0x730
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class hknpBSMouseSpringAction
{
public:
    char pad00[0x18];
    int iBodyId;   // +0x18
};

extern "C" PlayerCharacter* pPlayer_2;
extern "C" const float fMagicTelekinesisDualCastDamageMult_uValue_str;
extern "C" const float fMagicTelekinesisDamageMult_uValue_str;
extern "C" float bhkCharacterController_fMinHurtfulMass;
extern "C" const float fMagicTelekinesisThrow_uValue_str;
extern "C" const float fMagicTelekinesisDualCastThrowMult_uValue_str;
extern "C" const float fBS2HkScaleSC_TelekinesisEffect;

__forceinline void SetHkVector(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector(0) = arPoint.x * fBS2HkScaleSC_TelekinesisEffect;
    arVector(1) = arPoint.y * fBS2HkScaleSC_TelekinesisEffect;
    arVector(2) = arPoint.z * fBS2HkScaleSC_TelekinesisEffect;
    arVector(3) = 0.0f;
}

class TelekinesisEffect
{
public:
    class RemoveSpringFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const hkRefPtr<hknpBSMouseSpringAction>& arSpringAction) const;
        TelekinesisEffect& rEffect;
    };

    char pad00[0x84];
    unsigned int uiFlags;    // +0x84
    char pad88[0x9c - 0x88];
    float fForce;            // +0x9c
    char padA0[0xa8 - 0xa0];
    bool bThrow;             // +0xa8
};

BSContainer::ForEachResult TelekinesisEffect::RemoveSpringFunctor::operator()(const hkRefPtr<hknpBSMouseSpringAction>& arSpringAction) const
{
    if (arSpringAction->iBodyId != 0x7fffffff) {
        hknpWorld* pWorld = pPlayer_2->GetParentCell()->GetbhkWorld()->pWorld;
        bhkNPCollisionObject* pObject = bhkNPCollisionObject::Getbhk(pWorld->getBody(arSpringAction->iBodyId));
        if (pObject) {
            float fValue = static_cast<bool>((rEffect.uiFlags >> 12) & 1) ? fMagicTelekinesisDualCastDamageMult_uValue_str : fMagicTelekinesisDamageMult_uValue_str;
            BGSEntryPoint::HandleEntryPoint((BGSEntryPoint::ENTRY_POINT)0x18, pPlayer_2, &fValue);
            TESHavokUtilities::SetTelekinesisObject(pObject, fValue);
            if (rEffect.bThrow) {
                const float fMinMass = bhkCharacterController_fMinHurtfulMass;
                if (!(pObject->GetMass() >= fMinMass))
                    TESHavokUtilities::PushTemporaryMass(pObject, bhkCharacterController_fMinHurtfulMass);
                NiMatrix3 kRotation;
                kRotation.FromEulerAnglesZXY(pPlayer_2->kAngle.z, pPlayer_2->kAngle.x, pPlayer_2->kAngle.y);
                const float fScale = fMagicTelekinesisThrow_uValue_str + rEffect.fForce;
                float afDir[3];
                for (int i = 0; i < 3; ++i)
                    afDir[i] = kRotation.entry[1][i] * fScale;
                if (static_cast<bool>((rEffect.uiFlags >> 12) & 1)) {
                    for (int i = 0; i < 3; ++i)
                        afDir[i] *= fMagicTelekinesisDualCastThrowMult_uValue_str;
                }
                hkVector4f kImpulse;
                for (int i = 0; i < 3; ++i)
                    kImpulse(i) = afDir[i] * fBS2HkScaleSC_TelekinesisEffect;
                kImpulse(3) = 0.0f;
                kImpulse.mul(hkSimdFloat32(pObject->GetMass()));
                pObject->SetLinearVelocity(hkVector4f::getZero());
                pObject->SetAngularVelocity(hkVector4f::getZero());
                pObject->ApplyLinearImpulse(kImpulse);
                BGSSoundDescriptorForm* pSound = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pTelekinesisReleaseSound;
                if (pSound)
                    pPlayer_2->PlayASound(*pSound, true);
            }
            else
                pObject->SetLinearVelocity(hkVector4f::getZero());
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_TelekinesisEffect_RemoveSpringFunctor_operator_call

// @f4 0x140c89a20
namespace ns_TelekinesisEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class TelekinesisEffect;

void ActiveEffect_dtor(TelekinesisEffect* object);  // TelekinesisEffect's destructor

// src: RTTI (slot 0 of TelekinesisEffect's vtable, .?AVTelekinesisEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TelekinesisEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_TelekinesisEffect_scalar_deleting_dtor
