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

// @f4 0x140ff9560
namespace ns_lambda_3917b636_operator_call_CombatAnimation {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_CombatAnimation(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatAnimation

// @f4 0x140ff95b0
namespace ns_lambda_4b841932_operator_call_CombatAnimation {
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
bool lambda_4b841932_operator_call_CombatAnimation(void* context, Entry** item)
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
}   // namespace ns_lambda_4b841932_operator_call_CombatAnimation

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
namespace ns_CombatAnimation_Execute_void {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void CombatAnimation_Execute_void(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace ns_CombatAnimation_Execute_void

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

unsigned char Actor_SetupTweenerForNextIdleTargetLocAndOrient_TESIdleForm_NiPoint3_NiPoint3(Type1_8*, unsigned __int64, unsigned __int64, void*);
void Actor_ClearTweenerData(Type1_8*);

unsigned char CombatAnimation_ExecuteTween_NiPoint3(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	float r0 = apThis->p8->V199();
	unsigned __int64 v0 = apThis->u48;
	Type1_8* v1 = apThis->p8;
	kLocalm18.f8 = r0;
	kLocalm18.u0 = 0;
	unsigned char r1 = Actor_SetupTweenerForNextIdleTargetLocAndOrient_TESIdleForm_NiPoint3_NiPoint3(v1, v0, auiArg1, &kLocalm18);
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
namespace ns_CombatAnimation_CanExecute_void {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_30;
void TESIdleManager_HasAction(unsigned __int64, unsigned __int64, unsigned __int64);

void CombatAnimation_CanExecute(Object* apThis)
{
	TESIdleManager_HasAction(BSTSingletonSDMBase_pinstanceS_30, apThis->u8, apThis->u18);
}
}   // namespace ns_CombatAnimation_CanExecute_void

// @f4 0x140ff9b40
namespace ns_CombatAnimation_GetEventData_BSFixedString_float {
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
}   // namespace ns_CombatAnimation_GetEventData_BSFixedString_float

// @f4 0x140ff9ba0
namespace ns_CombatAnimation_GetEventData_BSFixedString_float_NiPoint3 {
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
}   // namespace ns_CombatAnimation_GetEventData_BSFixedString_float_NiPoint3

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
