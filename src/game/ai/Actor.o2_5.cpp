// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include "NiRefObject.h"
#include <float.h>
#include "Setting.h"
#include <type_traits>
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "NiPoint3A.h"
#include <new>
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"
#include <stdlib.h>

// @f4 0x140d74000
namespace ns_Actor_SetGhost {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Sub68 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual bool v40();
};

struct SubE0 {
    uint8_t unk00[0x68];
    Sub68 sub68;
};

struct LockTarget {
    uint8_t unk00[8];
    uint8_t data08[0x18];
    BSReadWriteLock lock20;
};

struct Sub58 {
    uint8_t unk00[0x2c];
    uint32_t flags2c;
};

struct Sub300 {
    uint8_t unk00[0x58];
    Sub58* sub58;
};

struct Obj {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68(uint32_t flag);
    uint8_t unk08[0xd8];
    SubE0* ptre0;
    uint8_t unk0e8[0x18];
    LockTarget* ptr100;
    uint8_t unk108[0x1f8];
    Sub300* ptr300;
};

extern "C" {
void BaseExtraList_RemoveExtra_u_char(void* p, uint8_t flag);
void ExtraDataList_SetGhost(LockTarget* t, bool flag);
}

void Actor_SetGhost(Obj* self, bool flag) {
    if (self->ptre0->sub68.v40() == flag) {
        LockTarget* t = self->ptr100;
        AutoWriteLock guard(&t->lock20);
        BaseExtraList_RemoveExtra_u_char(t->data08, 0x1f);
    } else {
        ExtraDataList_SetGhost(self->ptr100, flag);
    }
    if (self->ptr300 && self->ptr300->sub58) {
        if (flag) {
            self->ptr300->sub58->flags2c |= 0x100000u;
        } else {
            self->ptr300->sub58->flags2c &= ~0x100000u;
        }
    }
    self->v68(0x80000000u);
}
}   // namespace ns_Actor_SetGhost

// @f4 0x140d741e0
namespace ns_Actor_CanDrawWeapon {
unsigned char ActorState_DoGetMoveModeBits(__int64, int);

bool Actor_CanDrawWeapon(__int64 actor)
{
    __int64 stateAddress = actor + 296;
    unsigned int moveBits = 1024;
    unsigned char canMove = (unsigned char)ActorState_DoGetMoveModeBits(stateAddress, (int)moveBits);
    if (canMove != 0)
    {
        __int64 race = *(__int64*)((uint8_t*)actor + 0x418);
        unsigned int flags = *(unsigned int*)((uint8_t*)race + 0x1a0);
        if (((uint8_t)(flags >> 6) & 1) == 0)
            goto fail;
        uint8_t invertedBit = (uint8_t)(~(uint8_t)(flags >> 11) & 1);
        if ((invertedBit & invertedBit) == 0)
            goto fail;
    }
    __int64 state = *(__int64*)((uint8_t*)actor + 0x128);
    int result = ((int (*)(__int64))(*(__int64*)((uint8_t*)state + 0x120)))(actor + 296);
    if (result == 0)
    {
        return true;
    }
fail:
    return false;
}
}   // namespace ns_Actor_CanDrawWeapon

// @f4 0x140d74260
namespace ns_Actor_DrawWeaponMagicHands {
// src: PC_PDB_2019 0x141b41e60
class BSFixedString
{
public:
    ~BSFixedString();  // src: PC_PDB_2019 0x141b41e60
    uint64_t unk00;
};

struct Object
{
    void* vptr;
    uint8_t unk08[0x20];
    uint64_t str1;
    uint64_t str2;
    uint32_t unk38;
    uint32_t unk3c;
    __m128i unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
};

struct ActionInputData
{
    float value;
};

struct Object2
{
    uint8_t unk00[0x1e0];
    void* action1;
    void* action2;
};

struct ActionInterface
{
    void** vptr;
};

struct Object3
{
    uint8_t unk00[0x48];
    uint8_t unk48[0x80];
    uint8_t unkc8[0x60];
    ActionInterface iface;
    uint32_t unk130;
    uint32_t flags;
};

typedef void (__fastcall *InterfaceCall)(void* self, int arg);

extern "C" {
extern uint8_t TESActionData_vftable;
extern uint8_t BGSActionData_vftable;
extern uint8_t FixedStrings_strWeaponDrawnSyncState;

Object2* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void ActionInput_ctor(Object* input, int priority, Object3* actor, void* action, void* target, ActionInputData data);
void BSFixedString_ctor_void(BSFixedString* str);
bool TESActionData_DoIt(Object* input);
void ActionInput_dtor(Object* input);
void IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(uint8_t* part, uint8_t* action, int flag);
void Actor_ForceUpdateCachedMovementType(Object3* actor);
}

void Actor_DrawWeaponMagicHands(Object3* actor, bool draw)
{
    uint32_t mode = (actor->flags >> 1) & 7;
    Object input;
    bool result;

    if (draw)
    {
        if (mode == 4)
        {
            ((InterfaceCall)actor->iface.vptr[34])(&actor->iface, 3);
            return;
        }
        if (mode - 2 <= 1)
            return;

        ActionInputData data = { 0.0f };
        Object2* manager = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        ActionInput_ctor(&input, 1, actor, manager->action1, 0, data);
        BSFixedString_ctor_void((BSFixedString*)&input.str1);
        BSFixedString_ctor_void((BSFixedString*)&input.str2);
        input.unk40 = _mm_castps_si128(_mm_setzero_ps());
        input.vptr = &TESActionData_vftable;
        input.unk38 = 0;
        input.unk50 = 0;
        input.unk58 = 0;
        IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(actor->unk48, &FixedStrings_strWeaponDrawnSyncState, 1);
        result = TESActionData_DoIt(&input);
        IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(actor->unk48, &FixedStrings_strWeaponDrawnSyncState, 0);
        if (result)
        {
            bool special = (actor->flags & 0xe) == 6;
            ((InterfaceCall)actor->iface.vptr[34])(&actor->iface, special ? 3 : 2);
        }
        else
            ((InterfaceCall)actor->iface.vptr[34])(&actor->iface, 1);
    }
    else
    {
        if (mode == 1)
        {
            ((InterfaceCall)actor->iface.vptr[34])(&actor->iface, 0);
            return;
        }
        if (mode == 5 || mode == 0)
            return;

        ActionInputData data = { 0.0f };
        Object2* manager = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        ActionInput_ctor(&input, 1, actor, manager->action2, 0, data);
        BSFixedString_ctor_void((BSFixedString*)&input.str1);
        BSFixedString_ctor_void((BSFixedString*)&input.str2);
        input.unk40 = _mm_castps_si128(_mm_setzero_ps());
        input.vptr = &TESActionData_vftable;
        input.unk38 = 0;
        input.unk50 = 0;
        input.unk58 = 0;
        result = TESActionData_DoIt(&input);
        if (result)
        {
            bool special = (actor->flags & 0xe) != 0;
            ((InterfaceCall)actor->iface.vptr[34])(&actor->iface, special ? 5 : 0);
        }
        else
            ((InterfaceCall)actor->iface.vptr[34])(&actor->iface, 4);
    }

    input.vptr = &BGSActionData_vftable;
    ((BSFixedString*)&input.str2)->~BSFixedString();
    ((BSFixedString*)&input.str1)->~BSFixedString();
    ActionInput_dtor(&input);
    if (result)
        Actor_ForceUpdateCachedMovementType(actor);
}
}   // namespace ns_Actor_DrawWeaponMagicHands

// @f4 0x140d74610
namespace ns_Actor_GetSex {
struct Member;

void TESActorBase_GetSex(Member* member);

struct Object
{
    void Actor_GetSex();

    uint8_t unk00[0xE0];
    Member* member; // 0xE0
};

// Forwards to the member.
void Object::Actor_GetSex()
{
    TESActorBase_GetSex(member);
}
}   // namespace ns_Actor_GetSex

// @f4 0x140d74630
namespace ns_Actor_GetAnimationSex {
enum SEX { SEX_MALE, SEX_FEMALE };

class TESNPC
{
public:
    SEX GetSex();

    char pad00[0x70];
    uint32_t flags70;       // 0x70

    bool IsFlagged() const { return (flags70 >> 0x13) & 1; }
};

struct Race
{
    char pad00[0x1d8];
    uint32_t flags1d8;      // 0x1d8

    bool IsFlagged() const { return (flags1d8 >> 9) & 1; }
};

class Actor
{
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
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual Race* GetRace();

    char pad08[0xe0 - 0x8];
    TESNPC* npc;            // 0xe0

    int Actor_GetAnimationSex();
};

int Actor::Actor_GetAnimationSex()
{
    int result = 0;
    Race* race = GetRace();
    if (!race || !race->IsFlagged())
    {
        result = npc->GetSex();
        if (npc && npc->IsFlagged())
            result = result == 0;
    }
    return result;
}
}   // namespace ns_Actor_GetAnimationSex

// @f4 0x140d746a0
namespace ns_Actor_IsAutoCalc {
// Actor_IsAutoCalc: calls virtual function 76 of the object held at +0xE0.
// src: reasoned (name unknown)
class Inner {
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
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();  // 260
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner* inner;  // E0

    void Actor_IsAutoCalc();
};

void Object::Actor_IsAutoCalc()
{
    inner->Unk4C();
}
}   // namespace ns_Actor_IsAutoCalc

// @f4 0x140d746c0
namespace ns_Actor_TryMoveToMiddleLow {
// Moves the actor's process down to middle-low through the object at BSTSingletonSDMBase_pinstanceS_15 (ProcessLists_AddActorToTempChangeList), when bit 11 of its form flags is clear and its process is at level 3.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (AIProcess), processLevel after CommonLibF4 Actor.h
class AIProcess
{
public:
    unsigned char unknown000[0xDF];
    char processLevel;   // DF
};

// src: RTTI (Actor), members after CommonLibF4 TESForms.h and Actor.h
class Actor
{
public:
    virtual ~Actor();

    bool IsFlagSet(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    void TryMoveToMiddleLow();   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot B9; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x8];
    uint32_t formFlags;   // 010
    unsigned char unknown014[0x2EC];
    AIProcess* currentProcess;   // 300
};

class ProcessLists;

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;
void ProcessLists_AddActorToTempChangeList(ProcessLists* lists, Actor* actor);

void Actor::TryMoveToMiddleLow()
{
    if (!IsFlagSet(11) && currentProcess && currentProcess->processLevel == 3)
        ProcessLists_AddActorToTempChangeList(BSTSingletonSDMBase_pinstanceS_15, this);
}
}   // namespace ns_Actor_TryMoveToMiddleLow

// @f4 0x140d74700
namespace ns_Actor_OutsideSkyCellRange {
class TESObjectCELL;

// Listing uses aligned 128-bit loads/stores (movaps at +0x006f/+0x0072/+0x00c9/+0x00d4).
class __declspec(align(16)) NiPoint3A {
public:
  float x;
  float y;
  float z;

  NiPoint3A() {}
  NiPoint3A(float afX, float afY, float afZ) {
    x = afX;
    y = afY;
    z = afZ;
  }
  NiPoint3A(const NiPoint3A &arOther) {
    _mm_store_ps(&x, _mm_load_ps(&arOther.x));
  }
  NiPoint3A &operator=(const NiPoint3A &arOther) {
    _mm_store_ps(&x, _mm_load_ps(&arOther.x));
    return *this;
  }
  NiPoint3A operator-(const NiPoint3A &arOther) const {
    NiPoint3A res;
    _mm_store_ps(&res.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arOther.x)));
    return res;
  }
  float SqrXYLength() const {
    return x * x + y * y;
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *apObject = 0) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};

struct OBJ_REFR {
  NiPoint3A Angle;
  NiPoint3A Location;
  void *pObjectReference;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  TESObjectCELL *GetParentCell() const { return pParentCell; }
  const NiPoint3A &GetLocation() const { return data.Location; }
};

class Actor : public TESObjectREFR {
public:
  // Listing has no C++ EH unwind frame (sub rsp, 0x50 with no -2 state cookie); GetMount does not throw.
  bool GetMount(NiPointer<Actor> &arspMount) const throw();
  bool OutsideSkyCellRange() const;
};

class TES {
public:
  char pad00[0x48];
  int iCurrentGridX;
  int iCurrentGridY;
  int iCurrentQueuedX;
  int iCurrentQueuedY;
  TESObjectCELL *pInteriorCell;
  TESObjectCELL **pInteriorBuffer;
  TESObjectCELL **pExteriorBuffer;
  unsigned int iTempInteriorBufferSize;
  unsigned int iTempExteriorBufferSize;
  int iSaveGridX;
  int iSaveGridY;

  // Actor.obj has no C++ EH frame (sub rsp, 0x50; no -2 unwind state), forcing throw() under /EHsc.
  TESObjectCELL *GetSkyCell() const throw();
  TESObjectCELL *GetInterior() const { return pInteriorCell; }
};

extern TES *tes_2;
extern float TESObjectCELL_fSkyCellRefProcessDistanceMult_uValue_str;

// src: PC_PDB_2019 0x140d74700
bool Actor::OutsideSkyCellRange() const {
  bool bResult = true;
  if (tes_2->GetSkyCell() == GetParentCell()) {
    NiPointer<Actor> spMount;
    NiPoint3A checkLoc = (GetMount(spMount) && spMount) ? spMount->GetLocation() : GetLocation();
    TES *pTES = tes_2;
    float fMaxDist = TESObjectCELL_fSkyCellRefProcessDistanceMult_uValue_str * 4096.0f;
    float fMaxDistSq = fMaxDist * fMaxDist;
    int iGridX = pTES->iSaveGridX;
    int iGridY = pTES->iSaveGridY;
    if (!pTES->pInteriorCell)
      iGridY = pTES->iCurrentGridY;
    if (!pTES->pInteriorCell)
      iGridX = pTES->iCurrentGridX;
    NiPoint3A gridcenter(static_cast<float>(iGridX << 12), static_cast<float>(iGridY << 12), 0.0f);
    bResult = (gridcenter - checkLoc).SqrXYLength() > fMaxDistSq;
  }
  return bResult;
}
}   // namespace ns_Actor_OutsideSkyCellRange

// @f4 0x140d74840
namespace ns_Actor_TryChangeSkyCellActorsProcessLevel {
class Actor;
class NiAVObject;
class NiPoint3;
class TESObjectCELL;

enum IO_TASK_PRIORITY : int;

class TESForm {
protected:
    virtual ~TESForm();

    const void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESObjectREFR : public TESForm {
protected:
    void Set3D(NiAVObject* object, bool update) { GetReferenceVTable().set3D(this, object, update); }
    NiAVObject* Get3D() const { return GetReferenceVTable().get3D(this); }

    unsigned char referenceState[0xb8 - sizeof(TESForm)];
    TESObjectCELL* parentCell;

private:
    struct VTable {
        void* beforeSet3D[0x440 / sizeof(void*)];
        void (*set3D)(TESObjectREFR*, NiAVObject*, bool);
        void* beforeGet3D[3];
        NiAVObject* (*get3D)(const TESObjectREFR*);
    };

    const VTable& GetReferenceVTable() const { return **reinterpret_cast<const VTable* const*>(this); }
};

class TESObjectCELL {
public:
    static bool CheckRefWants3D(const TESObjectCELL* cell, const TESObjectREFR* reference);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* cell, bool includeSkyCell);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* cell, NiPoint3* position);
};

class ModelLoader {
public:
    void QueueReference(TESObjectREFR* reference, IO_TASK_PRIORITY priority, bool queueImmediately);
};

class ProcessLists {
public:
    void AddActorToTempChangeList(Actor* actor);
};

namespace TESObjectREFR_Events {
void SendObjectLoaded(unsigned int formID, bool loaded);
}

struct Record;
bool IsStateByteOne(const void* loader, const Record* reference);

extern TES* tes_2;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_14;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;

class Actor : public TESObjectREFR {
public:
    virtual bool TryChangeSkyCellActorsProcessLevel();
    bool OutsideSkyCellRange() const;

private:
    Actor* AsActor() { return formType == 0x41 ? this : 0; }
};

// src: PC_PDB_2019 0x140d74840
bool Actor::TryChangeSkyCellActorsProcessLevel()
{
    TESObjectCELL* cell = parentCell;
    if (Get3D() && (!cell || !tes_2->IsCellLoaded(cell, true) || OutsideSkyCellRange())) {
        Set3D(0, true);
        TESObjectREFR_Events::SendObjectLoaded(formID, false);
        BSTSingletonSDMBase_pinstanceS_15->AddActorToTempChangeList(AsActor());
        return true;
    }

    if (!Get3D() && !IsStateByteOne(BSTSingletonSDMBase_pinstanceS_14, reinterpret_cast<const Record*>(this)) && cell &&
        tes_2->IsCellLoaded(cell, true) && TESObjectCELL::CheckRefWants3D(cell, this)) {
        ModelLoader* loader = BSTSingletonSDMBase_pinstanceS_14;
        loader->QueueReference(this, tes_2->GetCellPriority(cell, 0), true);
        BSTSingletonSDMBase_pinstanceS_15->AddActorToTempChangeList(AsActor());
        return true;
    }
    return false;
}
}   // namespace ns_Actor_TryChangeSkyCellActorsProcessLevel

// @f4 0x140d74990
namespace ns_Actor_UpdateSkyCellSkin {
class TES;
class ModelLoader;
class NiAVObject;
class BipedAnim;
class ExtraDataList;
class TESBoundObject;
class TESObjectREFR;

struct BSTSmartPointerIntrusiveRefCount;
class NiPoint3;
enum IO_TASK_PRIORITY {};
enum RESET_3D_FLAGS {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(const BSTSmartPointer &r) : pPtr(r.pPtr) {}
  ~BSTSmartPointer() {}
};

class NiCamera {
public:
  char transform[0xa0];
  float x, y, z;
};
extern NiCamera *Main_WorldRootCamera();

class TESObjectCELL {
public:
  char form[0x10];
  unsigned uiFormFlags;
  bool GetFormFlag(unsigned uiBit) const { return ((uiFormFlags >> uiBit) & 1) != 0; }
};

class TESNPC {
public:
  char data[0x23c];
  unsigned short usFarDistance;
  char more[0x2a0 - 0x23e];
  TESBoundObject *pFarSkin;
  void InitParts(TESObjectREFR *apRef, const BSTSmartPointer<BipedAnim> &aspBipedAnim, bool abForceInitDefaultWorn);
};

class AIProcess {
public:
  char data[0xdf];
  unsigned char cProcessLevel;
  bool QFarGeometry() const;
  void SetFarGeometry(bool abFlags);
  void Set3DUpdateFlag(RESET_3D_FLAGS aeFlag);
};

extern TES *tes_2;
class TES {
public:
  static TES *GetSingleton() { return tes_2; }
  IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL *apCell, NiPoint3 *apPos);
};
extern ModelLoader *BSTSingletonSDMBase_pinstanceS_14;
class ModelLoader {
public:
  static ModelLoader *GetSingleton() { return BSTSingletonSDMBase_pinstanceS_14; }
  void QueueReference(TESObjectREFR *apRef, IO_TASK_PRIORITY aePriority, bool abAllowQueueReferenceQueuing);
};

class TESObjectREFR {
public:
  virtual void VMethod0();
  virtual void VMethod1();
  virtual void VMethod2();
  virtual void VMethod3();
  virtual void VMethod4();
  virtual void VMethod5();
  virtual void VMethod6();
  virtual void VMethod7();
  virtual void VMethod8();
  virtual void VMethod9();
  virtual void VMethod10();
  virtual void VMethod11();
  virtual void VMethod12();
  virtual void VMethod13();
  virtual void VMethod14();
  virtual void VMethod15();
  virtual void VMethod16();
  virtual void VMethod17();
  virtual void VMethod18();
  virtual void VMethod19();
  virtual void VMethod20();
  virtual void VMethod21();
  virtual void VMethod22();
  virtual void VMethod23();
  virtual void VMethod24();
  virtual void VMethod25();
  virtual void VMethod26();
  virtual void VMethod27();
  virtual void VMethod28();
  virtual void VMethod29();
  virtual void VMethod30();
  virtual void VMethod31();
  virtual void VMethod32();
  virtual void VMethod33();
  virtual void VMethod34();
  virtual void VMethod35();
  virtual void VMethod36();
  virtual void VMethod37();
  virtual void VMethod38();
  virtual void VMethod39();
  virtual void VMethod40();
  virtual void VMethod41();
  virtual void VMethod42();
  virtual void VMethod43();
  virtual void VMethod44();
  virtual void VMethod45();
  virtual void VMethod46();
  virtual void VMethod47();
  virtual void VMethod48();
  virtual void VMethod49();
  virtual void VMethod50();
  virtual void VMethod51();
  virtual void VMethod52();
  virtual void VMethod53();
  virtual void VMethod54();
  virtual void VMethod55();
  virtual void VMethod56();
  virtual void VMethod57();
  virtual void VMethod58();
  virtual void VMethod59();
  virtual void VMethod60();
  virtual void VMethod61();
  virtual void VMethod62();
  virtual void VMethod63();
  virtual void VMethod64();
  virtual void VMethod65();
  virtual void VMethod66();
  virtual void VMethod67();
  virtual void VMethod68();
  virtual void VMethod69();
  virtual void VMethod70();
  virtual void VMethod71();
  virtual void VMethod72();
  virtual void VMethod73();
  virtual void VMethod74();
  virtual void VMethod75();
  virtual void VMethod76();
  virtual void VMethod77();
  virtual void VMethod78();
  virtual void VMethod79();
  virtual void VMethod80();
  virtual void VMethod81();
  virtual void VMethod82();
  virtual void VMethod83();
  virtual void VMethod84();
  virtual void VMethod85();
  virtual void VMethod86();
  virtual void VMethod87();
  virtual void VMethod88();
  virtual void VMethod89();
  virtual void VMethod90();
  virtual void VMethod91();
  virtual void VMethod92();
  virtual void VMethod93();
  virtual void VMethod94();
  virtual void VMethod95();
  virtual void VMethod96();
  virtual void VMethod97();
  virtual void VMethod98();
  virtual void VMethod99();
  virtual void VMethod100();
  virtual void VMethod101();
  virtual void VMethod102();
  virtual void VMethod103();
  virtual void VMethod104();
  virtual void VMethod105();
  virtual void VMethod106();
  virtual void VMethod107();
  virtual void VMethod108();
  virtual void VMethod109();
  virtual void VMethod110();
  virtual void VMethod111();
  virtual void VMethod112();
  virtual void VMethod113();
  virtual void VMethod114();
  virtual void VMethod115();
  virtual void VMethod116();
  virtual void VMethod117();
  virtual void VMethod118();
  virtual void VMethod119();
  virtual void VMethod120();
  virtual void VMethod121();
  virtual void AddObjectToContainer(TESBoundObject *apObject, BSTSmartPointer<ExtraDataList> aspExtra, int aiCount, TESObjectREFR *apOldContainer, int aeReason);
  virtual void VMethod123();
  virtual void VMethod124();
  virtual void VMethod125();
  virtual void VMethod126();
  virtual void VMethod127();
  virtual void VMethod128();
  virtual void VMethod129();
  virtual void VMethod130();
  virtual void VMethod131();
  virtual void VMethod132();
  virtual void VMethod133();
  virtual void VMethod134();
  virtual void VMethod135();
  virtual void VMethod136();
  virtual void VMethod137();
  virtual void VMethod138();
  virtual void VMethod139();
  virtual NiAVObject *Get3D() const;
  virtual void VMethod141();
  virtual void VMethod142();
  virtual void VMethod143();
  virtual void VMethod144();
  virtual void VMethod145();
  virtual void VMethod146();
  virtual void VMethod147();
  virtual void VMethod148();
  virtual void VMethod149();
  virtual void VMethod150();
  virtual void VMethod151();
  virtual void VMethod152();
  virtual void VMethod153();
  virtual void VMethod154();
  virtual void VMethod155();
  virtual void VMethod156();
  virtual void VMethod157();
  virtual void VMethod158();
  virtual void VMethod159();
  virtual void VMethod160();
  virtual void VMethod161();
  virtual const BSTSmartPointer<BipedAnim> &GetBiped() const;
  char form[0xb8 - 8];
  TESObjectCELL *pParentCell;
  char loc[0xd0 - 0xc0];
  float x, y, z;
  char pad[0xe0 - 0xdc];
  TESBoundObject *pBaseObject;
  unsigned int GetInventoryObjectCount(const TESBoundObject *apObject) const;
};

class Actor : public TESObjectREFR {
public:
  char more[0x300 - 0xe8];
  AIProcess *pCurrentProcess;
  int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1; }
  TESNPC *GetNPC() const { return (TESNPC *)pBaseObject; }
  void RemoveFarSkinObject();
  bool UpdateSkyCellSkin();
};

// src: PC_PDB_2019 0x140d74990
bool Actor::UpdateSkyCellSkin() {
  if (GetProcessLevel() != 0)
    return false;
  TESObjectCELL *pCell = pParentCell;
  TESNPC *pNPC = GetNPC();
  TESBoundObject *pSkin = pNPC->pFarSkin;
  if (pCell && pCell->GetFormFlag(13) && pSkin) {
    NiCamera *pCamera = Main_WorldRootCamera();
    float dx = pCamera->x - x;
    float dy = pCamera->y - y;
    float dz = pCamera->z - z;
    float fFarDistance = (float)pNPC->usFarDistance;
    if (fFarDistance > 0.0f && dx * dx + dy * dy + dz * dz > fFarDistance * fFarDistance) {
      if (pCurrentProcess->QFarGeometry())
        return false;
      pCurrentProcess->SetFarGeometry(true);
      if (GetInventoryObjectCount(pSkin) == 0)
        AddObjectToContainer(pSkin, BSTSmartPointer<ExtraDataList>(), 1, 0, 0);
      if (Get3D()) {
        GetNPC()->InitParts(this, GetBiped(), true);
        ModelLoader::GetSingleton()->QueueReference(this, TES::GetSingleton()->GetCellPriority(pParentCell, 0), true);
        pCurrentProcess->Set3DUpdateFlag((RESET_3D_FLAGS)0x81);
      }
      return true;
    }
  }
  RemoveFarSkinObject();
  return false;
}
}   // namespace ns_Actor_UpdateSkyCellSkin

// @f4 0x140d74cb0
namespace ns_Actor_DoMoveToHigh {
extern void* BSTSingletonSDMBase_pinstanceS_15;
void Actor_MovetoHigh(void*);
void ProcessLists_RemoveActorFromTempChangeList(void*, void*);

void Actor_DoMoveToHigh(void* apArg1)
{
    Actor_MovetoHigh(apArg1);
    ProcessLists_RemoveActorFromTempChangeList(BSTSingletonSDMBase_pinstanceS_15, apArg1);
}
}   // namespace ns_Actor_DoMoveToHigh

// @f4 0x140d74ce0
namespace ns_Actor_SaveGameTest {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
    uint8_t pad8[0x8];
    unsigned int m10; // +0x10
    uint8_t pad14[0x428];
    unsigned int m43c; // +0x43c
};

extern void* pPlayer_2;
void TESObjectREFR_SaveGameTest(void*);
void Actor_Kill(void*, int, float, unsigned char, unsigned char);
void Actor_StartCombat(void*, void*, int);

void Actor_SaveGameTest(Object* apArg1)
{
    TESObjectREFR_SaveGameTest(apArg1);
    uint8_t flag = (uint8_t)(apArg1->m43c >> 18) & 1;
    if ((flag & flag) == 0)
    {
        if ((((uint8_t)(apArg1->m10 >> 11) & 1)) == 0)
        {
            if ((((uint8_t)(apArg1->m10 >> 5) & 1)) == 0)
            {
                if (apArg1->vf192(0) == 0)
                {
                    Actor_StartCombat(apArg1, pPlayer_2, 0);
                    Actor_Kill(apArg1, 0, 0.0f, 1, 0);
                }
            }
        }
    }
}
}   // namespace ns_Actor_SaveGameTest

// @f4 0x140d74d60
namespace ns_Actor_ShouldActorReset {
void Actor_ShouldReset();

void Actor_ShouldActorReset(void)
{
    Actor_ShouldReset();
    return;
}
}   // namespace ns_Actor_ShouldActorReset

// @f4 0x140d74d70
namespace ns_Actor_TryUpdateActorLastSeenTime {
struct Process
{
    uint32_t GetState() const { return state; }

    uint64_t unk00[27];
    uint8_t  unkD8[7];
    uint8_t  state; // 0xDF
};

struct Info
{
    uint64_t unk00[6];
    uint16_t unk30;
    uint8_t  flags; // 0x32
};

struct Clock;
extern Clock* BSTSingletonSDMBase_pinstanceS_34;

uint32_t Calendar_GetHoursPassed(Clock* clock);
void     BGSLocation_SetRefMetaDataSeenTime(uint32_t formID, uint32_t value);

struct Actor
{
    bool            TESObjectREFR_HasLocationRefType(uint32_t unk);
    Info* TESObjectREFR_GetEncounterZone();
    bool            TESObjectREFR_GetRefRespawns();
    void            Actor_TryUpdateActorLastSeenTime();

    uint64_t           unk000;
    uint64_t           unk008;
    uint32_t           unk010;
    uint32_t           formID;  // 0x14
    uint64_t           unk018[93];
    Process* process; // 0x300
    uint64_t           unk308[46];
    uint32_t           stamp;   // 0x478
};

// Stamps the actor with the current time and reports it, or reports "none" when the actor does not qualify.
void Actor::Actor_TryUpdateActorLastSeenTime()
{
    uint32_t state = process ? process->GetState() : 1;
    if (state == 0)
    {
        stamp = Calendar_GetHoursPassed(BSTSingletonSDMBase_pinstanceS_34);
        if (TESObjectREFR_HasLocationRefType(0))
        {
            uint32_t value = stamp;
            Info* info = TESObjectREFR_GetEncounterZone();
            if ((info && (info->flags & 1)) || !TESObjectREFR_GetRefRespawns())
            {
                value = 0xFFFFFFFF;
            }
            BGSLocation_SetRefMetaDataSeenTime(formID, value);
        }
    }
}
}   // namespace ns_Actor_TryUpdateActorLastSeenTime

// @f4 0x140d7f140
namespace ns_Actor_FindClosestLandingZone {
struct NiPoint3_140d7f140;
struct ExtraData;
struct TESWorldSpace;

struct RefCounted {
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct TESObjectREFR {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted refCounted;
};

struct NiPointer {
    TESObjectREFR* ptr;
};

struct Handle {
    uint64_t value;
};

struct OutSlot {
    uint32_t value;
};

struct Actor {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraData* extraData;
};

Handle ExtraDataList_GetForcedLandingMarker(ExtraData* data, OutSlot* out);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(Handle handle, NiPointer* result);
TESWorldSpace* TESObjectREFR_GetWorldSpace(Actor* actor);
TESObjectREFR* TESWorldSpace_FindClosestLandingZone(TESWorldSpace* world, const NiPoint3_140d7f140* location, bool land, bool crash);

TESObjectREFR* Actor_FindClosestLandingZone(Actor* actor, const NiPoint3_140d7f140& location, bool land, bool crash)
{
    NiPointer marker;
    OutSlot out;

    Handle handle = ExtraDataList_GetForcedLandingMarker(actor->extraData, &out);
    marker.ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, &marker);

    TESObjectREFR* markerPtr = marker.ptr;
    if (markerPtr == 0)
    {
        TESWorldSpace* world = TESObjectREFR_GetWorldSpace(actor);
        if (world == 0)
            return 0;
        return TESWorldSpace_FindClosestLandingZone(world, &location, land, crash);
    }

    RefCounted& counter = markerPtr->refCounted;
    long refs = _InterlockedExchangeAdd(&counter.refCount, -1) - 1;
    if ((refs & 0x3ff) == 0)
        counter.unk08();
    return markerPtr;
}
}   // namespace ns_Actor_FindClosestLandingZone

// @f4 0x140d7f2b0
namespace ns_Actor_FindClosestPerch {
void* TESObjectREFR_GetWorldSpace();
void TESWorldSpace_FindClosestPerch(void*, void*);

void Actor_FindClosestPerch(void*, void* object)
{
    void* result = TESObjectREFR_GetWorldSpace();
    if (result != 0) {
        TESWorldSpace_FindClosestPerch(result, object);
    }
}
}   // namespace ns_Actor_FindClosestPerch

// @f4 0x140d7f2e0
namespace ns_Actor_GetAnimationMoveDelta {
class Actor;
class NiAVObject;
class PlayerCharacter;
class BGSBodyPartData;
struct BGSBodyPart {
  BSFixedString partNode;
};
struct ActorMethods {
  void *referenceMethods[140];
  NiAVObject *(*Get3D)(const Actor *);
  void *actorMethods[51];
  bool (*IsDead)(const Actor *, bool);
};
class Actor {
public:
  ActorMethods *methods;
  char referenceState[0xc0 - sizeof(ActorMethods *)];
  NiPoint3 Angle;
  char positionAndState[0x130 - 0xcc];
  unsigned nMoveMode : 14, nFlyState : 3, nLifeState : 4, nKnockState : 4;
  char processState[0x484 - 0x134];
  unsigned nVisFlags;
  bool GetAnimationMoveDelta(NiPoint3 &aMoveDelta);
};

extern PlayerCharacter *pPlayer_2;
extern const NiPoint3 NiPoint3_ZERO_2;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
extern bool PlayerCharacter_IsSleepingorResting(PlayerCharacter *);
extern BGSBodyPartData *Actor_GetBodyPartData(const Actor *);
extern BGSBodyPart *BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(const BGSBodyPartData *, int);
extern const char *BSFixedString_QString(const BSFixedString *);
extern NiAVObject *TESObjectREFR_Get3D_void(const Actor *);
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *, const BSFixedString &, bool,
                                 bool);
extern void AnimationUtils_SetBipTransform(NiAVObject *, NiAVObject *, NiPoint3 &, bool);
namespace DirectX {
void XMScalarSinCos(float *, float *, float);
}

struct NiMatrix3 {
  __m128 entry[3];

  void MakeZRotation(float angle) {
    float sine, cosine;
    DirectX::XMScalarSinCos(&sine, &cosine, angle);
    entry[0] = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    entry[1] =
        _mm_mul_ps(_mm_shuffle_ps(entry[0], entry[0], 0xe1), DirectX_g_XMNegateX);
    entry[2] = DirectX_g_XMIdentityR2;
  }
  NiPoint3 operator*(const NiPoint3 &point) const {
    NiPoint3 result;
    result.y = point.x * entry[1].m128_f32[0] + point.y * entry[1].m128_f32[1] +
               point.z * entry[1].m128_f32[2];
    result.z = point.x * entry[2].m128_f32[0] + point.y * entry[2].m128_f32[1] +
               point.z * entry[2].m128_f32[2];
    result.x = point.x * entry[0].m128_f32[0] + point.y * entry[0].m128_f32[1] +
               point.z * entry[0].m128_f32[2];
    return result;
  }
};

// src: PC_PDB_2019 0x140d7f2e0
bool Actor::GetAnimationMoveDelta(NiPoint3 &aMoveDelta) {
  bool result;
  if (methods->Get3D(this) && (nVisFlags & 7) == 7 &&
      !PlayerCharacter_IsSleepingorResting(pPlayer_2)) {
    if ((nKnockState == 0 || nKnockState == 7) &&
        !methods->IsDead(this, false)) {
      result = true;
    } else {
      NiAVObject *nonAccum = 0;
      BGSBodyPartData *parts = Actor_GetBodyPartData(this);
      if (parts) {
        const BSFixedString &node = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(parts, 0)->partNode;
        if (BSFixedString_QString(&node))
          nonAccum = BSUtilities_GetObjectByName(TESObjectREFR_Get3D_void(this), node, true, true);
      }
      AnimationUtils_SetBipTransform(TESObjectREFR_Get3D_void(this), nonAccum, aMoveDelta,
                    !methods->IsDead(this, false));
      NiMatrix3 rotation;
      rotation.MakeZRotation(-Angle.z);
      const NiPoint3 rotated = rotation * aMoveDelta;
      aMoveDelta.x = rotated.x;
      aMoveDelta.y = rotated.y;
      aMoveDelta.z = rotated.z;
      return true;
    }
  } else
    result = false;
  aMoveDelta.x = NiPoint3_ZERO_2.x;
  aMoveDelta.y = NiPoint3_ZERO_2.y;
  aMoveDelta.z = NiPoint3_ZERO_2.z;
  return result;
}
}   // namespace ns_Actor_GetAnimationMoveDelta

// @f4 0x140d7f520
namespace ns_Actor_MediatorCallback {
enum BSEventNotifyControl
{
    kNotifyContinue,
    kNotifyStop
};
struct AnimationNotification;
class NotificationReceiver
{
public:
    virtual ~NotificationReceiver();
    virtual BSEventNotifyControl Receive(const AnimationNotification& notification, const void* eventData);
};
struct NotifiedObject
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    NotificationReceiver receiver;      // 0x38
};
struct AnimationNotification
{
    NotifiedObject* object;     // 0x00
};

// Passes a notification on to the object it names; 0 when it names none.
BSEventNotifyControl Actor_MediatorCallback(const AnimationNotification& notification, const void* eventData)
{
    NotifiedObject* object = notification.object;
    if (object)
        return object->receiver.Receive(notification, eventData);
    return kNotifyContinue;
}
}   // namespace ns_Actor_MediatorCallback

// @f4 0x140d7f570
namespace ns_Actor_GetCurrentPackageCoordinate {
void AIProcess_GetCurrentPackageLocation(char*, char*, char*);
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* Actor_GetCurrentPackageCoordinate(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        AIProcess_GetCurrentPackageLocation(value1, arg1, arg0);
        return arg1;
    }
    float value2 = NiPoint3_ZERO_2;
    *reinterpret_cast<float*>(arg1) = value2;
    float value3 = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>((arg1 + 0x4)) = value3;
    float value4 = NiPoint3_ZERO_z;
    *reinterpret_cast<float*>((arg1 + 0x8)) = value4;
    return arg1;
}
}   // namespace ns_Actor_GetCurrentPackageCoordinate

// @f4 0x140d7f620
namespace ns_Actor_GetCurrentPackageLocation {
char* AIProcess_GetPackageThatIsRunning_AIProcess_2(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* Actor_GetCurrentPackageLocation(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        char* result2 = AIProcess_GetPackageThatIsRunning_AIProcess_2(value1);
        if (result2 != 0) {
            char* value3 = *reinterpret_cast<char**>((result2 + 0x38));
            return value3;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_Actor_GetCurrentPackageLocation

// @f4 0x140d7f650
namespace ns_Actor_GetCurrentTarget {
class TESObjectREFR;
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : v(o.v) {}
    uint32_t v;
};

class AIProcess
{
public:
    bool IsRunningRunOnce() const;
};
void AIProcess_GetTarget(AIProcess* process, BSPointerHandle* out);
extern BSPointerHandle BSUntypedPointerHandle_21_5_hNull;

class Actor
{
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
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual bool IsInRunOnceAI();
    char pad[0x300 - 8];
    AIProcess* pCurrentProcess;
    char pad2[0x380 - 0x308];
    BSPointerHandle hCurrentTarget;
    bool IsFleeing();
    BSPointerHandle GetCurrentTarget();
};

// src: PC_PDB_2019 0x140d7f650
BSPointerHandle Actor::GetCurrentTarget()
{
    BSPointerHandle result;
    if (pCurrentProcess) {
        if (IsInRunOnceAI() && (!pCurrentProcess->IsRunningRunOnce() || IsFleeing())) {
            result = hCurrentTarget;
        } else {
            AIProcess_GetTarget(pCurrentProcess, &result);
        }
    } else {
        result = BSUntypedPointerHandle_21_5_hNull;
    }
    return result;
}
}   // namespace ns_Actor_GetCurrentTarget

// @f4 0x140d7f6f0
namespace ns_Actor_SetCurrentTarget {
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*);
void AIProcess_SetTarget(char*, char*, uint32_t*);
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_SetCurrentTarget(char* arg0, char* arg1)
{
    uint32_t out1;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        if (arg1 != 0) {
            uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
            if ((value2 & 0x3FF) == 0) {
                uint32_t value4 = BSUntypedPointerHandle_21_5_hNull;
                out1 = value4;
            } else {
                BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out1);
            }
            char* value6 = *reinterpret_cast<char**>((arg0 + 0x300));
            AIProcess_SetTarget(value6, arg0, &out1);
            return;
        }
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out1);
        char* value9 = *reinterpret_cast<char**>((arg0 + 0x300));
        AIProcess_SetTarget(value9, arg0, &out1);
    }
}
}   // namespace ns_Actor_SetCurrentTarget

// @f4 0x140d7f750
namespace ns_Actor_GetCurrentPackageTarget {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* Actor_GetCurrentPackageTarget(char* arg0, char* arg1)
{
    uint32_t value1 = BSUntypedPointerHandle_21_5_hNull;
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value2 != 0) {
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value2 + 0x30));
        *reinterpret_cast<uint32_t*>(arg1) = value3;
    }
    return arg1;
}
}   // namespace ns_Actor_GetCurrentPackageTarget

// @f4 0x140d7f780
namespace ns_Actor_GetCurrentEditorPackage {
extern "C" bool TESPackage_IsInterruptPackage(void* self);
extern "C" void* ExtraDataList_GetPackageExtra(void* self);

struct Cls {
    uint8_t unk00[0x100];
    void* ptr100;
    uint8_t unk108[0x1f8];
    void* ptr300;
};

extern "C" void* Actor_GetCurrentEditorPackage(Cls* self)
{
    void* p = self->ptr300;
    if (p != nullptr) {
        void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x20);
        if (q == nullptr || TESPackage_IsInterruptPackage(q)) {
            return ExtraDataList_GetPackageExtra(self->ptr100);
        }
        return q;
    }
    return nullptr;
}
}   // namespace ns_Actor_GetCurrentEditorPackage

// @f4 0x140d7f7f0
namespace ns_Actor_CheckForCurrentAliasPackage {
extern "C" void* ExtraDataList_GetCurrentAliasPackage(void* extraDataList, void* self);

struct Actor_CheckForCurrentAliasPackage_Struct;

typedef uint8_t (*Actor_CheckForCurrentAliasPackage_VFunc)(Actor_CheckForCurrentAliasPackage_Struct*, uint8_t);

struct Actor_CheckForCurrentAliasPackage_VTable {
    uint64_t unk_field_1[192];
    Actor_CheckForCurrentAliasPackage_VFunc func600;
};

struct Actor_CheckForCurrentAliasPackage_Struct {
    Actor_CheckForCurrentAliasPackage_VTable* vtable;
    uint8_t unk08[0xF8];
    uint64_t unk100;
    uint8_t unk108[0x28];
    uint32_t unk130;
};

extern "C" void* Actor_CheckForCurrentAliasPackage(Actor_CheckForCurrentAliasPackage_Struct* self)
{
    uint8_t result = self->vtable->func600(self, 1);
    if (result == 0) {
        if ((self->unk130 & 0x1E0000) != 0x80000) {
            return ExtraDataList_GetCurrentAliasPackage((void*)self->unk100, self);
        }
    }
    return nullptr;
}
}   // namespace ns_Actor_CheckForCurrentAliasPackage

// @f4 0x140d7f840
namespace ns_Actor_GetPackageSetAsPcurrent {
struct Object;
struct Type1_300;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
	char pad108[0x1f8];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x20];
	unsigned __int64 u20;
};

unsigned char TESPackage_IsInterruptPackage(unsigned __int64);
unsigned __int64 ExtraDataList_GetPackageExtra(unsigned __int64);

unsigned __int64 Actor_GetPackageSetAsPcurrent(Object* apThis)
{
	Type1_300* v0 = (Type1_300*)apThis->p300;
	if (v0)
	{
	unsigned __int64 v1 = v0->u20;
	if (v1)
	{
	unsigned char r0 = TESPackage_IsInterruptPackage(v1);
	if ((unsigned char)r0)
	{
	return ExtraDataList_GetPackageExtra(apThis->u100);

	}
	}
	return v1;
	}
	return 0;
}
}   // namespace ns_Actor_GetPackageSetAsPcurrent

// @f4 0x140d7f8b0
namespace ns_Actor_UnlockLockDoorsProcedure {
struct Globals
{
    char pad[0x360];
    uint32_t flags;   // 0x360
    bool IsBit1() const { return (flags >> 1) & 1; }
};

extern Globals* pSaveLoadGame_2;
extern void* BSTSingletonSDMBase_pinstanceS_17;
extern const float real_459c4000;

struct Target
{
    char pad[0x20];
    void* q;   // 0x20
};

struct Holder
{
    char pad[0x300];
    Target* target;   // 0x300
};

bool TESPackage_IsInterruptPackage(void* q);
bool TESPackage_GetUnlockDoorsAtStart(void* q);
void TESDataHandler_EnumReferencesCloseToPoint_TESDataHandler(void* manager, void* r, void* d0, float f, void* d0b, float f2, void (*callback)(), void* self);
void AIProcessUtils_UnLockDoorsatLocation();

class Object
{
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
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual bool Slot192(void* arg);

    char pad08[0xb8 - 8];
    void* r;                    // 0xb8
    char padc0[0xd0 - 0xc0];
    char d0[0x30];              // 0xd0
    char pad100[0x300 - 0x100];
    void* p;                    // 0x300

    void Actor_UnlockLockDoorsProcedure();
};

void Object::Actor_UnlockLockDoorsProcedure()
{
    if (p && !Slot192(0) && !pSaveLoadGame_2->IsBit1())
    {
        void* q = ((Target*)p)->q;
        if (q && r && !TESPackage_IsInterruptPackage(q) && TESPackage_GetUnlockDoorsAtStart(q))
            TESDataHandler_EnumReferencesCloseToPoint_TESDataHandler(BSTSingletonSDMBase_pinstanceS_17, r, d0, real_459c4000, d0, real_459c4000, AIProcessUtils_UnLockDoorsatLocation, this);
    }
}
}   // namespace ns_Actor_UnlockLockDoorsProcedure

// @f4 0x140d7ff20
namespace ns_Actor_EvaluatePackageAfter3DLoaded {
// addr: 0x140d7ff20
// src: public symbols PC_PDB_2019 0x140d7ff20 (Actor::EvaluatePackageAfter3DLoaded)

class Calendar { public: float Calendar_GetHour() const; };
extern Calendar* BSTSingletonSDMBase_pinstanceS_34;   // calendar singleton
class AIProcess { public: void AIProcess_SetLastTimeProcessed(float afTime, bool abHigh); };   // SetLastTimeProcessed

struct BitFlags {
    uint32_t uiFlags;
    void Set(uint32_t auiMask, bool abSet) {
        if (abSet) uiFlags |= auiMask;
        else uiFlags &= ~auiMask;
    }
};

class Actor_140d7ff20 {
public:
    void Actor_EvaluatePackageAfter3DLoaded(bool abResetAI);
    char pad000[0x2d0];
    BitFlags boolBits;            // 2d0
    char pad2d4[0x300 - 0x2d4];
    AIProcess* currentProcess;    // 300
    char pad308[0x440 - 0x308];
    BitFlags boolFlags;           // 440
};

void Actor_140d7ff20::Actor_EvaluatePackageAfter3DLoaded(bool abResetAI) {
    boolFlags.uiFlags |= 4;
    boolBits.Set(0x10000, true);
    boolBits.Set(0x20000, abResetAI);
    if (currentProcess)
        currentProcess->AIProcess_SetLastTimeProcessed(BSTSingletonSDMBase_pinstanceS_34->Calendar_GetHour() - 1.0f, false);
}
}   // namespace ns_Actor_EvaluatePackageAfter3DLoaded

// @f4 0x140d7ffa0
namespace ns_Actor_InitiateDoNothingPackage {
// Creates a pending message (type 0x1b) for an object, flags it and sends it, unless the
// object's state is too far along. Runs with the memory context set to 0x6d.

extern __declspec(thread) uint32_t etMemContextS_2;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct Message {
    uint8_t unk00[0x20];
    uint32_t flags;  // +0x20
};

struct StateInfo {
    uint8_t unk00[0xdf];
    uint8_t state;   // +0xdf
};

Message* TESPackage_CreatePackage(uint32_t type);
void TESPackage_CalculateProcedureType(Message* message, int arg);

class Sender {
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V00a();
    virtual void V00b();
    virtual void V00c();
    virtual void V00d();
    virtual void V00e();
    virtual void V00f();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V01a();
    virtual void V01b();
    virtual void V01c();
    virtual void V01d();
    virtual void V01e();
    virtual void V01f();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V02a();
    virtual void V02b();
    virtual void V02c();
    virtual void V02d();
    virtual void V02e();
    virtual void V02f();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V03a();
    virtual void V03b();
    virtual void V03c();
    virtual void V03d();
    virtual void V03e();
    virtual void V03f();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V04a();
    virtual void V04b();
    virtual void V04c();
    virtual void V04d();
    virtual void V04e();
    virtual void V04f();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V05a();
    virtual void V05b();
    virtual void V05c();
    virtual void V05d();
    virtual void V05e();
    virtual void V05f();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V06a();
    virtual void V06b();
    virtual void V06c();
    virtual void V06d();
    virtual void V06e();
    virtual void V06f();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V07a();
    virtual void V07b();
    virtual void V07c();
    virtual void V07d();
    virtual void V07e();
    virtual void V07f();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V08a();
    virtual void V08b();
    virtual void V08c();
    virtual void V08d();
    virtual void V08e();
    virtual void V08f();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V09a();
    virtual void V09b();
    virtual void V09c();
    virtual void V09d();
    virtual void V09e();
    virtual void V09f();
    virtual void V0a0();
    virtual void V0a1();
    virtual void V0a2();
    virtual void V0a3();
    virtual void V0a4();
    virtual void V0a5();
    virtual void V0a6();
    virtual void V0a7();
    virtual void V0a8();
    virtual void V0a9();
    virtual void V0aa();
    virtual void V0ab();
    virtual void V0ac();
    virtual void V0ad();
    virtual void V0ae();
    virtual void V0af();
    virtual void V0b0();
    virtual void V0b1();
    virtual void V0b2();
    virtual void V0b3();
    virtual void V0b4();
    virtual void V0b5();
    virtual void V0b6();
    virtual void V0b7();
    virtual void V0b8();
    virtual void V0b9();
    virtual void V0ba();
    virtual void V0bb();
    virtual void V0bc();
    virtual void V0bd();
    virtual void V0be();
    virtual void V0bf();
    virtual void V0c0();
    virtual void V0c1();
    virtual void V0c2();
    virtual void V0c3();
    virtual void V0c4();
    virtual void V0c5();
    virtual void V0c6();
    virtual void V0c7();
    virtual void V0c8();
    virtual void V0c9();
    virtual void V0ca();
    virtual void V0cb();
    virtual void V0cc();
    virtual void V0cd();
    virtual void V0ce();
    virtual void V0cf();
    virtual void V0d0();
    virtual void V0d1();
    virtual void V0d2();
    virtual void V0d3();
    virtual void V0d4();
    virtual void V0d5();
    virtual void V0d6();
    virtual void V0d7();
    virtual void V0d8();
    virtual void V0d9();
    virtual void V0da();
    virtual void V0db();
    virtual void V0dc();
    virtual void V0dd();
    virtual void V0de();
    virtual void V0df();
    virtual void V0e0();
    virtual void V0e1();
    virtual void V0e2();
    virtual void V0e3();
    virtual void V0e4();
    virtual void V0e5();
    virtual void V0e6();
    virtual void V0e7();
    virtual void V0e8();
    virtual void V0e9();
    virtual void V0ea();
    virtual void V0eb();
    virtual void V0ec();
    virtual void V0ed();
    virtual void V0ee();
    virtual void V0ef();
    virtual void V0f0();
    virtual void V0f1();
    virtual void V0f2();
    virtual void V0f3();
    virtual void V0f4();
    virtual void V0f5();
    virtual void V0f6();
    virtual void V0f7();
    virtual void V0f8();
    virtual void V0f9();
    virtual void Send(Message* message, int arg, bool flag, uint8_t extra);  // +0x7d0
    uint8_t unk08[0x2f8];
    StateInfo* info;  // +0x300
    void Notify();
};

void Actor_InitiateDoNothingPackage(Sender* self)
{
    ContextSave save(0x6d);
    StateInfo* info = self->info;
    if (info && info->state < 2) {
        Message* message = TESPackage_CreatePackage(0x1b);
        message->flags |= 4;
        TESPackage_CalculateProcedureType(message, 0);
        self->Send(message, 0, true, 0);
    }
    save.Restore();
}
}   // namespace ns_Actor_InitiateDoNothingPackage

// @f4 0x140d89200
namespace ns_Actor_FinalizeInitPackageLocationsFromPathing {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
    uint8_t padc0[0x8];
    float mc8; // +0xc8
    uint8_t padcc[0x4];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x2f];
    void* m100; // +0x100
    uint8_t pad108[0x1f8];
    void* m300; // +0x300
};

void* ExtraDataList_GetPackageStartLocation(void*);
void* ExtraDataList_AddBadPositionExtra(void*, void*, float, void*);
void* TESObjectREFR_GetWorldSpace(void*);
void* TESObjectREFR_SetPackageStartLocation(void*, void*, void*, void*, float);
void* Actor_WarpActorAndFollowers_Actor(void*, void*, float, float, void*, void*, unsigned char, unsigned char, unsigned char);
void* AIProcess_GetPackageThatIsRunning_AIProcess_2(void*);

void Actor_FinalizeInitPackageLocationsFromPathing(Object* apArg1, void* apArg2, float apArg3, void* apArg4, void* apArg5)
{
    ExtraDataList_AddBadPositionExtra(apArg1->m100, apArg2, apArg3, apArg4);
    Actor_WarpActorAndFollowers_Actor(apArg1, apArg2, apArg3, 0.0f, apArg4, apArg5, 1, 0, 0);
    void* result3 = ExtraDataList_GetPackageStartLocation(apArg1->m100);
    void* value9 = apArg2;
    if (result3 != 0 && apArg1->m300 != 0)
    {
        void* __restrict result4 = AIProcess_GetPackageThatIsRunning_AIProcess_2(apArg1->m300);
        void* value8 = apArg2;
        if (result4 != 0)
        {
            void* value5 = apArg1->mb8;
            TESObjectREFR_SetPackageStartLocation(apArg1, (TESObjectREFR_GetWorldSpace(apArg1)), value5, &apArg1->md0, apArg1->mc8);
            value8 = value5;
        }
        value9 = value8;
    }
}
}   // namespace ns_Actor_FinalizeInitPackageLocationsFromPathing

// @f4 0x140d89690
namespace ns_Actor_GetActorHandle {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void* out, void* src);

struct TESObjectREFR_GetHandle_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" uint32_t* Actor_GetActorHandle(TESObjectREFR_GetHandle_Struct* self, uint32_t* out)
{
    if (self != nullptr && (self->unk28 & 0x3FF) == 0) {
        *out = BSUntypedPointerHandle_21_5_hNull;
        return out;
    }
    BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(out, self);
    return out;
}
}   // namespace ns_Actor_GetActorHandle

// @f4 0x140d896e0
namespace ns_Actor_GetEyeLevel {
// src: PC_PDB_2019 0x140d896e0 (Actor::GetEyeLevel, Game/AI/Actor.cpp)

class PlayerCamera
{
public:
    float Get3rdPersonCameraEyeHeight();
};

struct CachedValues
{
    char pad00[0x14];
    float cachedEyeLevel;  // 14
    char pad18[0x14];
    uint32_t flags;        // 2c

    bool IsEyeLevelDirty() const { return !((flags >> 9) & 1); }
};

class AIProcess
{
public:
    char pad00[0x58];
    CachedValues* cachedValues;  // 58

    const CachedValues* GetCachedValues() const { return cachedValues; }
};

class Actor;
extern Actor* TESObjectREFR_pPlayerRefr;          // player character
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;   // PlayerCamera::pinstanceS

class Actor
{
public:
    float GetEyeLevel() const;
    float CalculateCachedEyeLevel() const;

    char pad000[0x300];
    AIProcess* pCurrentProcess;  // 300
};

float Actor::GetEyeLevel() const
{
    if (this == TESObjectREFR_pPlayerRefr) {
        return BSTSingletonSDMBase_pinstanceS_6->Get3rdPersonCameraEyeHeight();
    }
    const CachedValues* cached = pCurrentProcess ? pCurrentProcess->GetCachedValues() : 0;
    if (cached && !cached->IsEyeLevelDirty()) {
        return cached->cachedEyeLevel;
    }
    return CalculateCachedEyeLevel();
}
}   // namespace ns_Actor_GetEyeLevel

// @f4 0x140d89a10
namespace ns_Actor_GetReach {
struct BSIntrusiveRefCounted {
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* ptr = pPtr;
        if (ptr && ptr->DecRef() == 0) {
            delete ptr;
        }
    }

    T* get() const { return pPtr; }

private:
    T* pPtr;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class TESObjectWEAP : public TESForm {
public:
    struct InstanceData : public TBO_InstanceData {
        uint8_t precedingReach[0xcc - sizeof(TBO_InstanceData)];
        float reach;
    };

    uint8_t precedingWeaponData[0x198 - sizeof(TESForm)];
    InstanceData weaponData;
};

class BGSObjectInstance {
protected:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    const T* GetObject() const { return static_cast<const T*>(pObject); }
    const typename T::InstanceData* GetInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(spInstanceData.get());
    }
};

class Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    float GetReach() const;
};

// src: PC_PDB_2019 0x140d89a10
float Actor::GetReach() const
{
    const BGSObjectInstanceT<TESObjectWEAP> weapon = GetUnarmedWeapon();
    const TESObjectWEAP::InstanceData* data = weapon.GetInstanceData();
    return data ? data->reach : weapon.GetObject()->weaponData.reach;
}
}   // namespace ns_Actor_GetReach

// @f4 0x140d89a70
namespace ns_Actor_GetEyeVector {
// src: reasoned name (DirectXMath SSE path, Windows 8 SDK)
namespace DirectX
{
typedef __m128 XMVECTOR;

struct __declspec(align(16)) XMVECTORF32 {
    union {
        float f[4];
        XMVECTOR v;
    };
    operator XMVECTOR() const { return v; }
};

extern const XMVECTORF32 g_XMIdentityR3;

void XMScalarSinCos(float* pSin, float* pCos, float Value);   // 0x14018a1b0

struct __declspec(align(16)) XMMATRIX {
    XMVECTOR r[4];
    XMMATRIX() {}
};
}

// DirectXMath constants without a name in the map
extern const DirectX::XMVECTORF32 DirectX_g_XMIdentityR2;  // g_XMIdentityR2
extern const DirectX::XMVECTORF32 DirectX_g_XMNegateX;  // g_XMNegateX

namespace DirectX
{
inline XMMATRIX XMMatrixRotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    M.r[1] = vCos;
    M.r[2] = DirectX_g_XMIdentityR2;
    M.r[3] = g_XMIdentityR3;
    return M;
}
}

// src: PC_PDB_2019 (NiMatrix3: three 16-byte rows)
class NiMatrix3 {
public:
    union NiPoint4 { DirectX::XMVECTOR v; float pt[4]; } entry[3];
    NiMatrix3() {}
    explicit NiMatrix3(const DirectX::XMMATRIX& m)
    {
        _mm_store_ps(entry[0].pt, m.r[0]);
        _mm_store_ps(entry[1].pt, m.r[1]);
        _mm_store_ps(entry[2].pt, m.r[2]);
    }
    DirectX::XMVECTOR GetRowV(int i) const { return _mm_load_ps(entry[i].pt); }
    void MakeZRotation(float fAngle) { *this = NiMatrix3(DirectX::XMMatrixRotationZ(-fAngle)); }
    NiPoint3 GetRow(int i) const
    {
        DirectX::XMVECTOR v = GetRowV(i);
        NiPoint3 r;
        r.x = _mm_cvtss_f32(v);
        r.y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)));
        r.z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)));
        return r;
    }
};

class PlayerCamera {
public:
    float Get3rdPersonCameraEyeHeight();   // 0x14124a040
};
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;   // PlayerCamera::pinstanceS

// src: CommonLibF4 (AIProcess cached values, eye level at 0x14, flags at 0x2c)
struct CachedValues {
    float fCachedRadius;        // 0x00
    float fCachedWidth;         // 0x04
    float fCachedLength;        // 0x08
    float fCachedForwardLength; // 0x0c
    float fCachedDPS;           // 0x10
    float fCachedEyeLevel;      // 0x14
    char pad18[0x2c - 0x18];
    union {
        unsigned int uiFlags;       // 0x2c
        struct {
            unsigned int uiLowFlags : 9;
            unsigned int bEyeLevelCached : 1;   // bit 9
            unsigned int uiHighFlags : 22;
        };
    };
    bool IsEyeLevelDirty() const { return !bEyeLevelCached; }
};

class AIProcess {
public:
    char pad00[0x58];
    CachedValues* pCachedValues;   // 0x58

    CachedValues* GetCachedValues() const { return pCachedValues; }
};

class Actor;
extern Actor* TESObjectREFR_pPlayerRefr;   // the player reference

// src: PC_PDB_2019 (Actor, 0x490 bytes; vtable slots by offset, GetEyeHeading at 0x638, GetEyeVector slot 231)
class Actor {
public:
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018(); virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058(); virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098(); virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8(); virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118(); virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158(); virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198(); virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8(); virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218(); virtual void v220(); virtual void v228(); virtual void v230(); virtual void v238();
    virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258(); virtual void v260(); virtual void v268(); virtual void v270(); virtual void v278();
    virtual void v280(); virtual void v288(); virtual void v290(); virtual void v298(); virtual void v2a0(); virtual void v2a8(); virtual void v2b0(); virtual void v2b8();
    virtual void v2c0(); virtual void v2c8(); virtual void v2d0(); virtual void v2d8(); virtual void v2e0(); virtual void v2e8(); virtual void v2f0(); virtual void v2f8();
    virtual void v300(); virtual void v308(); virtual void v310(); virtual void v318(); virtual void v320(); virtual void v328(); virtual void v330(); virtual void v338();
    virtual void v340(); virtual void v348(); virtual void v350(); virtual void v358(); virtual void v360(); virtual void v368(); virtual void v370(); virtual void v378();
    virtual void v380(); virtual void v388(); virtual void v390(); virtual void v398(); virtual void v3a0(); virtual void v3a8(); virtual void v3b0(); virtual void v3b8();
    virtual void v3c0(); virtual void v3c8(); virtual void v3d0(); virtual void v3d8(); virtual void v3e0(); virtual void v3e8(); virtual void v3f0(); virtual void v3f8();
    virtual void v400(); virtual void v408(); virtual void v410(); virtual void v418(); virtual void v420(); virtual void v428(); virtual void v430(); virtual void v438();
    virtual void v440(); virtual void v448(); virtual void v450(); virtual void v458(); virtual void v460(); virtual void v468(); virtual void v470(); virtual void v478();
    virtual void v480(); virtual void v488(); virtual void v490(); virtual void v498(); virtual void v4a0(); virtual void v4a8(); virtual void v4b0(); virtual void v4b8();
    virtual void v4c0(); virtual void v4c8(); virtual void v4d0(); virtual void v4d8(); virtual void v4e0(); virtual void v4e8(); virtual void v4f0(); virtual void v4f8();
    virtual void v500(); virtual void v508(); virtual void v510(); virtual void v518(); virtual void v520(); virtual void v528(); virtual void v530(); virtual void v538();
    virtual void v540(); virtual void v548(); virtual void v550(); virtual void v558(); virtual void v560(); virtual void v568(); virtual void v570(); virtual void v578();
    virtual void v580(); virtual void v588(); virtual void v590(); virtual void v598(); virtual void v5a0(); virtual void v5a8(); virtual void v5b0(); virtual void v5b8();
    virtual void v5c0(); virtual void v5c8(); virtual void v5d0(); virtual void v5d8(); virtual void v5e0(); virtual void v5e8(); virtual void v5f0(); virtual void v5f8();
    virtual void v600(); virtual void v608(); virtual void v610(); virtual void v618(); virtual void v620(); virtual void v628(); virtual void v630();
    virtual float GetEyeHeading() const;
    virtual void v640(); virtual void v648(); virtual void v650(); virtual void v658(); virtual void v660(); virtual void v668(); virtual void v670(); virtual void v678();
    virtual void v680(); virtual void v688(); virtual void v690(); virtual void v698(); virtual void v6a0(); virtual void v6a8(); virtual void v6b0(); virtual void v6b8();
    virtual void v6c0(); virtual void v6c8(); virtual void v6d0(); virtual void v6d8(); virtual void v6e0(); virtual void v6e8(); virtual void v6f0(); virtual void v6f8();
    virtual void v700(); virtual void v708(); virtual void v710(); virtual void v718(); virtual void v720(); virtual void v728(); virtual void v730();
    virtual void GetEyeVector(NiPoint3& aOrigin, NiPoint3& aDirection, bool) const;

    float CalculateCachedEyeLevel() const;   // 0x140db0da0
    float GetEyeLevel() const
    {
        if (this == TESObjectREFR_pPlayerRefr)
            return BSTSingletonSDMBase_pinstanceS_6->Get3rdPersonCameraEyeHeight();
        CachedValues* pCached = pCurrentProcess ? pCurrentProcess->GetCachedValues() : 0;
        if (pCached && !pCached->IsEyeLevelDirty())
            return pCached->fCachedEyeLevel;
        return CalculateCachedEyeLevel();
    }

    char pad008[0xd0 - 0x8];
    NiPoint3 kLocation;            // 0xd0 (data.Location)
    char pad0dc[0x300 - 0xdc];
    AIProcess* pCurrentProcess;    // 0x300
};

// src: PC_PDB_2019 0x140d89a70
void Actor::GetEyeVector(NiPoint3& aOrigin, NiPoint3& aDirection, bool) const
{
    aOrigin = kLocation;
    const float fEyeLevel = GetEyeLevel();
    NiPoint3* __restrict pOrigin = &aOrigin;
    pOrigin->z += fEyeLevel;
    NiMatrix3 rot(DirectX::XMMatrixRotationZ(-GetEyeHeading()));
    DirectX::XMVECTOR v = rot.GetRowV(1);
    aDirection.x = _mm_cvtss_f32(v);
    aDirection.y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)));
    aDirection.z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)));
    aDirection.Unitize();
}
}   // namespace ns_Actor_GetEyeVector

// @f4 0x140d89ba0
namespace ns_Actor_IsMobile {
class AIProcess;
class ActorMover;
class BGSKeyword;
class BGSLocation;
class CombatController;
class MagicItem;
class MovementControllerNPC;
class SpellItem;
class TESFaction;
class TESForm;
class TESPackage;

class bhkNonSupportContactEvent;
class BSTransformDeltaEvent;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
namespace PerkValueEvents {
struct PerkValueChangedEvent;
struct PerkEntryUpdatedEvent;
}

// src: PC_PDB_2019 (Actor base class); unidentified virtual declarations preserve the dispatch order.
class TESObjectREFR {
public:
    virtual void UnidentifiedVirtual000();
    virtual void UnidentifiedVirtual001();
    virtual void UnidentifiedVirtual002();
    virtual void UnidentifiedVirtual003();
    virtual void UnidentifiedVirtual004();
    virtual void UnidentifiedVirtual005();
    virtual void UnidentifiedVirtual006();
    virtual void UnidentifiedVirtual007();
    virtual void UnidentifiedVirtual008();
    virtual void UnidentifiedVirtual009();
    virtual void UnidentifiedVirtual00A();
    virtual void UnidentifiedVirtual00B();
    virtual void UnidentifiedVirtual00C();
    virtual void UnidentifiedVirtual00D();
    virtual void UnidentifiedVirtual00E();
    virtual void UnidentifiedVirtual00F();
    virtual void UnidentifiedVirtual010();
    virtual void UnidentifiedVirtual011();
    virtual void UnidentifiedVirtual012();
    virtual void UnidentifiedVirtual013();
    virtual void UnidentifiedVirtual014();
    virtual void UnidentifiedVirtual015();
    virtual void UnidentifiedVirtual016();
    virtual void UnidentifiedVirtual017();
    virtual void UnidentifiedVirtual018();
    virtual void UnidentifiedVirtual019();
    virtual void UnidentifiedVirtual01A();
    virtual void UnidentifiedVirtual01B();
    virtual void UnidentifiedVirtual01C();
    virtual void UnidentifiedVirtual01D();
    virtual void UnidentifiedVirtual01E();
    virtual void UnidentifiedVirtual01F();
    virtual void UnidentifiedVirtual020();
    virtual void UnidentifiedVirtual021();
    virtual void UnidentifiedVirtual022();
    virtual void UnidentifiedVirtual023();
    virtual void UnidentifiedVirtual024();
    virtual void UnidentifiedVirtual025();
    virtual void UnidentifiedVirtual026();
    virtual void UnidentifiedVirtual027();
    virtual void UnidentifiedVirtual028();
    virtual void UnidentifiedVirtual029();
    virtual void UnidentifiedVirtual02A();
    virtual void UnidentifiedVirtual02B();
    virtual void UnidentifiedVirtual02C();
    virtual void UnidentifiedVirtual02D();
    virtual void UnidentifiedVirtual02E();
    virtual void UnidentifiedVirtual02F();
    virtual void UnidentifiedVirtual030();
    virtual void UnidentifiedVirtual031();
    virtual void UnidentifiedVirtual032();
    virtual void UnidentifiedVirtual033();
    virtual void UnidentifiedVirtual034();
    virtual void UnidentifiedVirtual035();
    virtual void UnidentifiedVirtual036();
    virtual void UnidentifiedVirtual037();
    virtual void UnidentifiedVirtual038();
    virtual void UnidentifiedVirtual039();
    virtual void UnidentifiedVirtual03A();
    virtual void UnidentifiedVirtual03B();
    virtual void UnidentifiedVirtual03C();
    virtual void UnidentifiedVirtual03D();
    virtual void UnidentifiedVirtual03E();
    virtual void UnidentifiedVirtual03F();
    virtual void UnidentifiedVirtual040();
    virtual void UnidentifiedVirtual041();
    virtual void UnidentifiedVirtual042();
    virtual void UnidentifiedVirtual043();
    virtual void UnidentifiedVirtual044();
    virtual void UnidentifiedVirtual045();
    virtual void UnidentifiedVirtual046();
    virtual void UnidentifiedVirtual047();
    virtual void UnidentifiedVirtual048();
    virtual void UnidentifiedVirtual049();
    virtual void UnidentifiedVirtual04A();
    virtual void UnidentifiedVirtual04B();
    virtual void UnidentifiedVirtual04C();
    virtual void UnidentifiedVirtual04D();
    virtual void UnidentifiedVirtual04E();
    virtual void UnidentifiedVirtual04F();
    virtual void UnidentifiedVirtual050();
    virtual void UnidentifiedVirtual051();
    virtual void UnidentifiedVirtual052();
    virtual void UnidentifiedVirtual053();
    virtual void UnidentifiedVirtual054();
    virtual void UnidentifiedVirtual055();
    virtual void UnidentifiedVirtual056();
    virtual void UnidentifiedVirtual057();
    virtual void UnidentifiedVirtual058();
    virtual void UnidentifiedVirtual059();
    virtual void UnidentifiedVirtual05A();
    virtual void UnidentifiedVirtual05B();
    virtual void UnidentifiedVirtual05C();
    virtual void UnidentifiedVirtual05D();
    virtual void UnidentifiedVirtual05E();
    virtual void UnidentifiedVirtual05F();
    virtual void UnidentifiedVirtual060();
    virtual void UnidentifiedVirtual061();
    virtual void UnidentifiedVirtual062();
    virtual void UnidentifiedVirtual063();
    virtual void UnidentifiedVirtual064();
    virtual void UnidentifiedVirtual065();
    virtual void UnidentifiedVirtual066();
    virtual void UnidentifiedVirtual067();
    virtual void UnidentifiedVirtual068();
    virtual void UnidentifiedVirtual069();
    virtual void UnidentifiedVirtual06A();
    virtual void UnidentifiedVirtual06B();
    virtual void UnidentifiedVirtual06C();
    virtual void UnidentifiedVirtual06D();
    virtual void UnidentifiedVirtual06E();
    virtual void UnidentifiedVirtual06F();
    virtual void UnidentifiedVirtual070();
    virtual void UnidentifiedVirtual071();
    virtual void UnidentifiedVirtual072();
    virtual void UnidentifiedVirtual073();
    virtual void UnidentifiedVirtual074();
    virtual void UnidentifiedVirtual075();
    virtual void UnidentifiedVirtual076();
    virtual void UnidentifiedVirtual077();
    virtual void UnidentifiedVirtual078();
    virtual void UnidentifiedVirtual079();
    virtual void UnidentifiedVirtual07A();
    virtual void UnidentifiedVirtual07B();
    virtual void UnidentifiedVirtual07C();
    virtual void UnidentifiedVirtual07D();
    virtual void UnidentifiedVirtual07E();
    virtual void UnidentifiedVirtual07F();
    virtual void UnidentifiedVirtual080();
    virtual void UnidentifiedVirtual081();
    virtual void UnidentifiedVirtual082();
    virtual void UnidentifiedVirtual083();
    virtual void UnidentifiedVirtual084();
    virtual void UnidentifiedVirtual085();
    virtual void UnidentifiedVirtual086();
    virtual void UnidentifiedVirtual087();
    virtual void UnidentifiedVirtual088();
    virtual void UnidentifiedVirtual089();
    virtual void UnidentifiedVirtual08A();
    virtual void UnidentifiedVirtual08B();
    virtual void UnidentifiedVirtual08C();
    virtual void UnidentifiedVirtual08D();
    virtual void UnidentifiedVirtual08E();
    virtual void UnidentifiedVirtual08F();
    virtual void UnidentifiedVirtual090();
    virtual void UnidentifiedVirtual091();
    virtual void UnidentifiedVirtual092();
    virtual void UnidentifiedVirtual093();
    virtual void UnidentifiedVirtual094();
    virtual void UnidentifiedVirtual095();
    virtual void UnidentifiedVirtual096();
    virtual void UnidentifiedVirtual097();
    virtual void UnidentifiedVirtual098();
    virtual void UnidentifiedVirtual099();
    virtual void UnidentifiedVirtual09A();
    virtual void UnidentifiedVirtual09B();
    virtual void UnidentifiedVirtual09C();
    virtual void UnidentifiedVirtual09D();
    virtual void UnidentifiedVirtual09E();
    virtual void UnidentifiedVirtual09F();
    virtual void UnidentifiedVirtual0A0();
    virtual void UnidentifiedVirtual0A1();
    virtual void UnidentifiedVirtual0A2();
    virtual void UnidentifiedVirtual0A3();
    virtual void UnidentifiedVirtual0A4();
    virtual void UnidentifiedVirtual0A5();
    virtual void UnidentifiedVirtual0A6();
    virtual void UnidentifiedVirtual0A7();
    virtual void UnidentifiedVirtual0A8();
    virtual void UnidentifiedVirtual0A9();
    virtual void UnidentifiedVirtual0AA();
    virtual void UnidentifiedVirtual0AB();
    virtual void UnidentifiedVirtual0AC();
    virtual void UnidentifiedVirtual0AD();
    virtual void UnidentifiedVirtual0AE();
    virtual void UnidentifiedVirtual0AF();
    virtual void UnidentifiedVirtual0B0();
    virtual void UnidentifiedVirtual0B1();
    virtual void UnidentifiedVirtual0B2();
    virtual void UnidentifiedVirtual0B3();
    virtual void UnidentifiedVirtual0B4();
    virtual void UnidentifiedVirtual0B5();
    virtual void UnidentifiedVirtual0B6();
    virtual void UnidentifiedVirtual0B7();
    virtual void UnidentifiedVirtual0B8();
    virtual void UnidentifiedVirtual0B9();
    virtual void UnidentifiedVirtual0BA();
    virtual void UnidentifiedVirtual0BB();
    virtual void UnidentifiedVirtual0BC();
    virtual void UnidentifiedVirtual0BD();
    virtual void UnidentifiedVirtual0BE();
    virtual void UnidentifiedVirtual0BF();
    virtual bool IsDead(bool checkEssential) const; // src: PC_PDB_2019 0x14040f520

private:
    uint64_t unidentified008;
    uint64_t unidentified010;
    uint64_t unidentified018;
    uint64_t unidentified020;
    uint64_t unidentified028;
    uint64_t unidentified030;
    uint64_t unidentified038;
    uint64_t unidentified040;
    uint64_t unidentified048;
    uint64_t unidentified050;
    uint64_t unidentified058;
    uint64_t unidentified060;
    uint64_t unidentified068;
    uint64_t unidentified070;
    uint64_t unidentified078;
    uint64_t unidentified080;
    uint64_t unidentified088;
    uint64_t unidentified090;
    uint64_t unidentified098;
    uint64_t unidentified0A0;
    uint64_t unidentified0A8;
    uint64_t unidentified0B0;
    uint64_t unidentified0B8;
    uint64_t unidentified0C0;
    uint64_t unidentified0C8;
    uint64_t unidentified0D0;
    uint64_t unidentified0D8;
    uint64_t unidentified0E0;
    uint64_t unidentified0E8;
    uint64_t unidentified0F0;
    uint64_t unidentified0F8;
    uint64_t unidentified100;
    uint64_t unidentified108;
};

// src: PC_PDB_2019 (Actor base class).
class MagicTarget {
protected:
    virtual ~MagicTarget();

    uint64_t unidentified008;
    uint64_t unidentified010;
};

// src: reasoned names for the movement states.
enum ActorLifeState {
    kAlive = 0,
    kBleedout = 7
};

enum KnockState {
    kKnockedDown = 3,
    kGettingUp = 6
};

enum SitSleepState {
    kNormal = 0
};

// src: PC_PDB_2019 (Actor base class and DoGetSitSleepState override).
class ActorState {
public:
    virtual void UnidentifiedVirtual000();
    virtual void UnidentifiedVirtual001();
    virtual void UnidentifiedVirtual002();
    virtual void UnidentifiedVirtual003();
    virtual void UnidentifiedVirtual004();
    virtual void UnidentifiedVirtual005();
    virtual void UnidentifiedVirtual006();
    virtual void UnidentifiedVirtual007();
    virtual void UnidentifiedVirtual008();
    virtual void UnidentifiedVirtual009();
    virtual void UnidentifiedVirtual00A();
    virtual void UnidentifiedVirtual00B();
    virtual void UnidentifiedVirtual00C();
    virtual void UnidentifiedVirtual00D();
    virtual void UnidentifiedVirtual00E();
    virtual void UnidentifiedVirtual00F();
    virtual void UnidentifiedVirtual010();
    virtual void UnidentifiedVirtual011();
    virtual void UnidentifiedVirtual012();
    virtual void UnidentifiedVirtual013();
    virtual void UnidentifiedVirtual014();
    virtual void UnidentifiedVirtual015();
    virtual void UnidentifiedVirtual016();
    virtual void UnidentifiedVirtual017();
    virtual void UnidentifiedVirtual018();
    virtual void UnidentifiedVirtual019();
    virtual void UnidentifiedVirtual01A();
    virtual void UnidentifiedVirtual01B();
    virtual void UnidentifiedVirtual01C();
    virtual void UnidentifiedVirtual01D();
    virtual void UnidentifiedVirtual01E();
    virtual void UnidentifiedVirtual01F();
    virtual void UnidentifiedVirtual020();
    virtual void UnidentifiedVirtual021();
    virtual void UnidentifiedVirtual022();
    virtual void UnidentifiedVirtual023();
    virtual SitSleepState DoGetSitSleepState() const;

protected:
    unsigned int movementFlags : 17;
    unsigned int knockState : 4;
    unsigned int lifeState : 4;
    unsigned int otherMovementFlags : 7;
    unsigned int secondaryMovementFlags;
};

// src: PC_PDB_2019 (Actor base classes).
template <class Event>
class BSTEventSink {
protected:
    virtual ~BSTEventSink();
};

class IPostAnimationChannelUpdateFunctor {
protected:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

template <class Event>
class BSTEventSource {
    uint64_t unidentified000;
    uint64_t unidentified008;
    uint64_t unidentified010;
    uint64_t unidentified018;
    uint64_t unidentified020;
    uint64_t unidentified028;
    uint64_t unidentified030;
    uint64_t unidentified038;
    uint64_t unidentified040;
    uint64_t unidentified048;
    uint64_t unidentified050;
};

class ActorMagicCaster;
class CastPowerItem;
class BGSDialogueBranch;

// src: PC_PDB_2019 (Actor::AVStorage type and extent).
class ActorValueStorage {
    uint64_t unidentified000;
    uint64_t unidentified008;
    uint64_t unidentified010;
    uint64_t unidentified018;
    uint64_t unidentified020;
    uint64_t unidentified028;
    uint64_t unidentified030;
};

// src: PC_PDB_2019 (Actor layout); the race flags are named for their use here.
class TESRace {
    uint64_t unidentified000;
    uint64_t unidentified008;
    uint64_t unidentified010;
    uint64_t unidentified018;
    uint64_t unidentified020;
    uint64_t unidentified028;
    uint64_t unidentified030;
    uint64_t unidentified038;
    uint64_t unidentified040;
    uint64_t unidentified048;
    uint64_t unidentified050;
    uint64_t unidentified058;
    uint64_t unidentified060;
    uint64_t unidentified068;
    uint64_t unidentified070;
    uint64_t unidentified078;
    uint64_t unidentified080;
    uint64_t unidentified088;
    uint64_t unidentified090;
    uint64_t unidentified098;
    uint64_t unidentified0A0;
    uint64_t unidentified0A8;
    uint64_t unidentified0B0;
    uint64_t unidentified0B8;
    uint64_t unidentified0C0;
    uint64_t unidentified0C8;
    uint64_t unidentified0D0;
    uint64_t unidentified0D8;
    uint64_t unidentified0E0;
    uint64_t unidentified0E8;
    uint64_t unidentified0F0;
    uint64_t unidentified0F8;
    uint64_t unidentified100;
    uint64_t unidentified108;
    uint64_t unidentified110;
    uint64_t unidentified118;
    uint64_t unidentified120;
    uint64_t unidentified128;
    uint64_t unidentified130;
    uint64_t unidentified138;
    uint64_t unidentified140;
    uint64_t unidentified148;
    uint64_t unidentified150;
    uint64_t unidentified158;
    uint64_t unidentified160;
    uint64_t unidentified168;
    uint64_t unidentified170;
    uint64_t unidentified178;
    uint64_t unidentified180;
    uint64_t unidentified188;
    uint64_t unidentified190;
    uint64_t unidentified198;
public:
    unsigned int raceFlags;

    bool IsImmobile() const { return (raceFlags >> 9) & 1; }

private:
    uint32_t unidentified1A4;
    uint64_t unidentified1A8;
    uint64_t unidentified1B0;
    uint64_t unidentified1B8;
    uint64_t unidentified1C0;
    uint64_t unidentified1C8;
    uint64_t unidentified1D0;
public:
    unsigned int extendedRaceFlags;

    bool AllowsBleedoutMovement() const { return (extendedRaceFlags >> 10) & 1; }
};

// src: PC_PDB_2019 (Actor base classes and fields through pRace).
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent> {
public:
    bool IsOnMount() const; // src: PC_PDB_2019 0x140024370
    bool IsOnFlyingMount() const; // src: PC_PDB_2019 0x140db4f80
    bool IsMobile() const;

private:
    bool IsImmobilized() const { return (m_uFlags >> 31) & 1; }

    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    ActorValueStorage AVStorage;
    BGSDialogueBranch* pExclusiveBranch;
    uint32_t eCriticalStage;
    uint32_t hDialogueItemTarget;
    uint32_t hCurrentCombatTarget;
    uint32_t hMyKiller;
    float fCheckMyDeadBodyTimer;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    float fUnderWaterTimer;
    int iThiefCrimeStamp;
    int iActionValue;
    float fTimeronAction;
    float fCalculateVendorFactionTimer;
    unsigned int iIntimidateBribeDayStamp;
    float fEquippedWeight;
    SpellItem** addedSpellsData;
    unsigned int addedSpellsCapacity;
    unsigned int addedSpellsCount;
    SpellItem* addedSpellsLocal;
    ActorMagicCaster* pMagicCastersA[4];
    MagicItem* pSelectedSpell[4];
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
};

// src: PC_PDB_2019 0x140d89ba0
bool Actor::IsMobile() const {
    if (IsImmobilized())
        return false;
    if (IsDead(false))
        return false;

    const TESRace* race = pRace;
    const bool raceIsImmobile = race ? race->IsImmobile() : false;
    if (raceIsImmobile || !(lifeState == kAlive || lifeState == kBleedout) ||
        (lifeState == kBleedout && !race->AllowsBleedoutMovement()))
        return false;

    const unsigned int currentKnockState = knockState;
    if (currentKnockState == kGettingUp || currentKnockState == kKnockedDown)
        return false;

    if (DoGetSitSleepState() != kNormal && (!IsOnMount() || IsOnFlyingMount()))
        return false;

    return true;
}
}   // namespace ns_Actor_IsMobile

// @f4 0x140d89c60
namespace ns_Actor_CanMove {
// src: PC_PDB_2019 0x140d89c60
// An actor can move when it is mobile, unless it is standing on a moving object (the player always can).

class Actor
{
public:
    bool CanMove() const;
    bool IsMobile() const;
    bool IsOnMovingObject(bool abCheckParent) const;
};

class PlayerCharacter : public Actor
{
};

extern PlayerCharacter* TESObjectREFR_pPlayerRefr;   // PlayerCharacter singleton

bool Actor::CanMove() const
{
    bool bCanMove = true;
    if (!IsMobile())
        bCanMove = false;
    else if (this != TESObjectREFR_pPlayerRefr && IsOnMovingObject(true))
        bCanMove = false;
    return bCanMove;
}
}   // namespace ns_Actor_CanMove

// @f4 0x140d89cd0
namespace ns_Actor_CanRotate {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum PROCESS_TYPE { kInvalidProcess = -1, kHighProcess, kMiddleHighProcess, kMiddleLowProcess, kLowProcess };

class AIProcess
{
public:
    ObjectRefHandle GetPathLookAtTarget() const;
    PROCESS_TYPE ProcessType() const { return static_cast<PROCESS_TYPE>(FieldAt<uint8_t>(this, 0xdf)); }
};

class Actor
{
public:
    bool IsMobile() const;
    unsigned FlyState() const { return (FieldAt<uint32_t>(this, 0x130) >> 14) & 7; }
    PROCESS_TYPE GetCurrentProcessType() const
    {
        const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
        return process ? process->ProcessType() : kInvalidProcess;
    }
    bool CanRotate();
};

// src: PC_PDB_2019 0x140d89cd0
bool Actor::CanRotate()
{
    if (IsMobile()) {
        const unsigned fly = FlyState();
        if (fly == 0 || fly == 3) {
            const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
            if (GetCurrentProcessType() != kHighProcess || process->GetPathLookAtTarget().value == 0)
                return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_CanRotate

// @f4 0x140d89d40
namespace ns_Actor_IsDead {
// Whether the actor is dead by its life state: dying (1), dead (2) or recycled (5); unless only states that are
// not essential count, an essential down actor (7) too.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (MagicTarget)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    unsigned char unknown008[0x10];
};

// src: RTTI (IMovementState)
class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: RTTI (ActorState), members after CommonLibF4 Actor.h
class ActorState : public IMovementState
{
public:
    uint32_t moveMode : 14;           // 08:00
    uint32_t flyState : 3;            // 08:14
    uint32_t lifeState : 4;           // 08:17 (ACTOR_LIFE_STATE)
    uint32_t knockState : 4;          // 08:21
    uint32_t meleeAttackState : 3;    // 08:25
    uint32_t talkingToPlayer : 1;     // 08:28
    uint32_t forceRun : 1;            // 08:29
    uint32_t forceSneak : 1;          // 08:30
    uint32_t headTracking : 1;        // 08:31
};

// src: RTTI (Actor; TESObjectREFR, MagicTarget at +110, ActorState at +128 after CommonLibF4 Actor.h)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsDead(bool notEssential) const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot C0; vtable from the f4decomp symbol map)
};

bool Actor::IsDead(bool notEssential) const
{
    uint32_t state = lifeState;
    if (notEssential)
    {
        switch (state)
        {
        case 1:
        case 2:
        case 5:
            return true;
        }
    }
    else
    {
        switch (state)
        {
        case 1:
        case 2:
        case 5:
        case 7:
            return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_IsDead

// @f4 0x140d89d90
namespace ns_Actor_IsKnockedOut {
struct TargetStruct
{
    uint8_t unk00[0x130];
    uint32_t unk130;
};

extern "C" bool Actor_IsKnockedOut(TargetStruct* self)
{
    uint32_t val = self->unk130;
    uint32_t extracted = (val >> 0x15) & 0xF;

    if (extracted != 0 && extracted != 7)
    {
        return true;
    }

    return false;
}
}   // namespace ns_Actor_IsKnockedOut

// @f4 0x140d89db0
namespace ns_Actor_IsKnockedDown {
class Form
{
public:
    bool Actor_IsKnockedDown();

    char pad[0x130];
    uint32_t flags;
};

bool Form::Actor_IsKnockedDown()
{
    return (flags & 0x1e00000) == 0xe00000;
}
}   // namespace ns_Actor_IsKnockedDown

// @f4 0x140d89dd0
namespace ns_Actor_CanKnockDown {
// The race form; only its flag word at +0x1A0 is read here.
class TESRace {
public:
    bool GetFlag9() const { return ((uiRaceFlags >> 9) & 1) != 0; }
    bool GetFlag22() const { return ((uiRaceFlags >> 22) & 1) != 0; }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    uint32_t uiRaceFlags;
};

// uiNumLegsToConsiderFullyCrippledSC (2 in the executable).
extern unsigned int uiNumLegsToConsiderFullyCrippledSC_2;

class Actor {
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual bool IsDead(bool abNotEssential) const;

    bool CanKnockDown(bool abAllowDeadActors);
    unsigned char GetMobilityCrippled() const;

    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    uint32_t uiActorStateFlags1;  // ActorState (+0x128) first flag word
    uint32_t uiActorStateFlags2;  // ActorState second flag word
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    void* pUnknown300;
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    void* pUnknown3A0;
    void* pUnknown3A8;
    void* pUnknown3B0;
    void* pUnknown3B8;
    void* pUnknown3C0;
    void* pUnknown3C8;
    void* pUnknown3D0;
    void* pUnknown3D8;
    void* pUnknown3E0;
    void* pUnknown3E8;
    void* pUnknown3F0;
    void* pUnknown3F8;
    void* pUnknown400;
    void* pUnknown408;
    void* pUnknown410;
    TESRace* pRace;
};

// src: PC_PDB_2019 0x140d89dd0
bool Actor::CanKnockDown(bool abAllowDeadActors) {
    return (abAllowDeadActors || !IsDead(false) || (uiActorStateFlags2 & 0xC0000) == 0x80000) &&
           !(pRace ? pRace->GetFlag9() : false) && (uiActorStateFlags1 & 0x1E0000) != 0xC0000 && !pRace->GetFlag22() &&
           GetMobilityCrippled() != uiNumLegsToConsiderFullyCrippledSC_2;
}
}   // namespace ns_Actor_CanKnockDown

// @f4 0x140d89e60
namespace ns_Actor_IsAnimationDriven {
class IAnimationGraphManagerHolder
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual bool GetGraphVariableImplBool(uint32_t aeVar, bool& abValue) const;
};

struct ActorBasePad
{
    virtual ~ActorBasePad();
    uint64_t pad[8]; // +0x08..+0x48
};

class Actor : public ActorBasePad, public IAnimationGraphManagerHolder
{
public:
    bool IsAnimationDriven() const;
};

// src: PC_PDB_2019 0x140d89e60
bool Actor::IsAnimationDriven() const
{
    bool bResult = false;
    bool bgraphVariableValue = false;
    if (GetGraphVariableImplBool(1, bgraphVariableValue) && bgraphVariableValue)
    {
        bResult = true;
    }
    else if (GetGraphVariableImplBool(0, bgraphVariableValue) && bgraphVariableValue)
    {
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_Actor_IsAnimationDriven

// @f4 0x140d89f00
namespace ns_Actor_IsMovementAnimationDriven {
// True when the actor's movement controller hands out an object for the key global and that object's slot 4
// answers false.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; type names other than RTTI's are our own words, virtual slots
// are named by their offsets.
struct ControllerKey;
extern const ControllerKey IMovementMotionDrivenControl_TypeString;   // the key the object is looked up by

struct ControllerPart
{
    virtual ~ControllerPart();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual bool unknown020();
};

// src: RTTI
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void unknown008();
    virtual void unknown010();
    virtual ControllerPart* unknown018(const ControllerKey& key);
};

// src: RTTI (Actor); movementController after CommonLibF4 Actor.h (a BSTSmartPointer there)
class Actor
{
public:
    bool IsMovementAnimationDriven() const;

    uint8_t unknown000[0x318];
    MovementControllerNPC* movementController;   // 318
};

bool Actor::IsMovementAnimationDriven() const
{
    if (movementController) {
        ControllerPart* part = movementController->unknown018(IMovementMotionDrivenControl_TypeString);
        if (part && !part->unknown020()) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_IsMovementAnimationDriven

// @f4 0x140da6090
namespace ns_Actor_ProcessDamageImpacts {
class Actor;
class bhkNPCollisionObject;
struct DamageImpactData;

struct DamageImpactEntry {
    bhkNPCollisionObject* object;
    DamageImpactData* impact;
    DamageImpactEntry* next;
};

struct ImpactIterator {
    DamageImpactEntry* current;
    DamageImpactEntry* end;

    ImpactIterator() : current(0), end(0) {}

    void Start(DamageImpactEntry* first, DamageImpactEntry* last) {
        current = first;
        end = last;
        bool found = false;
        while (!found && current < end) {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance() {
        do
            ++current;
        while (current < end && !current->next);
    }
};

struct ProcessDamageImpactsVisitor {
    Actor* actor;
};

int ProcessDamageImpactsVisitor_operator_call(ProcessDamageImpactsVisitor*, bhkNPCollisionObject*, DamageImpactData*);

struct DamageImpactTable {
    uint32_t unusedHeader;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unusedAlign;
    DamageImpactEntry* sentinel;
    uint64_t allocatorState;
    DamageImpactEntry* entries;
};

class bhkCharacterController {
public:
    struct Dispatch {
        void* slots[64];
        void* (*queryState)(bhkCharacterController*);
    }* dispatch;
    uint8_t controllerState[0x3e8];
    DamageImpactTable damageImpacts;
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
};

class Actor {
    uint8_t actorState[0x300];
    AIProcess* pCurrentProcess;
public:
    // src: PDB signature
    void ProcessDamageImpacts();
};

void Actor::ProcessDamageImpacts()
{
    if (!pCurrentProcess)
        return;

    bhkCharacterController* controller = pCurrentProcess->GetCharController();
    if (!controller || !controller->dispatch->queryState(controller))
        return;

    DamageImpactEntry* entries = controller->damageImpacts.entries;
    ProcessDamageImpactsVisitor visitor = { this };
    ImpactIterator it;
    if (entries)
        it.Start(entries, entries + controller->damageImpacts.capacity);

    DamageImpactEntry* stop = 0;
    if (entries)
        stop = entries + controller->damageImpacts.capacity;

    int result = 1;
    for (; it.current != stop && result == 1; it.Advance())
        result = ProcessDamageImpactsVisitor_operator_call(&visitor, it.current->object, it.current->impact);
}
}   // namespace ns_Actor_ProcessDamageImpacts

// @f4 0x140da6200
namespace ns_Actor_AddPerk {
class BSReadWriteLock
{
public:
    void UnlockWrite();
    uint32_t writerThread;
    uint32_t lockCount;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct LockGuard {
    explicit LockGuard(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    void Release() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

struct Extra {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Event {
    uint16_t kind;
    uint32_t id;
    void* target;
    uint8_t flag;
};

struct Owner {
    uint8_t pad00[0x28];
    uint32_t flags;
    uint8_t pad2c[0x19c];
    uint8_t list[0x258];
    Extra* extra;
    uint8_t pad428[0xc];
    BSReadWriteLock lock;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* out, Owner* self);
void Perks_AddPerk(Extra* extra, Owner* self, void* p, bool flag);
void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(void* list, Event* e);

void Actor_AddPerk(Owner* self, void* p, bool flag)
{
    LockGuard guard(&self->lock);
    if (!self->extra) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        Extra* e = (Extra*)MemoryManager_Instance_cbuffer.Allocate(sizeof(Extra), 0, false);
        if (e) {
            e->unk00 = 0;
            e->unk08 = 0;
            e->unk10 = 0;
        } else {
            e = 0;
        }
        self->extra = e;
    }
    Perks_AddPerk(self->extra, self, p, flag);
    uint32_t id;
    if ((self->flags & 0x3ff) == 0) {
        id = BSUntypedPointerHandle_21_5_hNull;
    } else {
        uint32_t tmp;
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp, self);
        id = tmp;
    }
    Event ev;
    ev.kind = 0;
    ev.id = id;
    ev.target = p;
    ev.flag = flag;
    BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(self->list, &ev);
    guard.Release();
}
}   // namespace ns_Actor_AddPerk

// @f4 0x140da6310
namespace ns_Actor_RemovePerk {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Item420 {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

struct Sub420 {
    Item420* a;
    Item420* b;
    Item420* c;
};

struct Msg {
    uint16_t type;
    uint16_t unk02;
    uint32_t id;
    void* arg2;
    uint8_t flag;
    uint8_t unk11[7];
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void Perks_RemovePerk(Sub420* s, void* self, void* arg2);
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* out, void* self);
extern "C" void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(void* sub, Msg* msg);
extern "C" void Actor_DeletePerks(void* self);

struct Target {
    uint8_t unk00[0x28];
    uint32_t flags28;
    uint8_t unk2c[0x19c];
    uint8_t unk1c8[0x258];
    Sub420* sub420;
    uint8_t unk428[0x0c];
    BSReadWriteLock lock;

    uint32_t GetId() {
        if ((flags28 & 0x3ff) == 0) {
            return BSUntypedPointerHandle_21_5_hNull;
        }
        uint32_t tmp;
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp, this);
        return tmp;
    }

    void Fn(void* arg2);
};

void Target::Fn(void* arg2) {
    AutoWriteLock guard(&lock);
    Sub420* s = sub420;
    if (s) {
        Perks_RemovePerk(s, this, arg2);
        uint32_t id = GetId();
        Msg msg;
        msg.type = 1;
        msg.id = id;
        msg.arg2 = arg2;
        msg.flag = 0;
        BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(unk1c8, &msg);
        Sub420* s2 = sub420;
        if ((!s2->a || s2->a->unk10 == 0) &&
            (!s2->b || s2->b->unk10 == 0) &&
            (!s2->c || s2->c->unk10 == 0)) {
            Actor_DeletePerks(this);
        }
    }
}
}   // namespace ns_Actor_RemovePerk

// @f4 0x140da6510
namespace ns_Actor_RemoveTemporaryPerk {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Item420 {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

struct Sub420 {
    Item420* a;
    Item420* b;
    Item420* c;
};

struct Msg {
    uint16_t type;
    uint16_t unk02;
    uint32_t id;
    void* arg2;
    uint8_t flag;
    uint8_t unk11[7];
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void Perks_RemoveTemporaryPerk(Sub420* s, void* self, void* arg2);
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* out, void* self);
extern "C" void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(void* sub, Msg* msg);
extern "C" void Actor_DeletePerks(void* self);

struct Target {
    uint8_t unk00[0x28];
    uint32_t flags28;
    uint8_t unk2c[0x19c];
    uint8_t unk1c8[0x258];
    Sub420* sub420;
    uint8_t unk428[0x0c];
    BSReadWriteLock lock;

    uint32_t GetId() {
        if ((flags28 & 0x3ff) == 0) {
            return BSUntypedPointerHandle_21_5_hNull;
        }
        uint32_t tmp;
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp, this);
        return tmp;
    }

    void Actor_RemoveTemporaryPerk(void* arg2);
};

void Target::Actor_RemoveTemporaryPerk(void* arg2) {
    AutoWriteLock guard(&lock);
    Sub420* s = sub420;
    if (s) {
        Perks_RemoveTemporaryPerk(s, this, arg2);
        uint32_t id = GetId();
        Msg msg;
        msg.type = 1;
        msg.id = id;
        msg.arg2 = arg2;
        msg.flag = 0;
        BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(unk1c8, &msg);
        Sub420* s2 = sub420;
        if ((!s2->a || s2->a->unk10 == 0) &&
            (!s2->b || s2->b->unk10 == 0) &&
            (!s2->c || s2->c->unk10 == 0)) {
            Actor_DeletePerks(this);
        }
    }
}
}   // namespace ns_Actor_RemoveTemporaryPerk

// @f4 0x140da6600
namespace ns_Actor_GetPerkRank {
uint64_t AIProcess_GetPerkRank(uint64_t, uint64_t, uint64_t);

uint64_t Actor_GetPerkRank(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = AIProcess_GetPerkRank(value1, arg1, arg2);
        return static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(callResult1)));
    }
    return value1;
}
}   // namespace ns_Actor_GetPerkRank

// @f4 0x140da6640
namespace ns_Actor_AddPerkEntry {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_AddPerkEntry(Part* part);

// Passes the part on when there is one.
void Actor_AddPerkEntry(Owner* owner)
{
    if (owner->part)
        AIProcess_AddPerkEntry(owner->part);
}
}   // namespace ns_Actor_AddPerkEntry

// @f4 0x140da6660
namespace ns_Actor_RemovePerkEntry {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_RemovePerkEntry(Part* part);

// Passes the part on when there is one.
void Actor_RemovePerkEntry(Owner* owner)
{
    if (owner->part)
        AIProcess_RemovePerkEntry(owner->part);
}
}   // namespace ns_Actor_RemovePerkEntry

// @f4 0x140da6680
namespace ns_Actor_HasPerkEntries {
extern "C" {
    bool AIProcess_HasPerkEntries(void* param_rcx);
}

bool Actor_HasPerkEntries(void* param_rcx)
{

    void* ptr = *(void**)((uint8_t*)param_rcx + 0x300);

    if (ptr != nullptr)
    {
        if (AIProcess_HasPerkEntries(ptr))
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_Actor_HasPerkEntries

// @f4 0x140da66b0
namespace ns_Actor_ForEachPerkEntry {
void AIProcess_ForEachPerkEntry(void *nested);

void Actor_ForEachPerkEntry(void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *nested = *reinterpret_cast<void *const *>(bytes + 0x300);
  if (nested) {
    AIProcess_ForEachPerkEntry(nested);
  }
}
}   // namespace ns_Actor_ForEachPerkEntry

// @f4 0x140da66d0
namespace ns_Actor_ResetCachedValuesForPerk {
// A counted object: the counter at +0x18 is raised while it is in use.
struct Guard {
    char pad00[0x18];
    uint8_t useCount;

    void BSTArray_ForEach_lambda_1f3cc53e(uint32_t* result);
};

// A member at +0x110 that hands out the guarded object.
struct Holder {
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005();
    virtual void v006();
    virtual struct Guard* Get();
};

struct Source {
    char pad00[0xa8];
    void* value;
};

struct Settings {
    char pad00[0x360];
    uint32_t flags;

    bool IsFlag1Set() const { return (flags >> 1) & 1; }
};

struct Queue {
    char pad00[0x1e0];
    uint32_t count;

    bool UI_GetMenuOpen_BSFixedString(void* key);
};

void ActorValueStorage_RemoveBaseActorValue(void* target, void* value);
void BGSInventoryList_SetCachedWeightDirty(void* object);
void* InterfaceStrings_QConsole();

// The object being reset: two timers at +0x47c/+0x480.
struct Object {
    Source* BSTSingletonImplicit_ActorValue_QInstance();
    void ActorUtils_CalculateDamageTypeResistances();
    void Actor_ForceUpdateCachedMovementType();
    void Actor_UpdateMagic(float value);
    void Actor_ResetCachedValuesForPerk();

    char pad00[0xf8];
    void* unkF8;
    char pad100[0x110 - 0x100];
    Holder holder;
    char pad118[0x338 - 0x118];
    char unk338[0x47c - 0x338];
    float timer47c;
    float timer480;
};

extern Object* TESObjectREFR_pPlayerRefr;
extern Settings* pSaveLoadGame_2;
extern Queue* BSTSingletonSDMBase_pinstanceS_26;

// Resets the timers and dependent state; for the player it also re-applies the guarded object.
void Object::Actor_ResetCachedValuesForPerk()
{
    timer47c = -1.0f;
    timer480 = -1.0f;
    ActorValueStorage_RemoveBaseActorValue(unk338, BSTSingletonImplicit_ActorValue_QInstance()->value);
    ActorUtils_CalculateDamageTypeResistances();
    if (unkF8)
        BGSInventoryList_SetCachedWeightDirty(unkF8);
    Actor_ForceUpdateCachedMovementType();
    if (this == TESObjectREFR_pPlayerRefr && !pSaveLoadGame_2->IsFlag1Set()) {
        Queue* queue = BSTSingletonSDMBase_pinstanceS_26;
        if (queue->count > 0 && !queue->UI_GetMenuOpen_BSFixedString(InterfaceStrings_QConsole())) {
            Guard* guard = holder.Get();
            if (guard && !(guard->useCount > 0)) {
                Actor_UpdateMagic(0.0f);
                Guard* used = holder.Get();
                if (used) {
                    uint32_t result;
                    ++used->useCount;
                    used->BSTArray_ForEach_lambda_1f3cc53e(&result);
                    --used->useCount;
                }
            }
        }
    }
}
}   // namespace ns_Actor_ResetCachedValuesForPerk

// @f4 0x140da67e0
namespace ns_Actor_ApplyPerksFromBase {
void AIProcess_ApplyPerksFromBase(char*, char*);
void Perks_ApplyPerksFromBase(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_ApplyPerksFromBase(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        AIProcess_ApplyPerksFromBase(value1, arg0);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x420));
    if (value3 != 0) {
        Perks_ApplyPerksFromBase(value3, arg0);
    }
}
}   // namespace ns_Actor_ApplyPerksFromBase

// @f4 0x140da6850
namespace ns_Actor_DoRemovePerk {
struct Object;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void Perks_DoRemovePerk(void* manager, Object* object, void* arg, uint8_t flag);
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* handle, Object* object);
void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(void* queue, void* item);

struct Object
{
    uint8_t unk00[0x28];
    uint32_t handleBits;
    uint8_t unk2c[0x1c8 - 0x2c];
    uint8_t queue;
    uint8_t unk1c9[0x420 - 0x1c9];
    void* manager;
};

struct QueueItem
{
    uint16_t kind;
    uint16_t unk02;
    uint32_t handle;
    void* arg;
    uint8_t flag;
};

void Actor_DoRemovePerk(Object* object, void* arg, uint8_t flag)
{
    void* manager = object->manager;
    if (!manager)
        return;

    Perks_DoRemovePerk(manager, object, arg, flag);

    uint32_t handle;
    if ((object->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&resolved, object);
        handle = resolved;
    }

    QueueItem item;
    item.kind = 1;
    item.handle = handle;
    item.arg = arg;
    item.flag = 0;
    BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(&object->queue, &item);
}
}   // namespace ns_Actor_DoRemovePerk

// @f4 0x140da68e0
namespace ns_Actor_BlockHit {
// Registers a transient action-data record with the process-wide action table.
// src: RTTI (TESActionData / BGSActionData vtables)
extern "C" {
void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void* self);
void ActionInput_ctor(void* self, int a, void* b, void* c, uint64_t d, int e);
void BSFixedString_ctor_void(void* self);
void ActorMediator_DoAction(void* table, void* data);
void BSFixedString_dtor(void* self);
void ActionInput_dtor(void* self);
extern void* BSTSingletonSDMBase_pinstanceS_287;
}

class TESActionData {
public:
    virtual void vf() {}
};

class BGSActionData {
public:
    virtual void vf() {}
};

struct ActionMember {
    void* data;
};

struct ActionData {
    void* vtable;
    char baseData[0x20];
    ActionMember unk28;
    ActionMember unk30;
    int unk38;
    __m128i unk40;
    int unk50;
    int reserved54;
    int unk58;
};

void Actor_BlockHit(void* self)
{
    void* p = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(self);
    float fz = 0.0f;
    ActionData data;
    int zero = 0;
    ActionInput_ctor(&data, zero + 2, self, *(void**)((char*)p + 0x220), zero, *(int*)&fz);
    BSFixedString_ctor_void(&data.unk28);
    BSFixedString_ctor_void(&data.unk30);
    TESActionData tes;
    void* tesVt = *(void**)&tes;
    data.unk40 = _mm_setzero_si128();
    data.vtable = tesVt;
    data.unk38 = zero;
    data.unk50 = zero;
    data.unk58 = zero;
    ActorMediator_DoAction(BSTSingletonSDMBase_pinstanceS_287, &data);
    BGSActionData bgs;
    data.vtable = *(void**)&bgs;
    BSFixedString_dtor(&data.unk30);
    BSFixedString_dtor(&data.unk28);
    ActionInput_dtor(&data);
}
}   // namespace ns_Actor_BlockHit

// @f4 0x140da69c0
namespace ns_Actor_Recoil {
class TESObjectREFR;

class Actor
{
public:
    bool PerformAction(uint32_t auiAction, TESObjectREFR* apTarget);
    void Recoil(bool abLargeRecoil);

    char pad0[0x134];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140da69c0
void Actor::Recoil(bool abLargeRecoil)
{
    if (PerformAction(abLargeRecoil ? 0x43 : 0x42, 0))
    {
        uiFlags &= ~0xC0;
        uiFlags |= ((abLargeRecoil ? 2 : 1) & 3) << 6;
    }
}
}   // namespace ns_Actor_Recoil

// @f4 0x140da6c90
namespace ns_Actor_SetBodyPartHitGraphVariable {
namespace BGSBodyPartDefs {
enum LIMB_ENUM { kNone = -1 };
}

class NiNode;
class NiAVObject {
public:
    NiNode* AsNode() { return Methods().asNode(this); }

private:
    struct VTable {
        void* earlierMethods[4];
        NiNode* (*asNode)(NiAVObject*);
    };
    const VTable& Methods() const { return **reinterpret_cast<const VTable* const*>(this); }
};

class BGSBodyPart {
public:
    char precedingHitGraphIndex[0x115];
    uint8_t hitGraphIndex;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class HitData {
public:
    __m128 hitPosition;
    char precedingHitLimb[0xd0 - 0x10];
    BGSBodyPartDefs::LIMB_ENUM hitLimb;
};

class hkSphere {
public:
    hkSphere(__m128 xyz, float radius)
    {
        positionAndRadius = xyz;
        positionAndRadius.m128_f32[3] = radius;
    }

private:
    __m128 positionAndRadius;
};

namespace TESHavokUtilities {
NiAVObject* GetClosestBipedAVObject(NiAVObject*, const hkSphere&, bool);
}

class BSFixedString;
class IAnimationGraphManagerHolder;
extern "C" bool IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(IAnimationGraphManagerHolder*, const BSFixedString&, int);
extern const BSFixedString FixedStrings_strHitReactionBodyPart;

struct LOADED_REF_DATA {
    char precedingHavokState[0x20];
    bool havokInitialized : 1;
};

class Actor;
extern Actor* TESObjectREFR_pPlayerRefr;
extern BGSBodyPartData* BGSBodyPartData_pPlayerBodyPartData; // Player body part data override.
extern BGSBodyPartData* BGSBodyPartData_pDefaultBodyPartData; // Default body part data.
extern bool bUseHitLocationAnim_uValue_str; // Enables body-part hit graph updates.
extern const __m128 vBS2HkScaleSC_Actor; // World-to-Havok scale.
extern const __m128 DirectX_g_XMMask3; // XYZ lane mask.
extern const float fBS2HkScaleSC_Actor; // Scalar world-to-Havok scale.
extern const float real_41a00000; // Search radius in world units.

class TESForm {
public:
    virtual ~TESForm();

private:
    char formData[0x18];
};

class BSHandleRefObject : public NiRefObject {};

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

class IAnimationGraphManagerHolder {
protected:
    virtual ~IAnimationGraphManagerHolder();
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
protected:
    NiAVObject* Get3D(bool firstPerson) const { return Methods().get3D(this, firstPerson); }
    TESRace* GetRace() const { return Methods().getRace(this); }
    bool IsHavokInitialized() const { return pLoadedData ? pLoadedData->havokInitialized : false; }

    struct VTable {
        void* earlierMethods[0x458 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*, bool);
        void* beforeGetRace[5];
        TESRace* (*getRace)(const TESObjectREFR*);
    };
    const VTable& Methods() const { return **reinterpret_cast<const VTable* const*>(this); }

    char precedingLoadedData[0xf0 - 0x50];
    LOADED_REF_DATA* pLoadedData;
};

class Actor : public TESObjectREFR {
public:
    void SetBodyPartHitGraphVariable(const HitData* hitData);
    BGSBodyPartDefs::LIMB_ENUM GetDamageLocation(NiNode* node);

private:
    BGSBodyPartData* GetBodyPartData() const;
};

inline BGSBodyPartData* Actor::GetBodyPartData() const
{
    BGSBodyPartData* data = nullptr;
    if (BGSBodyPartData_pPlayerBodyPartData && this == TESObjectREFR_pPlayerRefr)
        data = BGSBodyPartData_pPlayerBodyPartData;
    const TESRace* race = GetRace();
    if (!data) {
        if (race)
            data = race->GetBodyPartData();
        if (!data)
            data = BGSBodyPartData_pDefaultBodyPartData;
    }
    return data;
}

// src: PC_PDB_2019 0x140da6c90
void Actor::SetBodyPartHitGraphVariable(const HitData* hitData)
{
    NiAVObject* root = Get3D(false);
    const BGSBodyPartData* bodyPartData = GetBodyPartData();
    if (root && bodyPartData && hitData && bUseHitLocationAnim_uValue_str && IsHavokInitialized()) {
        BGSBodyPart* part = bodyPartData->GetBodyPart(hitData->hitLimb);
        if (!part) {
            const __m128 center = _mm_and_ps(_mm_mul_ps(hitData->hitPosition, vBS2HkScaleSC_Actor), DirectX_g_XMMask3);
            hkSphere sphere(center, real_41a00000 * fBS2HkScaleSC_Actor);
            NiAVObject* object = TESHavokUtilities::GetClosestBipedAVObject(root, sphere, false);
            if (object)
                part = bodyPartData->GetBodyPart(GetDamageLocation(object->AsNode()));
        }
        if (part)
            IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(this, FixedStrings_strHitReactionBodyPart, part->hitGraphIndex);
    }
}
}   // namespace ns_Actor_SetBodyPartHitGraphVariable

// @f4 0x140da6df0
namespace ns_Actor_SetActionSoundValue {
extern float fActorAlertSoundTimer_uValue_str;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Actor_SetActionSoundValue(char* arg0, uint32_t arg1)
{
    *reinterpret_cast<uint32_t*>((arg0 + 0x39C)) = arg1;
    float value1 = fActorAlertSoundTimer_uValue_str;
    *reinterpret_cast<float*>((arg0 + 0x3A0)) = value1;
}
}   // namespace ns_Actor_SetActionSoundValue

// @f4 0x140da6e10
namespace ns_Actor_SetRunOnceExtraPackage {
extern "C" {
    void ExtraDataList_SetRunOnceExtraPackage(void* param1);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint16_t unk_field_31;
    void* unk_field_0x100;
};

void Actor_SetRunOnceExtraPackage(TargetObject* self) {
    void* arg_rcx = self->unk_field_0x100;
    ExtraDataList_SetRunOnceExtraPackage(arg_rcx);

    void* vtable = self->vtable;
    int32_t arg_edx = 0x80000000;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace ns_Actor_SetRunOnceExtraPackage

// @f4 0x140da6e40
namespace ns_Actor_AddFollower {
uint64_t BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint64_t);
uint64_t ExtraDataList_AddFollower(uint64_t, uint64_t, float);
class DispatchInterface_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void Actor_AddFollower(uint64_t arg1, uint64_t arg2, float arg3)
{
    uint32_t outputValue1;
    if (!(arg2 == 0)) {
        const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
        if (!((value101 & 0x3ff) != 0)) {
            const uint32_t value301 = BSUntypedPointerHandle_21_5_hNull;
            outputValue1 = value301;
        } else {
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(reinterpret_cast<uintptr_t>(&outputValue1));
        }
        const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
        ExtraDataList_AddFollower(value521, reinterpret_cast<uintptr_t>(&outputValue1), arg3);
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface_53*>(arg1)->Invoke(0x800);
    }
}
}   // namespace ns_Actor_AddFollower

// @f4 0x140da6eb0
namespace ns_Actor_HasFollower {
struct Object
{
    char pad00[0x28];
    uint32_t bits;              // 0x28
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* out, Object* object);
bool ExtraDataList_HasFollower(void* target, uint32_t* id);

struct Owner
{
    char pad00[0x100];
    void* target;               // 0x100

    bool Actor_HasFollower(Object* object);
};

bool Owner::Actor_HasFollower(Object* object)
{
    if (object)
    {
        uint32_t id;
        if ((object->bits & 0x3ff) == 0)
            id = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&id, object);
        return ExtraDataList_HasFollower(target, &id);
    }
    return false;
}
}   // namespace ns_Actor_HasFollower

// @f4 0x140dac090
namespace ns_Actor_CalculateDetectionRange {
// src: PC_PDB_2019 0x140dac090
class Actor;

struct DetectionFormulaData
{
    DetectionFormulaData();
    int eType;          // +0x00
    char pad04[0x60];
    bool bFlag64;       // +0x64
    bool bFlag65;       // +0x65
    char pad66[0x1a];
};

bool GatherDetectionFormulaData_Actor(Actor& arActor, Actor& arTarget, DetectionFormulaData& arData, int aiFlag); // GatherDetectionFormulaData

class AiFormulas
{
public:
    static void CalculateDetectionFormula(Actor& arActor, Actor& arTarget, DetectionFormulaData& arData);
    static float CalculateDetectionRange(const DetectionFormulaData& arData, float afDetectionLevel);
};

class Actor
{
public:
    char pad[0x300];
    void* pCurrentProcess; // +0x300
    float CalculateDetectionRange(Actor& arTarget, float afDetectionLevel);
};

float Actor::CalculateDetectionRange(Actor& arTarget, float afDetectionLevel)
{
    float fRange = -3.402823466e+38f;
    DetectionFormulaData detectionData;
    detectionData.bFlag64 = true;
    detectionData.bFlag65 = true;
    detectionData.eType = 2;
    if (pCurrentProcess && arTarget.pCurrentProcess && GatherDetectionFormulaData_Actor(*this, arTarget, detectionData, true))
    {
        AiFormulas::CalculateDetectionFormula(*this, arTarget, detectionData);
        fRange = AiFormulas::CalculateDetectionRange(detectionData, afDetectionLevel);
    }
    return fRange;
}
}   // namespace ns_Actor_CalculateDetectionRange

// @f4 0x140dac140
namespace ns_Actor_CalculateVisualDetectionRange {
class AIProcess;

struct DetectionFormulaData
{
    int eType;                  // 0x00
    char pad04[0x34];
    float fTargetAngle;         // 0x38
    float fTargetVerticalAngle; // 0x3c
    char pad40[0x24];
    bool bFlagA;                // 0x64
    bool bFlagB;                // 0x65
    char pad66[0x1a];
    DetectionFormulaData();
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* currentProcess;     // 0x300

    AIProcess* GetCurrentProcess() const { return currentProcess; }
    float CalculateVisualDetectionRange(Actor& arTarget, float afTargetAngle, float afTargetVerticalAngle, float afDetectionLevel);
};

class AiFormulas
{
public:
    static void CalculateDetectionFormula(Actor& arActor, Actor& arTarget, DetectionFormulaData& arData);
    static float CalculateDetectionRange(const DetectionFormulaData& arData, float afDetectionLevel);
};

bool GatherDetectionFormulaData_Actor(Actor* apActor, Actor* apTarget, DetectionFormulaData& arData, int aiType);

extern const float fDetectionViewCone_uValue_str;
extern const float DEG_1_Actor;
extern const float real_3f000000;
extern const float real_ff7fffff;

// src: PC_PDB_2019 0x140dac140
float Actor::CalculateVisualDetectionRange(Actor& arTarget, float afTargetAngle, float afTargetVerticalAngle, float afDetectionLevel)
{
    DetectionFormulaData detectionData;
    detectionData.bFlagB = true;
    detectionData.eType = 2;
    detectionData.fTargetAngle = afTargetAngle;
    detectionData.bFlagA = DEG_1_Actor * fDetectionViewCone_uValue_str * real_3f000000 > afTargetAngle;
    detectionData.fTargetVerticalAngle = afTargetVerticalAngle;
    if (GetCurrentProcess() && arTarget.GetCurrentProcess() && GatherDetectionFormulaData_Actor(this, &arTarget, detectionData, 2))
    {
        AiFormulas::CalculateDetectionFormula(*this, arTarget, detectionData);
        return AiFormulas::CalculateDetectionRange(detectionData, afDetectionLevel);
    }
    return real_ff7fffff;
}
}   // namespace ns_Actor_CalculateVisualDetectionRange

// @f4 0x140dac230
namespace ns_Actor_CalculateSoundDetectionRange {
// src: PC_PDB_2019 0x140dac230 (Actor::CalculateSoundDetectionRange(Actor&, bool, float) in f4decomp_symbols.json)

struct AIProcess;

struct DetectionFormulaData
{
    DetectionFormulaData();

    uint8_t pad00[0x65];
    bool soundOnly;  // 65
    uint8_t pad66[0x80 - 0x66];
};

struct Actor140dac230
{
    float Actor_CalculateSoundDetectionRange(Actor140dac230& target, bool soundOnly, float distance);
    bool GatherDetectionFormulaData_Actor(Actor140dac230& target, DetectionFormulaData& data, uint32_t type);

    uint8_t pad000[0x300];
    AIProcess* currentProcess;  // 300
};

void AiFormulas_CalculateDetectionFormula(Actor140dac230& actor, Actor140dac230& target, DetectionFormulaData& data);
float AiFormulas_CalculateSoundDetectionRange(const DetectionFormulaData& data, float distance);

float Actor140dac230::Actor_CalculateSoundDetectionRange(Actor140dac230& target, bool soundOnly, float distance)
{
    float range = -FLT_MAX;
    DetectionFormulaData data;
    data.soundOnly = soundOnly;
    if (currentProcess && target.currentProcess && GatherDetectionFormulaData_Actor(target, data, 3)) {
        AiFormulas_CalculateDetectionFormula(*this, target, data);
        range = AiFormulas_CalculateSoundDetectionRange(data, distance);
    }
    return range;
}
}   // namespace ns_Actor_CalculateSoundDetectionRange

// @f4 0x140dac2e0
namespace ns_Actor_CalculateNormalizedLightLevel {
class TESObjectCELL
{
public:
    std::aligned_storage<0x40, 8>::type formComponents;
    uint8_t cellFlags;  // src: reasoned name for the cell type flags

    enum { kInterior = 1 };
};

class TESWorldSpace
{
public:
    std::aligned_storage<0x190, 8>::type worldspaceData;
    TESWorldSpace* parentWorld;  // src: reasoned name from the parent world test
};

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldSpace() const;  // src: PC_PDB_2019 0x14040f290

    std::aligned_storage<0xb8, 8>::type referenceData;
    TESObjectCELL* parentCell;  // src: reasoned name from the interior cell test
    std::aligned_storage<0x50, 8>::type referenceState;
};

class AIProcess
{
public:
    float GetActorLightLevel() const;  // src: PC_PDB_2019 0x140e460c0
    void SetShouldCalculateLight();  // src: PC_PDB_2019 0x140e76f40
};

class Actor : public TESObjectREFR
{
public:
    float CalculateNormalizedLightLevel() const;

    std::aligned_storage<0x1f0, 8>::type actorBaseAndEditorData;
    AIProcess* pCurrentProcess;  // src: PC_PDB_2019 0x140dac2e0
};

// src: PC_PDB_2019
extern SettingT<GameSettingCollection> iLightLevelMax;
extern SettingT<GameSettingCollection> fSneakLightExteriorMult;
extern SettingT<GameSettingCollection> fSneakLightMult;

// src: PC_PDB_2019 0x140dac2e0
float Actor::CalculateNormalizedLightLevel() const
{
    float lightLevel = 0.0f;
    if (pCurrentProcess)
    {
        lightLevel = pCurrentProcess->GetActorLightLevel();
        pCurrentProcess->SetShouldCalculateLight();

        bool exterior;
        if (parentCell && (parentCell->cellFlags & TESObjectCELL::kInterior))
        {
            exterior = false;
        }
        else
        {
            exterior = true;
            TESWorldSpace* world = GetWorldSpace();
            if (world && world->parentWorld)
                exterior = false;
        }

        const float maxLightLevel = static_cast<float>(iLightLevelMax.uValue.i);
        if (lightLevel >= maxLightLevel)
            lightLevel = maxLightLevel;

        const float lightMultiplier = exterior ? fSneakLightExteriorMult.uValue.f : fSneakLightMult.uValue.f;
        lightLevel *= lightMultiplier;
    }
    return lightLevel;
}
}   // namespace ns_Actor_CalculateNormalizedLightLevel

// @f4 0x140dac3b0
namespace ns_Actor_GetHeadTrackConeAngle {
extern uint8_t FixedStrings_strMaxHeadTrackAngle;
extern const float real_40000000;
inline bool HasNumericQueryFlag(uint32_t flags) { return (flags >> 15) & 1; }
// src: reasoned — evaluates a flagged numeric property and applies its unit
// conversion.
float GetConvertedNumericProperty(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  const void *state = *reinterpret_cast<void **>(data + 0x418);
  float value = 0.0f;
  if (HasNumericQueryFlag(*reinterpret_cast<const uint32_t *>(
          static_cast<const uint8_t *>(state) + 0x1A0))) {
    void *component = data + 0x48;
    typedef void (*ReadProperty)(void *, const void *, float *);
    (*static_cast<ReadProperty **>(component))[19](component, &FixedStrings_strMaxHeadTrackAngle,
                                                   &value);
  }
  value *= real_40000000;
  return value;
}
}   // namespace ns_Actor_GetHeadTrackConeAngle

// @f4 0x140dac410
namespace ns_Actor_IsTargetInAggroRadius {
class TESPackage;
class TESAIForm {
public:
    bool HasAnAggroRadius() const;
    unsigned int GetAggroRadius(unsigned int radius) const;
};

class TESNPC {
    unsigned char beforeAIData[0xf8];
public:
    TESAIForm aiData;
};

class ActorPackage {
    BSSpinLock packageLock;
public:
    TESPackage* package;
private:
    unsigned char unmodeledPackageState[0x18];
    unsigned short modifiedInterruptFlag;
public:
    bool UsesAggroRadius() const { return (modifiedInterruptFlag >> 6) & 1; }
};

bool HasOptionalByteAt10Offset575(const unsigned char* const* processState);

class AIProcess {
    const unsigned char* processState[3];
    ActorPackage package;
public:
    ActorPackage* GetActorPackageThatIsRunning();
    ActorPackage* GetCurrentActorPackage() { return package.package ? &package : nullptr; }
    bool HasAggroRadiusOverride() const { return HasOptionalByteAt10Offset575(processState); }
};

class NiPoint3A {
public:
    NiPoint3A operator-(const NiPoint3A& other) const {
        NiPoint3A result;
        result.value = _mm_sub_ps(value, other.value);
        return result;
    }

    float DistanceSquared(const NiPoint3A& other) const {
        const NiPoint3A offset = *this - other;
        const float y = offset.value.m128_f32[1];
        const float x = offset.value.m128_f32[0];
        const float z = offset.value.m128_f32[2];
        return x * x + y * y + z * z;
    }

private:
    __m128 value;
};

enum ACTOR_AGGRO_RADIUS { kFirstRadius = 0, kAllRadii = 3 };

class Actor {
public:
    bool IsTargetInAggroRadius(Actor* target, ACTOR_AGGRO_RADIUS radius);

private:
    enum Flag : unsigned char { kCommanded = 1 };

    ActorPackage* GetCurrentActorPackage() {
        if (!currentProcess)
            return nullptr;
        ActorPackage* package = currentProcess->GetCurrentActorPackage();
        if (actorFlags & kCommanded)
            package = currentProcess->GetActorPackageThatIsRunning();
        return package;
    }

    unsigned char beforePosition[0xd0];
    NiPoint3A position;
    TESNPC* baseObject;
    unsigned char beforeProcess[0x300 - 0xe8];
    AIProcess* currentProcess;
    unsigned char beforeActorFlags[0x43e - 0x308];
    unsigned char actorFlags;
};

// src: PC_PDB_2019 0x140dac410
bool Actor::IsTargetInAggroRadius(Actor* target, ACTOR_AGGRO_RADIUS radius) {
    if (baseObject->aiData.HasAnAggroRadius() && !(currentProcess && currentProcess->HasAggroRadiusOverride())) {
        ActorPackage* package = GetCurrentActorPackage();
        if (!package || package->UsesAggroRadius()) {
            unsigned int maxRadius = 0;
            if (radius == kAllRadii) {
                for (unsigned int index = kFirstRadius; index < kAllRadii; ++index) {
                    const unsigned int limit = baseObject->aiData.GetAggroRadius(index);
                    maxRadius = maxRadius > limit ? maxRadius : limit;
                }
            } else {
                maxRadius = baseObject->aiData.GetAggroRadius(radius);
            }
            if (maxRadius != 0 &&
                !(position.DistanceSquared(target->position) >= static_cast<float>(maxRadius * maxRadius)))
                return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_IsTargetInAggroRadius

// @f4 0x140dacb70
namespace ns_Actor_StartFlightAction {
struct BSHandleRefObject {
    virtual void vf0() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
    __forceinline void DecRefCount() throw() {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR {
    char pad0[0x20];
    BSHandleRefObject refs;
};

struct RefPtr {
    TESObjectREFR* p;
    __forceinline RefPtr() throw() : p(0) {}
    __forceinline ~RefPtr() throw() { if (p) p->refs.DecRefCount(); }
};

struct BSFixedString {
    const char* data;
};

struct NamedThing {
    char pad0[0x50];
    BSFixedString name;
};

struct BSPathingRequest {
    virtual void DeleteThis(int) throw();
    virtual int GetId() throw();
    volatile long m_refCount;
    char pad0c[0x134];
    uint32_t hRef;
    char pad144[0x1c];
    int iAction;
    uint32_t hTarget;
    char pad168[0x18];
    NamedThing* p180;
    NamedThing* p188;
};

struct ReqPtr {
    BSPathingRequest* p;
    __forceinline ReqPtr() throw() : p(0) {}
    __forceinline ~ReqPtr() throw() {
        BSPathingRequest* q = p;
        if (q && _InterlockedDecrement(&q->m_refCount) == 0) q->DeleteThis(1);
    }
};

struct ActionList {
    char pad0[0x20];
    void* actions[1];
};

struct ActionData;
struct Actor;
struct FW { float f; __forceinline FW(float v) throw() : f(v) {} };
void ActionInput_ctor(ActionData*, int, Actor*, void*, TESObjectREFR*, FW) throw();
void BSFixedString_ctor_void(BSFixedString*) throw();
void BSFixedString_dtor(BSFixedString*) throw();
void ActionInput_dtor(ActionData*) throw();
extern char TESActionData_vftable[];
extern char BGSActionData_vftable[];
struct ActionData {
    void* vtable;
    char pad8[0x20];
    BSFixedString str1;
    BSFixedString str2;
    uint32_t f38;
    char pad3c[4];
    __m128i xmm;
    uint32_t f50;
    char pad54[4];
    uint32_t f58;
    char pad5c[4];
    __forceinline ActionData(int prio, Actor* src, void* action, TESObjectREFR* target, FW data) throw() {
        ActionInput_ctor(this, prio, src, action, target, data);
        BSFixedString_ctor_void(&str1);
        BSFixedString_ctor_void(&str2);
        f38 = 0;
        xmm = _mm_setzero_si128();
        f50 = 0;
        f58 = 0;
        vtable = TESActionData_vftable;
    }
    __forceinline ~ActionData() throw() {
        vtable = BGSActionData_vftable;
        BSFixedString_dtor(&str2);
        BSFixedString_dtor(&str1);
        ActionInput_dtor(this);
    }
};

struct Actor;

extern void* BSTSingletonSDMBase_pinstanceS_287;

void* Actor_GetCurrentActorMover(Actor*) throw();
void ActorMover_GetCurrentRequest(void*, ReqPtr*) throw();
int PathingRequestFlyAction_GetClassType() throw();
__declspec(noalias) void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t*, RefPtr*) throw();
ActionList* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
void BSFixedString_operator_assign_BSFixedString(BSFixedString*, BSFixedString*) throw();
bool TESCondition_IsTrue_TESObjectREFR_TESObjectREFR(void*, TESObjectREFR*, TESObjectREFR*) throw();
void ActorMediator_DoAction(void*, ActionData*) throw();

struct Actor {
    void StartFlightAction() throw();
};

void Actor::StartFlightAction() throw()
{
    ReqPtr sprequest;
    ActorMover_GetCurrentRequest(Actor_GetCurrentActorMover(this), &sprequest);
    if (sprequest.p && sprequest.p->GetId() == PathingRequestFlyAction_GetClassType()) {
        BSPathingRequest* req = sprequest.p;
        RefPtr spref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&req->hRef, &spref);
        RefPtr sptarget;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&req->hTarget, &sptarget);
        int idx = req->iAction;
        ActionList* list = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        ActionData actionData(0, this, list->actions[idx], sptarget.p, FW(0.0f));
        if (TESCondition_IsTrue_TESObjectREFR_TESObjectREFR((char*)req->p180 + 0x20, spref.p, sptarget.p))
            BSFixedString_operator_assign_BSFixedString(&actionData.str1, &req->p180->name);
        else
            BSFixedString_operator_assign_BSFixedString(&actionData.str1, &req->p188->name);
        ActorMediator_DoAction(BSTSingletonSDMBase_pinstanceS_287, &actionData);
    }
}
}   // namespace ns_Actor_StartFlightAction

// @f4 0x140dacfa0
namespace ns_Actor_StartHover {
class BGSAction;
class TESIdleForm;
class TESConditionItem;

// src: reasoned name for the flight state set after a failed hover action.
enum FLY_STATE { kFlyStateHovering = 3 };

extern "C" void BSFixedString_ctor_void(BSFixedString*);
extern "C" void BSFixedString_dtor(BSFixedString*);
extern "C" BSFixedString& BSFixedString_operator_assign_BSFixedString(BSFixedString*, const BSFixedString&);
extern "C" unsigned int PathingRequestFlyHover_GetClassType();
extern const float real_7f7fffff;

// src: PC_PDB_2019 0x14016a990, with the layout from Actor::StopHover.
class ActionInput {
public:
    enum ACTIONPRIORITY { kNormal = 0 };

    struct Data {
        Data() : value(0.0f) {}

        union {
            float value;
            unsigned int equipIndex;
        };
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);

private:
    TESObjectREFR* subject;
    TESObjectREFR* target;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

// src: Actor::StopHover.
class ActionOutput {
public:
    ActionOutput()
    {
        BSFixedString_ctor_void(&animEvent);
        BSFixedString_ctor_void(&targetAnimEvent);
        sequenceType = kNoSequence;
        idleSequence = nullptr;
        selectedIdle = nullptr;
        sequenceIndex = 0;
    }

    ~ActionOutput()
    {
        BSFixedString_dtor(&targetAnimEvent);
        BSFixedString_dtor(&animEvent);
    }

    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    enum SequenceType { kNoSequence } sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    unsigned int sequenceIndex;
};

// src: Actor::StopHover.
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() {}

protected:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action,
                  TESObjectREFR* target, Data data)
        : ActionInput(priority, subject, action, target, data), flags(0) {}

private:
    unsigned int flags;
};

// src: Actor::StopHover.
class TESActionData : public BGSActionData {
public:
    virtual ~TESActionData() {}

    TESActionData(TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(kNormal, subject, action, target, data) {}
};

static_assert(sizeof(TESActionData) == 0x60, "TESActionData layout");

class BGSDefaultObjectManager;

// src: PC_PDB_2019 0x14006b2a0.
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// src: Actor::StopHover, with the start-hover action index inferred from its slot.
enum DEFAULT_OBJECT { kActionStartHover = 0x4f, kTotalDefaultObjects = 0x18a };

class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    TESForm* objects[kTotalDefaultObjects];
};

// src: Actor::StopHover, which uses the same event-name member.
class TESIdleForm : public TESForm {
private:
    // src: Reasoned prefix from the idle condition, child, and event members.
    TESConditionItem* conditions;
    uint32_t idleFlags;
    TESIdleForm** children;
    TESIdleForm* parent;
    TESIdleForm* previous;
    BSFixedString animationFile;

public:
    BSFixedString eventName;
};

// src: PC_PDB_2019 0x142503660. The location follows the goal's facing data.
class BSPathingGoal {
public:
    float GetZAngle(const NiPoint3&, float) const;

private:
    std::aligned_storage<0x10, 8>::type faceTarget;

public:
    BSPathingLocation destination;
};

// src: Actor::StopHover for the request hierarchy and intrusive reference count.
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    mutable long refCount;

private:
    BSPathingLocation start;
    float startAngle;

public:
    BSPathingGoal goal;

private:
    // The flight request follows the base request's search parameters.
    std::aligned_storage<0xb8, 8>::type pathSearchData;
};

// src: RTTI.
class PathingRequest : public BSPathingRequest {};

// src: RTTI, with the flight request fields from Actor::StopHover.
class PathingRequestFly : public PathingRequest {
private:
    unsigned int conditionSubjectHandle;
    unsigned int flightFlags;
};

// src: Actor::StopHover for the adjacent idle field. The start idle and hover
// position are named for their use in preparing the hover action.
class PathingRequestFlyHover : public PathingRequestFly {
public:
    TESIdleForm* hoverIdle;

private:
    NiPoint3A hoverOrientation;

public:
    NiPoint3 hoverPosition;
};

static_assert(sizeof(BSPathingRequest) == 0x140, "BSPathingRequest layout");

// src: Actor::StopHover, with the policy template from the request signature.
template <>
class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    ~BSTSmartPointer() { Release(pPtr); }

    BSPathingRequest* get() const { return pPtr; }
    BSPathingRequest* operator->() const { return pPtr; }

private:
    static void Release(BSPathingRequest* request)
    {
        if (request && _InterlockedDecrement(&request->refCount) == 0)
            delete request;
    }

    BSPathingRequest* pPtr;
};

// src: PC_PDB_2019 0x140f21130.
class ActorMover {
public:
    bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) const;
};

// src: PC_PDB_2019 0x140e20fb0.
class ActorMediator {
public:
    bool DoAction(BGSActionData&);
};

// src: PC_PDB_2019, ActorMediator::pinstanceS.
extern ActorMediator* BSTSingletonSDMBase_pinstanceS_287;

extern "C" ActorMover* Actor_GetCurrentActorMover(const Actor*);
extern "C" bool Actor_SetFlyState(Actor*, FLY_STATE);
extern "C" void Actor_SetupGraphTweener(Actor*, const NiPoint3&, const NiPoint3&);

// src: PC_PDB_2019 0x140dacfa0, Actor::StartHover.
extern "C" void Actor_StartHover(Actor* actor)
{
    const BGSDefaultObjectManager& defaults = BGSDefaultObjectManager::QInstance();
    BGSAction* action = reinterpret_cast<BGSAction*>(defaults.objects[kActionStartHover]);
    TESObjectREFR* subject = actor;
    TESActionData actionData(subject, action, nullptr, ActionInput::Data());

    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
    Actor_GetCurrentActorMover(actor)->GetCurrentRequest(sprequest);
    if (sprequest.get() && sprequest->GetType() == PathingRequestFlyHover_GetClassType()) {
        PathingRequestFlyHover* hover = static_cast<PathingRequestFlyHover*>(sprequest.get());
        if (const TESIdleForm* idle = hover->hoverIdle)
            BSFixedString_operator_assign_BSFixedString(&actionData.animEvent, idle->eventName);

        const BSPathingGoal& goal = sprequest->goal;
        const NiPoint3 targetRotation = {
            0.0f, 0.0f, goal.GetZAngle(goal.destination.Location, real_7f7fffff)
        };
        Actor_SetupGraphTweener(actor, hover->hoverPosition, targetRotation);
    }

    if (!BSTSingletonSDMBase_pinstanceS_287->DoAction(actionData))
        Actor_SetFlyState(actor, kFlyStateHovering);
}
}   // namespace ns_Actor_StartHover

// @f4 0x140dad120
namespace ns_Actor_RequestStopHover {
void Actor_RequestFlight();

void Actor_RequestStopHover(void)
{
    Actor_RequestFlight();
    return;
}
}   // namespace ns_Actor_RequestStopHover

// @f4 0x140dad130
namespace ns_Actor_HasRequestedStopHover {
void Actor_HasRequestedFlight();

void Actor_HasRequestedStopHover(void)
{
    Actor_HasRequestedFlight();
    return;
}
}   // namespace ns_Actor_HasRequestedStopHover

// @f4 0x140dad2a0
namespace ns_Actor_SetFlying {
class hknpCharacterState {
public:
    enum hknpCharacterStateType { HK_CHARACTER_ON_GROUND = 0, HK_CHARACTER_FLYING = 4 };
};

class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const;

private:
    __declspec(align(16)) char characterStateData[0x60];
};

class bhkCharacterController {
public:
    typedef hknpCharacterState::hknpCharacterStateType StateType;
    StateType GetState() const { return characterContext.getState(); }
    void SetTrueState(StateType state);

    void SetFlying(bool flying)
    {
        const StateType state = flying ? hknpCharacterState::HK_CHARACTER_FLYING : hknpCharacterState::HK_CHARACTER_ON_GROUND;
        pendingState = state;
        SetTrueState(state);
    }

private:
    char beforeCharacterContext[0x2a0];
    hknpCharacterContext characterContext;
    uint32_t collisionFilterInfo;
    StateType pendingState;
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
};

class MovementControllerNPC {
public:
    void SetFlying(bool flying);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class Actor;
namespace ActorUtils {
    bool FixupCollisionForLandedFlyingActor(Actor& actor);
}

class Actor {
public:
    void SetFlying(bool flying);

private:
    char beforeCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
    char beforeMovementController[0x318 - 0x308];
    BSTSmartPointer<MovementControllerNPC> spMovementController;
};

// src: PC_PDB_2019 0x140dad2a0
void Actor::SetFlying(bool flying)
{
    if (pCurrentProcess) {
        if (bhkCharacterController* controller = pCurrentProcess->GetCharController()) {
            const bool wasFlying = controller->GetState() == hknpCharacterState::HK_CHARACTER_FLYING;
            controller->SetFlying(flying);
            if (wasFlying && !flying)
                ActorUtils::FixupCollisionForLandedFlyingActor(*this);
        }
    }
    spMovementController->SetFlying(flying);
}
}   // namespace ns_Actor_SetFlying

// @f4 0x140dad340
namespace ns_Actor_GetFlightLandingRequestType {
// The pathing request object: vtable slot 0 deletes it, slot 1 returns the
// request kind, the refcount sits at +0x08 and the payload id at +0x170.
// src: reasoned name
class PathObject
{
public:
    virtual void Delete(uint32_t uiFree);   // +0x00
    virtual uint32_t GetKind();             // +0x08

    long m_iRefCount;                       // +0x08
    char pad0C[0x164];                      // +0x0c
    int32_t m_iField170;                    // +0x170
};

// Produces the lookup result for the context.  src: reasoned name
extern "C" void* Actor_GetCurrentActorMover(void* pContext);

// Resolves the request object from the lookup result.  src: reasoned name
extern "C" void ActorMover_GetCurrentRequest(void* pSource, PathObject** ppObject);

// Returns the interned "PathingRequestFlyLand" kind id.  src: reasoned name
extern "C" uint32_t PathingRequestFlyLand_GetClassType(void);

// Releases the object, deleting it when the count reaches zero.  src: reasoned name
inline void ReleasePathObject(PathObject* pObject)
{
    if (pObject != NULL && _InterlockedDecrement(&pObject->m_iRefCount) == 0)
        pObject->Delete(1);
}

// Returns the fly-land request id when the context resolves to one, else 0.
// src: reasoned name
int32_t Actor_GetFlightLandingRequestType(void* pContext)
{
    PathObject* pObject = NULL;
    ActorMover_GetCurrentRequest(Actor_GetCurrentActorMover(pContext), &pObject);

    int32_t iResult = 0;
    if (pObject != NULL)
    {
        if (pObject->GetKind() == PathingRequestFlyLand_GetClassType())
        {
            if (pObject != NULL)
                iResult = pObject->m_iField170;
        }
    }

    ReleasePathObject(pObject);

    return iResult;
}
}   // namespace ns_Actor_GetFlightLandingRequestType

// @f4 0x140dadae0
namespace ns_Actor_InitItemImpl {
// Vtable slots used by Actor::InitItemImpl.
struct ActorVTable {
    void* unused[0x114];
    void (*CreateMovementController)(void* actor);
};

// Partial Actor layout.  src: PDB 1.10.155
struct Actor {
    void* vtable;                       // 0x000
    char pad008[0x8];                   // 0x008
    unsigned int iFormFlags;            // 0x010
    char pad014[0x14];                  // 0x014
    unsigned int m_uiRefCount;          // 0x028
    char pad02c[0xb4];                  // 0x02c
    struct ActorData* pData;            // 0x0e0
    char pad0e8[0x330];                 // 0x0e8
    void* pRace;                        // 0x418
    char pad420[0x1c];                  // 0x420
    unsigned int uiFlags;               // 0x43c
};

struct ActorData {
    char pad000[0x70];
    unsigned int dataFlags;             // 0x070
    char pad074[0x144];                 // 0x074
    void* raceField;                    // 0x1b8
};

struct SaveLoadGame {
    char pad000[0x360];
    unsigned int iGlobalFlags;          // 0x360
};

extern "C" SaveLoadGame* pSaveLoadGame_2;
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* BSTSingletonSDMBase_pinstanceS_15;
extern "C" unsigned BSUntypedPointerHandle_21_5_hNull;

void TESObjectREFR_InitItemImpl(void* actor);
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(unsigned int* handle, void* actor);
void ProcessLists_AddActorToInitPackageLocationsQueue(void* processLists, unsigned int* handle);
void TESNPC_StoreUniqueActor(void* actor);
void ProcessLists_AddActorToTempChangeList(void* processLists, void* actor);
bool TESObjectREFR_GetEditorUnconscious(void* actor);
void Actor_SetUnconscious(void* actor, bool enable);
bool Actor_ShouldCutNavmesh(void* actor);
void TESForm_SetObstacle(void* actor, bool enable);

// Actor::InitItemImpl  // src: PDB 1.10.155
void Actor_InitItemImpl(Actor* self)
{
    self->pRace = self->pData->raceField;
    TESObjectREFR_InitItemImpl(self);
    ((ActorVTable*)self->vtable)->CreateMovementController(self);

    if (((unsigned char)((unsigned int)pSaveLoadGame_2->iGlobalFlags >> 1) & 1) == 0 && self != TESObjectREFR_pPlayerRefr)
    {
        unsigned int handle;
        if ((self->m_uiRefCount & 0x3ff) == 0)
            handle = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&handle, self);
        ProcessLists_AddActorToInitPackageLocationsQueue(BSTSingletonSDMBase_pinstanceS_15, &handle);
    }

    if (((unsigned char)((unsigned int)self->pData->dataFlags >> 5) & 1) != 0)
        TESNPC_StoreUniqueActor(self);

    if (((unsigned char)((unsigned int)self->iFormFlags >> 0xb) & 1) != 0)
        ProcessLists_AddActorToTempChangeList(BSTSingletonSDMBase_pinstanceS_15, self);

    if (((unsigned char)((unsigned int)self->pData->dataFlags >> 6) & 1) != 0)
        self->uiFlags |= 0x4000000;

    if (TESObjectREFR_GetEditorUnconscious(self))
        Actor_SetUnconscious(self, true);

    if (Actor_ShouldCutNavmesh(self))
        TESForm_SetObstacle(self, true);
}
}   // namespace ns_Actor_InitItemImpl

// @f4 0x140dadbf0
namespace ns_Actor_QMovementControllerNPC {
struct Obj { char m_pad[1]; };
Obj* Actor_QMovementControllerNPC(Obj* self) { return (Obj*)((char*)self + 0x318); }
}   // namespace ns_Actor_QMovementControllerNPC

// @f4 0x140dadd30
namespace ns_Actor_DestroyMovementController {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_DestroyMovementController(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x318));
    if (value1 != 0) {
        *reinterpret_cast<char**>((arg0 + 0x318)) = 0;
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
        return;
    }
}
}   // namespace ns_Actor_DestroyMovementController

// @f4 0x140dadd70
namespace ns_Actor_ForceMovementControllerToHigh {
extern void Actor_ForceMovementControllerActive(void* context, bool flag);
void Actor_ForceMovementControllerToHigh(void* context)
{
    Actor_ForceMovementControllerActive(context, true);
}
}   // namespace ns_Actor_ForceMovementControllerToHigh

// @f4 0x140dadd80
namespace ns_Actor_ForceMovementControllerToNotHigh {
extern void Actor_ForceMovementControllerActive(void* context, unsigned int value);
void Actor_ForceMovementControllerToNotHigh(void* context)
{
    Actor_ForceMovementControllerActive(context, 0);
}
}   // namespace ns_Actor_ForceMovementControllerToNotHigh

// @f4 0x140dadf50
namespace ns_Actor_TurnOffHeadtracking {
struct ActorUpdate;
struct ActorManager;
void AIProcess_ClearDefaultHeadTrackTarget(ActorManager* manager, ActorUpdate* update);
void AIProcess_DisableLookAt(ActorManager* manager, ActorUpdate* update);

struct ActorState
{
    uint8_t state[0x1a0];
    uint32_t flags;

    bool NeedsRefresh() const { return (flags >> 15) & 1; }
};

struct ActorUpdate
{
    uint8_t updateState[0x130];
    uint32_t flags;
    uint8_t managerState[0x1cc];
    ActorManager* manager;
    uint8_t actorState[0x110];
    ActorState* actor;

    void Actor_TurnOffHeadtracking();
};

void ActorUpdate::Actor_TurnOffHeadtracking()
{
    flags &= 0x7fffffffu;
    if (manager)
    {
        AIProcess_ClearDefaultHeadTrackTarget(manager, this);
        if (actor->NeedsRefresh())
            AIProcess_DisableLookAt(manager, this);
    }
}
}   // namespace ns_Actor_TurnOffHeadtracking

// @f4 0x140daf050
namespace ns_Actor_BuildRequest_Actor_2 {
extern __declspec(thread) int etMemContextS_2;

struct MemContextScope
{
    int saved;
    MemContextScope(int ctx) throw() : saved(etMemContextS_2) { etMemContextS_2 = ctx; }
    ~MemContextScope() throw() { etMemContextS_2 = saved; }
};

struct NiPoint3_140daf050;
struct TESObjectCELL;
struct TESWorldSpace;
struct BSPathingRequest;
struct BSPathingAvoidNodeArray;

// ~BSPathingLocation
void BSPathingLocation_dtor(void* apThis) throw();

struct BSPathingLocation_140daf050
{
    char data[0x38];
    ~BSPathingLocation_140daf050() throw() { BSPathingLocation_dtor(this); }
};

struct Pathing
{
    // MakePathingLocation
    BSPathingLocation_140daf050 Pathing_MakePathingLocation_NiPoint3_TESObjectCELL_TESWorldSpace(const NiPoint3_140daf050& aLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace) throw();
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_3;

struct BSHandleRefObject
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};

struct BSTSmartPointer
{
    BSPathingRequest* pPtr;
};

struct Actor_140daf050;

struct NiPointer
{
    Actor_140daf050* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw();
    Actor_140daf050* operator->() const throw() { return m_pObject; }
};

struct Actor_140daf050
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;

    // GetControllingActor
    bool Actor_GetControllingActor_NiPointer_Actor(NiPointer& aspActor) throw();
    // BuildRequest
    void Actor_BuildRequest_Actor(const BSTSmartPointer& aspRequest, BSPathingLocation_140daf050& aGoalLocation, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool bWalkingExitsOnly) throw();
    void Actor_BuildRequest_Actor_2(const BSTSmartPointer& aspRequest, const NiPoint3_140daf050& aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool bWalkingExitsOnly);
};

inline NiPointer::~NiPointer() throw()
{
    if (m_pObject) {
        BSHandleRefObject* o = &m_pObject->handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
}

// addr: 0x140daf050
// src: public symbol PC_PDB_2019 0x140daf050
// Actor::BuildRequest
void Actor_140daf050::Actor_BuildRequest_Actor_2(const BSTSmartPointer& aspRequest, const NiPoint3_140daf050& aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool bWalkingExitsOnly)
{
    MemContextScope scope(0x4a);
    BSPathingLocation_140daf050 goalLocation = BSTSingletonSDMBase_pinstanceS_3->Pathing_MakePathingLocation_NiPoint3_TESObjectCELL_TESWorldSpace(aGoalLocation, apCell, apWorldSpace);
    NiPointer spactor;
    Actor_GetControllingActor_NiPointer_Actor(spactor);
    spactor->Actor_BuildRequest_Actor(aspRequest, goalLocation, afTargetRadius, apAvoidNodes, bWalkingExitsOnly);
}
}   // namespace ns_Actor_BuildRequest_Actor_2

// @f4 0x140daf290
namespace ns_Actor_CalculatePredictedPathLocation {
// rewrite: frame (insights hand-0x142105bb0)

// src: PC_PDB_2019 0x140daf290 (declaration types; members are read and written at byte offsets)

extern uint8_t IMovementQueryPathFollowing_TypeString[];
bool ActorMover_IsPathing(uint8_t*);
bool BSPathingLocation_IsValidLocation(uint8_t*, float);
float Actor_GetRadius(uint8_t*);
uint8_t* Actor_GetCurrentActorMover(uint8_t*);
uint8_t* BSPathingLocation_ctor_NiPoint3_BSPathingLocation(uint8_t*, uint8_t*, uint8_t*);
uint8_t* BSPathingLocation_operator_assign(uint8_t*, uint8_t*);
void BSPathingLocation_dtor(uint8_t*);

bool Actor_CalculatePredictedPathLocation(uint8_t* self, float a1, uint8_t* a2)
{
    uint64_t l58[2];
    uint64_t l48[6];
    uint8_t* r0;
    bool r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint8_t* t5;
    uint64_t t6;
    uint64_t r7;
    uint64_t t8;
    uint64_t r9;
    uint8_t* t10;
    uint8_t* r11;
    float r12;
    bool r13;
    r0 = Actor_GetCurrentActorMover(self);
    r1 = ActorMover_IsPathing(r0);
    if (((uint8_t)r1 != (uint8_t)0x0)) {
        t2 = *(uint64_t*)(self + 0x318);
        if ((t2 != (uint64_t)0)) {
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
            r4 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x18))(t2, IMovementQueryPathFollowing_TypeString);
            t5 = *(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x18);
            if ((r4 != (uint64_t)0)) {
                t6 = *(uint64_t*)((uint8_t*)(uint8_t*)r4);
                r7 = ((uint64_t (*)(uint64_t, float, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x58))(r4, a1, ((uint8_t*)l58));
                if (((uint8_t)r7 != (uint8_t)0x0)) {
                    t8 = *(uint64_t*)((uint8_t*)(uint8_t*)r4);
                    r9 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t8 + 0xb8))(r4);
                    t10 = *(uint8_t**)((uint8_t*)(uint8_t*)t8 + 0xb8);
                    if ((r9 != (uint64_t)0)) {
                        r11 = BSPathingLocation_ctor_NiPoint3_BSPathingLocation(((uint8_t*)l48), ((uint8_t*)l58), (uint8_t*)r9);
                        BSPathingLocation_operator_assign(a2, r11);
                        BSPathingLocation_dtor(((uint8_t*)l48));
                        r12 = Actor_GetRadius(self);
                        r13 = BSPathingLocation_IsValidLocation(a2, r12);
                        return r13;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}
}   // namespace ns_Actor_CalculatePredictedPathLocation

// @f4 0x140daf470
namespace ns_Actor_MakeMovementParametersWalk {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned int etMemContextS_2;
extern const float real_3f800000;
extern float DefaultRotationSpeedMultS_Actor;
extern float DefaultRotationSpeedMultS_y_Actor;
extern float DefaultRotationSpeedMultS_z_Actor;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state) throw();

public:
    static MemoryManager& GetSingleton() throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();
};

class AutoMemContext {
public:
    explicit AutoMemContext(unsigned int context) throw() : previous(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext() throw() { etMemContextS_2 = previous; }

private:
    unsigned int previous;
};

class IMovementParameters {
public:
    IMovementParameters() throw() : refCount(0) {}
    virtual ~IMovementParameters() throw();

    void AddRef() throw() { _InterlockedIncrement(&refCount); }
    void Release() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

private:
    long refCount;
};

class MovementParameters : public IMovementParameters {
public:
    MovementParameters(float forward, float strafe, float turn) throw()
    {
        walkSpeed = DefaultRotationSpeedMultS_Actor;
        runSpeed = DefaultRotationSpeedMultS_y_Actor;
        _mm_store_ss(&turnSpeed, _mm_load_ss(&DefaultRotationSpeedMultS_z_Actor));
        forwardScale = forward;
        strafeScale = strafe;
        verticalScale = 1.0f;
        turnScale = turn;
    }
    virtual ~MovementParameters() throw();

private:
    float walkSpeed;
    float runSpeed;
    float turnSpeed;
    float verticalScale;
    float forwardScale;
    float strafeScale;
    float turnScale;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    void reset(T* value) throw()
    {
        T* old = pointer;
        if (value != old) {
            if (value) {
                value->AddRef();
            }
            pointer = value;
            if (old) {
                old->Release();
            }
        }
    }

private:
    T* pointer;
};

class TESRace {
    char prefix[0x1a4];

public:
    float forwardSpeed;
    float strafeSpeed;

private:
    char movementData[0x24];

public:
    float turnSpeed;
};

class Actor {
    char prefix[0x418];
    TESRace* race;

public:
    void MakeMovementParametersWalk(
        BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& parameters);
};

// src: PC_PDB_2019 0x140daf470
void Actor::MakeMovementParametersWalk(
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& parameters)
{
    AutoMemContext context(0x4a);
    MovementParameters* movement = static_cast<MovementParameters*>(
        MemoryManager::GetSingleton().Allocate(sizeof(MovementParameters), 0, false));
    if (movement) {
        const TESRace* actorRace = race;
        const float normalScale = real_3f800000;
        const __m128 zero = _mm_setzero_ps();
        float turn = normalScale;
        if (actorRace) {
            const __m128 speed = _mm_load_ss(&actorRace->turnSpeed);
            if (_mm_ucomineq_ss(speed, zero)) {
                turn /= _mm_cvtss_f32(speed);
            }
        }
        float strafe = normalScale;
        if (actorRace) {
            const __m128 speed = _mm_load_ss(&actorRace->strafeSpeed);
            if (_mm_ucomineq_ss(speed, zero)) {
                strafe /= _mm_cvtss_f32(speed);
            }
        }
        float forward = normalScale;
        if (actorRace) {
            const __m128 speed = _mm_load_ss(&actorRace->forwardSpeed);
            if (_mm_ucomineq_ss(speed, zero)) {
                forward /= _mm_cvtss_f32(speed);
            }
        }
        new (movement) MovementParameters(forward, strafe, turn);
    }
    parameters.reset(movement);
}
}   // namespace ns_Actor_MakeMovementParametersWalk

// @f4 0x140daf5f0
namespace ns_Actor_MakeMovementParametersRun {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern const float real_3f800000;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state) throw();
};

class MemoryContext {
public:
    explicit MemoryContext(unsigned int context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    void Restore() const
    {
        etMemContextS_2 = previousContext;
    }

private:
    unsigned int previousContext;
};

class IMovementParameters {
public:
    IMovementParameters() throw() : refCount(0) {}
    virtual ~IMovementParameters() throw();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(IMovementParameters* pointer)
    {
        if (pointer)
            _InterlockedIncrement(&pointer->refCount);
    }

    static void Release(IMovementParameters* pointer)
    {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* pointer)
    {
        T* previous = value;
        if (pointer != previous) {
            RefCount::Acquire(pointer);
            value = pointer;
            RefCount::Release(previous);
        }
        return *this;
    }

private:
    T* value;
};

struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 DefaultRotationSpeedMultS_Actor;

class MovementParameters : public IMovementParameters {
public:
    MovementParameters(float forwardScale, float lateralScale, float turnScale) throw()
        : baseParameters(DefaultRotationSpeedMultS_Actor)
    {
        rateScale.x = forwardScale;
        rateScale.y = lateralScale;
        gain = 2.0f;
        rateScale.z = turnScale;
    }

    virtual ~MovementParameters() throw();

private:
    NiPoint3 baseParameters;
    float gain;
    NiPoint3 rateScale;
};

class TESRace {
public:
    char raceData[0x1a4];
    float runForwardRate;
    float runLateralRate;
    char movementData[0x24];
    float runTurnRate;
};

class Actor {
public:
    void MakeMovementParametersRun(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& parameters);

private:
    char actorData[0x418];
    TESRace* race;
};

// src: PC_PDB_2019 0x140daf5f0
void Actor::MakeMovementParametersRun(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& parameters)
{
    const MemoryContext memoryContext(74);
    MovementParameters* movement = static_cast<MovementParameters*>(
        MemoryManager::GetSingleton().Allocate(sizeof(MovementParameters), 0, false));
    if (movement) {
        const TESRace* movementRace = race;
        const __m128 one = _mm_load_ss(&real_3f800000);
        const __m128 zero = _mm_setzero_ps();
        __m128 turnScale = one;
        if (movementRace) {
            const __m128 rate = _mm_load_ss(&movementRace->runTurnRate);
            if (_mm_ucomineq_ss(rate, zero))
                turnScale = _mm_div_ss(turnScale, rate);
        }
        __m128 lateralScale = one;
        if (movementRace) {
            const __m128 rate = _mm_load_ss(&movementRace->runLateralRate);
            if (_mm_ucomineq_ss(rate, zero))
                lateralScale = _mm_div_ss(lateralScale, rate);
        }
        __m128 forwardScale = one;
        if (movementRace) {
            const __m128 rate = _mm_load_ss(&movementRace->runForwardRate);
            if (_mm_ucomineq_ss(rate, zero))
                forwardScale = _mm_div_ss(forwardScale, rate);
        }
        new (movement) MovementParameters(_mm_cvtss_f32(forwardScale), _mm_cvtss_f32(lateralScale),
                                         _mm_cvtss_f32(turnScale));
    }
    parameters = movement;
    memoryContext.Restore();
}
}   // namespace ns_Actor_MakeMovementParametersRun

// @f4 0x140daf770
namespace ns_Actor_GetCachedPathingLocation {
struct Actor_OnArchetypeChanged_Object
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    void* unk300;
};

extern "C" void AIProcess_GetCachedPathingLocation(void* rcx, Actor_OnArchetypeChanged_Object* rdx, void* r8);

extern "C" void Actor_GetCachedPathingLocation(Actor_OnArchetypeChanged_Object* rcx, void* rdx)
{
    void* target = rcx->unk300;

    if (target != nullptr)
    {
        AIProcess_GetCachedPathingLocation(target, rcx, rdx);
    }
}
}   // namespace ns_Actor_GetCachedPathingLocation

// @f4 0x140daf7a0
namespace ns_Actor_IsPathValid {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_IsPathValid(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_IsPathValid(Arg* arg)
{
    ActorMover_IsPathValid(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_IsPathValid

// @f4 0x140daf7c0
namespace ns_Actor_IsPathingComplete {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_IsPathingComplete(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_IsPathingComplete(Arg* arg)
{
    ActorMover_IsPathingComplete(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_IsPathingComplete

// @f4 0x140daf7e0
namespace ns_Actor_IsWaitingOnPath {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_IsWaitingOnPath(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_IsWaitingOnPath(Arg* arg)
{
    ActorMover_IsWaitingOnPath(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_IsWaitingOnPath

// @f4 0x140daf800
namespace ns_Actor_IsPathing {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_IsPathing(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_IsPathing(Arg* arg)
{
    ActorMover_IsPathing(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_IsPathing

// @f4 0x140daf820
namespace ns_Actor_IsStopping {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_IsStopping(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_IsStopping(Arg* arg)
{
    ActorMover_IsStopping(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_IsStopping

// @f4 0x140daf840
namespace ns_Actor_IsWaitingForAvoidance {
// src: reasoned name

void Actor_GetCurrentActorMover();

bool Actor_IsWaitingForAvoidance()
{
    Actor_GetCurrentActorMover();
    return 0;
}
}   // namespace ns_Actor_IsWaitingForAvoidance

// @f4 0x140daf860
namespace ns_Actor_DidPathingFail {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_DidPathingFail(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_DidPathingFail(Arg* arg)
{
    ActorMover_DidPathingFail(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_DidPathingFail

// @f4 0x140daf880
namespace ns_Actor_HasActivePath {
void* Actor_GetCurrentActorMover();
uint8_t ActorMover_IsStopping(void*);
uint8_t ActorMover_IsPathValid(void*);

bool Actor_HasActivePath()
{
    void* result = Actor_GetCurrentActorMover();
    if (ActorMover_IsPathValid(result) != 0) {
        if (ActorMover_IsStopping(result) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_HasActivePath

// @f4 0x140dafad0
namespace ns_Actor_SetLookAtTarget_NiPoint3_float_float_float {
// Builds a description of the supplied values and forwards it to the writer.  src: reasoned name
void* Actor_GetCurrentActorMover(void* owner, void* arg, float a, float b);

// Writes the prepared description for the given owner.  src: reasoned name
void* ActorMover_SetLookAtTarget_NiPoint3_float_float_float(void* owner, void* arg, float a, float b, float c);

// Prepares and then writes a description of the owner, threading the third value through unchanged.
void* Actor_SetLookAtTarget_NiPoint3_float_float_float(void* owner, void* arg, float a, float b, float c)
{
    return ActorMover_SetLookAtTarget_NiPoint3_float_float_float(Actor_GetCurrentActorMover(owner, arg, a, b), arg, a, b, c);
}
}   // namespace ns_Actor_SetLookAtTarget_NiPoint3_float_float_float

// @f4 0x140dafb20
namespace ns_Actor_SetLookAtTarget_float_float_NiPoint3_float_float {
struct Target;
Target* Actor_GetCurrentActorMover(void* self);
void ActorMover_SetLookAtTarget_NiPoint3_float_float_float_float(Target* target, void* data, float a, float b, float e, float f);
void Actor_SetLookAtTarget_float_float_NiPoint3_float_float(void* self, float a, float b, void* data, float e, float f)
{
    ActorMover_SetLookAtTarget_NiPoint3_float_float_float_float(Actor_GetCurrentActorMover(self), data, a, b, e, f);
}
}   // namespace ns_Actor_SetLookAtTarget_float_float_NiPoint3_float_float

// @f4 0x140dafb70
namespace ns_Actor_SetLookAtTarget_float_float_float_float {
void* Actor_GetCurrentActorMover(void*);  // Actor::GetCurrentActorMover (src: PDB 1.10.155)
void ActorMover_SetLookAtTarget_float_float_float_float(void*, float, float, float, float);  // ActorMover::SetLookAtTarget (src: PDB 1.10.155)

void Actor_SetLookAtTarget_float_float_float_float(void* object, float amount, float scale, float factor, float weight)
{
    void* entry;

    entry = Actor_GetCurrentActorMover(object);
    ActorMover_SetLookAtTarget_float_float_float_float(entry, amount, scale, factor, weight);
}
}   // namespace ns_Actor_SetLookAtTarget_float_float_float_float

// @f4 0x140dafbc0
namespace ns_Actor_HasLookAtTarget {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_HasLookAtTarget(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_HasLookAtTarget(Arg* arg)
{
    ActorMover_HasLookAtTarget(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_HasLookAtTarget

// @f4 0x140dafbe0
namespace ns_Actor_CanLookAtTarget {
struct Obj;
extern Obj* TESObjectREFR_pPlayerRefr;

bool Actor_IsMobile(Obj* self);
bool Actor_IsOnMovingObject(Obj* self, bool flag);
void* Actor_GetCurrentActorMover(Obj* self);
bool ActorMover_IsPathing(void* p);
bool IMovementState_CanStrafe(void* p);

struct Obj
{
    char pad[0x128];
    char sub[0x1a8];
    uint32_t flags;
    bool IsBit4() const { return (flags >> 4) & 1; }
};

bool Actor_CanLookAtTarget(Obj* self)
{
    if (Actor_IsMobile(self))
    {
        if (self == TESObjectREFR_pPlayerRefr || !Actor_IsOnMovingObject(self, true))
        {
            if (!self->IsBit4())
            {
                if (!ActorMover_IsPathing(Actor_GetCurrentActorMover(self)) || IMovementState_CanStrafe(self->sub))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace ns_Actor_CanLookAtTarget

// @f4 0x140dafc50
namespace ns_Actor_GetLookAtTarget {
extern uint8_t IMovementQueryState_TypeString;

struct Result
{
    uint32_t type;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
};

struct InterfaceB
{
    virtual void unk00();
    virtual Result* resolve();
};

struct InterfaceA
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual InterfaceB* find(uint8_t* key);
};

struct Self
{
    uint8_t pad00[0x318];
    InterfaceA* component;
};

struct Output
{
    uint32_t value0;
    uint32_t value4;
    uint32_t value8;
};

bool Actor_GetLookAtTarget(Self* self, Output* out)
{
    InterfaceA* component = self->component;
    bool result = false;
    if (component != 0)
    {
        InterfaceB* source = component->find(&IMovementQueryState_TypeString);
        if (source != 0)
        {
            Result* value = source->resolve();
            uint32_t type = value->type;
            if ((uint32_t)(type - 2) <= 1)
            {
                out->value0 = value->field04;
                out->value4 = value->field08;
                out->value8 = value->field0c;
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_GetLookAtTarget

// @f4 0x140dafcc0
namespace ns_Actor_GetLookAtVector {
extern uint8_t IMovementQueryState_TypeString[];

struct FaceTargetInfo {
    int32_t type;
    float x;
    float y;
    float z;
    float heading;
};

struct FaceTargetProvider {
    virtual void unk00();
    virtual FaceTargetInfo* GetFaceTargetInfo() const;
};

struct FaceTargetLink {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual FaceTargetProvider* GetFaceTargetProvider(void* arg) const;
};

struct PositionSource {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void GetFaceTargetInfo(NiPoint3& source, NiPoint3& orientation) const;
};

class Actor {
public:
    bool GetLookAtVector(NiPoint3& arVector) const;

    char pad00[0x128];
    PositionSource positionSource;
    char pad148[0x1f0];
    char pad318[8];
    FaceTargetLink* faceTargetLink;
};

extern NiPoint3& CombatUtilities_CalculateHeadingVector_float_NiPoint3(float heading, NiPoint3& result);

// src: PC_PDB_2019 0x140dafcc0
bool Actor::GetLookAtVector(NiPoint3& arVector) const
{
    FaceTargetLink* link = *(FaceTargetLink**)((uint8_t*)this + 0x318);
    bool result = false;
    if (link) {
        FaceTargetProvider* provider = link->GetFaceTargetProvider(IMovementQueryState_TypeString);
        if (provider) {
            FaceTargetInfo* info = provider->GetFaceTargetInfo();
            int32_t type = info->type;
            if (type == 1) {
                CombatUtilities_CalculateHeadingVector_float_NiPoint3(info->heading, arVector);
                result = true;
            } else {
                uint32_t index = (uint32_t)(type - 2);
                if (index <= 1) {
                    NiPoint3 faceTargetSource;
                    NiPoint3 faceTargetOrientation;
                    positionSource.GetFaceTargetInfo(faceTargetSource, faceTargetOrientation);

                    float dx = info->x - faceTargetSource.x;
                    float dy = info->y - faceTargetSource.y;
                    float dz = info->z - faceTargetSource.z;
                    arVector.z = dz;
                    arVector.x = dx;
                    arVector.y = dy;
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_GetLookAtVector

// @f4 0x140dafed0
namespace ns_Actor_ClearLookAtTarget {
struct Arg;
struct Result;
Result* Actor_GetCurrentActorMover(Arg* arg);
void ActorMover_ClearLookAtTarget(Result* result);

// Passes what the first helper finds for the argument to the second.
void Actor_ClearLookAtTarget(Arg* arg)
{
    ActorMover_ClearLookAtTarget(Actor_GetCurrentActorMover(arg));
}
}   // namespace ns_Actor_ClearLookAtTarget

// @f4 0x140dafef0
namespace ns_Actor_GetAnimationMovementState {
struct Inventory
{
    virtual void Destroy(uint32_t deleteFlags);
    long references;
};
struct InventorySource
{
    virtual void Destroy();
    virtual void Load();
    virtual void Save();
    virtual void Reset();
    virtual bool GetInventory(Inventory** inventory);
};
struct InventoryOwner
{
    uint8_t objectState[0x48];
    InventorySource inventorySource;
};
struct ItemQuery
{
    const void* item;
    bool found;
};

void BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_GetMotionStateFunctor(Inventory* inventory, ItemQuery* query);

bool Actor_GetAnimationMovementState(InventoryOwner* owner, const void* item)
{
    bool found = false;
    Inventory* inventory = 0;
    InventorySource* source = &owner->inventorySource;
    if (source->GetInventory(&inventory))
    {
        ItemQuery query = { item, false };
        BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_GetMotionStateFunctor(inventory, &query);
        found = query.found;
    }
    Inventory* shared = inventory;
    if (shared && !_InterlockedDecrement(&shared->references))
        shared->Destroy(1);
    return found;
}
}   // namespace ns_Actor_GetAnimationMovementState

// @f4 0x140db9040
namespace ns_Actor_GetPlayerActivated {
struct Part;
bool AIProcess_GetPlayerActivated(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool Actor_GetPlayerActivated();
};

// Hands the part on when there is one.
bool Owner::Actor_GetPlayerActivated()
{
    if (part)
        return AIProcess_GetPlayerActivated(part);
    return false;
}
}   // namespace ns_Actor_GetPlayerActivated

// @f4 0x140db9060
namespace ns_Actor_GetAllowPickpocket {
extern "C" const void* const EnsureAliasCanBePickpocketedFunc_vftable[];

namespace TESObjectREFRDef
{
class IAliasFunctor;
}

struct EnsureAliasCanBePickpocketedFunc
{
    EnsureAliasCanBePickpocketedFunc() : vftable(EnsureAliasCanBePickpocketedFunc_vftable), canPickpocket(true) {}

    const void* vftable;
    bool canPickpocket;
};

class ExtraDataList;
class BSExtraData {};
class ExtraAliasInstanceArray : public BSExtraData
{
public:
    void ForEachAlias(TESObjectREFRDef::IAliasFunctor& functor);
};
BSExtraData* GetAliasInstanceArrayExtraData(const ExtraDataList* list);

class TESRace
{
public:
    bool CanBePickpocketed() const { return (flags >> 23 & 1) != 0; }

private:
    char precedingRaceData[0x1a0];
    uint32_t flags;
};

class Actor
{
public:
    bool GetAllowPickpocket() const;

private:
    bool IsInDeadState() const { return (stateFlags & 0x1e0000) == 0x40000; }

    char beforeExtraList[0x100];
    ExtraDataList* spExtraList;
    char beforeStateFlags[0x130 - 0x108];
    uint32_t stateFlags;
    char beforeRace[0x418 - 0x134];
    TESRace* pRace;
};

// src: PC_PDB_2019 0x140db9060
bool Actor::GetAllowPickpocket() const
{
    bool canPickpocket = !IsInDeadState();
    if (canPickpocket) {
        if (pRace && pRace->CanBePickpocketed()) {
            if (ExtraAliasInstanceArray* aliases = static_cast<ExtraAliasInstanceArray*>(GetAliasInstanceArrayExtraData(spExtraList))) {
                EnsureAliasCanBePickpocketedFunc functor;
                aliases->ForEachAlias(*reinterpret_cast<TESObjectREFRDef::IAliasFunctor*>(&functor));
                return functor.canPickpocket;
            }
            return true;
        } else {
            canPickpocket = false;
        }
    }
    return canPickpocket;
}
}   // namespace ns_Actor_GetAllowPickpocket

// @f4 0x140db91f0
namespace ns_Actor_GetVisualsRace {
char* ExtraDataList_GetPowerArmorRace(char*);
void TESObjectREFR_GetVisualsRace(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_GetVisualsRace(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x100));
    char* result2 = ExtraDataList_GetPowerArmorRace(value1);
    if (result2 == 0) {
        TESObjectREFR_GetVisualsRace(arg0);
    }
}
}   // namespace ns_Actor_GetVisualsRace

// @f4 0x140db9230
namespace ns_Actor_ShouldApplyHelmetAudioEffect {
uint8_t PowerArmor_QActorInPowerArmor();
bool PowerArmor_IsLimbCoveredByPowerArmor(char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_ShouldApplyHelmetAudioEffect(char* arg0)
{
    uint32_t out1;
    uint8_t result1 = PowerArmor_QActorInPowerArmor();
    if (result1 != 0) {
        out1 = 0x1;
        bool result2 = PowerArmor_IsLimbCoveredByPowerArmor(arg0, &out1);
        return result2;
    }
    return false;
}
}   // namespace ns_Actor_ShouldApplyHelmetAudioEffect

// @f4 0x140db9270
namespace ns_Actor_ShouldBeAvoided {
// Stand-in for the callback table reached through the owner at +0x50.
struct CallbackTable {
    void* reserved;
    bool (*invoke)(void* target, void* value, uint32_t unused);
};

// Stand-in for the object reached through the owner at +0x418.
struct SubObject {
    uint8_t pad0[0x1a0];
    uint32_t flags;
};

// Stand-in for the owner object passed in rcx.
struct OwnerObject {
    uint8_t pad0[0x50];
    CallbackTable* callbacks;
    uint8_t pad1[0x130 - 0x58];
    uint32_t state;
    uint8_t pad2[0x418 - 0x134];
    SubObject* sub;
};

void* InteractionUtils_GetCutNavmeshWhenLandedKeyword(OwnerObject* owner);

bool Actor_ShouldBeAvoided(OwnerObject* owner) {
    SubObject* sub = owner->sub;
    uint8_t shifted = static_cast<uint8_t>(sub->flags >> 7);
    if ((shifted & 1u) == 0) {
        goto allow;
    }

    {
        CallbackTable* callbacks = owner->callbacks;
        void* value = InteractionUtils_GetCutNavmeshWhenLandedKeyword(owner);
        if (!callbacks->invoke(&owner->callbacks, value, 0)) {
            goto allow;
        }
    }

    uint32_t mode = (owner->state >> 14) & 7u;
    if (mode == 0 || mode == 5) {
        return false;
    }

allow:
    return true;
}
}   // namespace ns_Actor_ShouldBeAvoided

// @f4 0x140db92f0
namespace ns_Actor_ShouldCutNavmesh {
__forceinline bool TestBit(uint32_t value, uint32_t bit) {
    return ((value >> bit) & 1) != 0;
}

struct ProcessFlags {
    uint8_t unk00[0x1a0];
    uint32_t flags;
};

class PackageCheck {
public:
    virtual void v00();
    virtual bool Check(void* package, uint32_t mode);
};

struct ActorPackageOwner;
void* InteractionUtils_GetCutNavmeshWhenLandedKeyword(ActorPackageOwner* owner);

struct ActorPackageOwner {
    bool Actor_ShouldCutNavmesh();

    uint8_t unk00[0x50];
    PackageCheck check;
    uint8_t unk58[0xd8];
    uint32_t stateFlags;
    uint8_t unk134[0x2e4];
    ProcessFlags* process;
};

// True when the package applies and the actor is in a neutral state.
bool ActorPackageOwner::Actor_ShouldCutNavmesh() {
    if (TestBit(process->flags, 7) && check.Check(InteractionUtils_GetCutNavmeshWhenLandedKeyword(this), 0) && !(stateFlags & 0x1c000)) {
        return true;
    }
    return false;
}
}   // namespace ns_Actor_ShouldCutNavmesh

// @f4 0x140db9360
namespace ns_Actor_OnHeadInitialized {
void Actor_SetFaceToArchetypeExpression();
void AIProcess_CloseEyesInstantly(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_OnHeadInitialized(char* arg0)
{
    Actor_SetFaceToArchetypeExpression();
    char* value2 = *reinterpret_cast<char**>(arg0);
    uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*, uint32_t)>(arg0))[192](arg0, 0);
    if (result3 != 0) {
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x300));
        if (value4 != 0) {
            AIProcess_CloseEyesInstantly(value4, arg0);
        }
        return;
    }
}
}   // namespace ns_Actor_OnHeadInitialized

// @f4 0x140db9840
namespace ns_Actor_ResetHavokPhysics {
class Actor;
class ModelHandleList;
class NiAVObject;
class TESWaterForm;

struct LOADED_REF_DATA {
    ModelHandleList* handleList;
    NiAVObject* data3D;
    TESWaterForm* currentWaterType;
    float relevantWaterHeight;
    float cachedRadius;
    bool havokInitialized : 1;
};

class bhkCharacterController {
    char beforeFallStartHeight[0x328];

public:
    float fFallStartHeight;
    float fFallTime;
    float fGravity;
    float fPitchAngle;
    float fRollAngle;
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
};

class TESObjectREFR;
class ExtraDataList {
public:
    bool RestoreSavedHavokData(TESObjectREFR*);
};

class TESObjectREFR {
protected:
    struct VTable {
        void* earlierMethods[0x420 / sizeof(void*)];
        bool (*detachHavok)(TESObjectREFR*, NiAVObject*);
        void (*initHavok)(TESObjectREFR*);
    };

    const VTable& GetVTable() const { return **reinterpret_cast<const VTable* const*>(this); }

    virtual ~TESObjectREFR();

    char beforeLoadedData[0xf0 - sizeof(void*)];
    LOADED_REF_DATA* pLoadedData;
    class BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};

class Actor : public TESObjectREFR {
public:
    virtual void ResetHavokPhysics();
    bool RemoveCharController();

private:
    bhkCharacterController* GetCurrentCharController() const
    {
        return pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    }

    char beforeCurrentProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140db9840
void Actor::ResetHavokPhysics()
{
    bhkCharacterController* controller = GetCurrentCharController();
    float pitchAngle = 0.0f;
    float rollAngle = 0.0f;
    float fallStartHeight = 0.0f;
    if (controller) {
        fallStartHeight = controller->fFallStartHeight;
        pitchAngle = controller->fPitchAngle;
        rollAngle = controller->fRollAngle;
    }

    GetVTable().detachHavok(this, 0);
    RemoveCharController();
    GetVTable().initHavok(this);
    const bool havokInitialized = pLoadedData ? pLoadedData->havokInitialized : false;
    if (havokInitialized)
        spExtraList->RestoreSavedHavokData(this);

    controller = GetCurrentCharController();
    if (controller) {
        controller->fFallStartHeight = fallStartHeight;
        controller->fPitchAngle = pitchAngle;
        controller->fRollAngle = rollAngle;
    }
}
}   // namespace ns_Actor_ResetHavokPhysics

// @f4 0x140db9ce0
namespace ns_Actor_OnCrippleLimb {
class BGSBodyPart;
class BGSExplosion;
class TESObjectCELL;
class TESObjectREFR;
class MagicItem;
class EffectItem;
class MagicCaster;
class Actor;
class TESRace;

class BGSArtObject;
class BGSBodyPart {
public:
  BSFixedString NodeName, TargetName;
  char reactionData[0x38];
  BSFixedString GoreObjectName;
  char explosionSpecialDebris[0x30];
  struct PART_DATA {
    char debrisAndImpactData[0x88];
    BGSArtObject *pArtObject;
    float fExplosionSpecialDebrisScale;
    unsigned char cFlags, cType;
    unsigned char healthAndDebrisCounts[10];
    unsigned char cGeometrySegmentIndex;
  } Data;
};
class BGSDebris {
public:
  void SpawnDebris(TESObjectCELL *, const NiPoint3 &, unsigned, float,
                   TESObjectREFR *) const;
};
class TESRace {
public:
  unsigned char GetOnCrippleDecalCount(BGSBodyPart *);
  class BGSImpactDataSet *GetOnCrippleImpactDataSet(BGSBodyPart *);
  BGSExplosion *GetOnCrippleExplosion(BGSBodyPart *);
  BGSDebris *GetOnCrippleGenericDebris(BGSBodyPart *);
  unsigned char GetOnCrippleGenericDebrisCount(BGSBodyPart *);
  float GetOnCrippleGenericDebrisScale(BGSBodyPart *) const;
};

struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 rows[3];
  NiMatrix3 &operator=(const NiMatrix3 &other) {
    for (int i = 0; i < 3; ++i) {
      NiPoint4 &x = rows[i];
      const NiPoint4 &y = other.rows[i];
      x.x = y.x;
      x.y = y.y;
      x.z = y.z;
      x.w = y.w;
    }
    return *this;
  }
};
class NiTransform;
extern const NiTransform NiTransform_IDENTITY;
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform(const NiTransform &other)
      : m_Rotate(other.m_Rotate), m_fScale(1.f) {
    _mm_store_ps(&m_Translate.x, _mm_load_ps(&other.m_Translate.x));
  }
};
class NiAVObject {
public:
  char objectData[0x70];
  NiTransform m_kWorld;
};
struct SpawnExplosionData {
  BGSExplosion *pExplosionBase;
  TESObjectCELL *pCell;
  TESObjectREFR *pOwnerRef;
  TESObjectREFR *pExplodedRef;
  TESObjectREFR *pSpawnRef;
  MagicItem *pSpell;
  EffectItem *pEffect;
  MagicCaster *pCaster;
  NiPoint3 Origin;
  NiMatrix3 Rotation;
  float fScale;
  SpawnExplosionData()
      : pExplosionBase(0), pCell(0), pOwnerRef(0), pExplodedRef(0),
        pSpawnRef(0), pSpell(0), pEffect(0), pCaster(0), fScale(1.0f) {}
};
class Explosion {
public:
  static Explosion *SpawnExplosion(SpawnExplosionData &);
};
struct ReferenceMethods {
  void *formAndReferenceMethods[145];
  TESRace *(*GetRace)(Actor *);
};
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char referenceData[0xb8 - 8];
  TESObjectCELL *parentCell;
  float GetScale() const;
};
class Actor : public TESObjectREFR {
public:
  void OnCrippleLimb(BGSBodyPart *apBodyPart);
};
class TESModel {
  struct Methods {
    void *componentMethods[7];
    const char *(*GetModel)(TESModel *);
  };

public:
  Methods *methods;
  BSFixedString Model;
};
class BGSTextureSet;
class BGSImpactData {
public:
  char formData[0x20];
  TESModel model;
  char impactProperties[0x38];
  BGSTextureSet *pDecalTextureSet;
};
class BGSDecalEmitter;
class BSTempEffectParticle {
public:
  char particleState[0xe8];
  BGSDecalEmitter *pDecalEmitter;
};
class BGSDecalEmitter {
  char emitterData[0x18];

public:
  BGSDecalEmitter(BSTempEffectParticle *, BGSImpactData *, int) throw();
};
extern class NiAVObject *TESObjectREFR_Get3D_void(TESObjectREFR const *self);
extern void BGSBodyPart_HideShowMeatcap(class NiAVObject *apObj, unsigned int aiShowIndex,
                          unsigned int aiShowSubindex, bool abDisableOthers,
                          bool abRecurse);
extern class ModelReferenceEffect *
ReferenceEffect_InstantiateBipedAnimHitEffect(class TESObjectREFR *apRefObject, class BGSArtObject *apArt);
extern class NiAVObject *BSUtilities_GetObjectByName(class NiAVObject *apScene,
                                       class BSFixedString const &aName,
                                       bool bTestScenegraph, bool abDefer);
extern void Actor_SetupDismembermentGoreTransform(Actor *self, class BGSBodyPart const &arBodyPart,
                          class NiAVObject const &arGoreObject,
                          float afCutXOffset, class NiTransform &arTransform);
extern class BGSMaterialType *Actor_GetBloodImpactMaterial(Actor *self, int aeDamagedLimb);
extern class BGSImpactData *BGSImpactDataSet_GetImpactData_BGSMaterialType(BGSImpactDataSet *self,
                                          class BGSMaterialType const *apType);
extern unsigned int BSFixedString_QLength(BSFixedString const *self);
extern class BSTempEffectParticle *
BSTempEffectParticle_Spawn_BSTempEffectParticle_2(class TESObjectCELL *apCell, float afLifetime,
              char const *apParticleFilename, class NiMatrix3 const &aRotation,
              class NiPoint3 const &aPosition, float afScale,
              unsigned int auiFlags, class NiAVObject *apFollowObject);
extern void BSTempEffectParticle_SetDecalImpactData(BSTempEffectParticle *self,
                          class BGSImpactData *apObject);

// src: PC_PDB_2019 0x140db9ce0
void Actor::OnCrippleLimb(BGSBodyPart *apBodyPart) {
  NiAVObject *root = TESObjectREFR_Get3D_void(this);
  if (apBodyPart->Data.cFlags & 0x80)
    BGSBodyPart_HideShowMeatcap(root, apBodyPart->Data.cGeometrySegmentIndex, 102, false,
                  true);
  if (apBodyPart->Data.pArtObject)
    ReferenceEffect_InstantiateBipedAnimHitEffect(this, apBodyPart->Data.pArtObject);
  NiAVObject *gore =
      BSUtilities_GetObjectByName(root, apBodyPart->GoreObjectName, true, true);
  if (!gore)
    gore = BSUtilities_GetObjectByName(root, apBodyPart->TargetName, true, true);
  NiTransform goreTransform(NiTransform_IDENTITY);
  if (gore)
    Actor_SetupDismembermentGoreTransform(this, *apBodyPart, *gore, 0.f, goreTransform);
  TESRace *race = methods->GetRace(this);
  BGSExplosion *explosion = race->GetOnCrippleExplosion(apBodyPart);
  BGSDebris *debris = race->GetOnCrippleGenericDebris(apBodyPart);
  unsigned char count = race->GetOnCrippleGenericDebrisCount(apBodyPart);
  float debrisScale = race->GetOnCrippleGenericDebrisScale(apBodyPart);
  unsigned char decalCount = race->GetOnCrippleDecalCount(apBodyPart);
  BGSImpactDataSet *set = race->GetOnCrippleImpactDataSet(apBodyPart);
  if (explosion) {
    SpawnExplosionData data;
    data.pExplosionBase = explosion;
    data.pCell = parentCell;
    data.Origin.x = goreTransform.m_Translate.x;
    data.Origin.y = goreTransform.m_Translate.y;
    data.Origin.z = goreTransform.m_Translate.z;
    data.Rotation = goreTransform.m_Rotate;
    Explosion::SpawnExplosion(data);
  }
  if (debris && count > 0) {
    TESObjectCELL *cell = parentCell;
    debris->SpawnDebris(cell, goreTransform.m_Translate, count,
                        GetScale() * debrisScale, 0);
  }
  BGSMaterialType *material = Actor_GetBloodImpactMaterial(this, apBodyPart->Data.cType);
  if (set) {
    BGSImpactData *impact = BGSImpactDataSet_GetImpactData_BGSMaterialType(set, material);
    if (impact) {
      TESModel *model = &impact->model;
      if (model && BSFixedString_QLength(&model->Model) && gore) {
        TESObjectCELL *cell = parentCell;
        float scale = GetScale();

        BSTempEffectParticle *particle = BSTempEffectParticle_Spawn_BSTempEffectParticle_2(
            cell, 1.f, model->methods->GetModel(model), gore->m_kWorld.m_Rotate,
            goreTransform.m_Translate, scale, 7, gore);
        if (impact->pDecalTextureSet) {
          BSTempEffectParticle_SetDecalImpactData(particle, impact);
          particle->pDecalEmitter =
              new BGSDecalEmitter(particle, impact, decalCount);
        }
      }
    }
  }
}
}   // namespace ns_Actor_OnCrippleLimb

// @f4 0x140dbc770
namespace ns_Actor_ShouldUpdateAnimation {
// src: reasoned name (a flag test: bit 8 of the uint32_t at offset 0x3F4; its real name is not known yet).
uint8_t Actor_ShouldUpdateAnimation(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x3F4) & 0x100) != 0;
}
}   // namespace ns_Actor_ShouldUpdateAnimation

// @f4 0x140dbc790
namespace ns_Actor_ModifyInitialAnimationStateImpl {
class TESObjectCELL;
class Actor;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual0A();
    virtual void Virtual0B();
    virtual void Virtual0C();
    virtual void Virtual0D();
    virtual void Virtual0E();
    virtual void Virtual0F();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual1A();
    virtual void Virtual1B();
    virtual void Virtual1C();
    virtual void Virtual1D();
    virtual void Virtual1E();
    virtual void Virtual1F();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual2A();
    virtual void Virtual2B();
    virtual void Virtual2C();
    virtual void Virtual2D();
    virtual void Virtual2E();
    virtual void Virtual2F();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
    virtual void Virtual38();
    virtual void Virtual39();
    virtual void Virtual3A();
    virtual void Virtual3B();
    virtual void Virtual3C();
    virtual void Virtual3D();
    virtual void Virtual3E();
    virtual void Virtual3F();
    virtual void Virtual40();
    virtual void Virtual41();
    virtual void Virtual42();
    virtual void Virtual43();
    virtual void Virtual44();
    virtual void Virtual45();
    virtual void Virtual46();
    virtual void Virtual47();
    virtual void Virtual48();
    virtual void Virtual49();
    virtual void Virtual4A();
    virtual void Virtual4B();
    virtual void Virtual4C();
    virtual void Virtual4D();
    virtual void Virtual4E();
    virtual void Virtual4F();
    virtual void Virtual50();
    virtual void Virtual51();
    virtual void Virtual52();
    virtual void Virtual53();
    virtual void Virtual54();
    virtual void Virtual55();
    virtual void Virtual56();
    virtual void Virtual57();
    virtual void Virtual58();
    virtual void Virtual59();
    virtual void Virtual5A();
    virtual void Virtual5B();
    virtual void Virtual5C();
    virtual void Virtual5D();
    virtual void Virtual5E();
    virtual void Virtual5F();
    virtual void Virtual60();
    virtual void Virtual61();
    virtual void Virtual62();
    virtual void Virtual63();
    virtual void Virtual64();
    virtual void Virtual65();
    virtual void Virtual66();
    virtual void Virtual67();
    virtual void Virtual68();
    virtual void Virtual69();
    virtual void Virtual6A();
    virtual void Virtual6B();
    virtual void Virtual6C();
    virtual void Virtual6D();
    virtual void Virtual6E();
    virtual void Virtual6F();
    virtual void Virtual70();
    virtual void Virtual71();
    virtual void Virtual72();
    virtual void Virtual73();
    virtual void Virtual74();
    virtual void Virtual75();
    virtual void Virtual76();
    virtual void Virtual77();
    virtual void Virtual78();
    virtual void Virtual79();
    virtual void Virtual7A();
    virtual void Virtual7B();
    virtual void Virtual7C();
    virtual void Virtual7D();
    virtual void Virtual7E();
    virtual void Virtual7F();
    virtual void Virtual80();
    virtual void Virtual81();
    virtual void Virtual82();
    virtual void Virtual83();
    virtual void Virtual84();
    virtual void Virtual85();
    virtual void Virtual86();
    virtual void Virtual87();
    virtual void Virtual88();
    virtual void Virtual89();
    virtual void Virtual8A();
    virtual void Virtual8B();
    virtual void Virtual8C();
    virtual void Virtual8D();
    virtual void Virtual8E();
    virtual void Virtual8F();
    virtual void Virtual90();
    virtual void Virtual91();
    virtual void Virtual92();
    virtual void Virtual93();
    virtual void Virtual94();
    virtual void Virtual95();
    virtual void Virtual96();
    virtual void Virtual97();
    virtual void Virtual98();
    virtual void Virtual99();
    virtual void Virtual9A();
    virtual void Virtual9B();
    virtual void Virtual9C();
    virtual void Virtual9D();
    virtual void Virtual9E();
    virtual void Virtual9F();
    virtual void VirtualA0();
    virtual void VirtualA1();
    virtual void VirtualA2();
    virtual void VirtualA3();
    virtual void VirtualA4();
    virtual void VirtualA5();
    virtual void VirtualA6();
    virtual void VirtualA7();
    virtual void VirtualA8();
    virtual void VirtualA9();
    virtual void VirtualAA();
    virtual void VirtualAB();
    virtual void VirtualAC();
    virtual void VirtualAD();
    virtual void VirtualAE();
    virtual void VirtualAF();
    virtual void VirtualB0();
    virtual void VirtualB1();
    virtual void VirtualB2();
    virtual void VirtualB3();
    virtual void VirtualB4();
    virtual void VirtualB5();
    virtual void VirtualB6();
    virtual void VirtualB7();
    virtual void VirtualB8();
    virtual void VirtualB9();
    virtual void VirtualBA();
    virtual void VirtualBB();
    virtual void VirtualBC();
    virtual void VirtualBD();
    virtual void VirtualBE();
    virtual void VirtualBF();
    virtual bool VirtualC0(bool abArg);   // vtable +0x600

    void*    pSourceFiles;      // 08
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t  cFormType;         // 1a
};

class BSHandleRefObject : public NiRefObject
{
};

class BSActiveGraphIfInactiveEventSink
{
public:
    virtual ~BSActiveGraphIfInactiveEventSink();
};

class BSAnimationGraphEventSink
{
public:
    virtual ~BSAnimationGraphEventSink();
};

class BGSInventoryListEventSink
{
public:
    virtual ~BGSInventoryListEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
protected:
    virtual void ModifyInitialAnimationStateImpl(bool abAllowWhileLoadingC);
public:
    bool HasAnimationGraphManager() const;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

// Stand-in for BSTEventSource<ActorValueEvents::ActorValueChangedEvent> (0x58 bytes).
struct ActorValueChangedEventSource
{
    void*    pSinks;               // 00
    uint64_t uiSinksCap;           // 08
    uint64_t uiSinksSize;          // 10
    void*    pPendingRegisters;    // 18
    uint64_t uiPendingRegCap;      // 20
    uint64_t uiPendingRegSize;     // 28
    void*    pPendingUnregisters;  // 30
    uint64_t uiPendingUnregCap;    // 38
    uint64_t uiPendingUnregSize;   // 40
    uint64_t uiLock;               // 48
    bool     bNotifying;           // 50
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSActiveGraphIfInactiveEventSink,
                      public BSAnimationGraphEventSink,
                      public BGSInventoryListEventSink,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
public:
    bool GetEditorDead() const;

    ActorValueChangedEventSource avChangedSource;  // 60
    TESObjectCELL* parentCell;                     // b8
};

class AIProcess
{
public:
    bool GetQueuedModifyInitialAnimationPose() const;  // PDB: AIProcess::GetAvoidPlayer (body shared by folded functions)
    void InitActorAnimPose(Actor* apActor);
    void ClearQueuedModifyInitialAnimationPose() const;
};

class BGSSaveLoadGame
{
public:
    bool HasLoadFormBuffer(uint32_t aiFormID) const;
    bool IsLoading() const { return (uiGlobalFlags >> 1) & 1; }

    uint8_t  unk000[0x360];
    uint32_t uiGlobalFlags;  // 360
};

class ProcessLists
{
public:
    uint8_t unk000[0x217];
    bool    bAIDisabled;  // 217
};

class Actor : public TESObjectREFR
{
public:
    struct RagdollInstantData
    {
        void* pHitData;       // 00
        bool  bForceRagdoll;  // 08
        bool  bNoImpulse;     // 09
        bool  bHasGraph;      // 0a
    };

    bool ShouldBeRagdolled() const;
    bool GetQueuedModifyInitialAnimationReset() const { return (uiFlags >> 28) & 1; }
    bool GetQueuedModifyInitialAnimationPose() const { return (uiFlags >> 25) & 1; }
    void SetQueuedModifyInitialAnimationPose(bool abSet)
    {
        if (abSet)
            uiFlags |= 0x2000000u;
        else
            uiFlags &= ~0x2000000u;
    }
    void RagdollInstant(const RagdollInstantData& arData);

protected:
    virtual void ModifyInitialAnimationStateImpl(bool abAllowWhileLoadingC);

public:
    uint8_t    unkC0[0x240];
    AIProcess* pCurrentProcess;  // 300
    uint8_t    unk308[0x134];
    uint32_t   uiFlags;          // 43c
};

namespace BGSAnimationSystemUtils
{
    bool InitializeActorInstant(Actor& arActor, bool abForce);
}

extern BGSSaveLoadGame* pSaveLoadGame_2;  // save/load manager singleton
extern Actor* pPlayer_2;            // player singleton
extern bool TES_bLoadingMenuOpen;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;     // ProcessLists::pinstanceS

// src: PC_PDB_2019 0x140dbc790
void Actor::ModifyInitialAnimationStateImpl(bool abAllowWhileLoadingC)
{
    if (abAllowWhileLoadingC || !pSaveLoadGame_2 || !pSaveLoadGame_2->IsLoading() ||
        !pSaveLoadGame_2->HasLoadFormBuffer(iFormID) ||
        (pCurrentProcess && pCurrentProcess->GetQueuedModifyInitialAnimationPose()))
    {
        if (!ShouldBeRagdolled())
            BGSAnimationSystemUtils::InitializeActorInstant(*this, true);
    }

    if (pCurrentProcess && !(pSaveLoadGame_2 && pSaveLoadGame_2->IsLoading()))
    {
        if (GetQueuedModifyInitialAnimationReset() ||
            ((!GetQueuedModifyInitialAnimationPose() || TES_bLoadingMenuOpen) && !VirtualC0(false) &&
             (!parentCell || parentCell != pPlayer_2->parentCell || TES_bLoadingMenuOpen) &&
             !BSTSingletonSDMBase_pinstanceS_15->bAIDisabled))
        {
            pCurrentProcess->InitActorAnimPose(this);
        }
    }

    if (GetEditorDead() && ShouldBeRagdolled())
    {
        RagdollInstantData data;
        data.pHitData = 0;
        data.bForceRagdoll = true;
        data.bNoImpulse = false;
        data.bHasGraph = HasAnimationGraphManager();
        RagdollInstant(data);
    }

    SetQueuedModifyInitialAnimationPose(false);
    if (pCurrentProcess)
        pCurrentProcess->ClearQueuedModifyInitialAnimationPose();
}
}   // namespace ns_Actor_ModifyInitialAnimationStateImpl

// @f4 0x140dbc900
namespace ns_Actor_PostChangeAnimationManager {
typedef __int64 (*Callback)(__int64, int);
extern __int64 BSTSingletonSDMBase_pinstanceS_89;
void TESObjectREFR_PostChangeAnimationManager();
void BSAnimationGraphManager_VisitActiveGraph_RemoveSinksVisitor(__int64, __int64);
void AIProcess_ClearActiveButUnusedSubGraphIdleManagerRoot(__int64);
void BSRagdollContactListenerModifierInterface_ReleaseRagdoll(__int64);
void AnimationFileManagerSingleton_CancelAllLoadingIdlesForGraphManager(__int64, __int64);

void Actor_PostChangeAnimationManager(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    ptr = obj;
    TESObjectREFR_PostChangeAnimationManager();
    if (*(__int64*)obj2 == 0) {
        value = *(__int64*)obj3;
        if (value == 0) goto done;
        ptr2 = ptr + -72;
        value2 = (__int64)&value3;
        value3 = ptr2;
        BSAnimationGraphManager_VisitActiveGraph_RemoveSinksVisitor(value, value2);
        value4 = *(__int64*)((char*)ptr + 0x2b8);
        if (value4 != 0) {
            AIProcess_ClearActiveButUnusedSubGraphIdleManagerRoot(value4);
        }
        BSRagdollContactListenerModifierInterface_ReleaseRagdoll(((Callback)*(__int64*)((char*)*(__int64*)ptr2 + 0x458))(ptr2, 0));
    }
    if (*(__int64*)obj3 != 0) {
        AnimationFileManagerSingleton_CancelAllLoadingIdlesForGraphManager(BSTSingletonSDMBase_pinstanceS_89, obj3);
    }
    done:
    return;
}
}   // namespace ns_Actor_PostChangeAnimationManager

// @f4 0x140dbc990
namespace ns_Actor_EventSuccessfullyProcessed {
class Actor;

// src: RTTI (slot 2 of Actor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Actor_EventSuccessfullyProcessed(Actor* object)
{
}
}   // namespace ns_Actor_EventSuccessfullyProcessed

// @f4 0x140dbc9a0
namespace ns_Actor_GetAnimationCanBeInterpolated {
class TESObjectCELL {
public:
  unsigned char pad_0000[0x44];
  unsigned char cCellState;
};

class BGSSaveLoadGame {
public:
  unsigned char pad_0000[0x360];
  unsigned int uiFlags;
  bool HasFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
};

class NiCamera {
public:
  unsigned char pad_0000[0xa0];
  NiPoint3 kWorldTranslate;
};

class TESForm {
public:
  virtual ~TESForm();
  unsigned char pad_0008[0x18];
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  unsigned int uiRefCount;
};

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const void *arEventName);
  virtual void ModifyInitialAnimationStateImpl(bool abFlag);
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual bool SetupAnimEventSinks(const void *aspGraph);
  virtual void unresolved_vfunc_7();
  virtual bool InitializeAnimationGraphVariables(const void *aspGraph) const;
  virtual bool CreateAnimationChannels(void *arChannels);
  virtual void DoFailedToLoadGraph() const;
  virtual void PostCreateAnimationGraphManager(void *aspManager);
  virtual bool ShouldUpdateAnimation() const;
  virtual void PostChangeAnimationManager(const void *aspOld, const void *aspNew);
  virtual unsigned int GetGraphVariableCacheSize() const;
  virtual void unresolved_vfunc_15();
  virtual void PostUpdateAnimationGraphManager(const void *aspManager) const;
  virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool &arOut) const;
};

class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};

class MagicTarget {
public:
  virtual ~MagicTarget();
  unsigned char pad_0008[0x10];
};

class ActorState {
public:
  virtual ~ActorState();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12();
  virtual void unresolved_vfunc_13();
  virtual void unresolved_vfunc_14();
  virtual void unresolved_vfunc_15();
  virtual void unresolved_vfunc_16();
  virtual void unresolved_vfunc_17();
  virtual void unresolved_vfunc_18();
  virtual void unresolved_vfunc_19();
  virtual void unresolved_vfunc_20();
  virtual void unresolved_vfunc_21();
  virtual void unresolved_vfunc_22();
  virtual void unresolved_vfunc_23();
  virtual void unresolved_vfunc_24();
  virtual void unresolved_vfunc_25();
  virtual void unresolved_vfunc_26();
  virtual void unresolved_vfunc_27();
  virtual void unresolved_vfunc_28();
  virtual void unresolved_vfunc_29();
  virtual void unresolved_vfunc_30();
  virtual void unresolved_vfunc_31();
  virtual void unresolved_vfunc_32();
  virtual void unresolved_vfunc_33();
  virtual void unresolved_vfunc_34();
  virtual void unresolved_vfunc_35();
  virtual int unresolved_vfunc_36() const;
  unsigned int uiState[2];
};

struct __declspec(align(16)) OBJ_REFR {
  NiPoint3 Angle;
  unsigned int pad_000c;
  NiPoint3 Location;
  unsigned int pad_001c;
  void *pObjectReference;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<int>,
                      public BSTEventSink<char>,
                      public BSTEventSink<short>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
  unsigned char pad_0060[0x58];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  unsigned char pad_00f0[0x20];
};

class PlayerCharacterRef : public TESObjectREFR {};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  bool GetAnimationCanBeInterpolated() const;
};

extern bool bAnimInterpEnableS_uValue_str;
extern BGSSaveLoadGame *pSaveLoadGame_2;
extern TESObjectREFR *pPlayer_2;
extern NiCamera *Main_WorldRootCamera();
namespace BShkbAnimationGraphHelpers {
float GetMinimumInterpolationDistance();
}

// src: PC_PDB_2019 0x140dbc9a0
bool Actor::GetAnimationCanBeInterpolated() const {
  if (!bAnimInterpEnableS_uValue_str)
    return false;
  if (unresolved_vfunc_36() != 0)
    return false;
  if (pSaveLoadGame_2 && pSaveLoadGame_2->HasFlag(1))
    return false;
  if (!Main_WorldRootCamera())
    return false;
  TESObjectCELL *pCell = pPlayer_2->pParentCell;
  if (!pCell || pCell->cCellState != 8)
    return false;
  NiCamera *pCamera = Main_WorldRootCamera();
  float fDX = pCamera->kWorldTranslate.x - data.Location.x;
  float fDY = pCamera->kWorldTranslate.y - data.Location.y;
  float fDZ = pCamera->kWorldTranslate.z - data.Location.z;
  float fMinDist = BShkbAnimationGraphHelpers::GetMinimumInterpolationDistance();
  bool bResult = fDX * fDX + fDY * fDY + fDZ * fDZ > fMinDist * fMinDist;
  if (bResult) {
    bool bcanNotBeInterpolated = false;
    GetGraphVariableImpl(7, bcanNotBeInterpolated);
    if (!bcanNotBeInterpolated) {
      GetGraphVariableImpl(9, bcanNotBeInterpolated);
      if (!bcanNotBeInterpolated)
        GetGraphVariableImpl(0x23, bcanNotBeInterpolated);
    }
    bResult = !bcanNotBeInterpolated;
  }
  return bResult;
}
}   // namespace ns_Actor_GetAnimationCanBeInterpolated

// @f4 0x140dbcb20
namespace ns_Actor_GetResponseString {
extern char FixedStrings_strActorResponse;

class BGSProcedureRangeExecState
{
public:
    const void* Actor_GetResponseString() const;
};

const void* BGSProcedureRangeExecState::Actor_GetResponseString() const
{
    return &FixedStrings_strActorResponse;
}
}   // namespace ns_Actor_GetResponseString

// @f4 0x140dbcb30
namespace ns_Actor_ApplyMovementDelta {
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(float pointX, float pointY, float pointZ) : x(pointX), y(pointY), z(pointZ) {}
    Point3(const __m128& value)
        : x(_mm_cvtss_f32(value)),
          y(_mm_cvtss_f32(_mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1)))),
          z(_mm_cvtss_f32(_mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2))))
    {
    }
};

__declspec(align(16)) struct Point3A
{
    union {
        __m128 q;
        struct { float x, y, z, w; };
    };

    Point3A() {}
    Point3A(const __m128& value) : q(value) {}
};

inline Point3A operator+(const Point3A& left, const Point3A& right)
{
    return Point3A(_mm_add_ps(_mm_load_ps(&left.x), _mm_load_ps(&right.x)));
}

struct Matrix3
{
    __m128 rows[3];
};

inline Point3A operator*(const Matrix3& matrix, Point3A vector)
{
    const __m128 value = _mm_load_ps(&vector.x);
    const __m128 x = _mm_shuffle_ps(value, value, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2));
    return Point3A(_mm_add_ps(_mm_add_ps(_mm_mul_ps(y, matrix.rows[1]), _mm_mul_ps(x, matrix.rows[0])),
                              _mm_mul_ps(z, matrix.rows[2])));
}

inline void StorePoint(Point3& destination, const Point3A& source)
{
    const __m128 value = _mm_load_ps(&source.x);
    _mm_store_ss(&destination.x, value);
    _mm_store_ss(&destination.y, _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1)));
    _mm_store_ss(&destination.z, _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2)));
}

inline Point3 operator-(const Point3& left, const Point3& right)
{
    Point3 difference(left);
    difference.x -= right.x;
    difference.y -= right.y;
    difference.z -= right.z;
    return difference;
}

struct MotionRecord;
inline void FillRecord(MotionRecord& record, const Matrix3& orientation, const Point3A& translation, float speed, float turnSpeed);

struct MovementListener
{
    const void* methods;

    void OnMove(const Point3A& translation)
    {
        typedef void (*Method)(MovementListener*, const Point3A&);
        static_cast<const Method*>(methods)[1](this, translation);
    }
};

struct InterfaceOwner
{
    const void* methods;

    MovementListener* QueryInterface(const void* identifier)
    {
        typedef MovementListener* (*Method)(InterfaceOwner*, const void*);
        return static_cast<const Method*>(methods)[3](this, identifier);
    }
};

struct ParentCell
{
    const void* methods;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint32_t unknown40;
    uint8_t cellState;
};

struct StateFlags
{
    uint32_t lowFlags : 6;
    uint32_t acceptsRotation : 1;
};

struct CharacterState
{
    StateFlags& Flags()
    {
        const size_t flagsOffset = 0x300;
        return *reinterpret_cast<StateFlags*>(reinterpret_cast<uint8_t*>(this) + flagsOffset);
    }

    bool AcceptsRotation()
    {
        return Flags().acceptsRotation;
    }

    float& PendingPitch()
    {
        const size_t pitchOffset = 0x334;
        return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(this) + pitchOffset);
    }

    float& PendingRoll()
    {
        const size_t rollOffset = 0x338;
        return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(this) + rollOffset);
    }
};

struct ActorProcess;
struct GameState;

struct MotionRecord
{
    Point3 rotatedTranslation;
    Point3 positionChange;
    float speed;
    float turnSpeed;
    float heading;
};

inline void FillRecord(MotionRecord& record, const Matrix3& orientation, const Point3A& translation, float speed, float turnSpeed)
{
    StorePoint(record.rotatedTranslation, orientation * translation);
    record.speed = speed;
    record.turnSpeed = turnSpeed;
}
struct Actor;

extern const uint8_t IMovementDeltaStore_TypeString;
extern GameState* pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;
extern bool TES_bCollisionDisable;
extern bool bhkCharacterController_bUseCharacterRBS_uValue_str;
extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMIdentityR2;

bool PlayerCharacter_IsSleepingorResting(GameState* state);
bool PlayerCharacter_GetUnderAIControl(GameState* state);
void Actor_SetHeading_float(Actor* actor, float heading);
CharacterState* AIProcess_GetCharController(ActorProcess* process);
void Actor_SetLooking(Actor* actor, float pitch);
void Actor_ModBanking(Actor* actor, float roll);
bool TESObjectREFR_GetNoCollision(Actor* actor);
void Actor_Move(Actor* actor, float deltaTime, const Point3A& translation, bool notify);
float Actor_GetLooking(Actor* actor);
void NiMatrix3_FromEulerAnglesZXY(Matrix3* matrix, float heading, float pitch, float roll);
void Actor_SetRotation(Actor* actor, const Point3& angles);
float AIProcess_GetDirection(ActorProcess* process);
float AIProcess_GetDesiredSpeed(ActorProcess* process);
void DirectX_XMScalarSinCos(float* sine, float* cosine, float angle);
void TESObjectREFR_SetLocationOnReference(Actor* actor, const Point3A& position);

struct Actor
{
    const void* methods;

    float GetHeading()
    {
        typedef float (*Method)(Actor*);
        return static_cast<const Method*>(methods)[0x638 / sizeof(Method)](this);
    }

    void SetPosition(const Point3A& position, bool notify)
    {
        typedef void (*Method)(Actor*, const Point3A&, bool);
        static_cast<const Method*>(methods)[0x650 / sizeof(Method)](this, position, notify);
    }

    bool UsesAngleUpdate()
    {
        typedef bool (*Method)(Actor*);
        return static_cast<const Method*>(methods)[0x2d0 / sizeof(Method)](this);
    }

    bool BuildMotionResult(const MotionRecord* record, float deltaTime, uint64_t* result)
    {
        typedef bool (*Method)(Actor*, const MotionRecord*, float, uint64_t*);
        return static_cast<const Method*>(methods)[0x940 / sizeof(Method)](this, record, deltaTime, result);
    }

    void ApplyMotionResult(uint64_t* result)
    {
        typedef void (*Method)(Actor*, uint64_t*);
        static_cast<const Method*>(methods)[0x948 / sizeof(Method)](this, result);
    }

    ParentCell* GetParentCell()
    {
        const size_t parentCellOffset = 0xb8;
        return *reinterpret_cast<ParentCell**>(reinterpret_cast<uint8_t*>(this) + parentCellOffset);
    }

    float GetPitch()
    {
        const size_t pitchOffset = 0xc0;
        return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(this) + pitchOffset);
    }

    const Point3A& GetPosition()
    {
        const size_t positionOffset = 0xd0;
        return *reinterpret_cast<const Point3A*>(reinterpret_cast<uint8_t*>(this) + positionOffset);
    }

    const Point3& GetPositionPoint()
    {
        const size_t positionOffset = 0xd0;
        return *reinterpret_cast<const Point3*>(reinterpret_cast<uint8_t*>(this) + positionOffset);
    }

    uint32_t GetLifeState()
    {
        const size_t stateOffset = 0x130;
        return (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + stateOffset) >> 14) & 7;
    }

    ActorProcess* GetProcess()
    {
        const size_t processOffset = 0x300;
        return *reinterpret_cast<ActorProcess**>(reinterpret_cast<uint8_t*>(this) + processOffset);
    }

    InterfaceOwner* GetInterfaceOwner()
    {
        const size_t ownerOffset = 0x318;
        return *reinterpret_cast<InterfaceOwner**>(reinterpret_cast<uint8_t*>(this) + ownerOffset);
    }

    Matrix3 TESObjectREFR_GetOrientation();
    void ApplyMovementDelta(float deltaTime, const Point3A& translation, const Point3& rotation);
};

// Applies one step of animation-driven translation and rotation to the actor.
void Actor::ApplyMovementDelta(float deltaTime, const Point3A& translation, const Point3& rotation)
{
    InterfaceOwner* owner = GetInterfaceOwner();
    if (owner)
    {
        MovementListener* listener = owner->QueryInterface(&IMovementDeltaStore_TypeString);
        if (listener)
            listener->OnMove(translation);
    }

    ParentCell* cell = GetParentCell();
    if (cell && cell->cellState == 8 && !PlayerCharacter_IsSleepingorResting(pPlayer_2))
    {
        const float headingChange = rotation.z;
        Actor_SetHeading_float(this, GetHeading() + headingChange);

        CharacterState* state;
        if (GetProcess() && (state = AIProcess_GetCharController(GetProcess())) != 0 && state->AcceptsRotation())
        {
            state->PendingPitch() = rotation.x + state->PendingPitch();
            state->PendingRoll() = rotation.y + state->PendingRoll();
            state->Flags().acceptsRotation = false;
        }
        else
        {
            const uint32_t lifeState = GetLifeState();
            if (lifeState != 0 && lifeState != 5)
            {
                Actor_SetLooking(this, GetPitch() + rotation.x);
                Actor_ModBanking(this, rotation.y);
            }
            else if (this == TESObjectREFR_pPlayerRefr)
            {
                const float reversedPitch = -rotation.x;
                Actor_SetLooking(this, reversedPitch + GetPitch());
            }
        }

        const Point3 previousPosition = GetPositionPoint();
        if (!TESObjectREFR_GetNoCollision(this) && (this != TESObjectREFR_pPlayerRefr || !TES_bCollisionDisable))
        {
            Actor_Move(this, deltaTime, translation, true);
        }
        else
        {
            const float heading = GetHeading();
            float pitch = Actor_GetLooking(this);
            if (this == TESObjectREFR_pPlayerRefr && PlayerCharacter_GetUnderAIControl(pPlayer_2))
                pitch = 0.0f;
            Matrix3 orientation;
            NiMatrix3_FromEulerAnglesZXY(&orientation, heading, pitch, 0.0f);
            SetPosition(GetPosition() + orientation * translation, true);
            if (UsesAngleUpdate())
            {
                Actor_SetRotation(this, Point3(pitch, 0.0f, heading));
            }
        }

        const uint32_t lifeState = GetLifeState();
        if ((lifeState == 0 || lifeState == 5) && !bhkCharacterController_bUseCharacterRBS_uValue_str && GetProcess())
        {
            const float turnSpeed = AIProcess_GetDirection(GetProcess());
            const float speed = AIProcess_GetDesiredSpeed(GetProcess());
            MotionRecord record;
            FillRecord(record, TESObjectREFR_GetOrientation(), translation, speed, turnSpeed);
            record.positionChange = GetPositionPoint() - previousPosition;
            record.heading = GetHeading();
            uint64_t result = 0;
            if (BuildMotionResult(&record, deltaTime, &result))
                ApplyMotionResult(&result);
        }
    }
    else
    {
        float sine;
        float cosine;
        DirectX_XMScalarSinCos(&sine, &cosine, -GetHeading());
        Matrix3 orientation;
        const __m128 cosineLane = _mm_set_ss(cosine);
        const __m128 sineLane = _mm_set_ss(sine);
        orientation.rows[0] = _mm_unpacklo_ps(cosineLane, sineLane);
        orientation.rows[1] = _mm_mul_ps(_mm_shuffle_ps(orientation.rows[0], orientation.rows[0], 0xe1), DirectX_g_XMNegateX);
        orientation.rows[2] = DirectX_g_XMIdentityR2;
        TESObjectREFR_SetLocationOnReference(this, GetPosition() + orientation * translation);
    }
}
}   // namespace ns_Actor_ApplyMovementDelta

// @f4 0x140dd5060
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_ChangeMotionOnAttachments {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_ChangeMotionOnAttachments: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_ChangeMotionOnAttachments, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_ChangeMotionOnAttachments(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_ChangeMotionOnAttachments(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_ChangeMotionOnAttachments(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_ChangeMotionOnAttachments(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_ChangeMotionOnAttachments

// @f4 0x140dd5190
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RagdollInstanceCreated {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RagdollInstanceCreated: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_RagdollInstanceCreated, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_RagdollInstanceCreated(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RagdollInstanceCreated(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RagdollInstanceCreated(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_RagdollInstanceCreated(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RagdollInstanceCreated

// @f4 0x140dd52c0
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor

// @f4 0x140dd53f0
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RemoveRagdollFromWorldFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RemoveRagdollFromWorldFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_RemoveRagdollFromWorldFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_RemoveRagdollFromWorldFunctor(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RemoveRagdollFromWorldFunctor(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RemoveRagdollFromWorldFunctor(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_RemoveRagdollFromWorldFunctor(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_RemoveRagdollFromWorldFunctor

// @f4 0x140dd5520
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetRagdollGraphSyncFunctor {
// A reference-counted object: virtual destructor, count at +8.
struct RefCountedObject
{
	virtual ~RefCountedObject();

	volatile long refCount;
};

struct Provider
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual bool GetObject(RefCountedObject** a_out);

	void IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetRagdollGraphSyncFunctor(void* a_target);
};

void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetRagdollGraphSyncFunctor(RefCountedObject* a_object, void* a_target);

// Fetches the provider's object (virtual slot 4, which hands back a reference) and, when it succeeds, applies it to
// the target; then drops the reference.
void Provider::IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetRagdollGraphSyncFunctor(void* a_target)
{
	RefCountedObject* object = 0;
	if (GetObject(&object))
		BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetRagdollGraphSyncFunctor(object, a_target);
	RefCountedObject* release = object;
	if (release && _InterlockedDecrement(&release->refCount) == 0)
		delete release;
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetRagdollGraphSyncFunctor

// @f4 0x140dd5650
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetRagdollInWorldCacheValue {
// Reference-counted object; the count sits right after the vtable pointer.
struct Counted {
    virtual void Delete(int32_t flags);
    long refCount;
};

// Source of a counted object; GetObject fills the output pointer and reports success.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool GetObject(Counted** out);
};

void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetRagdollInWorldCacheValue(Counted* object, void* context);

// Fetches an object from the source, hands it to BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetRagdollInWorldCacheValue when available, then releases it.
void IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetRagdollInWorldCacheValue(Source* source, void* context)
{
    Counted* object = nullptr;
    if (source->GetObject(&object)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetRagdollInWorldCacheValue(object, context);
    }
    Counted* held = object;
    if (held != nullptr && _InterlockedDecrement(&held->refCount) == 0) {
        held->Delete(1);
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetRagdollInWorldCacheValue

// @f4 0x140dd5780
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraintStateFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraintStateFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraintStateFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraintStateFunctor(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraintStateFunctor(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraintStateFunctor(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraintStateFunctor(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraintStateFunctor

// @f4 0x140dd58b0
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraints {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraints: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraints, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraints(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraints(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraints(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraints(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_UpdateRagdollConstraints

// @f4 0x140dd5900
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_45bbf941 {
class RefCountedObject {
public:
    virtual ~RefCountedObject();
    volatile long refCount;
};

class ObjectSource {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual bool GetObject(RefCountedObject** out);
};

extern void BSAnimationGraphManager_ForEachAnimationGraph_lambda_45bbf941(RefCountedObject* object, void* target);

// src: reasoned name (fetches the source's object and applies it to the target)
void IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_45bbf941(ObjectSource* source, void* target)
{
    RefCountedObject* object = 0;
    if (source->GetObject(&object)) {
        BSAnimationGraphManager_ForEachAnimationGraph_lambda_45bbf941(object, target);
    }
    RefCountedObject* released = object;
    if (released && _InterlockedDecrement(&released->refCount) == 0) {
        delete released;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_45bbf941

// @f4 0x140dd5950
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_df9493e8 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_df9493e8: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_df9493e8(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_df9493e8(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_df9493e8

// @f4 0x140dd59a0
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_f6b56162 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_f6b56162: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result {
public:
    virtual ~Result();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162(Result* a_result, void* a_arg);

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_f6b56162(void* a_arg);
};

void Object::IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_f6b56162(void* a_arg)
{
    Result* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162(result, a_arg);
    }
    Result* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_lambda_f6b56162

// @f4 0x140dd59f0
namespace ns_Actor_ForEachAttackState_lambda_86b9eb0a {
// src: PC_PDB_2019 0x140dd59f0 (declaration types; members are read and written at byte offsets)

extern uint32_t BGSEquipIndex_DEFAULT;
uint64_t AIProcess_ForEachEquippedItem_lambda_b8a506a9(uint64_t, uint8_t, uint8_t*);
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(uint8_t*, uint8_t*, uint8_t*);

uint32_t Actor_ForEachAttackState_lambda_86b9eb0a(uint8_t* a0, uint64_t a1)
{
    uint64_t l28[2];
    uint64_t l18[2];
    uint8_t h8;
    uint64_t h10;
    uint64_t t0;
    uint32_t result;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint64_t t5;
    t0 = *(uint64_t*)(a0 + 0x300);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)(uint8_t*)&h8;
    *(uint64_t*)((uint8_t*)l28 + 0x8) = a1;
    h10 = (uint64_t)((uint8_t*)l28);
    h8 = (uint8_t)0x0;
    result = (uint32_t)AIProcess_ForEachEquippedItem_lambda_b8a506a9(t0, (uint8_t)0x2b, (uint8_t*)&h10);
    if (result == 1 && h8 == 0 && (*(uint32_t*)(a0 + 0x130) & 0xe000000) != 0) {
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(((uint8_t*)l18), 0, 0);
        uint32_t state = (*(uint32_t*)(a0 + 0x130) >> 25) & 7;
        if (state >= 9 && state <= 11) {
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)a1);
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
            r4 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x510))(t2);
            ((void (*)(uint64_t, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x768))(*(uint64_t*)((uint8_t*)(uint8_t*)a1), r4, BGSEquipIndex_DEFAULT);
        }
        t5 = *(uint64_t*)((uint8_t*)l18 + 0x8);
        if ((t5 != (uint64_t)0)) {
            if ((_InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t5 + 0x8)) == 0)) {
                ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5)))(t5, 1);
            }
        }
        return 1;
    }
    return result;
}
}   // namespace ns_Actor_ForEachAttackState_lambda_86b9eb0a

// @f4 0x140dd5ac0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_c3b4a79b_lambda_cb57c1df {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_c3b4a79b_lambda_cb57c1df(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_c3b4a79b_lambda_cb57c1df(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_c3b4a79b_lambda_cb57c1df

// @f4 0x140dd5b90
namespace ns_BipedAnim_ForEachBipedObject_lambda_c3bf1d01 {
extern "C" void TESObjectREFR_InitModHavok(void* a, void* b, void* c, void* d);
extern "C" void BipedAnim_InitHavok(void* a, uint32_t b, void* c);

struct Cls {
    uint8_t unk00[0x40];
    uint8_t unk40[0x2c * 0x58];
};

struct Cls_arg {
    uint8_t unk00[8];
    void** unk08;
    void* unk10;
};

extern "C" void BipedAnim_ForEachBipedObject_lambda_c3bf1d01(Cls* self, Cls_arg* arg)
{
    void* rsi = arg;
    uint32_t edi = 0;
    uint8_t* rbx = self->unk40;
    for (;;) {
        void* r8 = *reinterpret_cast<void**>(rbx - 0x20);
        if (r8 != nullptr) {
            void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 8);
            void* rdx = *reinterpret_cast<void**>(rbx);
            rcx = *reinterpret_cast<void**>(rcx);
            TESObjectREFR_InitModHavok(rcx, rdx, r8, nullptr);
        }
        void* r8b = *reinterpret_cast<void**>(rbx);
        void* rcx2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 0x10);
        BipedAnim_InitHavok(rcx2, edi, r8b);
        ++edi;
        rbx += 0x58;
        if (edi >= 0x2c) break;
    }
}
}   // namespace ns_BipedAnim_ForEachBipedObject_lambda_c3bf1d01

// @f4 0x140dd5c00
namespace ns_Actor_ForEachCastingSource_LoadGameMagicCasterVisitor {
// The object's vtable: slot 1 takes the index and reports whether to stop.
// src: reasoned name
struct ObjectVtbl {
    void* m_pad00;
    bool (*slot1)(void* self, int iIndex);   // +0x08
};

// The object iterated by the loop.  src: reasoned name
struct Object {
    ObjectVtbl* m_pVTable;   // +0x00
};

// Calls slot 1 for indices 0..3 until it reports false.  src: reasoned name
//
// Keeping the previous result in a bool loop variable reproduces the game's
// `mov al,1; test al,al; ... jl` loop with the condition at the top.
void Actor_ForEachCastingSource_LoadGameMagicCasterVisitor(void* pUnused, Object* pObject)
{
    (void)pUnused;

    bool bContinue = true;
    for (int i = 0; i < 4 && bContinue; i++)
        bContinue = pObject->m_pVTable->slot1(pObject, i);
}
}   // namespace ns_Actor_ForEachCastingSource_LoadGameMagicCasterVisitor

// @f4 0x140dd5c40
namespace ns_Actor_ForEachCastingSource_RevertSelectedSpellFunctor {
struct Obj
{
    virtual void V0();
    virtual bool V1(int i);
};

void Actor_ForEachCastingSource_RevertSelectedSpellFunctor(void* self, Obj* obj)
{
    bool ok = true;
    for (int i = 0; i < 4; ++i)
    {
        if (!ok)
            break;
        ok = obj->V1(i);
    }
}
}   // namespace ns_Actor_ForEachCastingSource_RevertSelectedSpellFunctor

// @f4 0x140dd5c80
namespace ns_Actor_ForEachCastingSource_SaveGameMagicCasterVisitor {
struct Obj
{
    virtual void V0();
    virtual bool V1(int i);
};

void Actor_ForEachCastingSource_SaveGameMagicCasterVisitor(void* self, Obj* obj)
{
    bool ok = true;
    for (int i = 0; i < 4; ++i)
    {
        if (!ok)
            break;
        ok = obj->V1(i);
    }
}
}   // namespace ns_Actor_ForEachCastingSource_SaveGameMagicCasterVisitor

// @f4 0x140dd5cc0
namespace ns_NiNode_ForEachChild_lambda_16f6f5d8 {
extern const char* BSFixedString_QString(const BSFixedString* apString);    // BSFixedString::QString
extern unsigned int BSFixedString_QLength(const BSFixedString* apString);   // BSFixedString::QLength
extern BSFixedString FXPickEndBaseName;   // "FXPickEndNode" prefix

struct AxisValue
{
    __m128 data;
    AxisValue(__m128 v) : data(v) {}
    operator __m128() const { return data; }
    AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
    AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
    template <int lane> AxisValue splat() const
    {
        return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
    }
};

class __declspec(align(16)) NiPoint4
{
public:
    float m_pt[4];

    __m128 vector() const { return _mm_load_ps(m_pt); }
    operator __m128() const { return vector(); }
    NiPoint4& operator=(__m128 v)
    {
        _mm_store_ps(m_pt, v);
        return *this;
    }
    NiPoint4& operator=(const NiPoint4& rhs)
    {
        m_pt[0] = rhs.m_pt[0];
        m_pt[1] = rhs.m_pt[1];
        m_pt[2] = rhs.m_pt[2];
        m_pt[3] = rhs.m_pt[3];
        return *this;
    }
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];

    NiMatrix3() {}
    NiMatrix3(__m128 x, __m128 y, __m128 z)
    {
        m_pEntry[2] = z;
        m_pEntry[1] = y;
        m_pEntry[0] = x;
    }

    bool Inverse(NiMatrix3& arInverse) const;

    static NiMatrix3 Zero()
    {
        NiMatrix3 kResult;
        kResult.m_pEntry[0] = _mm_setzero_ps();
        kResult.m_pEntry[1] = _mm_setzero_ps();
        kResult.m_pEntry[2] = _mm_setzero_ps();
        return kResult;
    }

    NiMatrix3 Inverse() const
    {
        NiMatrix3 kInverse;
        if (!Inverse(kInverse)) {
            return Zero();
        }
        return NiMatrix3(kInverse.m_pEntry[0].vector(), kInverse.m_pEntry[1].vector(),
                         kInverse.m_pEntry[2].vector());
    }

    NiMatrix3 operator*(const NiMatrix3& arRight) const
    {
        NiMatrix3 kProduct;
        AxisValue xAxis = AxisValue(m_pEntry[0].vector());
        AxisValue yAxis = AxisValue(m_pEntry[1].vector());
        AxisValue zAxis = AxisValue(m_pEntry[2].vector());
        AxisValue first(arRight.m_pEntry[0].vector());
        AxisValue second(arRight.m_pEntry[1].vector());
        AxisValue firstX = first.splat<0>() * xAxis;
        kProduct.m_pEntry[0] = (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis;
        kProduct.m_pEntry[1] = (second.splat<1>() * yAxis + second.splat<0>() * xAxis) + second.splat<2>() * zAxis;
        AxisValue third(arRight.m_pEntry[2].vector());
        kProduct.m_pEntry[2] = (third.splat<1>() * yAxis + third.splat<0>() * xAxis) + third.splat<2>() * zAxis;
        return kProduct;
    }
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiRTTI;
class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    unsigned int m_uiRefCount;   // 0x08
    BSFixedString m_kName;       // 0x10
    void* m_spControllers;       // 0x18
    void* m_pExtra;              // 0x20
    NiNode* m_pkParent;          // 0x28
    NiTransform m_kLocal;        // 0x30
    NiTransform m_kWorld;        // 0x70
    char padB0[0x70];            // 0xB0
};

class NiTObjectArray
{
public:
    void* vtable;
    NiAVObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class NiNode : public NiAVObject
{
public:
    NiTObjectArray m_kChildren;   // 0x120
};

struct ChildIterator
{
    NiNode* pNode;
    unsigned int uiIndex;

    explicit ChildIterator(NiNode* apNode) : pNode(apNode), uiIndex(0) {}
    void Advance() { ++uiIndex; }
    bool Read(NiAVObject*& arpChild) const
    {
        if (uiIndex >= pNode->m_kChildren.m_usSize) {
            return false;
        }
        arpChild = pNode->m_kChildren.m_pBase[uiIndex];
        return true;
    }
};

struct PickEndClosure
{
    const NiPoint3* pTranslate;
    const NiMatrix3* pRotate;
};

// NiNode::ForEachChild<lambda> with the lambda inlined, written as a plain function over its closure.
// src: PC_PDB_2019 0x140dd5cc0
BSContainer::ForEachResult NiNode_ForEachChild_lambda_16f6f5d8(NiNode* apNode, const PickEndClosure* apFunctor)
{
    ChildIterator it(apNode);
    NiAVObject* pChild;
    for (; it.Read(pChild); it.Advance()) {
        if (!pChild || !pChild->IsNode() || !BSFixedString_QString(&pChild->m_kName)) {
            continue;
        }

        const char* pPrefix = BSFixedString_QString(&FXPickEndBaseName);
        const char* pName = BSFixedString_QString(&pChild->m_kName);
        if (_strnicmp(pName, pPrefix, BSFixedString_QLength(&FXPickEndBaseName)) == 0) {
            pChild->m_kLocal.m_Translate = *apFunctor->pTranslate;
            pChild->m_kLocal.m_Rotate = pChild->m_pkParent->m_kWorld.m_Rotate.Inverse() * *apFunctor->pRotate;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_16f6f5d8

// @f4 0x140de1030
namespace ns_BSTEventSource_FactionRankChange_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1030 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1030();
};

// Starts unlocked with empty lists.
LockedLists140DE1030::LockedLists140DE1030() : flag(false)
{
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_ctor

// @f4 0x140de10a0
namespace ns_BSTEventSource_GrandTheftHorse_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE10A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE10A0();
};

// Starts unlocked with empty lists.
LockedLists140DE10A0::LockedLists140DE10A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_ctor

// @f4 0x140de1110
namespace ns_BSTEventSource_MurderCrime_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1110 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1110();
};

// Starts unlocked with empty lists.
LockedLists140DE1110::LockedLists140DE1110() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_ctor

// @f4 0x140de1180
namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1180 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1180();
};

// Starts unlocked with empty lists.
LockedLists140DE1180::LockedLists140DE1180() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_ctor

// @f4 0x140de11f0
namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE11F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE11F0();
};

// Starts unlocked with empty lists.
LockedLists140DE11F0::LockedLists140DE11F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_ctor

// @f4 0x140de1260
namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE1260 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE1260();
};

// Starts unlocked with empty lists.
LockedLists140DE1260::LockedLists140DE1260() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_ctor

// @f4 0x140de1340
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140de1380
namespace ns_BSTObjectArena_ctor_Actor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_Actor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_Actor

// @f4 0x140de13c0
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140de1400
namespace ns_BSTObjectArena_ctor_Actor_2 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_Actor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_Actor_2

// @f4 0x140de1450
namespace ns_BSTPathingSmartPointerMap_ctor_Actor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTPathingSmartPointerMap_ctor_Actor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTPathingSmartPointerMap_ctor_Actor

// @f4 0x140de1480
namespace ns_BSTPathingSmartPointerMap_ctor_Actor_2 {
struct __declspec(align(8)) ReadWriteLock
{
    uint32_t state;
};

ReadWriteLock* BSTArrayBase_ctor(ReadWriteLock* lock);

struct LockedArray
{
    void* entries;
    void* allocator;
    uint32_t count;
    ReadWriteLock lock;

    LockedArray* BSTPathingSmartPointerMap_ctor_Actor_2();
};

LockedArray* LockedArray::BSTPathingSmartPointerMap_ctor_Actor_2()
{
    entries = 0;
    allocator = 0;
    count = 0;
    BSTArrayBase_ctor(&lock);
    return this;
}
}   // namespace ns_BSTPathingSmartPointerMap_ctor_Actor_2

// @f4 0x140de14b0
namespace ns_BSTPathingSmartPointerMap_ctor_Actor_3 {
void BSTArrayBase_ctor(BSTArrayBase* self);

struct Object
{
    void* first;            // 0x00
    void* second;           // 0x08
    uint32_t third;         // 0x10
    uint32_t pad14;
    BSTArrayBase base;      // 0x18
};

Object* BSTPathingSmartPointerMap_ctor_Actor_3(Object* self)
{
    self->first = 0;
    self->second = 0;
    self->third = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTPathingSmartPointerMap_ctor_Actor_3

// @f4 0x140de1530
namespace ns_BSTScatterTableDefaultKVStorage_ctor_Actor {
uint64_t BSFixedString_ctor_BSFixedString();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t BSTScatterTableDefaultKVStorage_ctor_Actor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BSFixedString_ctor_BSFixedString();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg3);
    if (value4 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value4)->value);
    return arg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_Actor

// @f4 0x140de1590
namespace ns_BSTScatterTableEntry_ctor_Actor {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString {
    void* data;
};

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Target {
    BSFixedString str;
    RefCounted* ptr;
    void* unk10;
};

extern "C" Target* BSTScatterTableEntry_ctor_Actor(Target* self, void* param_rdx, const void* param_r8, RefCounted** param_r9)
{
    BSFixedString_ctor_BSFixedString(&self->str, param_r8);
    RefCounted* obj = *param_r9;
    self->ptr = obj;
    RefCounted* obj2 = *param_r9;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_Actor

// @f4 0x140de1670
namespace ns_BSTSmallArray_SpellItem_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_SpellItem_1_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_SpellItem_1_ctor

// @f4 0x140de1790
namespace ns_BSTStaticHashMap_ctor_Actor {
extern char BSTScatterTableKernel_deadbeef_238;

void* BSTStaticHashMap_ctor_Actor(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&BSTScatterTableKernel_deadbeef_238;
    *(uint64_t*)((uint8_t*)rcx + 0x1a0) = 0;
    return rcx;
}
}   // namespace ns_BSTStaticHashMap_ctor_Actor

// @f4 0x140de17b0
namespace ns_BSTValueEvent_COMMAND_TYPE_ctor_COMMAND_TYPE {
// Reasoned: an optional 32-bit value; assignment resets it, then stores and engages.
struct BSTValueEvent_COMMAND_TYPE_ctor_COMMAND_TYPE_Optional
{
    BSTValueEvent_COMMAND_TYPE_ctor_COMMAND_TYPE_Optional* BSTValueEvent_COMMAND_TYPE_ctor_COMMAND_TYPE(const uint32_t& v);

    uint32_t value;   // 0x00
    bool     engaged; // 0x04
};

BSTValueEvent_COMMAND_TYPE_ctor_COMMAND_TYPE_Optional* BSTValueEvent_COMMAND_TYPE_ctor_COMMAND_TYPE_Optional::BSTValueEvent_COMMAND_TYPE_ctor_COMMAND_TYPE(const uint32_t& v)
{
    engaged = false;
    new (&value) uint32_t(v);
    engaged = true;
    return this;
}
}   // namespace ns_BSTValueEvent_COMMAND_TYPE_ctor_COMMAND_TYPE

// @f4 0x140de17c0
namespace ns_BSTValueEvent_COMMAND_TYPE_ctor_void {
struct Object
{
    Object* BSTValueEvent_COMMAND_TYPE_ctor_void();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object* Object::BSTValueEvent_COMMAND_TYPE_ctor_void()
{
    value = 0;
    return this;
}
}   // namespace ns_BSTValueEvent_COMMAND_TYPE_ctor_void

// @f4 0x140de17d0
namespace ns_CombatQueuedEventT_CombatAnimationEvent_ctor {
extern "C" void* CombatQueuedEventT_CombatAnimationEvent_vftable;
extern "C" void BSFixedString_ctor_BSFixedString(void* self, void* src);

struct CombatQueuedEventT {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" CombatQueuedEventT* CombatQueuedEventT_CombatAnimationEvent_ctor(CombatQueuedEventT* self, void* src)
{
    self->vtable = &CombatQueuedEventT_CombatAnimationEvent_vftable;
    self->unk08 = *reinterpret_cast<uint64_t*>(src);
    BSFixedString_ctor_BSFixedString(&self->unk10, reinterpret_cast<uint8_t*>(src) + 8);
    BSFixedString_ctor_BSFixedString(&self->unk18, reinterpret_cast<uint8_t*>(src) + 0x10);
    return self;
}
}   // namespace ns_CombatQueuedEventT_CombatAnimationEvent_ctor

// @f4 0x140de1a80
namespace ns_AnimationSystemUtils_ActiveSyncInfo_ctor {
struct Object;

struct Object
{
    bool pad0[8];
    void* __restrict m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* __restrict m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    int8_t pad3c[0x4];
    int m40; // +0x40
    uint32_t m44; // +0x44
    uint32_t m48; // +0x48
};

void BSTObjectArenaScrapAllocBase_ctor(void*) throw();
void* AnimationSystemUtils_ActiveSyncInfo_ctor(Object* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    apArg1->m8 = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m10)[0] = &apArg1->m8;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m30)[0] = 0;
    apArg1->m38 = 0;
    (&apArg1->m40)[0] = 0;
    (&apArg1->m44)[0] = 0x3f800000u;
    (&apArg1->m48)[0] = 3212836864;
    return apArg1;
}
}   // namespace ns_AnimationSystemUtils_ActiveSyncInfo_ctor

// @f4 0x140de1b00
namespace ns_ActorMovementData_ctor {
extern "C" float NiPoint3_ZERO_2;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

// A three-component float vector.  src: reasoned name
struct Vec3 {
    float x;
    float y;
    float z;
};

// An initialisation record holding four padded vectors and a disabled flag.
// src: reasoned name
struct InitRecord {
    Vec3 first;              // +0x00
    char pad0c[4];           // +0x0c
    Vec3 second;             // +0x10
    char pad1c[4];           // +0x1c
    volatile int32_t disabled;  // +0x20
    char pad24[12];          // +0x24
    Vec3 third;              // +0x30
    Vec3 fourth;             // +0x3c
};

// src: reasoned name
InitRecord* ActorMovementData_ctor(InitRecord* self)
{
    self->first.x = NiPoint3_ZERO_2;
    self->first.y = NiPoint3_ZERO_y;
    self->first.z = NiPoint3_ZERO_z;
    self->second.x = NiPoint3_ZERO_2;
    self->second.y = NiPoint3_ZERO_y;
    self->second.z = NiPoint3_ZERO_z;
    self->disabled = 0;
    self->third.x = NiPoint3_ZERO_2;
    self->third.y = NiPoint3_ZERO_y;
    self->third.z = NiPoint3_ZERO_z;
    self->fourth.x = NiPoint3_ZERO_2;
    self->fourth.y = NiPoint3_ZERO_y;
    self->fourth.z = NiPoint3_ZERO_z;
    return self;
}
}   // namespace ns_ActorMovementData_ctor

// @f4 0x140de1bb0
namespace ns_ActorStance_ctor {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ActorStance_ctor(char* p0, uint8_t p1, uint8_t p2, uint8_t p3)
{
    *reinterpret_cast<uint8_t*>(p0) = p1;
    *reinterpret_cast<uint8_t*>((p0 + 0x1)) = p2;
    *reinterpret_cast<uint8_t*>((p0 + 0x2)) = p3;
    return p0;
}
}   // namespace ns_ActorStance_ctor

// @f4 0x140de1bc0
namespace ns_AddPackagesToListFunc_ctor {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char AddPackagesToListFunc_vftable;
Obj* AddPackagesToListFunc_ctor(Obj* self, void* v) { self->m_arg = v; self->m_vt = &AddPackagesToListFunc_vftable; return self; }
}   // namespace ns_AddPackagesToListFunc_ctor

// @f4 0x140de1be0
namespace ns_AliasAddPackagesToListFunc_ctor {
extern char AliasAddPackagesToListFunc_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* AliasAddPackagesToListFunc_ctor(char* p0, char* p1, char* p2)
{
    *reinterpret_cast<char**>((p0 + 0x8)) = p1;
    *reinterpret_cast<char**>((p0 + 0x10)) = p2;
    *reinterpret_cast<char**>(p0) = AliasAddPackagesToListFunc_vftable;
    *reinterpret_cast<uint8_t*>((p0 + 0x18)) = 0x0;
    return p0;
}
}   // namespace ns_AliasAddPackagesToListFunc_ctor

// @f4 0x140de1c00
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_Actor {
struct PointerAtStart {
  void *pointer;
};

void *BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_Actor(PointerAtStart *object, void *value) {
  object->pointer = value;
  return object;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_Actor

// @f4 0x140de1c10
namespace ns_ActorUtils_ArmorRatingVisitor_ctor {
class Actor;
class TESBoundObject;
class ScrapHeap;

extern "C" const unsigned char ActorUtils_ArmorRatingVisitor_vftable[];  // vtable of ActorUtils::ArmorRatingVisitor  // src: PDB 1.10.155

// src: PDB 1.10.155
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace ActorUtils {

// src: PDB 1.10.155
class ArmorRatingVisitorBase {
public:
    void* __vftable;
    const Actor* rActor;
    float fRating;
    float fArmorPerks;
    bool bCheckEquipped;
};

// src: PDB 1.10.155
class ArmorRatingVisitor : public ArmorRatingVisitorBase {
public:
    BSScrapArray<TESBoundObject*> FoundArmorA;
};

}  // namespace ActorUtils

extern "C" {
void ActorUtils_ArmorRatingVisitorBase_ctor(ActorUtils::ArmorRatingVisitorBase* self, const Actor* arActor, bool abCheckEquipped);  // ArmorRatingVisitorBase ctor
void BSTArrayBase_ctor(BSTArrayBase* self);  // BSTArrayBase ctor
void BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor* functor, uint32_t itemCount, uint32_t itemSize);  // InitialReserve
}

// src: PDB 1.10.155 ActorUtils::ArmorRatingVisitor::ArmorRatingVisitor
ActorUtils::ArmorRatingVisitor* ActorUtils_ArmorRatingVisitor_ctor(ActorUtils::ArmorRatingVisitor* self, const Actor* arActor, bool abCheckEquipped)
{
    ActorUtils_ArmorRatingVisitorBase_ctor(self, arActor, abCheckEquipped);
    auto* foundArmor = &self->FoundArmorA;
    self->__vftable = (void*)ActorUtils_ArmorRatingVisitor_vftable;
    foundArmor->heap = nullptr;
    foundArmor->data = nullptr;
    foundArmor->capacity = 0;
    BSTArrayBase_ctor(static_cast<BSTArrayBase*>(foundArmor));
    foundArmor->size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> arFunctor(foundArmor);
    BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(foundArmor), &arFunctor, 0x2C, 8);
    return self;
}
}   // namespace ns_ActorUtils_ArmorRatingVisitor_ctor

// @f4 0x140de1ca0
namespace ns_BGSFootstepEvent_ctor {
void BSFixedString_ctor_BSFixedString(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BGSFootstepEvent_ctor(char* p0, void* p1, char* p2)
{
    uint32_t v1 = *reinterpret_cast<uint32_t*>(p2);
    *reinterpret_cast<uint32_t*>(((p0 + 0x8) - 0x8)) = v1;
    BSFixedString_ctor_BSFixedString((p0 + 0x8));
    return p0;
}
}   // namespace ns_BGSFootstepEvent_ctor

// @f4 0x140de1d30
namespace ns_CombatAnimationEvent_ctor_Actor_BSFixedString_BSFixedString {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, void* ptr);

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" Cls* CombatAnimationEvent_ctor_Actor_BSFixedString_BSFixedString(Cls* self, void* a, void* b, void* c)
{
    self->unk00 = a;
    BSFixedString_ctor_BSFixedString(&self->unk08, b);
    BSFixedString_ctor_BSFixedString(&self->unk10, c);
    return self;
}
}   // namespace ns_CombatAnimationEvent_ctor_Actor_BSFixedString_BSFixedString

// @f4 0x140de1d70
namespace ns_CombatAnimationEvent_ctor_CombatAnimationEvent {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn BSFixedString_ctor_BSFixedString;

// A record with two counted pointers.
struct RefPair {
    int64_t unk00;
    void* unk08;
    void* unk10;
};

// Copy assignment: the leading word is copied and both counted pointers are
// assigned one after the other.
RefPair* CombatAnimationEvent_ctor_CombatAnimationEvent(RefPair* self, const RefPair* rhs)
{
    self->unk00 = rhs->unk00;
    BSFixedString_ctor_BSFixedString((RefPtr*)&self->unk08, (const RefPtr*)&rhs->unk08);
    BSFixedString_ctor_BSFixedString((RefPtr*)&self->unk10, (const RefPtr*)&rhs->unk10);
    return self;
}
}   // namespace ns_CombatAnimationEvent_ctor_CombatAnimationEvent

// @f4 0x140de1db0
namespace ns_CombatNonSupportContactEvent_ctor {
class Counted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
};

struct InnerObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct Value
{
    uint32_t first;
    uint32_t second;
    uint32_t third;
    InnerObject* inner;
};

struct RefPtr
{
    InnerObject* object;
};

Value& CombatNonSupportContactEvent_ctor(Value* object, const Value* source, RefPtr* reference)
{
    object->first = source->first;
    object->second = source->second;
    object->third = source->third;
    object->inner = reference->object;
    InnerObject* added = reference->object;
    if (added != NULL)
        _InterlockedIncrement(&added->counted.refCount);
    object->inner = added;
    InnerObject* released = reference->object;
    if (released != NULL)
    {
        Counted* counted = &released->counted;
        long newCount = _InterlockedExchangeAdd(&counted->refCount, -1) - 1;
        if ((newCount & 0x3ff) == 0)
            counted->unknown008();
    }
    return *object;
}
}   // namespace ns_CombatNonSupportContactEvent_ctor

// @f4 0x140de1eb0
namespace ns_DISMEMBERMENT_CREATION_DATA_ctor_void {
// addr: 0x140de1eb0
// src: public symbol name, PC_PDB_2019 0x140de1eb0
// DISMEMBERMENT_CREATION_DATA::DISMEMBERMENT_CREATION_DATA: identity transform,
// empty object instance and the default dismemberment settings.

struct BGSObjectInstance_140de1eb0
{
    void* pObject;
    void* pInstanceData;
};

// BGSObjectInstance::BGSObjectInstance
void* BGSObjectInstance_ctor_TESForm_TBO_InstanceData(BGSObjectInstance_140de1eb0* instance, void* form, void* data);

struct BGSObjectInstanceInit : public BGSObjectInstance_140de1eb0
{
    BGSObjectInstanceInit(void* form, void* data) throw() { BGSObjectInstance_ctor_TESForm_TBO_InstanceData(this, form, data); }
};

// Identity rotation rows and zero translation.
extern __m128 NiTransform_IDENTITY;
extern __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x;
extern __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x;
extern __m128 NiTransform_IDENTITY_m_Translate_x;

struct NiTransform
{
    NiTransform()
    {
        _mm_store_ps((float*)&m_Rotate[0], _mm_load_ps((const float*)&NiTransform_IDENTITY));
        _mm_store_ps((float*)&m_Rotate[1], _mm_load_ps((const float*)&NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x));
        _mm_store_ps((float*)&m_Rotate[2], _mm_load_ps((const float*)&NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x));
        m_Translate.m128_f32[3] = 1.0f;
        _mm_store_ps((float*)&m_Translate, _mm_load_ps((const float*)&NiTransform_IDENTITY_m_Translate_x));
    }

    __m128 m_Rotate[3];
    __m128 m_Translate;
};

struct DISMEMBERMENT_CREATION_DATA_140de1eb0
{
    DISMEMBERMENT_CREATION_DATA_140de1eb0();

    NiTransform kTransform;   // +0x00
    unsigned int uiUnk40;               // +0x40
    void* pUnk48;                       // +0x48
    void* pUnk50;                       // +0x50
    void* pUnk58;                       // +0x58
    void* pUnk60;                       // +0x60
    BGSObjectInstanceInit kInstance;        // +0x68
    void* pUnk78;                       // +0x78
    unsigned int uiUnk80;               // +0x80
    float fUnk84;                       // +0x84
    float fUnk88;                       // +0x88
    int iUnk8C;                         // +0x8c
    int iUnk90;                         // +0x90
    unsigned int uiUnk94;               // +0x94
    bool bUnk98;                        // +0x98
    bool bUnk99;                        // +0x99
    bool bUnk9A;                        // +0x9a
    bool bUnk9B;                        // +0x9b
    unsigned int uiUnk9C;               // +0x9c
};

DISMEMBERMENT_CREATION_DATA_140de1eb0::DISMEMBERMENT_CREATION_DATA_140de1eb0()
    : uiUnk40(0), pUnk48(0), pUnk50(0), pUnk58(0), pUnk60(0), kInstance(0, 0), pUnk78(0), uiUnk80(0),
      fUnk84(3.0f), fUnk88(16.0f), iUnk8C(-1), iUnk90(-1), uiUnk94(0), bUnk98(false), bUnk99(true),
      bUnk9A(true), bUnk9B(false), uiUnk9C(0)
{
}
}   // namespace ns_DISMEMBERMENT_CREATION_DATA_ctor_void

// @f4 0x140de1f80
namespace ns_DefaultMessageMap_ctor {
namespace BSContainer { enum ForEachResult { Continue,Stop }; }
class MovementMessageWarpToLocation;
class MovementMessageActivateDoor;
class MovementMessageBlocked;
class MovementMessagePlayIdle;
class MovementMessageActorCollision;
class MovementMessageNewPath;
class MovementMessagePathComplete;
class MovementMessagePathFailed;
class MovementMessageFreezeDirection;
class MovementMessageSetStaticPath;
class MovementMessageJump;
class MovementMessageApproachingDoor;
class MovementMessageWarpToMultiple;
class CombatPathMovementMessage;
class MovementMessageUpdateRequestImmediate;
class MagicTarget { public: virtual ~MagicTarget(); };
class Actor:public TESObjectREFR,public MagicTarget {
public:
    BSContainer::ForEachResult OnWarpActor(const MovementMessageWarpToLocation&);
    BSContainer::ForEachResult OnActivateDoor(const MovementMessageActivateDoor&);
    BSContainer::ForEachResult OnMovementBlocked(const MovementMessageBlocked&);
    BSContainer::ForEachResult OnPlayIdle(const MovementMessagePlayIdle&);
    BSContainer::ForEachResult OnActorCollision(const MovementMessageActorCollision&);
    BSContainer::ForEachResult OnNewPath(const MovementMessageNewPath&);
    BSContainer::ForEachResult OnPathComplete(const MovementMessagePathComplete&);
    BSContainer::ForEachResult OnPathFailed(const MovementMessagePathFailed&);
    BSContainer::ForEachResult OnFreezeDirection(const MovementMessageFreezeDirection&);
    BSContainer::ForEachResult OnSetStaticPath(const MovementMessageSetStaticPath&);
    BSContainer::ForEachResult OnJump(const MovementMessageJump&);
    BSContainer::ForEachResult OnApproachDoor(const MovementMessageApproachingDoor&);
    BSContainer::ForEachResult OnWarpActorMultiple(const MovementMessageWarpToMultiple&);
    BSContainer::ForEachResult OnCombatPathMovementMessage(const CombatPathMovementMessage&);
    BSContainer::ForEachResult OnUpdateRequestImmediate(const MovementMessageUpdateRequestImmediate&);
};
template<class T,unsigned int Count>struct BSTStaticFreeList {
    unsigned char storage[536];
    BSTStaticFreeList();
};
extern const char BSTScatterTableKernel_deadbeef_238;
struct StaticMessageHandlerMapABI {
    unsigned char policyState[12];
    unsigned int size,freeCount,lastFree;
    const void* terminator;
    unsigned char staticEntries[384];
    void* table;
    StaticMessageHandlerMapABI():size(0),freeCount(0),lastFree(0),terminator(&BSTScatterTableKernel_deadbeef_238),table(0) {}
};
template<unsigned int Count>class ActorMovementMessageMap {
public:
    struct RawMessageHandlerWrapperType { unsigned char value[32]; };
    BSTStaticFreeList<RawMessageHandlerWrapperType,Count> MessageTypeWrappers;
    StaticMessageHandlerMapABI MessageTypeToMessageHandlerWrapperMap;
    template<class Message>bool RegisterMessageHandler(BSContainer::ForEachResult (Actor::*handler)(const Message&));
};
extern void* BSTSingletonSDMBase_pinstanceS_295;
template<class T>class BSTSingletonSDM {
public: BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_295=static_cast<T*>(this); }
};
namespace {
class DefaultMessageMap:public ActorMovementMessageMap<16>,public BSTSingletonSDM<DefaultMessageMap> {
public:DefaultMessageMap();
};
// src: PC_PDB_2019 0x140de1f80
DefaultMessageMap::DefaultMessageMap() {
    RegisterMessageHandler(&Actor::OnWarpActor);
    RegisterMessageHandler(&Actor::OnActivateDoor);
    RegisterMessageHandler(&Actor::OnMovementBlocked);
    RegisterMessageHandler(&Actor::OnPlayIdle);
    RegisterMessageHandler(&Actor::OnActorCollision);
    RegisterMessageHandler(&Actor::OnNewPath);
    RegisterMessageHandler(&Actor::OnPathComplete);
    RegisterMessageHandler(&Actor::OnPathFailed);
    RegisterMessageHandler(&Actor::OnFreezeDirection);
    RegisterMessageHandler(&Actor::OnSetStaticPath);
    RegisterMessageHandler(&Actor::OnJump);
    RegisterMessageHandler(&Actor::OnApproachDoor);
    RegisterMessageHandler(&Actor::OnWarpActorMultiple);
    RegisterMessageHandler(&Actor::OnCombatPathMovementMessage);
    RegisterMessageHandler(&Actor::OnUpdateRequestImmediate);
}
}
}   // namespace ns_DefaultMessageMap_ctor

// @f4 0x140df3170
namespace ns_Actor_SetCannibal {
class Actor;

// src: RTTI (slot 224 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_SetCannibal(Actor* object)
{
}
}   // namespace ns_Actor_SetCannibal

// @f4 0x140df3180
namespace ns_FleePackage_SetCombatMode {
struct Obj {
    char m_pad[0xf9];
    unsigned char m_value;
};

void FleePackage_SetCombatMode(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_FleePackage_SetCombatMode

// @f4 0x140df3190
namespace ns_PlayerCharacter_SetCommandActorShouldRespond {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PlayerCharacter_SetCommandActorShouldRespond(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0xE02)) &= 0xF7;
    uint8_t value1 = arg1 & 1;
    uint8_t value2 = value1 << 3;
    *reinterpret_cast<uint8_t*>((arg0 + 0xE02)) |= value2;
}
}   // namespace ns_PlayerCharacter_SetCommandActorShouldRespond

// @f4 0x140df31b0
namespace ns_PlayerCharacter_SetCommandTimer {
// src: reasoned - float setter at 0xcd8
void PlayerCharacter_SetCommandTimer(void* self, float v)
{
    *(float*)((char*)self + 0xcd8) = v;
}
}   // namespace ns_PlayerCharacter_SetCommandTimer

// @f4 0x140df31c0
namespace ns_Crime_SetCrimeFaction {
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* unk60;
};

void Crime_SetCrimeFaction(UnkObject* self, void* value) {
    self->unk60 = value;
}
}   // namespace ns_Crime_SetCrimeFaction

// @f4 0x140df31d0
namespace ns_Crime_SetCrimeGoldAdded {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
};
void Crime_SetCrimeGoldAdded(UnknownRecord* record, int value)
{
    record->unk58 = value;
}
}   // namespace ns_Crime_SetCrimeGoldAdded

// @f4 0x140df31e0
namespace ns_TrespassPackage_SetCrimeNumber {
struct Obj {
    char m_pad[0xd8];
    int m_value;
};

void TrespassPackage_SetCrimeNumber(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_TrespassPackage_SetCrimeNumber

// @f4 0x140df31f0
namespace ns_Script_SetCrimeVictim {
extern __declspec(thread) uint64_t Script_pCrimeVictim;

void Script_SetCrimeVictim(uint64_t arg1)
{
    Script_pCrimeVictim = arg1;
}
}   // namespace ns_Script_SetCrimeVictim

// @f4 0x140df3210
namespace ns_Actor_SetDeadFlag {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask800(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x800;
    } else {
        fields[180] &= ~0x800;
    }
}
}   // namespace ns_Actor_SetDeadFlag

// @f4 0x140df3230
namespace ns_Actor_SetDelayUpdateScenegraph {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask1(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x1;
    } else {
        fields[180] &= ~0x1;
    }
}
}   // namespace ns_Actor_SetDelayUpdateScenegraph

// @f4 0x140df3250
namespace ns_DetectionLevels_SetDetectionLevels {
struct Self {
    short f00;
    short f02;
};

// src: reasoned — writes two 16-bit fields
void DetectionLevels_SetDetectionLevels(Self* self, short a, short b)
{
    self->f00 = a;
    self->f02 = b;
}
}   // namespace ns_DetectionLevels_SetDetectionLevels

// @f4 0x140df3260
namespace ns_DetectionState_SetDetectionTime {
// A float kept as a one-member struct.
struct DetectionState_SetDetectionTime_Value
{
    float value;
};

// Reasoned: stores the value at 0x48.
struct DetectionState_SetDetectionTime_Object
{
    void DetectionState_SetDetectionTime(float value);

    uint8_t             unk00[0x48];
    DetectionState_SetDetectionTime_Value stored; // 0x48
};

void DetectionState_SetDetectionTime_Object::DetectionState_SetDetectionTime(float value)
{
    DetectionState_SetDetectionTime_Value v = { value };
    stored = v;
}
}   // namespace ns_DetectionState_SetDetectionTime

// @f4 0x140df3270
namespace ns_TESPackage_SetDialogueWait {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt20Mask20(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[8] |= 0x20;
    } else {
        fields[8] &= ~0x20;
    }
}
}   // namespace ns_TESPackage_SetDialogueWait

// @f4 0x140df3280
namespace ns_CachedValues_SetDirty {
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    int f28;
    unsigned int value;
};

// src: reasoned — clears the given bits in the field at 0x2c
void CachedValues_SetDirty(Self* self, unsigned int mask)
{
    self->value &= ~mask;
}
}   // namespace ns_CachedValues_SetDirty

// @f4 0x140df3290
namespace ns_Actor_SetDoNotPadDuration {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask1000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x1000000;
    } else {
        fields[180] &= ~0x1000000;
    }
}
}   // namespace ns_Actor_SetDoNotPadDuration

// @f4 0x140df32b0
namespace ns_Actor_SetDoNotRunSayToCallBack {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask400(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x400;
    } else {
        fields[180] &= ~0x400;
    }
}
}   // namespace ns_Actor_SetDoNotRunSayToCallBack

// @f4 0x140df32d0
namespace ns_Actor_SetEVPBuffered {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask10000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x10000;
    } else {
        fields[180] &= ~0x10000;
    }
}
}   // namespace ns_Actor_SetEVPBuffered

// @f4 0x140df32f0
namespace ns_ExtraDismemberedLimbs_SetEaten {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    unsigned char unk1c;
};
void ExtraDismemberedLimbs_SetEaten(UnknownRecord* record, unsigned char value)
{
    record->unk1c = value;
}
}   // namespace ns_ExtraDismemberedLimbs_SetEaten

// @f4 0x140df3300
namespace ns_BSSimpleScaleController_SetEndScale {
struct ObjectWithFloat4c {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  uint32_t unk48;
  float value4c;
};

void BSSimpleScaleController_SetEndScale(ObjectWithFloat4c *object, float value) {
  object->value4c = value;
}
}   // namespace ns_BSSimpleScaleController_SetEndScale

// @f4 0x140df3310
namespace ns_BSSimpleScaleController_SetEndTime {
// Stores value into the object's float slot at offset 0x50, its twenty-first float field.
void BSSimpleScaleController_SetEndTime(float* fields, float value)
{
    fields[20] = value;
}
}   // namespace ns_BSSimpleScaleController_SetEndTime

// @f4 0x140df3320
namespace ns_Actor_SetEquippedWeight {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8; void* f200; void* f208; void* f210; void* f218; void* f220; void* f228; void* f230; void* f238; void* f240; void* f248; void* f250; void* f258; void* f260; void* f268; void* f270; void* f278; void* f280; void* f288; void* f290; void* f298; void* f2a0; void* f2a8; void* f2b0; void* f2b8; void* f2c0; void* f2c8; void* f2d0; void* f2d8; void* f2e0; void* f2e8; void* f2f0; void* f2f8; void* f300; void* f308; void* f310; void* f318; void* f320; void* f328; void* f330; void* f338; void* f340; void* f348; void* f350; void* f358; void* f360; void* f368; void* f370; void* f378; void* f380; void* f388; void* f390; void* f398; void* f3a0; int f3a8;
    float value;
};

// src: reasoned - field accessor at offset 0x3ac
void Actor_SetEquippedWeight(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_Actor_SetEquippedWeight

// @f4 0x140df3330
namespace ns_PlayerCharacter_SetEquippingAmmoCount {
struct Obj {
    char m_pad[0xd88];
    int m_value;
};

void PlayerCharacter_SetEquippingAmmoCount(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_PlayerCharacter_SetEquippingAmmoCount

// @f4 0x140df3340
namespace ns_Actor_SetEvalSceneStopCombat {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask4000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x4000;
    } else {
        fields[272] &= ~0x4000;
    }
}
}   // namespace ns_Actor_SetEvalSceneStopCombat

// @f4 0x140df3360
namespace ns_Actor_SetExclusiveBranch {
struct Obj {
    char m_pad_0x0[0x370];
    void* m_value;
};

void Actor_SetExclusiveBranch(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_Actor_SetExclusiveBranch

// @f4 0x140df3370
namespace ns_ActorPackage_SetFOEnableAggroRadiusBehavior {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void ActorPackage_SetFOEnableAggroRadiusBehavior(bool on);
};

// Turns flag 0x40 on or off.
void Flags::ActorPackage_SetFOEnableAggroRadiusBehavior(bool on)
{
    if (on)
        bits |= 0x40;
    else
        bits &= ~0x40;
}
}   // namespace ns_ActorPackage_SetFOEnableAggroRadiusBehavior

// @f4 0x140df3390
namespace ns_ActorPackage_SetFOEnableAvoidRadiationBehavior {
// ActorPackage_SetFOEnableAvoidRadiationBehavior: sets or clears flag 0x100 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void ActorPackage_SetFOEnableAvoidRadiationBehavior(bool a_set);
};

void Object::ActorPackage_SetFOEnableAvoidRadiationBehavior(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}
}   // namespace ns_ActorPackage_SetFOEnableAvoidRadiationBehavior

// @f4 0x140df33b0
namespace ns_ActorPackage_SetFOEnableFriendlyFireComments {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void ActorPackage_SetFOEnableFriendlyFireComments(bool on);
};

// Turns flag 0x20 on or off.
void Flags::ActorPackage_SetFOEnableFriendlyFireComments(bool on)
{
    if (on)
        bits |= 0x20;
    else
        bits &= ~0x20;
}
}   // namespace ns_ActorPackage_SetFOEnableFriendlyFireComments

// @f4 0x140df33d0
namespace ns_ActorPackage_SetFOEnableGreetCorpseBehavior {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void ActorPackage_SetFOEnableGreetCorpseBehavior(bool on);
};

// Turns flag 0x8 on or off.
void Flags::ActorPackage_SetFOEnableGreetCorpseBehavior(bool on)
{
    if (on)
        bits |= 0x8;
    else
        bits &= ~0x8;
}
}   // namespace ns_ActorPackage_SetFOEnableGreetCorpseBehavior

// @f4 0x140df33f0
namespace ns_ActorPackage_SetFOEnableHellosToPlayer {
void ActorPackage_SetFOEnableHellosToPlayer(void* alphaProperty, bool enabled)
{
    char* property = static_cast<char*>(alphaProperty);
    uint16_t& flags = *reinterpret_cast<uint16_t*>(property + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1;
}
}   // namespace ns_ActorPackage_SetFOEnableHellosToPlayer

// @f4 0x140df3410
namespace ns_ActorPackage_SetFOEnableObserveCombatBehavior {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void ActorPackage_SetFOEnableObserveCombatBehavior(bool on);
};

// Turns flag 0x4 on or off.
void Flags::ActorPackage_SetFOEnableObserveCombatBehavior(bool on)
{
    if (on)
        bits |= 0x4;
    else
        bits &= ~0x4;
}
}   // namespace ns_ActorPackage_SetFOEnableObserveCombatBehavior

// @f4 0x140df3430
namespace ns_ActorPackage_SetFOEnableReactionToPlayerActions {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct Flags {
    char unknown000[0x28];
    uint16_t bits;

    void ActorPackage_SetFOEnableReactionToPlayerActions(bool on);
};

// Turns flag 0x10 on or off.
void Flags::ActorPackage_SetFOEnableReactionToPlayerActions(bool on)
{
    if (on)
        bits |= 0x10;
    else
        bits &= ~0x10;
}
}   // namespace ns_ActorPackage_SetFOEnableReactionToPlayerActions

// @f4 0x140df3450
namespace ns_ActorPackage_SetFOEnableWorldInteractions {
extern "C" void ActorPackage_SetFOEnableWorldInteractions(void* rcx, uint8_t r8)
{
    uint16_t* target = (uint16_t*)((uint8_t*)rcx + 0x28);

    if (r8 != 0)
    {
        *target |= 0x200;
    }
    else
    {
        *target &= 0xfdff;
    }
}
}   // namespace ns_ActorPackage_SetFOEnableWorldInteractions

// @f4 0x140df3470
namespace ns_Actor_SetFadingVoice {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask80(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x80;
    } else {
        fields[272] &= ~0x80;
    }
}
}   // namespace ns_Actor_SetFadingVoice

// @f4 0x140df3490
namespace ns_EquippedWeaponData_SetFireNode {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void EquippedWeaponData_SetFireNode(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace ns_EquippedWeaponData_SetFireNode

// @f4 0x140df34a0
namespace ns_ActorKnowledge_SetFlag {
// An object with 32-bit flags at +0x48.  src: reasoned name
struct Flags {
    char unknown000[0x48];
    uint32_t bits;

    void ActorKnowledge_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::ActorKnowledge_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace ns_ActorKnowledge_SetFlag

// @f4 0x140df34b0
namespace ns_CachedValues_SetFlag {
// An object with 32-bit flags at +0x2c.  src: reasoned name
struct Flags {
    char unknown000[0x2c];
    uint32_t bits;

    void CachedValues_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::CachedValues_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace ns_CachedValues_SetFlag

// @f4 0x140df34c0
namespace ns_bhkCharacterControllerCinfo_SetFlag {
// An object with 32-bit flags at +0x64.  src: reasoned name
struct Flags {
    char unknown000[0x64];
    uint32_t bits;

    void bhkCharacterControllerCinfo_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::bhkCharacterControllerCinfo_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace ns_bhkCharacterControllerCinfo_SetFlag

// @f4 0x140df34d0
namespace ns_FleePackage_SetFleeSucceeded {
struct Obj {
    char m_pad[0xfa];
    unsigned char m_value;
};

void FleePackage_SetFleeSucceeded(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_FleePackage_SetFleeSucceeded

// @f4 0x140df34e0
namespace ns_BSPathingActorAttributes_SetFloatHeight {
// The object whose float at 8 is written.
struct ScalarHolder
{
    uint64_t unk00;
    float value;
};

void BSPathingActorAttributes_SetFloatHeight(ScalarHolder* self, float value)
{
    self->value = value;
}
}   // namespace ns_BSPathingActorAttributes_SetFloatHeight

// @f4 0x140df34f0
namespace ns_TESPackage_SetFlyProceduralCrashLand {
// TESPackage_SetFlyProceduralCrashLand: sets or clears flag 0x2000 of the 16-bit flags at +0x2A.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t unk28;  // 28
    uint16_t flags;  // 2A

    void TESPackage_SetFlyProceduralCrashLand(bool a_set);
};

void Object::TESPackage_SetFlyProceduralCrashLand(bool a_set)
{
    if (a_set) {
        flags |= 0x2000;
    } else {
        flags &= ~0x2000;
    }
}
}   // namespace ns_TESPackage_SetFlyProceduralCrashLand

// @f4 0x140df3510
namespace ns_ActorState_SetFlyState {
// A flags word with a three-bit field at bit 14.  src: reasoned name
struct Flags
{
    char pad0[8];
    unsigned int m_uiLow : 14;   // bits 0..13
    unsigned int m_uiValue : 3;  // bits 14..16
    unsigned int m_uiHigh : 15;  // bits 17..31
};

// Stores the three-bit field.  src: reasoned name
bool ActorState_SetFlyState(Flags* self, unsigned int aValue)
{
    self->m_uiValue = aValue;
    return true;
}
}   // namespace ns_ActorState_SetFlyState

// @f4 0x140df3530
namespace ns_Crime_SetGuardResponding {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    unsigned char unk4c;
};
void Crime_SetGuardResponding(UnknownRecord* record, unsigned char value)
{
    record->unk4c = value;
}
}   // namespace ns_Crime_SetGuardResponding

// @f4 0x140df3540
namespace ns_Actor_SetHasSceneExtra {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x8;
    } else {
        fields[180] &= ~0x8;
    }
}
}   // namespace ns_Actor_SetHasSceneExtra

// @f4 0x140df3560
namespace ns_Actor_SetHeadingFixed {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask10(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x10;
    } else {
        fields[180] &= ~0x10;
    }
}
}   // namespace ns_Actor_SetHeadingFixed

// @f4 0x140df3580
namespace ns_BSPathingActorAttributes_SetHeight {
struct Self {
    int f000;
    float value;
};

// src: reasoned - field accessor at offset 0x4
void BSPathingActorAttributes_SetHeight(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BSPathingActorAttributes_SetHeight

// @f4 0x140df3590
namespace ns_TargetEntry_SetHit {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt8Mask1(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[2] |= 0x1;
    } else {
        fields[2] &= ~0x1;
    }
}
}   // namespace ns_TargetEntry_SetHit

// @f4 0x140df35a0
namespace ns_HitData_SetHitDirection {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void HitData_SetHitDirection(TargetStruct* dest, SourceStruct* src)
{
    dest->unk10 = src->unk00;
    dest->unk14 = src->unk04;
    dest->unk18 = src->unk08;
}
}   // namespace ns_HitData_SetHitDirection

// @f4 0x140df35c0
namespace ns_HitData_SetHitLocation {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}
}   // namespace ns_HitData_SetHitLocation

// @f4 0x140df35e0
namespace ns_bhkCharacterControllerCinfo_SetImmobile {
struct Obj {
    char m_pad[0x98];
    unsigned char m_value;
};

void bhkCharacterControllerCinfo_SetImmobile(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_bhkCharacterControllerCinfo_SetImmobile

// @f4 0x140df35f0
namespace ns_Actor_SetInDialoguewithPlayer {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x8;
    } else {
        fields[272] &= ~0x8;
    }
}
}   // namespace ns_Actor_SetInDialoguewithPlayer

// @f4 0x140df3610
namespace ns_Actor_SetInWater {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask40000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x40000;
    } else {
        fields[180] &= ~0x40000;
    }
}
}   // namespace ns_Actor_SetInWater

// @f4 0x140df3630
namespace ns_ActorState_SetInWrongProcessLevel {
struct Flags {
    char pad[0xc];
    uint32_t flags;
};

bool ActorState_SetInWrongProcessLevel(Flags* self, bool value)
{
    self->flags &= ~0x400u;
    self->flags |= (uint32_t)(value & 1) << 10;
    return true;
}
}   // namespace ns_ActorState_SetInWrongProcessLevel

// @f4 0x140df3650
namespace ns_ActorState_SetInteractingState {
struct Object;

struct Object
{
	char pad00[0xc];
	unsigned int uc;
};

void ActorState_SetInteractingState(Object* apThis, unsigned int auiArg1)
{
	apThis->uc = apThis->uc & 0xfff3ffff;
	apThis->uc = apThis->uc | (((unsigned int)auiArg1 & 3) << 0x12);
}
}   // namespace ns_ActorState_SetInteractingState

// @f4 0x140df3670
namespace ns_GuardActorPackageData_SetInterruptMode {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    unsigned char unk40;
};
void GuardActorPackageData_SetInterruptMode(UnknownRecord* record, unsigned char value)
{
    record->unk40 = value;
}
}   // namespace ns_GuardActorPackageData_SetInterruptMode

// @f4 0x140df3680
namespace ns_MagicTarget_SetInvisible {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt10Mask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[16] |= 0x2;
    } else {
        fields[16] &= ~0x2;
    }
}
}   // namespace ns_MagicTarget_SetInvisible

// @f4 0x140df3690
namespace ns_Actor_SetIsMount {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask2(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x2;
    } else {
        fields[271] &= ~0x2;
    }
}
}   // namespace ns_Actor_SetIsMount

// @f4 0x140df36b0
namespace ns_bhkCharacterControllerCinfo_SetKeepScaledCharacterStep {
struct Obj {
    char m_pad[0x94];
    unsigned char m_value;
};

void bhkCharacterControllerCinfo_SetKeepScaledCharacterStep(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_bhkCharacterControllerCinfo_SetKeepScaledCharacterStep

// @f4 0x140df36c0
namespace ns_FleePackage_SetKnowsTarget {
struct Obj {
    char m_pad[0xfb];
    unsigned char m_value;
};

void FleePackage_SetKnowsTarget(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_FleePackage_SetKnowsTarget

// @f4 0x140df36d0
namespace ns_Actor_SetLastRiddenMount {
// Does nothing (an empty override or callback).
void Actor_SetLastRiddenMount()
{
}
}   // namespace ns_Actor_SetLastRiddenMount

// @f4 0x140df36e0
namespace ns_bhkCharacterController_SetLinearVelocity {
extern "C" float fBS2HkScaleSC_Actor;

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Cls {
    void** vtable;
};

extern "C" void bhkCharacterController_SetLinearVelocity(Cls* self, Vec4* in)
{
    float s = fBS2HkScaleSC_Actor;
    Vec4 out;
    out.x = s * in->x;
    out.y = s * in->y;
    out.z = s * in->z;
    out.w = 0.0f;
    void** vt = self->vtable;
    typedef void (*Fn)(Cls*, Vec4*);
    Fn fn = reinterpret_cast<Fn>(vt[0x1d0 / 8]);
    fn(self, &out);
}
}   // namespace ns_bhkCharacterController_SetLinearVelocity

// @f4 0x140df38a0
namespace ns_bhkCharacterControllerCinfo_SetOrientation {
struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

extern "C" void bhkCharacterControllerCinfo_SetOrientation(void* self, Vec4* src)
{
    Vec4 tmp;
    tmp.x = src->y;
    tmp.y = src->z;
    tmp.z = src->w;
    tmp.w = src->x;
    void** vtable = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, Vec4*)>(vtable[2])(self, &tmp);
}
}   // namespace ns_bhkCharacterControllerCinfo_SetOrientation

// @f4 0x140df3950
namespace ns_bhkCharacterControllerCinfo_SetPosition {
extern __m128 vBS2HkScaleSC_Actor;

// Reasoned: passes the scaled vector to the virtual at 0x08.
class bhkCharacterControllerCinfo_SetPosition_Target
{
public:
    virtual void Unk000();
    virtual void Set(const __m128* value); // 0x08

    void bhkCharacterControllerCinfo_SetPosition(const __m128* value);
};

void bhkCharacterControllerCinfo_SetPosition_Target::bhkCharacterControllerCinfo_SetPosition(const __m128* value)
{
    __m128 scaled = _mm_mul_ps(*value, vBS2HkScaleSC_Actor);
    Set(&scaled);
}
}   // namespace ns_bhkCharacterControllerCinfo_SetPosition

// @f4 0x140df3c00
namespace ns_Actor_SetSpeakingDone {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask20(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x20;
    } else {
        fields[180] &= ~0x20;
    }
}
}   // namespace ns_Actor_SetSpeakingDone

// @f4 0x140df3c20
namespace ns_ActorState_SetSprinting {
void ActorState_DoClearMoveModeBits(char*, uint32_t);
void ActorState_DoSetMoveModeBits(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ActorState_SetSprinting(char* arg0, uint8_t arg1)
{
    if (arg1 != 0) {
        ActorState_DoSetMoveModeBits(arg0, 0x100);
        return true;
    }
    ActorState_DoClearMoveModeBits(arg0, 0x100);
    return true;
}
}   // namespace ns_ActorState_SetSprinting

// @f4 0x140df3d30
namespace ns_ActorState_SetSwimming {
void ActorState_DoClearMoveModeBits(char*, uint32_t);
void ActorState_DoSetMoveModeBits(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ActorState_SetSwimming(char* arg0, uint8_t arg1)
{
    if (arg1 != 0) {
        ActorState_DoSetMoveModeBits(arg0, 0x400);
        return true;
    }
    ActorState_DoClearMoveModeBits(arg0, 0x400);
    return true;
}
}   // namespace ns_ActorState_SetSwimming

// @f4 0x140df3f60
namespace ns_Actor_SetVampireFeed {
class Actor;

// src: RTTI (slot 226 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_SetVampireFeed(Actor* object)
{
}
}   // namespace ns_Actor_SetVampireFeed

// @f4 0x140df3f70
namespace ns_Actor_SetVoiceFileDone {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask100(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x100;
    } else {
        fields[180] &= ~0x100;
    }
}
}   // namespace ns_Actor_SetVoiceFileDone

// @f4 0x140df3f90
namespace ns_Actor_SetWasInFrustum {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask200000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x200000;
    } else {
        fields[180] &= ~0x200000;
    }
}
}   // namespace ns_Actor_SetWasInFrustum

// @f4 0x140df3fb0
namespace ns_bhkCharacterControllerCinfo_SetWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void bhkCharacterControllerCinfo_SetWorld(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace ns_bhkCharacterControllerCinfo_SetWorld

// @f4 0x140df3fc0
namespace ns_FindTriangleForLocationFilterCheckDeltaZ_Setup {
// An object holding a pair of floats at +0x8/+0xC (its first field is not known here).
struct FloatPairHolder
{
	void* unk00;
	float m_first;   // 08
	float m_second;  // 0C

	void FindTriangleForLocationFilterCheckDeltaZ_Setup(float a_first, float a_second);
};

// Sets both floats of the pair.
void FloatPairHolder::FindTriangleForLocationFilterCheckDeltaZ_Setup(float a_first, float a_second)
{
	m_first = a_first;
	m_second = a_second;
}
}   // namespace ns_FindTriangleForLocationFilterCheckDeltaZ_Setup

// @f4 0x140df3fd0
namespace ns_IMovementState_ShouldDecelerateToStop {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
};


void IMovementState_ShouldDecelerateToStop(Object* apArg1)
{
    apArg1->vf28();
}
}   // namespace ns_IMovementState_ShouldDecelerateToStop

// @f4 0x140df3fe0
namespace ns_Actor_ShouldDoCharacterUpdate {
class Actor;

bool Actor_ShouldDoCharacterUpdate(const Actor*)
{
    return true;
}
}   // namespace ns_Actor_ShouldDoCharacterUpdate

// @f4 0x140df3ff0
namespace ns_PlayerCharacter_ShouldFollowerSupressIdleChatter {
// Reasoned: the top bit of the flag byte at 0xe01.
struct PlayerCharacter_ShouldFollowerSupressIdleChatter_Object
{
    uint8_t PlayerCharacter_ShouldFollowerSupressIdleChatter() const;

    uint8_t unk000[0xe01];
    uint8_t unkLow : 7; // 0xe01
    uint8_t top : 1;    // bit 7
};

uint8_t PlayerCharacter_ShouldFollowerSupressIdleChatter_Object::PlayerCharacter_ShouldFollowerSupressIdleChatter() const
{
    return top;
}
}   // namespace ns_PlayerCharacter_ShouldFollowerSupressIdleChatter

// @f4 0x142aa4bb0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor

// @f4 0x142aa4be0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor

// @f4 0x142aa4bf0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Actor {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Actor

// @f4 0x142aa4c40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor

// @f4 0x142aa4c50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Actor_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_2

// @f4 0x142aa4c60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Actor_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_3

// @f4 0x142aa4c70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Actor_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_4

// @f4 0x142aa4c80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Actor_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_5

// @f4 0x142aa4c90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Actor_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_6

// @f4 0x142aa4ca0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_7 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_7();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Actor_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_7

// @f4 0x142aa4cb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_8 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_8();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_Actor_8()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_8);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Actor_8

// @f4 0x142aa4cc0
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor {
extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor_void(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor();

void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor()
{
    BSFixedString_ctor_void(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor

// @f4 0x142aa4d40
namespace ns_init_BSAttachTechniques_AttachTechniqueM_Actor {
void atexit_BSAttachTechniques_AttachTechniqueM_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_Actor()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_Actor);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_Actor

// @f4 0x142aa4d50
namespace ns_init_AttachReference_BGSAttachReferenceEventSource {
// src: PC_PDB_2019 0x142aa4d50
// AttachReference::`dynamic initializer for 'BGSAttachReferenceEventSource''

extern volatile unsigned long long AttachReference_BGSAttachReferenceEventSource;
extern volatile unsigned int AttachReference_BGSAttachReferenceEventSource_mLock_uiLockCount;
extern char AttachReference_BGSAttachReferenceEventSource_pSinksA_pBuffer[];
extern char AttachReference_BGSAttachReferenceEventSource_pSinksA_iSize[];
extern char AttachReference_BGSAttachReferenceEventSource_pPendingRegistersA_pBuffer[];
extern char AttachReference_BGSAttachReferenceEventSource_pPendingRegistersA_iSize[];
extern char AttachReference_BGSAttachReferenceEventSource_pPendingUnregistersA_pBuffer[];
extern char AttachReference_BGSAttachReferenceEventSource_pPendingUnregistersA_iSize[];
extern char AttachReference_BGSAttachReferenceEventSource_cNotifying[];
extern void atexit_AttachReference_BGSAttachReferenceEventSource();

extern "C" {
    void BSTArrayHeapAllocator_ctor(void*);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
    void BSTArrayBase_ctor(void*);   // BSTArrayBase::BSTArrayBase
}

// src: PC_PDB_2019 0x142aa4d50
namespace AttachReference {
void dynamic_initializer_for_BGSAttachReferenceEventSource() {
    AttachReference_BGSAttachReferenceEventSource_mLock_uiLockCount = 0;
    unsigned long long guard = AttachReference_BGSAttachReferenceEventSource;
    (void)guard;
    BSTArrayHeapAllocator_ctor(AttachReference_BGSAttachReferenceEventSource_pSinksA_pBuffer);
    BSTArrayBase_ctor(AttachReference_BGSAttachReferenceEventSource_pSinksA_iSize);
    BSTArrayHeapAllocator_ctor(AttachReference_BGSAttachReferenceEventSource_pPendingRegistersA_pBuffer);
    BSTArrayBase_ctor(AttachReference_BGSAttachReferenceEventSource_pPendingRegistersA_iSize);
    BSTArrayHeapAllocator_ctor(AttachReference_BGSAttachReferenceEventSource_pPendingUnregistersA_pBuffer);
    BSTArrayBase_ctor(AttachReference_BGSAttachReferenceEventSource_pPendingUnregistersA_iSize);
    *(char*)AttachReference_BGSAttachReferenceEventSource_cNotifying = 0;
    atexit(atexit_AttachReference_BGSAttachReferenceEventSource);
}
}
}   // namespace ns_init_AttachReference_BGSAttachReferenceEventSource

// @f4 0x142aa4dd0
namespace ns_init_ChangeProcessLock {
extern int ChangeProcessLock_uiLockCount;

void init_ChangeProcessLock()
{
    ChangeProcessLock_uiLockCount = 0;
}
}   // namespace ns_init_ChangeProcessLock

// @f4 0x142aa4de0
namespace ns_init_DEG_15_Actor {
extern float DEG_1_Actor;
extern float real_41700000;
extern float DEG_15_Actor;

void init_DEG_15_Actor()
{
	DEG_15_Actor = real_41700000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_15_Actor

// @f4 0x142aa4e00
namespace ns_init_DEG_180_Actor {
extern float DEG_1_Actor;
extern float real_43340000;
extern float DEG_180_Actor;

void init_DEG_180_Actor()
{
	DEG_180_Actor = real_43340000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_180_Actor

// @f4 0x142aa4e20
namespace ns_init_DEG_1_Actor {
extern float DEG_TO_RAD_Actor;
extern float DEG_1_Actor;

void init_DEG_1_Actor()
{
    DEG_1_Actor = DEG_TO_RAD_Actor;
}
}   // namespace ns_init_DEG_1_Actor

// @f4 0x142aa4e40
namespace ns_init_DEG_360_Actor {
extern float DEG_1_Actor;
extern float real_43b40000;
extern float DEG_360_Actor;

void init_DEG_360_Actor()
{
	DEG_360_Actor = real_43b40000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_360_Actor

// @f4 0x142aa4e60
namespace ns_init_DEG_45_Actor {
extern float DEG_1_Actor;
extern float real_42340000;
extern float DEG_45_Actor;

void init_DEG_45_Actor()
{
	DEG_45_Actor = real_42340000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_45_Actor

// @f4 0x142aa4e80
namespace ns_init_DEG_5_Actor {
extern float DEG_1_Actor;
extern float real_40a00000;
extern float DEG_5_Actor;

void init_DEG_5_Actor()
{
	DEG_5_Actor = real_40a00000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_5_Actor

// @f4 0x142aa4ea0
namespace ns_init_DEG_90_Actor {
extern float DEG_1_Actor;
extern float real_42b40000;
extern float DEG_90_Actor;

void init_DEG_90_Actor()
{
	DEG_90_Actor = real_42b40000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_90_Actor

// @f4 0x142aa4ec0
namespace ns_init_DefaultMovementParametersS {
extern float DefaultRotationSpeedMultS_Actor;
extern float DefaultRotationSpeedMultS_y_Actor;
extern float DefaultRotationSpeedMultS_z_Actor;
extern float DefaultMovementParametersS_MaxRotationSpeedMult_x_Actor;
extern float DefaultMovementParametersS_MaxRotationSpeedMult_y_Actor;
extern float DefaultMovementParametersS_MaxRotationSpeedMult_z_Actor;

void atexit_atonexit(void (*callback)());
void atexit_DefaultMovementParametersS();

void init_DefaultMovementParametersS()
{
    DefaultMovementParametersS_MaxRotationSpeedMult_x_Actor = DefaultRotationSpeedMultS_Actor;
    DefaultMovementParametersS_MaxRotationSpeedMult_y_Actor = DefaultRotationSpeedMultS_y_Actor;
    DefaultMovementParametersS_MaxRotationSpeedMult_z_Actor = DefaultRotationSpeedMultS_z_Actor;
    atexit_atonexit(atexit_DefaultMovementParametersS);
}
}   // namespace ns_init_DefaultMovementParametersS

// @f4 0x142aa4f00
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Actor {
extern unsigned char EmptyIdentifierSC_Actor[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Actor()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_Actor, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Actor

// @f4 0x142aa4f10
namespace ns_init_FXPickBoneBaseName {
class BSFixedString;

extern BSFixedString FXPickBoneBaseName;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FXPickBoneBaseName();

// src: The initializer's string literal supplies the name.
void InitializeFXPickNodeFixedString()
{
    BSFixedString_ctor_char(&FXPickBoneBaseName, "FXPickNode");
    atexit_atonexit(atexit_FXPickBoneBaseName);
}
}   // namespace ns_init_FXPickBoneBaseName

// @f4 0x142aa4f40
namespace ns_init_FXPickBoneVariableName {
class BSFixedString;

extern BSFixedString FXPickBoneVariableName;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FXPickBoneVariableName();

// src: The initializer's string literal supplies the name.
void InitializeFXPickNodeBlendFixedString()
{
    BSFixedString_ctor_char(&FXPickBoneVariableName, "FXPickNodeBlend");
    atexit_atonexit(atexit_FXPickBoneVariableName);
}
}   // namespace ns_init_FXPickBoneVariableName

// @f4 0x142aa4f70
namespace ns_init_FXPickBoneVariableType {
class BSFixedString;

extern BSFixedString FXPickBoneVariableType;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FXPickBoneVariableType();

// src: The initializer's string literal supplies the name.
void InitializeFXPickNodeBlendWaterFixedString()
{
    BSFixedString_ctor_char(&FXPickBoneVariableType, "FXPickNodeBlendWater");
    atexit_atonexit(atexit_FXPickBoneVariableType);
}
}   // namespace ns_init_FXPickBoneVariableType

// @f4 0x142aa4fa0
namespace ns_init_FXPickEndBaseName {
class BSFixedString;

extern BSFixedString FXPickEndBaseName;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FXPickEndBaseName();

// src: The initializer's string literal supplies the name.
void InitializeFXPickEndNodeFixedString()
{
    BSFixedString_ctor_char(&FXPickEndBaseName, "FXPickEndNode");
    atexit_atonexit(atexit_FXPickEndBaseName);
}
}   // namespace ns_init_FXPickEndBaseName

// @f4 0x142aa4fd0
namespace ns_init_GetUpDownwardVelocity {
extern __m128 xmm_00000000bf8000000000000000000000;
extern __m128 GetUpDownwardVelocity;

// src: REASONED; Copies the static scalar value.
void init_GetUpDownwardVelocity() {
    GetUpDownwardVelocity = xmm_00000000bf8000000000000000000000;
}
}   // namespace ns_init_GetUpDownwardVelocity

// @f4 0x142aa4fe0
namespace ns_init_ManualGraphChange {
class BSFixedString;

extern BSFixedString ManualGraphChange_Actor;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_ManualGraphChange();

// src: The initializer's string literal supplies the name.
void InitializeBManualGraphChangeFixedString()
{
    BSFixedString_ctor_char(&ManualGraphChange_Actor, "bManualGraphChange");
    atexit_atonexit(atexit_ManualGraphChange);
}
}   // namespace ns_init_ManualGraphChange

// @f4 0x142aa5010
namespace ns_init_MinDynamicMotionLinVel {
extern __m128 xmm_000000003f0000000000000000000000;
extern __m128 MinDynamicMotionLinVel;

// src: REASONED; Copies the static scalar value.
void init_MinDynamicMotionLinVel() {
    MinDynamicMotionLinVel = xmm_000000003f0000000000000000000000;
}
}   // namespace ns_init_MinDynamicMotionLinVel

// @f4 0x142aa5020
namespace ns_init_bActorSelfShadowing {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bActorSelfShadowing_2;   // INISetting "bActorSelfShadowing:Display"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bActorSelfShadowing();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bActorSelfShadowing:Display": registers it with the INISettingCollection.
// src: STRING "bActorSelfShadowing:Display" (the key of the setting at bActorSelfShadowing_2)
void InitINISetting_bActorSelfShadowing_Display()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bActorSelfShadowing_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bActorSelfShadowing);
}
}   // namespace ns_init_bActorSelfShadowing

// @f4 0x142aa5080
namespace ns_init_bAllowGraphDrivenS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bAllowGraphDrivenS;   // INISetting "bAllowGraphDriven:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bAllowGraphDrivenS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAllowGraphDriven:Animation": registers it with the INISettingCollection.
// src: STRING "bAllowGraphDriven:Animation" (the key of the setting at bAllowGraphDrivenS)
void InitINISetting_bAllowGraphDriven_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bAllowGraphDrivenS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bAllowGraphDrivenS);
}
}   // namespace ns_init_bAllowGraphDrivenS

// @f4 0x142aa50e0
namespace ns_init_bAnimInterpEnableS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bAnimInterpEnableS;   // INISetting "bAnimInterpEnable:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bAnimInterpEnableS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAnimInterpEnable:Animation": registers it with the INISettingCollection.
// src: STRING "bAnimInterpEnable:Animation" (the key of the setting at bAnimInterpEnableS)
void InitINISetting_bAnimInterpEnable_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bAnimInterpEnableS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bAnimInterpEnableS);
}
}   // namespace ns_init_bAnimInterpEnableS

// @f4 0x142aa5140
namespace ns_init_bAssertOnBadMovementAngleFromGraph {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bAssertOnBadMovementAngleFromGraph;   // INISetting "bAssertOnBadMovementAngle:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bAssertOnBadMovementAngleFromGraph();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAssertOnBadMovementAngle:Animation": registers it with the INISettingCollection.
// src: STRING "bAssertOnBadMovementAngle:Animation" (the key of the setting at bAssertOnBadMovementAngleFromGraph)
void InitINISetting_bAssertOnBadMovementAngle_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bAssertOnBadMovementAngleFromGraph);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bAssertOnBadMovementAngleFromGraph);
}
}   // namespace ns_init_bAssertOnBadMovementAngleFromGraph

// @f4 0x142aa53e0
namespace ns_init_bDismemberRedressLimb {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDismemberRedressLimb_2;   // INISetting "bDismemberRedressLimb:GamePlay"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDismemberRedressLimb();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDismemberRedressLimb:GamePlay": registers it with the INISettingCollection.
// src: STRING "bDismemberRedressLimb:GamePlay" (the key of the setting at bDismemberRedressLimb_2)
void InitINISetting_bDismemberRedressLimb_GamePlay()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDismemberRedressLimb_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bDismemberRedressLimb);
}
}   // namespace ns_init_bDismemberRedressLimb

// @f4 0x142aa5440
namespace ns_init_bFeedbackToGraphFromCharacterControllerS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bFeedbackToGraphFromCharacterControllerS;   // INISetting "bFeedbackToGraphFromCharacterController:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bFeedbackToGraphFromCharacterControllerS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFeedbackToGraphFromCharacterController:Animation": registers it with the INISettingCollection.
// src: STRING "bFeedbackToGraphFromCharacterController:Animation" (the key of the setting at bFeedbackToGraphFromCharacterControllerS)
void InitINISetting_bFeedbackToGraphFromCharacterController_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bFeedbackToGraphFromCharacterControllerS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bFeedbackToGraphFromCharacterControllerS);
}
}   // namespace ns_init_bFeedbackToGraphFromCharacterControllerS

// @f4 0x142aa54a0
namespace ns_init_bForceJumpingFromGraph {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bForceJumpingFromGraph_2;   // INISetting "bForceJumpingFromGraph:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bForceJumpingFromGraph();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceJumpingFromGraph:HAVOK": registers it with the INISettingCollection.
// src: STRING "bForceJumpingFromGraph:HAVOK" (the key of the setting at bForceJumpingFromGraph_2)
void InitINISetting_bForceJumpingFromGraph_HAVOK()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bForceJumpingFromGraph_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bForceJumpingFromGraph);
}
}   // namespace ns_init_bForceJumpingFromGraph

// @f4 0x142aa5500
namespace ns_init_bHumanoidFootIKEnableS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bHumanoidFootIKEnableS;   // INISetting "bHumanoidFootIKEnable:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bHumanoidFootIKEnableS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHumanoidFootIKEnable:Animation": registers it with the INISettingCollection.
// src: STRING "bHumanoidFootIKEnable:Animation" (the key of the setting at bHumanoidFootIKEnableS)
void InitINISetting_bHumanoidFootIKEnable_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bHumanoidFootIKEnableS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bHumanoidFootIKEnableS);
}
}   // namespace ns_init_bHumanoidFootIKEnableS

// @f4 0x142aa56e0
namespace ns_init_bUseAnimationBoneLOD {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseAnimationBoneLOD_2;   // INISetting "bUseAnimationBoneLOD:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseAnimationBoneLOD();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseAnimationBoneLOD:Animation": registers it with the INISettingCollection.
// src: STRING "bUseAnimationBoneLOD:Animation" (the key of the setting at bUseAnimationBoneLOD_2)
void InitINISetting_bUseAnimationBoneLOD_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseAnimationBoneLOD_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bUseAnimationBoneLOD);
}
}   // namespace ns_init_bUseAnimationBoneLOD

// @f4 0x142aa5860
namespace ns_init_NavMeshMovement_bUseNavMeshForMovement {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting NavMeshMovement_bUseNavMeshForMovement;   // INISetting "bUseNavMeshForMovement:Actor"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_NavMeshMovement_bUseNavMeshForMovement();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseNavMeshForMovement:Actor": registers it with the INISettingCollection.
// src: STRING "bUseNavMeshForMovement:Actor" (the key of the setting at NavMeshMovement_bUseNavMeshForMovement)
void InitINISetting_bUseNavMeshForMovement_Actor()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&NavMeshMovement_bUseNavMeshForMovement);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_NavMeshMovement_bUseNavMeshForMovement);
}
}   // namespace ns_init_NavMeshMovement_bUseNavMeshForMovement

// @f4 0x142aa59e0
namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor {
extern float fHk2BSScaleSC_Actor;
extern float fBS2HkScaleSC_Actor;

float init_bhkConvert_fBS2HkScaleSC_Actor()
{
    fBS2HkScaleSC_Actor = 1.0f / fHk2BSScaleSC_Actor;
    return 1.0f / fHk2BSScaleSC_Actor;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor

// @f4 0x142aa5a70
namespace ns_init_fDirectionToAngleSC {
extern float DEG_90_Actor;
extern float DEG_180_Actor;
extern float fDirectionToAngleSC;
extern float fDirectionToAngleSC_1;
extern float fDirectionToAngleSC_3;

void init_fDirectionToAngleSC()
{
    fDirectionToAngleSC = DEG_90_Actor;
    fDirectionToAngleSC_1 = -DEG_90_Actor;
    fDirectionToAngleSC_3 = DEG_180_Actor;
}
}   // namespace ns_init_fDirectionToAngleSC

// @f4 0x142aa5f00
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor {
extern float DEG_15_Actor;
extern float fMaxAngleToConsiderForwardC_Actor;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor()
{
    fMaxAngleToConsiderForwardC_Actor = DEG_15_Actor;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor

// @f4 0x142aa5f20
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor {
extern float DEG_15_Actor;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor = DEG_15_Actor;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor
