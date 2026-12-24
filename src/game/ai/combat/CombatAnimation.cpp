// Functions of game/ai/combat/CombatAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <DirectXMath.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x140ff9560
namespace ns_CombatAnimation_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatAnimation_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatAnimation_lambda_3917b636_operator_call

// @f4 0x140ff95b0
namespace ns_CombatAnimation_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatAnimation_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatAnimation_lambda_4b841932_operator_call

// @f4 0x140ff98b0
namespace ns_CombatAnimation_Check {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	char pad08[0x50];
	unsigned int u58;
};

void CombatAnimation_Check(Object* apThis)
{
	apThis->u58 = 1;
	apThis->V5();
}
}   // namespace ns_CombatAnimation_Check

// @f4 0x140ff98d0
namespace ns_CombatAnimation_Execute {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void CombatAnimation_Execute(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace ns_CombatAnimation_Execute

// @f4 0x140ff98e0
namespace ns_CombatAnimation_ExecuteTween_NiPoint3 {
class Object;
class Type1_8;
struct Localm18;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned char V5();
	Type1_8* p8;
	char pad10[0x38];
	unsigned __int64 u48;
};

class Type1_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual float V199();
};

struct Localm18
{
	unsigned __int64 u0;
	float f8;
	char pad0c[0x4];
};

unsigned char Actor_SetupTweenerForNextIdleTargetLocAndOrient(Type1_8*, unsigned __int64, unsigned __int64, void*);
void Actor_ClearTweenerData(Type1_8*);

unsigned char CombatAnimation_ExecuteTween_NiPoint3(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	float r0 = apThis->p8->V199();
	unsigned __int64 v0 = apThis->u48;
	Type1_8* v1 = apThis->p8;
	kLocalm18.f8 = r0;
	kLocalm18.u0 = 0;
	unsigned char r1 = Actor_SetupTweenerForNextIdleTargetLocAndOrient(v1, v0, auiArg1, &kLocalm18);
	if ((unsigned char)r1)
	{
	unsigned char r2 = apThis->V5();
	unsigned int v2 = (unsigned char)r2;
	if (!(unsigned char)r2)
	{
	Actor_ClearTweenerData(apThis->p8);
	}
	return (unsigned char)(unsigned char)v2;
	}
	return 0;
}
}   // namespace ns_CombatAnimation_ExecuteTween_NiPoint3

// @f4 0x140ff9b20
namespace ns_CombatAnimation_CanExecute {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESIdleManager;
void TESIdleManager_HasAction(unsigned __int64, unsigned __int64, unsigned __int64);

void CombatAnimation_CanExecute(Object* apThis)
{
	TESIdleManager_HasAction(BSTSingletonSDMBase_pinstanceS_TESIdleManager, apThis->u8, apThis->u18);
}
}   // namespace ns_CombatAnimation_CanExecute

// @f4 0x140ff9b40
namespace ns_CombatAnimation_GetEventData {
struct EventSource
{
    uint8_t header[0x60];
    uint8_t table[0x8];  // 0x60

    bool CombatAnimation_LoadClipData();
    bool CombatAnimation_GetEventData(void* key, void* value);
};

bool AnimationSystemUtils_GetEventTimeFromClipData(void* table, void* key, void* value, int flags);

// Adds the entry to the table at 0x60 when the source is ready for it.
bool EventSource::CombatAnimation_GetEventData(void* key, void* value)
{
    if (CombatAnimation_LoadClipData())
        return AnimationSystemUtils_GetEventTimeFromClipData(table, key, value, 0);
    return false;
}
}   // namespace ns_CombatAnimation_GetEventData

// @f4 0x140ff9ba0
namespace ns_CombatAnimation_GetEventData_NiPoint3 {
// src: PC_PDB_2019 0x140ff9ba0
// CombatAnimation::GetEventData (Game/AI/Combat/CombatAnimation.cpp): time of an animation event in the clip data and
// the clip's translation up to it, scaled by the actor's scale.

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    float GetScale() const;
};

namespace AnimationSystemUtils
{
    struct UtilsClipData;
}

// src: PC_PDB_2019 (BSScrapArray<T>, reduced)
template <class T>
class BSScrapArray
{
public:
    T* pData;
};

namespace AnimationSystemUtils
{
    bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData>& arClipData, const BSFixedString& arEvent,
                                  float& arfTime, bool abLast);
    void GetTranslationFromClipData(const BSScrapArray<UtilsClipData>& arClipData, float afTime, NiPoint3& arTranslation);
}

// src: PC_PDB_2019 (TESActionData, reduced)
struct TESActionData
{
    void* vtable;                   // 00
    TESObjectREFR* pSource;         // 08
    char unk10[0x60 - 0x10];
};

// src: PC_PDB_2019 (CombatAnimation, reduced)
class CombatAnimation
{
public:
    bool GetEventData(const BSFixedString& arEvent, float& arfTime, NiPoint3& arTranslation);

protected:
    bool LoadClipData();

public:
    TESActionData ActionData;                                       // 00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;     // 60
};

bool CombatAnimation::GetEventData(const BSFixedString& arEvent, float& arfTime, NiPoint3& arTranslation)
{
    bool bResult = false;
    if (LoadClipData()) {
        if (AnimationSystemUtils::GetEventTimeFromClipData(ClipData, arEvent, arfTime, false)) {
            AnimationSystemUtils::GetTranslationFromClipData(ClipData, arfTime, arTranslation);
            arTranslation *= ActionData.pSource->GetScale();
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_CombatAnimation_GetEventData_NiPoint3

// @f4 0x140ff9c50
namespace ns_CombatAnimation_GetTranslation {
struct Vector3
{
    float x, y, z;
};

struct Owner;

struct Sub
{
    char pad[0x20];
};

struct Object
{
    char pad000[8];
    Owner* owner;     // 0x08
    char pad010[0x60 - 0x10];
    Sub sub;          // 0x60
};

bool CombatAnimation_LoadClipData(Object* self);
bool AnimationSystemUtils_GetAnimationTranslation(Sub* sub, Vector3* v);
float TESObjectREFR_GetScale(Owner* owner);

bool CombatAnimation_GetTranslation(Object* self, Vector3* v)
{
    if (CombatAnimation_LoadClipData(self) && AnimationSystemUtils_GetAnimationTranslation(&self->sub, v))
    {
        float scale = TESObjectREFR_GetScale(self->owner);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
        return true;
    }
    return false;
}
}   // namespace ns_CombatAnimation_GetTranslation

// @f4 0x140ff9cd0
namespace ns_CombatAnimation_GetTranslationForDistance {
namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        uint8_t data[16];
    };

    class BSScrapArray
    {
    public:
        UtilsClipData* data;
        uint32_t count;
    };

    bool GetAnimationTimeForDistance(const BSScrapArray& clipData, float distance, float& time);
    void GetTranslationFromClipData(const BSScrapArray& clipData, float time, NiPoint3& translation);
}

class TESObjectREFR
{
public:
    float GetScale() const;
};

class CombatAnimation
{
public:
    bool GetTranslationForDistance(float afDistance, float& arfTime, NiPoint3& arTranslation);

private:
    uint8_t pad00[8];
    TESObjectREFR* reference;
    uint8_t pad10[0x50];
    AnimationSystemUtils::BSScrapArray clipData;
    uint8_t pad80[8];

    bool LoadClipData();
};

bool CombatAnimation_LoadClipData(CombatAnimation* animation);
bool AnimationSystemUtils_GetAnimationTimeForDistance(const AnimationSystemUtils::BSScrapArray& clipData, float distance, float& time);
void AnimationSystemUtils_GetTranslationFromClipData(const AnimationSystemUtils::BSScrapArray& clipData, float time, NiPoint3& translation);
float TESObjectREFR_GetScale(const TESObjectREFR* reference);

// src: PC_PDB_2019 0x140ff9cd0
bool CombatAnimation::GetTranslationForDistance(float afDistance, float& arfTime, NiPoint3& arTranslation)
{
    bool result = false;

    if (CombatAnimation_LoadClipData(this)) {
        if (AnimationSystemUtils_GetAnimationTimeForDistance(clipData, afDistance, arfTime)) {
            AnimationSystemUtils_GetTranslationFromClipData(clipData, arfTime, arTranslation);

            float scale = TESObjectREFR_GetScale(reference);
            arTranslation.x *= scale;
            arTranslation.y *= scale;
            arTranslation.z *= scale;

            result = true;
        }
    }

    return result;
}
}   // namespace ns_CombatAnimation_GetTranslationForDistance

// @f4 0x140ff9d80
namespace ns_CombatAnimation_GetLocationForDistance {
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    explicit NiPoint3A(DirectX::FXMVECTOR v) { _mm_store_ps(&x, v); }
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }
};

class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    __declspec(align(16)) NiPoint4 m_pEntry[3];
};

class BSHandleRefObject : public NiRefObject
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                   // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;             // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;  // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;// +38
    unsigned char cNotifying;                           // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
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

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    NiMatrix3& GetOrientation(NiMatrix3& arOrientation) const;
    float GetScale() const;

    TESObjectCELL* pParentCell;   // +B8
    OBJ_REFR data;                // +C0
};

class BGSActionData
{
public:
    virtual ~BGSActionData();

    TESObjectREFR* pSource;       // +08 guess
    uint64_t uiUnknown10;           // meaning unknown
    uint64_t uiUnknown18;           // meaning unknown
    uint64_t uiUnknown20;           // meaning unknown
    uint64_t uiUnknown28;           // meaning unknown
    uint64_t uiUnknown30;           // meaning unknown
    uint64_t uiUnknown38;           // meaning unknown
    uint64_t uiUnknown40;           // meaning unknown
    uint64_t uiUnknown48;           // meaning unknown
    uint64_t uiUnknown50;           // meaning unknown
    uint64_t uiUnknown58;           // meaning unknown
};

class TESActionData : public BGSActionData
{
};

class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;             // name guessed
    void* data;
    uint32_t capacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

namespace AnimationSystemUtils
{
    struct UtilsClipData;

    bool GetAnimationTimeForDistance(const BSScrapArray<UtilsClipData>& arClipData, float afDistance, float& arfTime);
    void GetTranslationFromClipData(const BSScrapArray<UtilsClipData>& arClipData, float afTime, NiPoint3& arTranslation);
}

class CombatAnimation
{
public:
    enum STATE
    {
    };

    bool GetLocationForDistance(float afDistance, float& arfTime, NiPoint3& arLocation);

protected:
    bool LoadClipData();

    TESActionData ActionData;                                     // +00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;   // +60
    STATE eState;                                                 // +80
};

// src: PC_PDB_2019 0x140ff9d80
bool CombatAnimation::GetLocationForDistance(float afDistance, float& arfTime, NiPoint3& arLocation)
{
    bool bFound = false;
    if (LoadClipData() && AnimationSystemUtils::GetAnimationTimeForDistance(ClipData, afDistance, arfTime)) {
        AnimationSystemUtils::GetTranslationFromClipData(ClipData, arfTime, arLocation);

        TESObjectREFR* pSource = ActionData.pSource;
        NiMatrix3 orientation;
        const NiMatrix3& rotation = pSource->GetOrientation(orientation);
        const NiPoint3A offset(
            arLocation.x * rotation.m_pEntry[0].x + arLocation.y * rotation.m_pEntry[1].x + arLocation.z * rotation.m_pEntry[2].x,
            arLocation.x * rotation.m_pEntry[0].y + arLocation.y * rotation.m_pEntry[1].y + arLocation.z * rotation.m_pEntry[2].y,
            arLocation.x * rotation.m_pEntry[0].z + arLocation.y * rotation.m_pEntry[1].z + arLocation.z * rotation.m_pEntry[2].z);
        const NiPoint3A scaled(DirectX::XMVectorScale(offset, pSource->GetScale()));
        const NiPoint3A location(DirectX::XMVectorAdd(ActionData.pSource->data.Location, scaled));
        arLocation.x = location.x;
        arLocation.y = location.y;
        arLocation.z = location.z;
        bFound = true;
    }
    return bFound;
}
}   // namespace ns_CombatAnimation_GetLocationForDistance

// @f4 0x140ff9ed0
namespace ns_CombatAnimation_GetEventTime {
struct BSFixedString;
struct CombatAnimation;

bool CombatAnimation_LoadClipData(CombatAnimation* apCombatAnimation);
bool AnimationSystemUtils_GetEventTimeFromClipData(const void* apClipData, const BSFixedString& arEvent, float& aftime, bool aCheck);

struct CombatAnimation
{
    uint64_t ActionData[12];
    uint64_t ClipData[4];
    uint8_t eState;

    float GetEventTime(const BSFixedString& arEvent);
};

float CombatAnimation::GetEventTime(const BSFixedString& arEvent)
{
    float ftime = 0.0f;
    if (CombatAnimation_LoadClipData(this))
    {
        AnimationSystemUtils_GetEventTimeFromClipData(ClipData, arEvent, ftime, false);
    }
    return ftime;
}
}   // namespace ns_CombatAnimation_GetEventTime

// @f4 0x140ff9f20
namespace ns_CombatAnimation_GetLength {
// The object that owns the queried sub-object.
struct Self
{
    unsigned char pad60[0x60];
    float field60;            // 0x60
};

extern "C" bool CombatAnimation_LoadClipData(void* self);
extern "C" float AnimationSystemUtils_GetAnimationEndTime(float* value);

// Returns the sub-object's value when the owner is ready, otherwise zero.
extern "C" float CombatAnimation_GetLength(Self* self)
{
    if (CombatAnimation_LoadClipData(self))
        return AnimationSystemUtils_GetAnimationEndTime(&self->field60);
    return 0.0f;
}
}   // namespace ns_CombatAnimation_GetLength

// @f4 0x140ffa070
namespace ns_CombatAnimation_FindAnimation {
void CombatAnimation_FindAnimation_lambda_0dd91ace(__int64, __int64);

void CombatAnimation_FindAnimation(__int64 a0)
{
    __int64 v1001;
    {
      __int64 v_lh1;
      v1001 = (__int64)((__int64)&v_lh1);
    }
    CombatAnimation_FindAnimation_lambda_0dd91ace((__int64)((__int64)(a0)), (__int64)(v1001));
    return;
}
}   // namespace ns_CombatAnimation_FindAnimation

// @f4 0x140ffa080
namespace ns_CombatAnimation_FindAnimation_float {
struct SearchState;

struct SearchBounds
{
    const float* centerX;
    const float* centerY;
    const float* centerZ;
    const float* radius;
};

bool CombatAnimation_FindAnimation_lambda_a537aee3(SearchState* search, const SearchBounds& bounds);

bool CombatAnimation_FindAnimation_float(SearchState* search, float centerX, float centerY, float centerZ, float radius)
{
    const SearchBounds bounds = { &centerX, &centerY, &centerZ, &radius };
    return CombatAnimation_FindAnimation_lambda_a537aee3(search, bounds);
}
}   // namespace ns_CombatAnimation_FindAnimation_float

// @f4 0x140ffa0d0
namespace ns_CombatAnimation_Execute_Actor_ANIM {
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
void BSFixedString_ctor(String* self);
void BSFixedString_dtor(String* self);
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* self);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* self);
void AnimationSystemUtils_UtilsClipData_dtor(ClipData* self);
Object2* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void ActionInput_dtor(Anim* self);

typedef bool (*ExecuteFn)(Anim* self);

// src: PC_PDB_2019 0x140ffa0d0
bool CombatAnimation_Execute_Actor(void* apActor, int aeAnim, uint32_t aActionData)
{
    Anim anim;
    ActionInput_ctor(&anim, 2, apActor, 0, 0, aActionData);
    BSFixedString_ctor(&anim.name1);
    BSFixedString_ctor(&anim.name2);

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
}   // namespace ns_CombatAnimation_Execute_Actor_ANIM

// @f4 0x140ffa210
namespace ns_CombatAnimation_Execute_TESObjectREFR {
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
}   // namespace ns_CombatAnimation_Execute_TESObjectREFR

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

extern "C" const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x140ffa940
bool CombatMovementAnimation::FindAnimation(float minDistance, float maxDistance, float directionAngle, float maxAngleDelta)
{
    const bool found = SelectAnimation(minDistance, maxDistance, directionAngle, maxAngleDelta);
    destination = found ? actor->position + direction * GetDistance()
                        : NiPoint3(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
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
namespace ns_CombatAnimation_lambda_0dd91ace_operator_call {
extern void CombatAnimation_LoadClipData(void* value);

void CombatAnimation_lambda_0dd91ace_operator_call(void*, void* value)
{
    CombatAnimation_LoadClipData(value);
}
}   // namespace ns_CombatAnimation_lambda_0dd91ace_operator_call

// @f4 0x140ffaa80
namespace ns_CombatAnimation_lambda_0dd91ace_helper_func_cdecl {
void CombatAnimation_LoadClipData();

void CombatAnimation_lambda_0dd91ace_helper_func_cdecl(void)
{
    CombatAnimation_LoadClipData();
    return;
}
}   // namespace ns_CombatAnimation_lambda_0dd91ace_helper_func_cdecl

// @f4 0x140ffaa90
namespace ns_CombatAnimation_lambda_0dd91ace_operator_cast_bool_cdecl_CombatAnimation {
// CombatAnimation_lambda_0dd91ace_operator_cast_bool_cdecl_CombatAnimation: returns the address of CombatAnimation_lambda_0dd91ace_helper_func_cdecl.
// src: reasoned â€” RIP-relative lea of a known function (L43).
extern "C" void CombatAnimation_lambda_0dd91ace_helper_func_cdecl();
void* CombatAnimation_lambda_0dd91ace_operator_cast_bool_cdecl_CombatAnimation(void* self) { return (void*)&CombatAnimation_lambda_0dd91ace_helper_func_cdecl; }
}   // namespace ns_CombatAnimation_lambda_0dd91ace_operator_cast_bool_cdecl_CombatAnimation

// @f4 0x140ffaaa0
namespace ns_CombatAnimation_lambda_a537aee3_ctor {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

Object* CombatAnimation_lambda_a537aee3_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u18 = auiArg4;
	apThis->u10 = auiArg3;
	return apThis;
}
}   // namespace ns_CombatAnimation_lambda_a537aee3_ctor

// @f4 0x140ffaac0
namespace ns_CombatAnimation_lambda_a537aee3_operator_call {
extern "C" void CombatAnimation_CheckAnimation(void* self, float a, float b, float c, float d);

extern "C" void CombatAnimation_lambda_a537aee3_operator_call(void* self, void* out)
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
}   // namespace ns_CombatAnimation_lambda_a537aee3_operator_call

// @f4 0x140ffab10
namespace ns_CombatAnimation_lambda_628fd897_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatAnimation_lambda_628fd897_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatAnimation_lambda_628fd897_operator_call

// @f4 0x140ffab90
namespace ns_CombatAnimation_lambda_f7961602_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatAnimation_lambda_f7961602_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatAnimation_lambda_f7961602_operator_call

// @f4 0x140ffac20
namespace ns_CombatAnimation_lambda_57eace99_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatAnimation_lambda_57eace99_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatAnimation_lambda_57eace99_operator_call

// @f4 0x140ffac40
namespace ns_CombatAnimation_lambda_57eace99_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatAnimation_lambda_57eace99_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatAnimation_lambda_57eace99_helper_func_cdecl

// @f4 0x140ffac90
namespace ns_CombatAnimation_lambda_316b6163_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatAnimation_lambda_316b6163_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatAnimation_lambda_316b6163_operator_call

// @f4 0x140fface0
namespace ns_CombatAnimation_lambda_316b6163_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAnimation_lambda_316b6163_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatAnimation_lambda_316b6163_helper_func_cdecl

// @f4 0x140ffad40
namespace ns_BSTArray_ConstructItems_AnimationSystemUtils {
void AnimationSystemUtils_UtilsClipData_ctor(void* entry, void* context);

struct Entry
{
    uint8_t unk00[0x20];
};

struct Owner
{
    void* unk00;
    Entry* entries;
};

void BSTArray_ConstructItems_AnimationSystemUtils(Owner* owner, uint32_t index, uint32_t count, void* context)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
            AnimationSystemUtils_UtilsClipData_ctor(entry, context);
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructItems_AnimationSystemUtils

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

extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_TESIdleManager;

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
    if (BSTSingletonSDMBase_pinstanceS_TESIdleManager->CollectIdles(ActionData, idleArray))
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

// @f4 0x140ffb070
namespace ns_Shuffle_TESIdleForm_BSScrapArrayAllocator {
class TESIdleForm;
class ScrapHeap;

// The scrap-heap allocator a BSScrapArray draws its block from.  src: CommonLibF4
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;      // 00
    void* pBuffer;         // 08
    uint32_t uiCapacity;   // 10
    uint32_t uiReserved;   // 14
};

// The engine's dynamic array.  src: CommonLibF4
template <class T, class Allocator>
class BSTArray
{
public:
    Allocator _allocator;   // 00
    uint32_t uiSize;        // 18
};

namespace BSRandom
{
    uint32_t UnsignedInt(uint32_t auiRange);
}

// Draws the array's items into a random order: every item from the top down trades places
// with one drawn from the items at or below it.
// src: PC_PDB_2019 0x140ffb070
template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator>& arArray)
{
    uint32_t uiSize = arArray.uiSize;
    if (uiSize > 1)
    {
        for (uint32_t i = uiSize - 1; i > 0; --i)
        {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            T* pBuffer = static_cast<T*>(arArray._allocator.pBuffer);
            T* pItem = pBuffer + i;
            T* pOther = pBuffer + j;
            T tTemp = *pItem;
            *pItem = *pOther;
            *pOther = tTemp;
        }
    }
}

template void Shuffle<const TESIdleForm*, BSScrapArrayAllocator>(
    BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arArray);
}   // namespace ns_Shuffle_TESIdleForm_BSScrapArrayAllocator

// @f4 0x140ffb0d0
namespace ns_BSScrapArray_TESIdleForm_ctor_CombatAnimation {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_TESIdleForm_ctor_CombatAnimation(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_TESIdleForm_ctor_CombatAnimation

// @f4 0x140ffb100
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_CombatAnimation {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_CombatAnimation(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_CombatAnimation

// @f4 0x140ffb130
namespace ns_BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void AnimationSystemUtils_UtilsClipData_ctor(void* a_elem, const void* a_src);

struct Functor {
    void* vftable;
    void* m_allocator;
};

struct Array {
    uint64_t m_o00;
    uint8_t* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_Add(Array* a_this, const void* a_src) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o18, &functor, a_this->m_o10, 0x20);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        uint8_t* elem = a_this->m_o08 + (static_cast<uint64_t>(idx) << 5);
        if (elem) {
            AnimationSystemUtils_UtilsClipData_ctor(elem, a_src);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_Add

// @f4 0x140ffb1c0
namespace ns_CombatAnimation_SetEvent {
void BSFixedString_operator_assign(BSSpinLock* lock);
void AnimationSystemUtils_UtilsClipData_dtor(void* element);

struct CombatAnimation_SetEvent_Object {
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	BSSpinLock lock;	// 0x28
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint8_t* data;		// 0x68
	uint64_t unk70;
	uint32_t count;		// 0x78
	uint32_t unk7C;
	uint32_t capacity;	// 0x80
};

void CombatAnimation_SetEvent(CombatAnimation_SetEvent_Object* self)
{
	BSFixedString_operator_assign(&self->lock);

	uint8_t* element = self->data;
	if (element != NULL) {
		uint32_t count = self->count;
		if (count != 0) {
			uintptr_t remaining = count;
			do {
				AnimationSystemUtils_UtilsClipData_dtor(element);
				element += 0x20;
				--remaining;
			} while (remaining != 0);
		}
		self->count = 0;
		self->capacity = 0;
	} else {
		self->capacity = 0;
	}
}
}   // namespace ns_CombatAnimation_SetEvent

// @f4 0x142ab7650
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation

// @f4 0x142ab7680
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAnimation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAnimation()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAnimation

// @f4 0x142ab7690
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAnimation {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAnimation();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAnimation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAnimation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAnimation

// @f4 0x142ab76a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAnimation {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAnimation();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAnimation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAnimation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAnimation

// @f4 0x142ab76b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAnimation {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAnimation();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAnimation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAnimation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAnimation

// @f4 0x142ab76c0
namespace ns_init_DEG_15_CombatAnimation {
extern float DEG_1_CombatAnimation;
extern float DEG_15_CombatAnimation;

// Derives one global setting from another at startup.
void init_DEG_15_CombatAnimation()
{
    DEG_15_CombatAnimation = DEG_1_CombatAnimation * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatAnimation

// @f4 0x142ab76e0
namespace ns_init_DEG_180_CombatAnimation {
extern float DEG_1_CombatAnimation;
extern float DEG_180_CombatAnimation;

// Derives one global setting from another at startup.
void init_DEG_180_CombatAnimation()
{
    DEG_180_CombatAnimation = DEG_1_CombatAnimation * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatAnimation

// @f4 0x142ab7700
namespace ns_init_DEG_1_CombatAnimation {
extern float DEG_TO_RAD_CombatAnimation;
extern float DEG_1_CombatAnimation;

void init_DEG_1_CombatAnimation()
{
    DEG_1_CombatAnimation = DEG_TO_RAD_CombatAnimation;
}
}   // namespace ns_init_DEG_1_CombatAnimation

// @f4 0x142ab7720
namespace ns_init_DEG_360_CombatAnimation {
extern float DEG_1_CombatAnimation;
extern float DEG_360_CombatAnimation;

// Derives one global setting from another at startup.
void init_DEG_360_CombatAnimation()
{
    DEG_360_CombatAnimation = DEG_1_CombatAnimation * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatAnimation

// @f4 0x142ab7740
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatAnimation {
extern unsigned char EmptyIdentifierSC_CombatAnimation[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAnimation()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatAnimation, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatAnimation

// @f4 0x142ab7750
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAnimation {
extern float fHk2BSScaleSC_CombatAnimation;
extern float fBS2HkScaleSC_CombatAnimation;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatAnimation()
{
    fBS2HkScaleSC_CombatAnimation = 1.0f / fHk2BSScaleSC_CombatAnimation;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAnimation

// @f4 0x142ab7770
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAnimation {
extern float DEG_15_CombatAnimation;
extern float fMaxAngleToConsiderForwardC_CombatAnimation;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAnimation()
{
    fMaxAngleToConsiderForwardC_CombatAnimation = DEG_15_CombatAnimation;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAnimation

// @f4 0x142ab7790
namespace ns_init_Movement_Constants_fSmallAngleS_CombatAnimation {
extern float DEG_1_CombatAnimation;
extern float fSmallAngleS_CombatAnimation;

void init_Movement_Constants_fSmallAngleS_CombatAnimation()
{
    fSmallAngleS_CombatAnimation = DEG_1_CombatAnimation;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatAnimation

// @f4 0x142ab77b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAnimation {
extern float DEG_1_CombatAnimation;
extern float fSmallAngleSpeedS_CombatAnimation;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAnimation()
{
    fSmallAngleSpeedS_CombatAnimation = DEG_1_CombatAnimation;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAnimation

// @f4 0x142ab77d0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAnimation {
extern float fBS2HkScaleSC_CombatAnimation;
extern float vBS2HkScaleSC_CombatAnimation;
extern float vBS2HkScaleSC_m128_f32_1_CombatAnimation;
extern float vBS2HkScaleSC_m128_f32_2_CombatAnimation;

void init_bhkConvert_vBS2HkScaleSC_CombatAnimation()
{
	vBS2HkScaleSC_CombatAnimation = fBS2HkScaleSC_CombatAnimation;
	vBS2HkScaleSC_m128_f32_1_CombatAnimation = fBS2HkScaleSC_CombatAnimation;
	vBS2HkScaleSC_m128_f32_2_CombatAnimation = fBS2HkScaleSC_CombatAnimation;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAnimation

// @f4 0x142ab7800
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAnimation {
extern float fHk2BSScaleSC_CombatAnimation;
extern float vHk2BSScaleSC_CombatAnimation;
extern float vHk2BSScaleSC_m128_f32_1_CombatAnimation;
extern float vHk2BSScaleSC_m128_f32_2_CombatAnimation;

void init_bhkConvert_vHk2BSScaleSC_CombatAnimation()
{
	vHk2BSScaleSC_CombatAnimation = fHk2BSScaleSC_CombatAnimation;
	vHk2BSScaleSC_m128_f32_1_CombatAnimation = fHk2BSScaleSC_CombatAnimation;
	vHk2BSScaleSC_m128_f32_2_CombatAnimation = fHk2BSScaleSC_CombatAnimation;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAnimation

// @f4 0x142be9df0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation

// @f4 0x142be9e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAnimation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAnimation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAnimation

// @f4 0x142be9e60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAnimation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAnimation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAnimation

// @f4 0x142be9e70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAnimation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAnimation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAnimation
