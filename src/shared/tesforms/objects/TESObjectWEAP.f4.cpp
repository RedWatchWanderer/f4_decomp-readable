// Functions of shared/tesforms/objects/TESObjectWEAP in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x14034b360
namespace ns_TESObjectWEAP_ClearData {
extern __declspec(thread) unsigned etMemContextS_2;
class MemoryContextScope {
    unsigned previous;
public:
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
};
struct WeaponEntry {
    unsigned formID;
    WeaponEntry* next;
};
extern WeaponEntry* MeleeAttackSpeedMap_pTable;
extern WeaponEntry* MeleeAttackSpeedMap_pTerminator;
extern unsigned MeleeAttackSpeedMap_uiSize, MeleeAttackSpeedMap_uiFree;
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void TESObjectWEAP_InstanceData_Clear(void *self);
class BGSModelMaterialSwap {
public:
    virtual ~BGSModelMaterialSwap();
};
class TESObjectWEAP {
public:
    char formHeader[8];
    unsigned formFlags, formID;
    char components[0x180];
    struct InstanceData {
        void* virtuals;
        long refCount;
        char soundAndAmmo[124];
        void* pAimModel;
        void* pZoomData;
        char additionalData[160];
    } WeaponData;
    BGSModelMaterialSwap* p1stPersonModel;
    bool IsInitialized() const { return ((formFlags >> 3) & 1) != 0; }
    virtual void ClearData();
};

// src: PC_PDB_2019 0x14034b360
void TESObjectWEAP::ClearData()
{
    MemoryContextScope context(0x62);
    if (!IsInitialized()) {
        WeaponData.pAimModel = 0;
        WeaponData.pZoomData = 0;
    }
    TESObjectWEAP_InstanceData_Clear(&WeaponData);
    if (WeaponData.refCount)
        _InterlockedDecrement(&WeaponData.refCount);
    delete p1stPersonModel;
    p1stPersonModel = 0;
    unsigned key = formID;
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key, 0);
    if (MeleeAttackSpeedMap_pTable) {
        WeaponEntry* entry = &MeleeAttackSpeedMap_pTable[hash & (MeleeAttackSpeedMap_uiSize - 1)];
        if (entry->next) {
            WeaponEntry* previous = 0;
            do {
                if (entry->formID == key) {
                    WeaponEntry* next = entry->next;
                    if (next == MeleeAttackSpeedMap_pTerminator) {
                        if (previous)
                            previous->next = MeleeAttackSpeedMap_pTerminator;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++MeleeAttackSpeedMap_uiFree;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != MeleeAttackSpeedMap_pTerminator);
        }
    }
}
}   // namespace ns_TESObjectWEAP_ClearData

// @f4 0x14034e150
namespace ns_WeaponUtils_FillWeaponAnimationTimes {
// src: PC_PDB_2019 WeaponUtils::FillWeaponAnimationTimes (TESObjectWEAP.obj)
class BGSKeyword;
class TBO_InstanceData;

// src: PC_PDB_2019 (the thread's memory context, TLS offset 0x9c0)
extern __declspec(thread) uint32_t etMemContextS_2;
extern BGSKeyword* WeaponRequiresMods_pForm;

// Files this thread's allocations under one memory context for the scope.
struct MemoryContextScope {
    uint32_t uiPrevious;
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
};

// src: PC_PDB_2019 class IKeywordFormBase (slot 1 is HasKeyword)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

// src: PC_PDB_2019 class BaseFormComponent (size 0x8)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 class BGSKeywordForm (BaseFormComponent@0, IKeywordFormBase@8, size 0x20)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeyword** pKeywordsA;      // 0x10
    unsigned int uiNumKeywords;   // 0x18
    unsigned int pad_001c;        // 0x1c
};

// src: PC_PDB_2019 class TESBoundObject (size 0x68)
class TESBoundObject {
public:
    virtual ~TESBoundObject();
    uint8_t pad_008[0x68 - 0x8];
};

// src: PC_PDB_2019 TESObjectWEAP bases before BGSKeywordForm (sizes from their PDB offsets)
class TESFullName {
public:
    virtual ~TESFullName();
    uint8_t pad_008[0x10 - 0x8];
};
class BGSModelMaterialSwap {
public:
    virtual ~BGSModelMaterialSwap();
    uint8_t pad_008[0x40 - 0x8];
};
class TESIcon {
public:
    virtual ~TESIcon();
    uint8_t pad_008[0x10 - 0x8];
};
class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();
    uint8_t pad_008[0x18 - 0x8];
};
class BGSDestructibleObjectForm {
public:
    virtual ~BGSDestructibleObjectForm();
    uint8_t pad_008[0x10 - 0x8];
};
class BGSEquipType {
public:
    virtual ~BGSEquipType();
    uint8_t pad_008[0x10 - 0x8];
};
class BGSPreloadable {
public:
    virtual ~BGSPreloadable();
};
class BGSMessageIcon {
public:
    virtual ~BGSMessageIcon();
    uint8_t pad_008[0x18 - 0x8];
};
class BGSPickupPutdownSounds {
public:
    virtual ~BGSPickupPutdownSounds();
    uint8_t pad_008[0x18 - 0x8];
};
class BGSBlockBashData {
public:
    virtual ~BGSBlockBashData();
    uint8_t pad_008[0x18 - 0x8];
};
class TESDescription {
public:
    virtual ~TESDescription();
    uint8_t pad_008[0x18 - 0x8];
};
class BGSInstanceNamingRulesForm {
public:
    virtual ~BGSInstanceNamingRulesForm();
    uint8_t pad_008[0x10 - 0x8];
};

// src: PC_PDB_2019 class TESObjectWEAP (size 0x300)
class TESObjectWEAP : public TESBoundObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESIcon,
                      public TESEnchantableForm,
                      public BGSDestructibleObjectForm,
                      public BGSEquipType,
                      public BGSPreloadable,
                      public BGSMessageIcon,
                      public BGSPickupPutdownSounds,
                      public BGSBlockBashData,
                      public BGSKeywordForm,
                      public TESDescription,
                      public BGSInstanceNamingRulesForm {
public:
    // src: PC_PDB_2019 struct TESObjectWEAP::InstanceData (size 0x138)
    struct InstanceData {
        uint8_t pad_000[0xc0];
        float fAttackSeconds;   // 0xc0
        uint8_t pad_0c4[0x138 - 0xc4];
    };
    // src: PC_PDB_2019 struct TESObjectWEAP::Data (InstanceData at 0)
    struct Data : InstanceData {
    };

    void SetFireSeconds(float afVal);
    // src: PC_PDB_2019 TESObjectWEAP statics (their folded values are 0.0f)
    static const float fDefaultReloadSeconds;
    static const float fDefaultBoltChargeSeconds;

    Data WeaponData;   // 0x198
    uint8_t pad_2d0[0x300 - 0x2d0];
};

const float TESObjectWEAP::fDefaultReloadSeconds = 0.0f;
const float TESObjectWEAP::fDefaultBoltChargeSeconds = 0.0f;

// src: PC_PDB_2019 SetRangedData insts. 0x140357990 (reload) and 0x140357150 (bolt charge),
// both called with a captureless lambda, the embedded InstanceData, the default value and the value.
struct lambda_e6c73420463155b926f030f436fcfccb {
};
struct lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b {
};
void SetRangedData_lambda_e6c73420_float(const lambda_e6c73420463155b926f030f436fcfccb& arSetValueFunc, TESObjectWEAP::InstanceData& arData, float aDefaultValue, float aSetValue);
void SetRangedData_lambda_2a93d11d_float(const lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b& arSetValueFunc, TESObjectWEAP::InstanceData& arData, float aDefaultValue, float aSetValue);

namespace WeaponUtils {
// src: PC_PDB_2019 WeaponUtils::GetAnimationTimes
bool GetAnimationTimes(const TESObjectWEAP& arWeapon, const TESObjectWEAP::InstanceData* apInstanceData, float& arfAttackSeconds, float& arfFireSeconds, float& arfReloadSeconds, float& arfBoltChargeSeconds);

// src: PC_PDB_2019 WeaponUtils::FillWeaponAnimationTimes
bool FillWeaponAnimationTimes(TESObjectWEAP& arWeapon)
{
    bool bresult = false;
    {
        MemoryContextScope context(0x73);
        if (!arWeapon.HasKeyword(WeaponRequiresMods_pForm, 0)) {
            float freloadSeconds;
            float fboltChargeSeconds;
            {
                float fattackSeconds;
                float ffireSeconds;
                bresult = GetAnimationTimes(arWeapon, 0, fattackSeconds, ffireSeconds, freloadSeconds, fboltChargeSeconds);
                if (fattackSeconds > 0.0f)
                    arWeapon.WeaponData.fAttackSeconds = fattackSeconds;
                if (ffireSeconds >= 0.0f)
                    arWeapon.SetFireSeconds(ffireSeconds);
            }
            if (freloadSeconds > TESObjectWEAP::fDefaultReloadSeconds) {
                lambda_e6c73420463155b926f030f436fcfccb lam;
                SetRangedData_lambda_e6c73420_float(lam, arWeapon.WeaponData, TESObjectWEAP::fDefaultReloadSeconds, freloadSeconds);
            }
            if (fboltChargeSeconds > TESObjectWEAP::fDefaultBoltChargeSeconds) {
                lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b lam;
                SetRangedData_lambda_2a93d11d_float(lam, arWeapon.WeaponData, TESObjectWEAP::fDefaultBoltChargeSeconds, fboltChargeSeconds);
            }
        }
    }
    return bresult;
}

}   // namespace WeaponUtils
}   // namespace ns_WeaponUtils_FillWeaponAnimationTimes

// @f4 0x14034e270
namespace ns_WeaponUtils_FillInstanceAnimationTimes {
struct MemoryManager;

extern __declspec(thread) int32_t etMemContextS_2; // current allocation context of this thread
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

// Tuning values attached to an entry; the defaults are used when no template is available.
struct EntrySettings
{
    EntrySettings()
        : unk00(0), unk08(0.0f), unk0c(0.5f), unk10(1.0f), unk14(0.33f), unk18(0.0f), unk1c(0.0f), unk20(0.25f),
          unk24(0.0f), unk28(0), enabled(true)
    {
    }

    void* unk00;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    uint32_t unk28;
    bool enabled;
};

struct Entry
{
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
    EntrySettings* settings;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    float unkC0;
};

struct EntryLoader
{
    uint64_t unk000;
    uint64_t unk008;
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
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    EntrySettings* defaultSettings;

    bool WeaponUtils_GetAnimationTimes(Entry* entry, float* first, float* second, float* third, float* fourth);
    bool WeaponUtils_FillInstanceAnimationTimes(Entry* entry);
};

// Reads the entry, makes sure it has settings (copied from the loader's defaults when present) and applies the
// positive values that were read.
bool EntryLoader::WeaponUtils_FillInstanceAnimationTimes(Entry* entry)
{
    AllocationContextScope scope;
    scope.Enter(0x73);

    float first;
    float second;
    float third;
    float fourth;
    bool result = WeaponUtils_GetAnimationTimes(entry, &first, &second, &third, &fourth);

    if (!entry->settings)
    {
        entry->settings = defaultSettings ? new (Allocate(sizeof(EntrySettings))) EntrySettings(*defaultSettings)
                                          : new (Allocate(sizeof(EntrySettings))) EntrySettings();
    }

    if (first > 0.0f)
        entry->unkC0 = first;
    if (second >= 0.0f)
        entry->settings->unk08 = second;
    if (third > 0.0f)
        entry->settings->unk18 = third;
    if (fourth > 0.0f)
        entry->settings->unk1c = fourth;

    scope.Leave();
    return result;
}
}   // namespace ns_WeaponUtils_FillInstanceAnimationTimes

// @f4 0x140352780
namespace ns_WeaponUtils_CalculateWeaponAnimationTime {
class TESObjectREFR;
class TESRace;

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
uint32_t BSFixedString_QLength(const BSFixedString* apString);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, auiCount, sizeof(T));
    }
    __forceinline ~BSScrapArray()
    {
        T* pItems = (T*)data;
        if (pItems) {
             uint32_t uiCount = size; T* p = pItems; for (uint32_t i = 0; i < uiCount; ++i, ++p) p->~T();
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

class BSFixedString_dtor_ : public BSFixedString
{
public:
    ~BSFixedString_dtor_();
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData();

        uint8_t pad00[0x20];
    };

    float GetAnimationEndTime(const BSScrapArray<UtilsClipData>& arClips);
    bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData>& arClips, const BSFixedString& arEvent, float& afTime, bool abWarn);
}

namespace InteractionUtils
{
    struct InteractionData
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
        void* pUnk20;
        BSFixedString_dtor_ EventName;
        void* pUnk30;
    };
}

struct EVENT_COLLECT_FILTER
{
    EVENT_COLLECT_FILTER();

    uint8_t pad00[0x8];
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint8_t pad10[0x8];
};

enum SEX { SEX_MALE, SEX_FEMALE };

namespace BGSAnimationSubGraphDataSingleton
{
    enum Role { ROLE_0, ROLE_1 };
}
class BGSAnimationSubGraphDataSingleton_Holder;

namespace InteractionUtils
{
    bool CollectInteractionData(const TESRace& arRace, SEX aeSex, bool abFlag, BGSAnimationSubGraphDataSingleton::Role aeRole,
                                unsigned int auiAction, const TESObjectREFR* apActor, const IKeywordFormBase* apKeywords,
                                const EVENT_COLLECT_FILTER* apFilter, BSScrapArray<InteractionData>& arData);
}

class TESObjectWEAP
{
public:
    uint8_t pad000[0x150];
    BGSKeywordForm Keywords;
    uint8_t pad168[0x2cf - 0x168];
    char cType;

    bool IsMelee() const
    {
        int itype = cType;
        return itype >= -1 && itype <= 6;
    }
};

class TESRace
{
public:
    float CalculateMeleeAttackTime(const TESObjectWEAP* apWeapon) const;
};

class TESNPC
{
public:
    SEX GetSex();

    uint8_t pad000[0x1b8];
    TESRace* pRace;
};

enum DEFAULT_OBJECT { DEFAULT_OBJECT_0 };

extern const float real_bf800000;

namespace WeaponUtils
{
    float CalculateWeaponAnimationTime(TESNPC& arNPC, TESObjectREFR* apActor, const TESObjectWEAP& arWeapon, BGSKeywordForm* apWeaponKeywords,
                                       DEFAULT_OBJECT aeAction, const char* apQueryReasonForWarning, const BSFixedString& arEventName);
}

// src: PC_PDB_2019 0x140352780
float WeaponUtils::CalculateWeaponAnimationTime(TESNPC& arNPC, TESObjectREFR* apActor, const TESObjectWEAP& arWeapon, BGSKeywordForm* apWeaponKeywords,
                                                DEFAULT_OBJECT aeAction, const char* apQueryReasonForWarning, const BSFixedString& arEventName)
{
    float factionAnimTime = real_bf800000;
    TESRace* prace = arNPC.pRace;
    if (prace) {
        if (!arWeapon.IsMelee()) {
            EVENT_COLLECT_FILTER filter;
            BSScrapArray<InteractionUtils::InteractionData> exitData(9);
            if (!InteractionUtils::CollectInteractionData(*prace, arNPC.GetSex(), false, BGSAnimationSubGraphDataSingleton::ROLE_1, aeAction, apActor,
                                                          apWeaponKeywords ? apWeaponKeywords : &arWeapon.Keywords, &filter, exitData)
                && aeAction == 0x76) {
                InteractionUtils::CollectInteractionData(*prace, arNPC.GetSex(), false, BGSAnimationSubGraphDataSingleton::ROLE_0, 0x76, apActor,
                                                         apWeaponKeywords ? apWeaponKeywords : &arWeapon.Keywords, &filter, exitData);
            }
            if (exitData.QSize()) {
                if (BSFixedString_QLength(&arEventName) == 0)
                    factionAnimTime = AnimationSystemUtils::GetAnimationEndTime(exitData[exitData.QSize() - 1].ClipData);
                else
                    AnimationSystemUtils::GetEventTimeFromClipData(exitData[exitData.QSize() - 1].ClipData, arEventName, factionAnimTime, false);
            }
        } else if (aeAction == 0x25) {
            return prace->CalculateMeleeAttackTime(&arWeapon);
        }
    }
    return factionAnimTime;
}
}   // namespace ns_WeaponUtils_CalculateWeaponAnimationTime

// @f4 0x140356620
namespace ns_TESFile_GetChunkDataStructStream_TESObjectWEAP_RangedData {

// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

struct SaveSource
{
    uint64_t unk000;
    uint64_t unk008;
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
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;    // 2B0
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t dataSize;   // 2B8
};

bool TESFile_GetChunkData_void_u_int(SaveSource* a_source, void* a_data, uint32_t a_size);
void TESObjectWEAP_RangedData_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_TESObjectWEAP_RangedData(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_void_u_int(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        TESObjectWEAP_RangedData_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_TESObjectWEAP_RangedData

// @f4 0x140358180
namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectWEAP, 43, 12, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 43 (0x2b); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectWEAP;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140358180 {
public:
    IFormFactory_140358180(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140358180();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_140358180* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140358180 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140358180(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESObjectWEAP, 43, 12, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_ctor

// @f4 0x140358680
namespace ns_ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_dtor {
// The destructor of ConcreteFormFactory<TESObjectWEAP, 43>: clears the factory slot of form type 43 (0x2b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectWEAP;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectWEAP, 43>::ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_dtor();
}   // namespace ns_ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_dtor

// @f4 0x1403586e0
namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_dtor {
// The destructor of ConcreteFormFactory<TESObjectWEAP, 43>: clears the factory slot of form type 43 (0x2b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectWEAP;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectWEAP, 43>::ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_dtor

// @f4 0x1429c6830
namespace ns_init_bAimSights {
// src: PC_PDB_2019 0x1429c6830: bAimSights. One definition, two functions: its dynamic initializer 0x1429c6830 and its atexit
// destructor 0x142b65750.
SettingT<INISettingCollection> bAimSights("bAimSights:Combat", false);
}   // namespace ns_init_bAimSights

// @f4 0x1429c6890
namespace ns_init_bForceNPCsUseAmmo {
// src: PC_PDB_2019 0x1429c6890: bForceNPCsUseAmmo. One definition, two functions: its dynamic initializer 0x1429c6890 and its atexit
// destructor 0x142b65790.
SettingT<INISettingCollection> bForceNPCsUseAmmo("bForceNPCsUseAmmo:Combat", false);
}   // namespace ns_init_bForceNPCsUseAmmo

// @f4 0x1429c68f0
namespace ns_init_bLaserSights {
// src: PC_PDB_2019 0x1429c68f0: bLaserSights. One definition, two functions: its dynamic initializer 0x1429c68f0 and its atexit
// destructor 0x142b657d0.
SettingT<INISettingCollection> bLaserSights("bLaserSights:Combat", false);
}   // namespace ns_init_bLaserSights

// @f4 0x1429c6950
namespace ns_init_f1PArrowTiltUpAngle {
// src: PC_PDB_2019 0x1429c6950: f1PArrowTiltUpAngle. One definition, two functions: its dynamic initializer 0x1429c6950 and its atexit
// destructor 0x142b65810.
SettingT<INISettingCollection> f1PArrowTiltUpAngle("f1PArrowTiltUpAngle:Combat", 2.0f);
}   // namespace ns_init_f1PArrowTiltUpAngle

// @f4 0x1429c6a50
namespace ns_init_fCombatSneak1HAxeMult {
// src: PC_PDB_2019 0x1429c6a50: fCombatSneak1HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6a50 and its atexit
// destructor 0x142b65890.
SettingT<GameSettingCollection> fCombatSneak1HAxeMult("fCombatSneak1HAxeMult", 2.0f);
}   // namespace ns_init_fCombatSneak1HAxeMult

// @f4 0x1429c6ac0
namespace ns_init_fCombatSneak1HDaggerMult {
// src: PC_PDB_2019 0x1429c6ac0: fCombatSneak1HDaggerMult. One definition, two functions: its dynamic initializer 0x1429c6ac0 and its atexit
// destructor 0x142b658d0.
SettingT<GameSettingCollection> fCombatSneak1HDaggerMult("fCombatSneak1HDaggerMult", 2.0f);
}   // namespace ns_init_fCombatSneak1HDaggerMult

// @f4 0x1429c6b30
namespace ns_init_fCombatSneak1HMaceMult {
// src: PC_PDB_2019 0x1429c6b30: fCombatSneak1HMaceMult. One definition, two functions: its dynamic initializer 0x1429c6b30 and its atexit
// destructor 0x142b65910.
SettingT<GameSettingCollection> fCombatSneak1HMaceMult("fCombatSneak1HMaceMult", 2.0f);
}   // namespace ns_init_fCombatSneak1HMaceMult

// @f4 0x1429c6ba0
namespace ns_init_fCombatSneak1HSwordMult {
// src: PC_PDB_2019 0x1429c6ba0: fCombatSneak1HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6ba0 and its atexit
// destructor 0x142b65950.
SettingT<GameSettingCollection> fCombatSneak1HSwordMult("fCombatSneak1HSwordMult", 2.0f);
}   // namespace ns_init_fCombatSneak1HSwordMult

// @f4 0x1429c6c10
namespace ns_init_fCombatSneak2HAxeMult {
// src: PC_PDB_2019 0x1429c6c10: fCombatSneak2HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6c10 and its atexit
// destructor 0x142b65990.
SettingT<GameSettingCollection> fCombatSneak2HAxeMult("fCombatSneak2HAxeMult", 1.0f);
}   // namespace ns_init_fCombatSneak2HAxeMult

// @f4 0x1429c6d60
namespace ns_init_fCombatSneakGrenadeMult {
// src: PC_PDB_2019 0x1429c6d60: fCombatSneakGrenadeMult. One definition, two functions: its dynamic initializer 0x1429c6d60 and its atexit
// destructor 0x142b65a50.
SettingT<GameSettingCollection> fCombatSneakGrenadeMult("fCombatSneakGrenadeMult", 2.0f);
}   // namespace ns_init_fCombatSneakGrenadeMult

// @f4 0x1429c6dd0
namespace ns_init_fCombatSneakGunMult {
// src: PC_PDB_2019 0x1429c6dd0: fCombatSneakGunMult. One definition, two functions: its dynamic initializer 0x1429c6dd0 and its atexit
// destructor 0x142b65a90.
SettingT<GameSettingCollection> fCombatSneakGunMult("fCombatSneakGunMult", 2.0f);
}   // namespace ns_init_fCombatSneakGunMult

// @f4 0x1429c6e40
namespace ns_init_fCombatSneakHandMult {
// src: PC_PDB_2019 0x1429c6e40: fCombatSneakHandMult. One definition, two functions: its dynamic initializer 0x1429c6e40 and its atexit
// destructor 0x142b65ad0.
SettingT<GameSettingCollection> fCombatSneakHandMult("fCombatSneakHandMult", 1.0f);
}   // namespace ns_init_fCombatSneakHandMult

// @f4 0x1429c6eb0
namespace ns_init_fCombatSneakMineMult {
// src: PC_PDB_2019 0x1429c6eb0: fCombatSneakMineMult. One definition, two functions: its dynamic initializer 0x1429c6eb0 and its atexit
// destructor 0x142b65b10.
SettingT<GameSettingCollection> fCombatSneakMineMult("fCombatSneakMineMult", 2.0f);
}   // namespace ns_init_fCombatSneakMineMult

// @f4 0x1429c8a50
namespace ns_init_fStagger1WeapAR {
// src: PC_PDB_2019 0x1429c8a50: fStagger1WeapAR. One definition, two functions: its dynamic initializer 0x1429c8a50 and its atexit
// destructor 0x142b66a90.
SettingT<GameSettingCollection> fStagger1WeapAR("fStagger1WeapAR", 10.0f);
}   // namespace ns_init_fStagger1WeapAR

// @f4 0x1429c8ac0
namespace ns_init_fStagger2WeapAR {
// src: PC_PDB_2019 0x1429c8ac0: fStagger2WeapAR. One definition, two functions: its dynamic initializer 0x1429c8ac0 and its atexit
// destructor 0x142b66ad0.
SettingT<GameSettingCollection> fStagger2WeapAR("fStagger2WeapAR", 15.0f);
}   // namespace ns_init_fStagger2WeapAR

// @f4 0x1429c8b30
namespace ns_init_fStaggerBowAR {
// src: PC_PDB_2019 0x1429c8b30: fStaggerBowAR. One definition, two functions: its dynamic initializer 0x1429c8b30 and its atexit
// destructor 0x142b66b10.
SettingT<GameSettingCollection> fStaggerBowAR("fStaggerBowAR", 5.0f);
}   // namespace ns_init_fStaggerBowAR

// @f4 0x142b65750
namespace ns_atexit_bAimSights {
// src: PC_PDB_2019 0x1429c6830: bAimSights. One definition, two functions: its dynamic initializer 0x1429c6830 and its atexit
// destructor 0x142b65750.
SettingT<INISettingCollection> bAimSights("bAimSights:Combat", false);
}   // namespace ns_atexit_bAimSights

// @f4 0x142b65790
namespace ns_atexit_bForceNPCsUseAmmo {
// src: PC_PDB_2019 0x1429c6890: bForceNPCsUseAmmo. One definition, two functions: its dynamic initializer 0x1429c6890 and its atexit
// destructor 0x142b65790.
SettingT<INISettingCollection> bForceNPCsUseAmmo("bForceNPCsUseAmmo:Combat", false);
}   // namespace ns_atexit_bForceNPCsUseAmmo

// @f4 0x142b657d0
namespace ns_atexit_bLaserSights {
// src: PC_PDB_2019 0x1429c68f0: bLaserSights. One definition, two functions: its dynamic initializer 0x1429c68f0 and its atexit
// destructor 0x142b657d0.
SettingT<INISettingCollection> bLaserSights("bLaserSights:Combat", false);
}   // namespace ns_atexit_bLaserSights

// @f4 0x142b65810
namespace ns_atexit_f1PArrowTiltUpAngle {
// src: PC_PDB_2019 0x1429c6950: f1PArrowTiltUpAngle. One definition, two functions: its dynamic initializer 0x1429c6950 and its atexit
// destructor 0x142b65810.
SettingT<INISettingCollection> f1PArrowTiltUpAngle("f1PArrowTiltUpAngle:Combat", 2.0f);
}   // namespace ns_atexit_f1PArrowTiltUpAngle

// @f4 0x142b65890
namespace ns_atexit_fCombatSneak1HAxeMult {
// src: PC_PDB_2019 0x1429c6a50: fCombatSneak1HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6a50 and its atexit
// destructor 0x142b65890.
SettingT<GameSettingCollection> fCombatSneak1HAxeMult("fCombatSneak1HAxeMult", 2.0f);
}   // namespace ns_atexit_fCombatSneak1HAxeMult

// @f4 0x142b658d0
namespace ns_atexit_fCombatSneak1HDaggerMult {
// src: PC_PDB_2019 0x1429c6ac0: fCombatSneak1HDaggerMult. One definition, two functions: its dynamic initializer 0x1429c6ac0 and its atexit
// destructor 0x142b658d0.
SettingT<GameSettingCollection> fCombatSneak1HDaggerMult("fCombatSneak1HDaggerMult", 2.0f);
}   // namespace ns_atexit_fCombatSneak1HDaggerMult

// @f4 0x142b65910
namespace ns_atexit_fCombatSneak1HMaceMult {
// src: PC_PDB_2019 0x1429c6b30: fCombatSneak1HMaceMult. One definition, two functions: its dynamic initializer 0x1429c6b30 and its atexit
// destructor 0x142b65910.
SettingT<GameSettingCollection> fCombatSneak1HMaceMult("fCombatSneak1HMaceMult", 2.0f);
}   // namespace ns_atexit_fCombatSneak1HMaceMult

// @f4 0x142b65950
namespace ns_atexit_fCombatSneak1HSwordMult {
// src: PC_PDB_2019 0x1429c6ba0: fCombatSneak1HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6ba0 and its atexit
// destructor 0x142b65950.
SettingT<GameSettingCollection> fCombatSneak1HSwordMult("fCombatSneak1HSwordMult", 2.0f);
}   // namespace ns_atexit_fCombatSneak1HSwordMult

// @f4 0x142b65990
namespace ns_atexit_fCombatSneak2HAxeMult {
// src: PC_PDB_2019 0x1429c6c10: fCombatSneak2HAxeMult. One definition, two functions: its dynamic initializer 0x1429c6c10 and its atexit
// destructor 0x142b65990.
SettingT<GameSettingCollection> fCombatSneak2HAxeMult("fCombatSneak2HAxeMult", 1.0f);
}   // namespace ns_atexit_fCombatSneak2HAxeMult

// @f4 0x142b659d0
namespace ns_atexit_fCombatSneak2HSwordMult {
// src: PC_PDB_2019 0x1429c6c80: fCombatSneak2HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6c80 and its atexit
// destructor 0x142b659d0.
SettingT<GameSettingCollection> fCombatSneak2HSwordMult("fCombatSneak2HSwordMult", 1.0f);
}   // namespace ns_atexit_fCombatSneak2HSwordMult

// @f4 0x142b65a10
namespace ns_atexit_fCombatSneakBowMult {
// src: PC_PDB_2019 0x1429c6cf0: fCombatSneakBowMult. One definition, two functions: its dynamic initializer 0x1429c6cf0 and its atexit
// destructor 0x142b65a10.
SettingT<GameSettingCollection> fCombatSneakBowMult("fCombatSneakBowMult", 2.0f);
}   // namespace ns_atexit_fCombatSneakBowMult

// @f4 0x142b65a50
namespace ns_atexit_fCombatSneakGrenadeMult {
// src: PC_PDB_2019 0x1429c6d60: fCombatSneakGrenadeMult. One definition, two functions: its dynamic initializer 0x1429c6d60 and its atexit
// destructor 0x142b65a50.
SettingT<GameSettingCollection> fCombatSneakGrenadeMult("fCombatSneakGrenadeMult", 2.0f);
}   // namespace ns_atexit_fCombatSneakGrenadeMult

// @f4 0x142b65a90
namespace ns_atexit_fCombatSneakGunMult {
// src: PC_PDB_2019 0x1429c6dd0: fCombatSneakGunMult. One definition, two functions: its dynamic initializer 0x1429c6dd0 and its atexit
// destructor 0x142b65a90.
SettingT<GameSettingCollection> fCombatSneakGunMult("fCombatSneakGunMult", 2.0f);
}   // namespace ns_atexit_fCombatSneakGunMult

// @f4 0x142b65ad0
namespace ns_atexit_fCombatSneakHandMult {
// src: PC_PDB_2019 0x1429c6e40: fCombatSneakHandMult. One definition, two functions: its dynamic initializer 0x1429c6e40 and its atexit
// destructor 0x142b65ad0.
SettingT<GameSettingCollection> fCombatSneakHandMult("fCombatSneakHandMult", 1.0f);
}   // namespace ns_atexit_fCombatSneakHandMult

// @f4 0x142b65b10
namespace ns_atexit_fCombatSneakMineMult {
// src: PC_PDB_2019 0x1429c6eb0: fCombatSneakMineMult. One definition, two functions: its dynamic initializer 0x1429c6eb0 and its atexit
// destructor 0x142b65b10.
SettingT<GameSettingCollection> fCombatSneakMineMult("fCombatSneakMineMult", 2.0f);
}   // namespace ns_atexit_fCombatSneakMineMult

// @f4 0x142b66a90
namespace ns_atexit_fStagger1WeapAR {
// src: PC_PDB_2019 0x1429c8a50: fStagger1WeapAR. One definition, two functions: its dynamic initializer 0x1429c8a50 and its atexit
// destructor 0x142b66a90.
SettingT<GameSettingCollection> fStagger1WeapAR("fStagger1WeapAR", 10.0f);
}   // namespace ns_atexit_fStagger1WeapAR

// @f4 0x142b66ad0
namespace ns_atexit_fStagger2WeapAR {
// src: PC_PDB_2019 0x1429c8ac0: fStagger2WeapAR. One definition, two functions: its dynamic initializer 0x1429c8ac0 and its atexit
// destructor 0x142b66ad0.
SettingT<GameSettingCollection> fStagger2WeapAR("fStagger2WeapAR", 15.0f);
}   // namespace ns_atexit_fStagger2WeapAR

// @f4 0x142b66b10
namespace ns_atexit_fStaggerBowAR {
// src: PC_PDB_2019 0x1429c8b30: fStaggerBowAR. One definition, two functions: its dynamic initializer 0x1429c8b30 and its atexit
// destructor 0x142b66b10.
SettingT<GameSettingCollection> fStaggerBowAR("fStaggerBowAR", 5.0f);
}   // namespace ns_atexit_fStaggerBowAR

// @f4 0x142b67ad0
namespace ns_atexit_sWeaponFactory {
// Destroys the global ConcreteFormFactory<TESObjectWEAP, 43>: clears the factory slot of form type 43 (0x2b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectWEAP;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectWEAP (form type 43).
extern ConcreteFormFactory<TESObjectWEAP, 43> sWeaponFactory;

// Destroys the global factory at shutdown.
void atexit_sWeaponFactory()
{
    sWeaponFactory.ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sWeaponFactory
