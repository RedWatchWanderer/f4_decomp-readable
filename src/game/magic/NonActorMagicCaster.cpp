// Functions of game/magic/NonActorMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140c772b0
namespace ns_NonActorMagicCaster_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool NonActorMagicCaster_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_NonActorMagicCaster_lambda_3917b636_operator_call

// @f4 0x140c77300
namespace ns_NonActorMagicCaster_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicCaster_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_NonActorMagicCaster_lambda_4b841932_operator_call

// @f4 0x140c77350
namespace ns_NonActorMagicCaster_dtor {
extern "C" void NonActorMagicCaster_Manager_Remove(void* a1, void* a2);
extern "C" void ExtraMagicCaster_dtor(void* a1);

extern char NonActorMagicCaster_vftable;
extern void* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

struct NonActorMagicCaster {
    virtual void update() {}

    char pad0[0x10];
    void* field_18;
    char pad1[0x40];
    void* field_60;

    ~NonActorMagicCaster();
};

// src: RTTI
NonActorMagicCaster::~NonActorMagicCaster() {
    field_18 = &NonActorMagicCaster_vftable;
    NonActorMagicCaster_Manager_Remove(BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster, field_60);
    ExtraMagicCaster_dtor(this);
}
}   // namespace ns_NonActorMagicCaster_dtor

// @f4 0x140c773a0
namespace ns_NonActorMagicCaster_CastSpellImmediate {
// src: PC_PDB_2019 0x140c773a0

class MagicItem;
class Actor;

class ActorObj {
public:
    char pad[0x28];
    uint32_t uiFlags;
};

struct CasterHandle {
    uint32_t value;
};

extern "C" {
    void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(CasterHandle* out, Actor*);

    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

class MagicCaster {
public:
    virtual void casterV0();
    virtual void casterV1();
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual void casterV3();
    virtual void casterV4();
    virtual void casterV5();
    virtual void casterV6();
    virtual void casterV7();
    virtual void casterV8();
    virtual void casterV9();
    virtual void casterV10();
    virtual void casterV11();
    virtual TESObjectREFR* GetCasterObject();
    void PrepareCastingSounds(MagicItem*);
    void PlayReleaseSound(MagicItem*);
    char pad[0x48];
};

class MagicItemObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual int getEffectTypeB();
    virtual void v106();
    virtual int getEffectTypeA();
    char pad[0x10];
};

class NonActorMagicCaster : public MagicCaster {
public:
    class Manager {
    public:
        void Add(TESObjectREFR*);
    };
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    uint32_t hBlameActor;
};

extern NonActorMagicCaster::Manager* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

void NonActorMagicCaster::CastSpellImmediate(MagicItem* apSpell, bool abLoadCast, TESObjectREFR* apDesiredTarget,
                                             float afEffectivenessMult, bool abAdjustOnlyHostileEffectiveness,
                                             float afMagnitudeOverride, Actor* apBlameActor)
{
    uint32_t handle;
    if (apBlameActor && !(((ActorObj*)apBlameActor)->uiFlags & 0x3ff))
        handle = BSUntypedPointerHandle_21_5_hNull;
    else {
        CasterHandle tmp;
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp, apBlameActor);
        handle = tmp.value;
    }
    hBlameActor = handle;

    MagicCaster::CastSpellImmediate(apSpell, abLoadCast, apDesiredTarget, afEffectivenessMult,
                                    abAdjustOnlyHostileEffectiveness, afMagnitudeOverride, apBlameActor);

    if (this->GetCasterObject()) {
        this->PrepareCastingSounds(apSpell);
        this->PlayReleaseSound(apSpell);
        if (((MagicItemObj*)apSpell)->getEffectTypeA() == 2 && ((MagicItemObj*)apSpell)->getEffectTypeB() == 2)
        {
            NonActorMagicCaster::Manager* manager = BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;
            manager->Add(this->GetCasterObject());
        }
    }
}
}   // namespace ns_NonActorMagicCaster_CastSpellImmediate

// @f4 0x140c774c0
namespace ns_NonActorMagicCaster_GetCasterAsActor {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* self, void** out);

typedef void (*FUN_VTABLE_RELEASE)(void*);

struct RefCounted {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

extern "C" void* NonActorMagicCaster_GetCasterAsActor(void* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(reinterpret_cast<uint8_t*>(self) + 0x50, &result);
    if (result != nullptr) {
        RefCounted* obj = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3ff) {
            return result;
        }
        FUN_VTABLE_RELEASE release =
            reinterpret_cast<FUN_VTABLE_RELEASE>(obj->vtable[1]);
        release(obj);
    }
    return result;
}
}   // namespace ns_NonActorMagicCaster_GetCasterAsActor

// @f4 0x140c77510
namespace ns_NonActorMagicCaster_GetCasterObjectReference {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void NonActorMagicCaster_GetCasterObjectReference(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s12();
    return;
}
}   // namespace ns_NonActorMagicCaster_GetCasterObjectReference

// @f4 0x140c77520
namespace ns_NonActorMagicCaster_SaveGame {
class NonActorCasterSaveBuffer;

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NonActorCasterHandleRefObject {
public:
    virtual ~NonActorCasterHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct NonActorCasterReference {
    uint8_t unk00[0x20];
    NonActorCasterHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference, filled by the handle lookup)
struct NonActorCasterReferencePointer {
    NonActorCasterReference* object;
};

// src: modding community (the reference's handle reference released)
inline void ReleaseNonActorCasterReference(NonActorCasterReference* reference) throw()
{
    if (reference) {
        NonActorCasterHandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t& handle, NonActorCasterReferencePointer& reference) throw();     // looks the handle up (modding community: LookupREFRByHandle)
void BGSSaveGameBuffer_SaveFormID_TESForm(NonActorCasterSaveBuffer* buffer, void* form, uint32_t flags) throw();   // saves a form as its ID

// src: RTTI (.?AVNonActorMagicCaster@@, a MagicCaster); fields from this function
struct NonActorMagicCasterSaveView {
    uint8_t unk00[0x48];
    void* unk48;             // 48 (a form)
    uint32_t casterHandle;   // 50 (the caster reference's handle)
};

void MagicCaster_SaveGame(NonActorMagicCasterSaveView* caster, NonActorCasterSaveBuffer* buffer) throw();   // the base caster's save

// src: RTTI (slot 25 of NonActorMagicCaster's vtable); the function's name is not known. Saves the base caster, the
// form at +0x48, then the reference its handle at +0x50 resolves to.
void NonActorMagicCaster_SaveGame(NonActorMagicCasterSaveView* caster, NonActorCasterSaveBuffer* buffer)
{
    MagicCaster_SaveGame(caster, buffer);
    BGSSaveGameBuffer_SaveFormID_TESForm(buffer, caster->unk48, 0);
    uint32_t handle = caster->casterHandle;
    NonActorCasterReferencePointer pointer;
    pointer.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, pointer);
    NonActorCasterReference* reference = pointer.object;
    BGSSaveGameBuffer_SaveFormID_TESForm(buffer, reference, 0);
    ReleaseNonActorCasterReference(reference);
}
}   // namespace ns_NonActorMagicCaster_SaveGame

// @f4 0x140c775b0
namespace ns_NonActorMagicCaster_LoadGame {
void MagicCaster_LoadGame();
void BGSLoadGameBuffer_LoadFormID(char*, uint32_t*);
char* TESForm_GetFormByNumericID(uint32_t);
char* RTDynamicCast(char*, uint32_t, char*, char*, uint32_t);
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(char*, char*);
void NonActorMagicCaster_Manager_Add(char*, char*);
extern char TESForm_RTTI_Type_Descriptor[];
extern char TESObjectREFR_RTTI_Type_Descriptor[];
extern char* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void NonActorMagicCaster_LoadGame(char* arg0, char* arg1)
{
    uint32_t out1;
    MagicCaster_LoadGame();
    out1 = 0x0;
    BGSLoadGameBuffer_LoadFormID(arg1, &out1);
    uint32_t value3 = out1;
    char* result4 = TESForm_GetFormByNumericID(value3);
    char* result5 = RTDynamicCast(result4, 0, TESForm_RTTI_Type_Descriptor, TESObjectREFR_RTTI_Type_Descriptor, 0x0);
    *reinterpret_cast<char**>((arg0 + 0x48)) = result5;
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(arg1, (arg0 + 0x50));
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value7 != 0) {
        char* value8 = *reinterpret_cast<char**>(value7);
        uint32_t result9 = (*reinterpret_cast<uint32_t (***)(char*)>(value7))[107](value7);
        if (result9 == 2) {
            char* value10 = *reinterpret_cast<char**>(value7);
            uint32_t result11 = (*reinterpret_cast<uint32_t (***)(char*)>(value7))[105](value7);
            if (result11 == 2) {
                char* value12 = *reinterpret_cast<char**>(arg0);
                char* result13 = (*reinterpret_cast<char* (***)(char*)>(arg0))[12](arg0);
                if (result13 != 0) {
                    char* value14 = *reinterpret_cast<char**>(arg0);
                    char* value15 = BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;
                    char* result16 = (*reinterpret_cast<char* (***)(char*)>(arg0))[12](arg0);
                    NonActorMagicCaster_Manager_Add(value15, result16);
                }
            }
        }
    }
}
}   // namespace ns_NonActorMagicCaster_LoadGame

// @f4 0x140c77680
namespace ns_NonActorMagicCaster_GetMagicNode {
// addr: 0x140c77680
// src: PC_PDB_2019 0x140c77680
// src: public symbol name, PC_PDB_2019 0x140c77680

// NiNode
class LocalNiNode;

// BSFixedString
struct LocalBSFixedString
{
    const char* pData;
};

// NiAVObject
class LocalNiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual LocalNiNode* IsNode();
};

// BSUtilities::GetObjectByName
LocalNiAVObject* BSUtilities_GetObjectByName(LocalNiAVObject* apRoot, const LocalBSFixedString& arName, bool abTestScenegraph, bool abDefer);

// TESObjectREFR
class LocalTESObjectREFR
{
public:
    // virtual at table offset 0x460
    LocalNiAVObject* Get3D()
    {
        typedef LocalNiAVObject* (*Get3DFn)(LocalTESObjectREFR*);
        return ((Get3DFn)vtbl[140])(this);
    }

    void** vtbl;
};

// name of the magic node
extern LocalBSFixedString FixedStrings_strProjectileNode;

// NonActorMagicCaster
class LocalNonActorMagicCaster
{
public:
    char pad00[0x48];
    LocalTESObjectREFR* pCasterObject;

    // GetMagicNode
    LocalNiNode* NonActorMagicCaster_GetMagicNode();
};

LocalNiNode* LocalNonActorMagicCaster::NonActorMagicCaster_GetMagicNode()
{
    if (pCasterObject && pCasterObject->Get3D())
    {
        bool bTest = true;
        LocalNiAVObject* pObj = BSUtilities_GetObjectByName(pCasterObject->Get3D(), FixedStrings_strProjectileNode, bTest, bTest);
        if (pObj)
            return pObj->IsNode();
    }
    return 0;
}
}   // namespace ns_NonActorMagicCaster_GetMagicNode

// @f4 0x140c776f0
namespace ns_NonActorMagicCaster_Manager_ctor {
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

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};

namespace NonActorMagicCaster {

class Manager;
// The one Manager.  src: reasoned (.data)
extern Manager* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

// Keeps the magic casters of objects that are not actors.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Manager : public BSTSingletonSDM<Manager, &BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster> {
public:
    Manager();

    uint64_t unknown00;
    BSTArray casters;
};

// src: modding community (Buffout 4 PDB)
Manager::Manager()
{
}
}
}   // namespace ns_NonActorMagicCaster_Manager_ctor

// @f4 0x140c77ad0
namespace ns_NonActorMagicCaster_GetCasterStatsObject {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* NonActorMagicCaster_GetCasterStatsObject(UnkObject* self) {
    return self->unk48;
}
}   // namespace ns_NonActorMagicCaster_GetCasterStatsObject

// @f4 0x140c77ae0
namespace ns_NonActorMagicCaster_FinishCastImpl {
void NonActorMagicCaster_Manager_Remove(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void NonActorMagicCaster_FinishCastImpl(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;
    char* result3 = (*reinterpret_cast<char* (***)(char*)>(arg0))[12](arg0);
    NonActorMagicCaster_Manager_Remove(value2, result3);
}
}   // namespace ns_NonActorMagicCaster_FinishCastImpl

// @f4 0x140c77b10
namespace ns_SpellRequiresUpdate {
struct Vtbl {
    uint8_t unk00[0x348];
    int (__fastcall* fn348)(void* self);
    uint8_t unk350[0x8];
    int (__fastcall* fn358)(void* self);
};

struct Obj {
    Vtbl* vtable;
};

extern "C" bool SpellRequiresUpdate(Obj* self)
{
    if (self->vtable->fn358(self) == 2) {
        if (self->vtable->fn348(self) == 2) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_SpellRequiresUpdate

// @f4 0x140c77d50
namespace ns_NonActorMagicCaster_lambda_05b114fb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool NonActorMagicCaster_lambda_05b114fb_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_NonActorMagicCaster_lambda_05b114fb_operator_call

// @f4 0x140c77dd0
namespace ns_NonActorMagicCaster_lambda_1bd1d248_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool NonActorMagicCaster_lambda_1bd1d248_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_NonActorMagicCaster_lambda_1bd1d248_operator_call

// @f4 0x140c77e50
namespace ns_NonActorMagicCaster_lambda_b587ea4e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool NonActorMagicCaster_lambda_b587ea4e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_NonActorMagicCaster_lambda_b587ea4e_operator_call

// @f4 0x140c77ee0
namespace ns_NonActorMagicCaster_lambda_b5409008_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicCaster_lambda_b5409008_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_NonActorMagicCaster_lambda_b5409008_operator_call

// @f4 0x140c77f30
namespace ns_NonActorMagicCaster_lambda_b5409008_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicCaster_lambda_b5409008_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_NonActorMagicCaster_lambda_b5409008_helper_func_cdecl

// @f4 0x140c77fb0
namespace ns_NonActorMagicCaster_lambda_93dd8150_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NonActorMagicCaster_lambda_93dd8150_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_NonActorMagicCaster_lambda_93dd8150_operator_call

// @f4 0x140c77fd0
namespace ns_NonActorMagicCaster_lambda_93dd8150_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool NonActorMagicCaster_lambda_93dd8150_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_NonActorMagicCaster_lambda_93dd8150_helper_func_cdecl

// @f4 0x140c78020
namespace ns_NonActorMagicCaster_lambda_792b6fa5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicCaster_lambda_792b6fa5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_NonActorMagicCaster_lambda_792b6fa5_operator_call

// @f4 0x140c78070
namespace ns_NonActorMagicCaster_lambda_792b6fa5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicCaster_lambda_792b6fa5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_NonActorMagicCaster_lambda_792b6fa5_helper_func_cdecl

// @f4 0x140c78150
namespace ns_BSTArray_ConditionalRemove_lambda_ada12217 {
struct FormIDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t* begin() { return size == 0 ? 0 : static_cast<uint32_t*>(data); }
    uint32_t* end() { return size == 0 ? 0 : static_cast<uint32_t*>(data) + size; }
};

class FormIDArrayIterator
{
public:
    FormIDArrayIterator(uint32_t* ptr) : ptr(ptr) {}
    FormIDArrayIterator(FormIDArray& array) : ptr(array.end()) {}
    ~FormIDArrayIterator() {}

    bool operator!=(const FormIDArrayIterator& other) const { return ptr != other.ptr; }
    FormIDArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }

    uint32_t* ptr;
};

int NonActorMagicCaster_lambda_ada12217_operator_call(void* context, uint32_t* item, int flags);

// src: reasoned name (visits each element until the visitor stops returning 1)
void VisitArrayElements(FormIDArray* items, void* context)
{
    FormIDArrayIterator it = items->begin();
    int result = 1;
    for (; it != FormIDArrayIterator(*items) && result == 1; ++it) {
        result = NonActorMagicCaster_lambda_ada12217_operator_call(context, it.ptr, 0);
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ada12217

// @f4 0x142a97450
namespace ns_init_DEG_15_NonActorMagicCaster {
extern float DEG_1_NonActorMagicCaster;
extern float real_41700000;
extern float DEG_15_NonActorMagicCaster;

void init_DEG_15_NonActorMagicCaster()
{
	DEG_15_NonActorMagicCaster = real_41700000 * DEG_1_NonActorMagicCaster;
}
}   // namespace ns_init_DEG_15_NonActorMagicCaster

// @f4 0x142a97470
namespace ns_init_DEG_1_NonActorMagicCaster {
extern float DEG_TO_RAD_NonActorMagicCaster;
extern float DEG_1_NonActorMagicCaster;

void init_DEG_1_NonActorMagicCaster()
{
    DEG_1_NonActorMagicCaster = DEG_TO_RAD_NonActorMagicCaster;
}
}   // namespace ns_init_DEG_1_NonActorMagicCaster

// @f4 0x142a97490
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_NonActorMagicCaster {
extern unsigned char EmptyIdentifierSC_NonActorMagicCaster[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NonActorMagicCaster()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NonActorMagicCaster, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_NonActorMagicCaster

// @f4 0x142a974a0
namespace ns_init_ListDataLock {
extern int ListDataLock_uiLockCount;

void init_ListDataLock()
{
    ListDataLock_uiLockCount = 0;
}
}   // namespace ns_init_ListDataLock

// @f4 0x142a974b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_NonActorMagicCaster {
extern float fHk2BSScaleSC_NonActorMagicCaster;
extern float fBS2HkScaleSC_NonActorMagicCaster;

float init_bhkConvert_fBS2HkScaleSC_NonActorMagicCaster()
{
    fBS2HkScaleSC_NonActorMagicCaster = 1.0f / fHk2BSScaleSC_NonActorMagicCaster;
    return 1.0f / fHk2BSScaleSC_NonActorMagicCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_NonActorMagicCaster

// @f4 0x142a974d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NonActorMagicCaster {
extern float DEG_15_NonActorMagicCaster;
extern float fMaxAngleToConsiderForwardC_NonActorMagicCaster;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_NonActorMagicCaster()
{
    fMaxAngleToConsiderForwardC_NonActorMagicCaster = DEG_15_NonActorMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NonActorMagicCaster

// @f4 0x142a974f0
namespace ns_init_Movement_Constants_fSmallAngleS_NonActorMagicCaster {
extern float DEG_1_NonActorMagicCaster;
extern float fSmallAngleS_NonActorMagicCaster;

void init_Movement_Constants_fSmallAngleS_NonActorMagicCaster()
{
    fSmallAngleS_NonActorMagicCaster = DEG_1_NonActorMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_NonActorMagicCaster

// @f4 0x142a97510
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NonActorMagicCaster {
extern float DEG_1_NonActorMagicCaster;
extern float fSmallAngleSpeedS_NonActorMagicCaster;

void init_Movement_Constants_fSmallAngleSpeedS_NonActorMagicCaster()
{
    fSmallAngleSpeedS_NonActorMagicCaster = DEG_1_NonActorMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NonActorMagicCaster

// @f4 0x142a97530
namespace ns_init_bhkConvert_vBS2HkScaleSC_NonActorMagicCaster {
extern float fBS2HkScaleSC_NonActorMagicCaster;
extern float vBS2HkScaleSC_NonActorMagicCaster;
extern float vBS2HkScaleSC_m128_f32_1_NonActorMagicCaster;
extern float vBS2HkScaleSC_m128_f32_2_NonActorMagicCaster;

void init_bhkConvert_vBS2HkScaleSC_NonActorMagicCaster()
{
	vBS2HkScaleSC_NonActorMagicCaster = fBS2HkScaleSC_NonActorMagicCaster;
	vBS2HkScaleSC_m128_f32_1_NonActorMagicCaster = fBS2HkScaleSC_NonActorMagicCaster;
	vBS2HkScaleSC_m128_f32_2_NonActorMagicCaster = fBS2HkScaleSC_NonActorMagicCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_NonActorMagicCaster

// @f4 0x142a97560
namespace ns_init_bhkConvert_vHk2BSScaleSC_NonActorMagicCaster {
extern const float fHk2BSScaleSC_NonActorMagicCaster;
extern float vHk2BSScaleSC_NonActorMagicCaster;
extern float vHk2BSScaleSC_m128_f32_1_NonActorMagicCaster;
extern float vHk2BSScaleSC_m128_f32_2_NonActorMagicCaster;

// Static initializer: sets three global floats to the same constant.
void init_bhkConvert_vHk2BSScaleSC_NonActorMagicCaster()
{
    vHk2BSScaleSC_NonActorMagicCaster = fHk2BSScaleSC_NonActorMagicCaster;
    vHk2BSScaleSC_m128_f32_1_NonActorMagicCaster = fHk2BSScaleSC_NonActorMagicCaster;
    vHk2BSScaleSC_m128_f32_2_NonActorMagicCaster = fHk2BSScaleSC_NonActorMagicCaster;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_NonActorMagicCaster

// @f4 0x142bd5950
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicCaster {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicCaster()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicCaster
