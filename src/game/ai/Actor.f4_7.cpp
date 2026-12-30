// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSTSingletonImplicit.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSEquipSlot.h"
#include "types/BipedAnim.h"

// @f4 0x140dba280
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Actor_ConstructorInitialize {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t etMemContextS;

struct AutoMemContext {
    uint32_t oldCtx;
    AutoMemContext(uint32_t ctx) : oldCtx(etMemContextS) {
        etMemContextS = ctx;
    }
    ~AutoMemContext() {
        etMemContextS = oldCtx;
    }
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float fUpdateDelaySecondsMin_uValue_str;
extern float fUpdateDelaySecondsMax_uValue_str;
extern NiPoint3 NiPoint3_ZERO;

namespace BSRandom {
    float Float(float afMin, float afMax);
}

class ActorValueInfo;
class ActorValue {
public:
    uint8_t pad00[0xa8];
    ActorValueInfo* pSomeAV;
};


class ActorValueStorage {
public:
    void RemoveBaseActorValue(const ActorValueInfo& arAV);
    uint8_t pad[0x38];
};

class AIProcess {
public:
    AIProcess();
    void StartMountDismountTimer();
    void ClearMountDismountTimer();
    uint8_t pad00[0xdf];
    uint8_t ucProcessLevel;
    uint8_t padE0[0xe8 - 0xe0];
};

template <int N1, int N2>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT {
public:
    explicit BSPointerHandle(uint32_t h = 0) { this->handle = h; }
    BSPointerHandle(const BSPointerHandle& o) { this->handle = o.handle; }
};

enum PROCESS_TYPE {
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};

class Actor;
class ProcessLists {
public:
    void AddActorToTempChangeList(Actor* apActor);
    void AddReference(BSPointerHandle<Actor> aHandle, PROCESS_TYPE aeType);
};

extern BSPointerHandle<Actor> BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Actor* apActor);

struct GlobalFlagObj1 {
    uint8_t pad[0x1010];
    bool bFlag1010;
};
extern GlobalFlagObj1* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct GlobalFlagObj2 {
    uint8_t pad[0x360];
    uint32_t uiFlags360;
    bool IsFlagBit1Set() const { return (uiFlags360 & 2) != 0; }
};
extern GlobalFlagObj2* pSaveLoadGame;

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

struct AITimeStamp {
    float fTimeStamp;
    AITimeStamp() {}
    explicit AITimeStamp(float f) : fTimeStamp(f) {}
};

class ActorVtable {
public:
    virtual void v0();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70();
    virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80();
    virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85();
    virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90();
    virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100();
    virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105();
    virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110();
    virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120();
    virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125();
    virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130();
    virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139(); virtual void v140();
    virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144(); virtual void v145();
    virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149(); virtual void v150();
    virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159(); virtual void v160();
    virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165();
    virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169(); virtual void v170();
    virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175();
    virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179(); virtual void v180();
    virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184(); virtual void v185();
    virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189(); virtual void v190();
    virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195();
    virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199(); virtual void v200();
    virtual void v201(); virtual void v202(); virtual void v203(); virtual void v204(); virtual void v205();
    virtual void v206(); virtual void v207(); virtual void v208(); virtual void v209(); virtual void v210();
    virtual void v211(); virtual void v212(); virtual void v213(); virtual void v214(); virtual void v215();
    virtual void v216(); virtual void v217(); virtual void v218(); virtual void v219(); virtual void v220();
    virtual void v221(); virtual void v222(); virtual void v223(); virtual void v224(); virtual void v225();
    virtual void v226(); virtual void v227(); virtual void v228(); virtual void v229(); virtual void v230();
    virtual void v231(); virtual void v232(); virtual void v233(); virtual void v234(); virtual void v235();
    virtual void v236(); virtual void v237(); virtual void v238(); virtual void v239(); virtual void v240();
    virtual void v241(); virtual void v242(); virtual void v243(); virtual void v244(); virtual void v245();
    virtual void v246(); virtual void v247(); virtual void v248(); virtual void v249(); virtual void v250();
    virtual void v251(); virtual void v252(); virtual void v253(); virtual void v254(); virtual void v255();
    virtual void v256(); virtual void v257(); virtual void v258(); virtual void v259(); virtual void v260();
    virtual void v261(); virtual void v262(); virtual void v263(); virtual void v264(); virtual void v265();
    virtual void v266(); virtual void v267(); virtual void v268(); virtual void v269(); virtual void v270();
    virtual void v271(); virtual void v272(); virtual void v273();
    virtual void vfunc_274(bool abFlag);
    virtual void v275(); virtual void v276(); virtual void v277(); virtual void v278(); virtual void v279();
    virtual void v280(); virtual void v281(); virtual void v282(); virtual void v283(); virtual void v284();
    virtual void v285(); virtual void v286(); virtual void v287(); virtual void v288(); virtual void v289();
    virtual void v290(); virtual void v291(); virtual void v292(); virtual void v293(); virtual void v294();
    virtual void v295(); virtual void v296(); virtual void v297(); virtual void v298(); virtual void v299();
    virtual void v300(); virtual void v301();
    virtual void CreateActorMover();
};

class TESForm;
class BGSLocation;
class ActorMover;
class BGSKeyword;
class TESPackage;
class CombatController;
class TESFaction;
class BGSDialogueBranch;
class CastPowerItem;
class TESRace;
class Perks;
class Actor : public ActorVtable {
public:
    void SetProcessMe(bool abProcessMe, bool abFlag);
    BSPointerHandle<Actor> CreateRefHandle() {
        if ((uiRefCount & 0x3ff) == 0) {
            return BSPointerHandle<Actor>(BSUntypedPointerHandle_21_5_hNull);
        }
        return BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(this);
    }
    int GetProcessLevel() const {
        return pCurrentProcess ? static_cast<int>(pCurrentProcess->ucProcessLevel) : -1;
    }
    void SetMountDismount(bool abVal) {
        if (abVal) actorFlags.uiFlags |= 8u;
        else actorFlags.uiFlags &= ~8u;
        if (GetProcessLevel() <= 1 && GetProcessLevel() >= 0) {
            if (abVal) pCurrentProcess->StartMountDismountTimer();
            else pCurrentProcess->ClearMountDismountTimer();
        }
    }

protected:
    void ConstructorInitialize(bool abAddToProcessLists);

public:
    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;                 // 0x010
    uint8_t pad14[0x1a - 0x14];
    uint8_t cFormType;                   // 0x01a
    uint8_t pad1B[0x28 - 0x1b];
    uint32_t uiRefCount;                 // 0x028
    uint8_t pad2C[0x130 - 0x2c];
    struct ActorStateData {
        uint32_t state1;
        uint32_t state2;
        void SetAllowFlying(bool b) { if (b) state2 |= 0x100; else state2 &= ~0x100; }
    } actorState;
    uint8_t pad138[0x2d0 - 0x138];
    struct NiTFlags {
        uint32_t m_uFlags;
        void ClearAll() { m_uFlags = 0; }
        void SetFlags(uint32_t f) { m_uFlags |= f; }
    } m_uFlags;
    float fUpdateTargetTimer;            // 0x2d4
    NiPoint3 EditorLocCoord;             // 0x2d8
    NiPoint3 EditorLocRot;               // 0x2e4
    TESForm* pEditorLocForm;                // 0x2f0
    BGSLocation* pEditorLocation;               // 0x2f8
    AIProcess* pCurrentProcess;          // 0x300
    ActorMover* pActorMover;                   // 0x308
    BGSKeyword* pSpeakingAnimArchType;         // 0x310
    uint8_t pad318[0x320 - 0x318];
    TESPackage* pInitialPackage;               // 0x320
    CombatController* pCombatController;             // 0x328
    TESFaction* pVendorFaction;                // 0x330
    ActorValueStorage AVStorage;         // 0x338
    BGSDialogueBranch* pExclusiveBranch;              // 0x370
    uint32_t eCriticalStage;             // 0x378
    uint32_t hDialogueItemTarget;        // 0x37c
    uint8_t pad380[0x384 - 0x380];
    uint32_t hMyKiller;                  // 0x384
    float fCheckMyDeadBodyTimer;         // 0x388
    float fVoiceTimer;                   // 0x38c
    float fVoiceLengthTotal;             // 0x390
    float fUnderWaterTimer;              // 0x394
    uint8_t pad398[0x39c - 0x398];
    int32_t iActionValue;                // 0x39c
    float fTimeronAction;                // 0x3a0
    AITimeStamp fCalculateVendorFactionTimer; // 0x3a4
    uint32_t iIntimidateBribeDayStamp;   // 0x3a8
    float fEquippedWeight;               // 0x3ac
    uint8_t pad3B0[0x3c8 - 0x3b0];
    void* pMagicCastersA[4];             // 0x3c8
    void* pSelectedSpell[4];             // 0x3e8
    CastPowerItem* pCastPowerItems;               // 0x408
    TESForm* pSelectedPower;                // 0x410
    TESRace* pRace;                         // 0x418
    Perks* pPerks;                        // 0x420
    uint8_t pad428[0x43c - 0x428];
    struct ActorFlags {
        uint32_t uiFlags;
        uint32_t uiMoreFlags;
        void Clear() { uiFlags = 0; uiMoreFlags = 0; }
        void InitFlags() { uiFlags = (uiFlags & ~3u) | 0x104u; }
        void SetBit3(bool b) { if (b) uiFlags |= 8u; else uiFlags &= ~8u; }
    } actorFlags;
    uint8_t pad444[0x474 - 0x444];
    float fLastUpdate;                   // 0x474
    uint32_t iLastSeenTime;              // 0x478
    float fArmorRating;                  // 0x47c
    float fArmorBaseFactorSum;           // 0x480
    uint32_t nVisFlags : 4;              // 0x484
    bool bRaceSwitchPending : 1;         // 0x488
    int8_t cSoundCallBackSet;            // 0x489
};

// src: PC_PDB_2019 0x140dba280
void Actor::ConstructorInitialize(bool abAddToProcessLists) {
    AutoMemContext memCtx(0x65);
    iFormFlags |= 0x200000;
    pActorMover = 0;
    pCurrentProcess = 0;
    pCastPowerItems = 0;
    cFormType = 0x41;
    pRace = 0;
    fEquippedWeight = -1.0f;
    fLastUpdate = -1.0f;
    iLastSeenTime = 0;
    eCriticalStage = 0;
    m_uFlags.ClearAll();
    actorFlags.Clear();
    SetProcessMe(true, false);
    m_uFlags.SetFlags(0x10602180);
    vfunc_274(true);
    m_uFlags.SetFlags(0x20000000);
    actorState.SetAllowFlying(true);
    actorFlags.InitFlags();
    hMyKiller = BSUntypedPointerHandle_21_5_hNull;
    fUpdateTargetTimer = BSRandom::Float(fUpdateDelaySecondsMin_uValue_str, fUpdateDelaySecondsMax_uValue_str);
    nVisFlags = 0;
    pEditorLocation = 0;
    pEditorLocForm = 0;
    EditorLocCoord = NiPoint3_ZERO;
    EditorLocRot = NiPoint3_ZERO;
    fCheckMyDeadBodyTimer = 0.0f;
    CreateActorMover();
    fArmorRating = -1.0f;
    fArmorBaseFactorSum = -1.0f;
    AVStorage.RemoveBaseActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().pSomeAV);
    iActionValue = 0;
    fTimeronAction = 0.0f;
    pSpeakingAnimArchType = 0;
    pInitialPackage = 0;
    pCurrentProcess = 0;
    hDialogueItemTarget = 0;
    cSoundCallBackSet = -1;
    fVoiceTimer = -1.0f;
    fVoiceLengthTotal = -1.0f;
    pCombatController = 0;
    AIProcess* pProc = static_cast<AIProcess*>(MemoryManager::Instance().Allocate(sizeof(AIProcess), 0, false));
    pCurrentProcess = pProc ? new (pProc) AIProcess() : 0;
    if (abAddToProcessLists) {
        if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->bFlag1010 && !pSaveLoadGame->IsFlagBit1Set()) {
            BSTSingletonSDMBase_pinstanceS_ProcessLists->AddActorToTempChangeList(this);
        } else {
            BSTSingletonSDMBase_pinstanceS_ProcessLists->AddReference(CreateRefHandle(), PROCESS_TYPE_LOW);
        }
    }
    for (int i = 0; i < 4; ++i) {
        pMagicCastersA[i] = 0;
    }
    for (int i = 0; i < 4; ++i) {
        pSelectedSpell[i] = 0;
    }
    bRaceSwitchPending = false;
    fCalculateVendorFactionTimer = AITimeStamp(-3.402823466e+38f);
    pSelectedPower = 0;
    pExclusiveBranch = 0;
    pVendorFaction = 0;
    iIntimidateBribeDayStamp = 0x7fffffff;
    fUnderWaterTimer = 0.0f;
    SetMountDismount(false);
    pPerks = 0;
}
}   // namespace ns_Actor_ConstructorInitialize
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140dc74e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Actor_lambda_31ff2ca6_operator_call {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class HandleManager;
class ExtraDataList;
class TESBoundObject;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject) {
            T* pOld = m_pObject;
            T* pNew = arOther.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>; copied through a temporary, as in the game)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;
};

template <class T, class Manager> class BSPointerHandleManagerInterface;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}

    // src: reasoned name (the object the handle stands for, or null)
    NiPointer<T> get() const
    {
        NiPointer<T> spObject;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spObject);
        return spObject;
    }
};

struct HandleEntry
{
    unsigned int iBits;             // 00
    BSHandleRefObject* pObject;     // 08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // 0x14000ac90 for TESObjectREFR: kept out of line
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject)
    {
        unsigned int iBits = arHandle.iBits;
        if (iBits) {
            unsigned int iIndex = iBits & 0x1fffff;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3e00000) != (iBits & 0x3e00000) ||
                (arspObject->m_uiRefCount >> 11) != iIndex)
                arspObject = 0;
        } else {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* pSourceFiles;                 // 08
    unsigned int iFormFlags;            // 10
    unsigned int iFormID;               // 14
    unsigned short sInGameFormFlags;    // 18
    unsigned char cFormType;            // 1a
};

// src: reasoned layout (the weapon type byte at 2cf: 10 grenade, 11 mine)
class TESObjectWEAP : public TESForm
{
public:
    unsigned char pad020[0x2cf - 0x20];
    unsigned char eWeaponType;          // 2cf
};


// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data)
class TBO_InstanceData;
class BGSObjectInstance
{
public:
    TESForm* pObject;                   // 00
    TBO_InstanceData* spInstanceData;               // 08
};

// src: PC_PDB_2019 (EquippedItem)
class EquippedItemData;
class EquippedItem
{
public:
    BGSObjectInstance item;             // 00
    const BGSEquipSlot* pEquipSlot;     // 10
    BGSEquipIndex equipIndex;           // 18
    EquippedItemData* spData;                       // 20
};

class NiAVObject : public NiRefObject
{
};


// src: Gamebryo NiTArray layout (vtable, m_pBase, m_usMaxSize, m_usSize, m_usESize, m_usGrowBy)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                         // 08
    unsigned short m_usMaxSize;         // 10
    unsigned short m_usSize;            // 12
    unsigned short m_usESize;           // 14
    unsigned short m_usGrowBy;          // 16
};

// src: reasoned layout (world rotation at 70, world translation at a0, the children at 120)
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

    unsigned char pad010[0x70 - 0x10];
    NiMatrix3 kWorldRotate;             // 70
    NiPoint3 kWorldTranslate;           // a0
    unsigned char pad0ac[0x120 - 0xac];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;     // 120
};

class Actor;

class AIProcess
{
public:
    NiNode* GetWeaponBone(const Actor& arActor, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped,
                          BGSEquipIndex aEquipIndex);                                                 // 0x140e70ef0
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void SetDroppedItemData(TESObjectREFR* apDropper, TESObjectREFR* apDropped);              // 0x140482d70
    void DropAddOn3DReplacement(NiAVObject* apAddOn3D);                                             // 0x140401970

    virtual void UnresolvedSlot1();
    virtual void UnresolvedSlot2();
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual void UnresolvedSlot5();
    virtual void UnresolvedSlot6();
    virtual void UnresolvedSlot7();
    virtual void UnresolvedSlot8();
    virtual void UnresolvedSlot9();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UnresolvedSlot20();
    virtual void UnresolvedSlot21();
    virtual void UnresolvedSlot22();
    virtual void UnresolvedSlot23();
    virtual void UnresolvedSlot24();
    virtual void UnresolvedSlot25();
    virtual void UnresolvedSlot26();
    virtual void UnresolvedSlot27();
    virtual void UnresolvedSlot28();
    virtual void UnresolvedSlot29();
    virtual void UnresolvedSlot30();
    virtual void UnresolvedSlot31();
    virtual void UnresolvedSlot32();
    virtual void UnresolvedSlot33();
    virtual void UnresolvedSlot34();
    virtual void UnresolvedSlot35();
    virtual void UnresolvedSlot36();
    virtual void UnresolvedSlot37();
    virtual void UnresolvedSlot38();
    virtual void UnresolvedSlot39();
    virtual void UnresolvedSlot40();
    virtual void UnresolvedSlot41();
    virtual void UnresolvedSlot42();
    virtual void UnresolvedSlot43();
    virtual void UnresolvedSlot44();
    virtual void UnresolvedSlot45();
    virtual void UnresolvedSlot46();
    virtual void UnresolvedSlot47();
    virtual void UnresolvedSlot48();
    virtual void UnresolvedSlot49();
    virtual void UnresolvedSlot50();
    virtual void UnresolvedSlot51();
    virtual void UnresolvedSlot52();
    virtual void UnresolvedSlot53();
    virtual void UnresolvedSlot54();
    virtual void UnresolvedSlot55();
    virtual void UnresolvedSlot56();
    virtual void UnresolvedSlot57();
    virtual void UnresolvedSlot58();
    virtual void UnresolvedSlot59();
    virtual void UnresolvedSlot60();
    virtual void UnresolvedSlot61();
    virtual void UnresolvedSlot62();
    virtual void UnresolvedSlot63();
    virtual void UnresolvedSlot64();
    virtual void UnresolvedSlot65();
    virtual void UnresolvedSlot66();
    virtual void UnresolvedSlot67();
    virtual void UnresolvedSlot68();
    virtual void UnresolvedSlot69();
    virtual void UnresolvedSlot70();
    virtual void UnresolvedSlot71();
    virtual void UnresolvedSlot72();
    virtual void UnresolvedSlot73();
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual void UnresolvedSlot90();
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual void UnresolvedSlot140();
    virtual void UnresolvedSlot141();
    virtual void UnresolvedSlot142();
    virtual void UnresolvedSlot143();
    virtual void UnresolvedSlot144();
    virtual void UnresolvedSlot145();
    virtual void UnresolvedSlot146();
    virtual void UnresolvedSlot147();
    virtual void UnresolvedSlot148();
    virtual void UnresolvedSlot149();
    virtual void UnresolvedSlot150();
    virtual void UnresolvedSlot151();
    virtual void UnresolvedSlot152();
    virtual void UnresolvedSlot153();
    virtual void UnresolvedSlot154();
    virtual void UnresolvedSlot155();
    virtual void UnresolvedSlot156();
    virtual void UnresolvedSlot157();
    virtual void UnresolvedSlot158();
    virtual void UnresolvedSlot159();
    virtual void UnresolvedSlot160();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;   // slot 161 (+0x508), reasoned name
    virtual void UnresolvedSlot162();
    virtual void UnresolvedSlot163();
    virtual void UnresolvedSlot164();
    virtual void UnresolvedSlot165();
    virtual void UnresolvedSlot166();
    virtual void UnresolvedSlot167();
    virtual void UnresolvedSlot168();
    virtual void UnresolvedSlot169();
    virtual void UnresolvedSlot170();
    virtual void UnresolvedSlot171();
    virtual void UnresolvedSlot172();
    virtual void UnresolvedSlot173();
    virtual void UnresolvedSlot174();
    virtual void UnresolvedSlot175();
    virtual void UnresolvedSlot176();
    virtual void UnresolvedSlot177();
    virtual void UnresolvedSlot178();
    virtual void UnresolvedSlot179();
    virtual void UnresolvedSlot180();
    virtual void UnresolvedSlot181();
    virtual void UnresolvedSlot182();
    virtual void UnresolvedSlot183();
    virtual void UnresolvedSlot184();
    virtual void UnresolvedSlot185();
    virtual void UnresolvedSlot186();
    virtual void UnresolvedSlot187();
    virtual void UnresolvedSlot188();
    virtual void UnresolvedSlot189();
    virtual void UnresolvedSlot190();
    virtual void UnresolvedSlot191();
    virtual void UnresolvedSlot192();
    virtual void UnresolvedSlot193();
    virtual void UnresolvedSlot194();
    virtual void UnresolvedSlot195();
    virtual void UnresolvedSlot196();
    virtual void UnresolvedSlot197();
    virtual void UnresolvedSlot198();
    virtual void UnresolvedSlot199();
    virtual void UnresolvedSlot200();
    virtual void UnresolvedSlot201();
    virtual void UnresolvedSlot202();
    virtual void UnresolvedSlot203();
    virtual void UnresolvedSlot204();
    virtual void UnresolvedSlot205();
    virtual void UnresolvedSlot206();
    virtual void UnresolvedSlot207();
    virtual void UnresolvedSlot208();
    virtual void UnresolvedSlot209();
    virtual void UnresolvedSlot210();
    virtual void UnresolvedSlot211();
    virtual void UnresolvedSlot212();
    virtual void UnresolvedSlot213();
    virtual void UnresolvedSlot214();
    virtual void UnresolvedSlot215();
    virtual void UnresolvedSlot216();
    virtual void UnresolvedSlot217();
    virtual void UnresolvedSlot218();
    virtual void UnresolvedSlot219();
    virtual void UnresolvedSlot220();
    virtual void UnresolvedSlot221();
    virtual void UnresolvedSlot222();
    virtual void UnresolvedSlot223();
    virtual void UnresolvedSlot224();
    virtual void UnresolvedSlot225();
    virtual void UnresolvedSlot226();
    virtual void UnresolvedSlot227();
    virtual void UnresolvedSlot228();
    virtual void UnresolvedSlot229();
    virtual void UnresolvedSlot230();
    virtual void UnresolvedSlot231();
    virtual void UnresolvedSlot232();
    virtual void UnresolvedSlot233();
    virtual void UnresolvedSlot234();
    virtual BSPointerHandle<TESObjectREFR> DropObject(const BGSObjectInstance& arObject, ExtraDataList* apExtra, int aiCount,
                                                      const NiPoint3* apLocation, const NiPoint3* apRotation);   // slot 235 (+0x758), reasoned name

    unsigned char pad030[0xd0 - 0x30];
    NiPoint3 kLocation;                 // d0
    unsigned char pad0dc[0xe0 - 0xdc];
};

// src: RTTI (Actor; its process at 300)
class Actor : public TESObjectREFR
{
public:
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;                                         // 0x140e00b50

    unsigned char pad0e0[0x300 - 0xe0];
    AIProcess* pCurrentProcess;         // 300
};

extern const NiPoint3 NiPoint3_ZERO;    // NiPoint3::ZERO

// src: the closure of the lambda in Actor.cpp that drops each equipped weapon (captures the actor and a dropped flag)
struct lambda_31ff2ca609117dfbcd029adba8696161
{
    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem) const;

    Actor* pThis;
    bool& rbDropped;
};

// src: PC_PDB_2019 0x140dc74e0
BSContainer::ForEachResult lambda_31ff2ca609117dfbcd029adba8696161::operator()(const EquippedItem& arEquippedItem) const
{
    if (arEquippedItem.item.pObject->cFormType == 0x2b) {
        const TESObjectWEAP* pWeapon = static_cast<const TESObjectWEAP*>(arEquippedItem.item.pObject);
        if ((pWeapon->eWeaponType != 10 && pWeapon->eWeaponType != 11) || pThis->IsStartingAttack(arEquippedItem.equipIndex)) {
            // Q14: the index is read into a local before the biped call (the game loads it there; written in the
            // argument list it is read after the call)
            const BGSEquipIndex equipIndex = arEquippedItem.equipIndex;
            NiNode* pBone = pThis->pCurrentProcess->GetWeaponBone(*pThis, pThis->GetBiped(false), equipIndex);
            NiPoint3 point(pBone ? pBone->kWorldTranslate : pThis->kLocation);
            NiPoint3 rotate(NiPoint3_ZERO);
            NiPointer<NiAVObject> spAddOn3D;
            if (pBone) {
                pBone->kWorldRotate.ToEulerAnglesXYZ(rotate.x, rotate.y, rotate.z);
                if (pBone->GetArrayCount() > 0)
                    spAddOn3D = pBone->GetAt(0);
            }
            NiPointer<TESObjectREFR> spdropref = pThis->DropObject(arEquippedItem.item, 0, 1, &point, &rotate).get();
            if (spdropref) {
                TESObjectREFR::SetDroppedItemData(pThis, spdropref);
                spdropref->DropAddOn3DReplacement(spAddOn3D);
                rbDropped = true;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_Actor_lambda_31ff2ca6_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
