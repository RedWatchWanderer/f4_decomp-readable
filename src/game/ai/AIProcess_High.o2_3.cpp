// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "Actor.h"
#include "Setting.h"

// @f4 0x140e49230
namespace ns_AIProcess_ClearCachedPathingLocation {
// AIProcess_ClearCachedPathingLocation: 142 bytes.

struct UnkSettings278 {
    float unk00;
    float unk04;
    float unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t unk28;
    uint8_t unk2A;
    uint8_t unk2B;
    uint32_t unk2C;
};

void* BSPathingLocation_ctor_void(UnkSettings278* self);
void* BSPathingLocation_operator_assign(UnkSettings278* self, const UnkSettings278* source);
void BSPathingLocation_dtor(UnkSettings278* self);

struct Outer {
    void* unk00;
    void* unk08;
    void* inner10;
};

void AIProcess_ClearCachedPathingLocation(Outer* self)
{
    char* lock = (char*)self->inner10;
    if (lock == 0) {
        return;
    }

    lock += 0x2B0;
    ((BSSpinLock*)lock)->Lock(0);

    UnkSettings278 temp;
    BSPathingLocation_operator_assign((UnkSettings278*)((char*)self->inner10 + 0x278),
                  (UnkSettings278*)BSPathingLocation_ctor_void(&temp));
    BSPathingLocation_dtor(&temp);

    *(void**)((char*)self->inner10 + 0x2A8) = 0;

    if (lock != 0) {
        ((BSSpinLock*)lock)->Unlock();
    }
}
}   // namespace ns_AIProcess_ClearCachedPathingLocation

// @f4 0x140e492d0
namespace ns_AIProcess_GetApproachingAutoTeleportDoor {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57F(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1407]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetApproachingAutoTeleportDoor

// @f4 0x140e492f0
namespace ns_AIProcess_SetApproachingAutoTeleportDoor {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetApproachingAutoTeleportDoor(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57f] = v; }
}   // namespace ns_AIProcess_SetApproachingAutoTeleportDoor

// @f4 0x140e49310
namespace ns_AIProcess_GetMovementOutputData {
class __declspec(align(16)) NiPoint3A:public NiPoint3 {public:NiPoint3A& operator=(const NiPoint3A& other){_mm_store_ps(&x,_mm_load_ps(&other.x));return *this;}};
struct MovementData {
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
    MovementData& operator=(const MovementData& other){MovementRotation=other.MovementRotation;RotationSpeed=other.RotationSpeed;fMovementSpeed=other.fMovementSpeed;return *this;}
};
struct MovementTweenerOutputData {
    NiPoint3 Velocity;
    NiPoint3 RotationSpeed;
    MovementTweenerOutputData& operator=(const MovementTweenerOutputData& other){Velocity=other.Velocity;RotationSpeed=other.RotationSpeed;return *this;}
};
struct ActorMovementData {MovementData HandlerData;MovementTweenerOutputData TweenerData;};
class MiddleLowProcessData;class MiddleHighProcessData;
class HighProcessData {
public:const ActorMovementData& GetMovementOutput()const {return *reinterpret_cast<const ActorMovementData*>(reinterpret_cast<const char*>(this)+288);}
};
class AIProcess {
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
public:bool GetMovementOutputData(ActorMovementData& arOutOutputData)const;
};
// src: PC_PDB_2019 0x140e49310
bool AIProcess::GetMovementOutputData(ActorMovementData& arOutOutputData)const {
    bool available=pHigh!=0;
    if(available)arOutOutputData=pHigh->GetMovementOutput();
    return available;
}
static_assert(sizeof(MovementData)==48,"Movement handler layout");
static_assert(sizeof(ActorMovementData)==80,"Actor movement layout");
}   // namespace ns_AIProcess_GetMovementOutputData

// @f4 0x140e49390
namespace ns_AIProcess_SetMovementOutputData {
void AIProcess_SetMovementOutputData(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const __m128 value2 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
    _mm_store_ps(reinterpret_cast<float*>(value1 + 0x120), value2);
    const __m128 value4 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(value1 + 0x130), value4);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(value1 + 0x140) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(value1 + 0x150) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(value1 + 0x154) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(value1 + 0x158) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(value1 + 0x15c) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint32_t*>(value1 + 0x160) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg2 + 0x44);
    *reinterpret_cast<uint32_t*>(value1 + 0x164) = value18;
    return;
}
}   // namespace ns_AIProcess_SetMovementOutputData

// @f4 0x140e49400
namespace ns_AIProcess_NotifyGunStateChanged {
struct AIProcess_NotifyGunStateChanged_Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" float AITimer_fTimer;

extern "C" void AIProcess_NotifyGunStateChanged(AIProcess_NotifyGunStateChanged_Object* self)
{
    uint64_t rdx_val = self->unk10;

    if (rdx_val != 0)
    {
        float val = AITimer_fTimer;
        uint32_t* target = (uint32_t*)rdx_val;
        target[0x18 / 4] = *(uint32_t*)&val;
    }
}
}   // namespace ns_AIProcess_NotifyGunStateChanged

// @f4 0x140e49430
namespace ns_AIProcess_GetTalkIdle {
// The part's value at +0x418.  src: reasoned name
struct Part {
    char unknown000[0x418];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetTalkIdle() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetTalkIdle() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetTalkIdle

// @f4 0x140e49450
namespace ns_AIProcess_SetTalkIdle {
class DispatchInterface_2d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void AIProcess_SetTalkIdle(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 == 0)) {
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(value131 + 0x418);
        if (!(value251 == 0)) {
            const uint64_t value371 = *reinterpret_cast<const uint64_t*>(value251);
            reinterpret_cast<DispatchInterface_2d*>(value251)->Invoke(1);
        }
        const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(value471 + 0x418) = arg2;
    }
}
}   // namespace ns_AIProcess_SetTalkIdle

// @f4 0x140e49510
namespace ns_AIProcess_SetEyeTrackingState {
extern "C" void* AIProcess_GetFaceAnimationData(void* self, void* a);
extern "C" void SetupEyeTrackingTarget_HighProcessData_Actor_NiAVObject_BSFaceGenAnimationData(void* self, void* a, uint32_t b, void* c);
extern "C" void EyeTrackingService_RemoveEyeTarget(void* a, void* b);
extern "C" uint32_t EyeTrackingService_uiInvalidEyeHandleC;
extern "C" uint8_t PlayerEyeSwapUV_2[];

struct Cls {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

extern "C" void AIProcess_SetEyeTrackingState(Cls* self, bool flag, void* arg)
{
    if (flag) {
        if (arg == nullptr) {
            return;
        }
        uint8_t* p = self->unk10;
        if (p == nullptr) {
            return;
        }
        if (*reinterpret_cast<uint32_t*>(p + 0x26c) != EyeTrackingService_uiInvalidEyeHandleC) {
            return;
        }
        void* r = AIProcess_GetFaceAnimationData(self, arg);
        SetupEyeTrackingTarget_HighProcessData_Actor_NiAVObject_BSFaceGenAnimationData(self->unk10, arg, 0, r);
        return;
    }
    uint8_t* p = self->unk10;
    if (p == nullptr) {
        return;
    }
    uint32_t* slot = reinterpret_cast<uint32_t*>(p + 0x26c);
    if (*slot == EyeTrackingService_uiInvalidEyeHandleC) {
        return;
    }
    EyeTrackingService_RemoveEyeTarget(slot, PlayerEyeSwapUV_2);
    *reinterpret_cast<uint32_t*>(self->unk10 + 0x26c) = EyeTrackingService_uiInvalidEyeHandleC;
}
}   // namespace ns_AIProcess_SetEyeTrackingState

// @f4 0x140e495d0
namespace ns_AIProcess_PlayVoiceFile {

class BGSKeyword;
class BGSSoundOutput;
class BGSSoundDescriptorForm;
class TESIdleForm;
class LipSynchAnim;

// An interned string compared case-sensitively.
class BSFixedStringCS
{
public:
    unsigned int QLength() const;
    void* pData;
};


class BSSoundHandle
{
public:
    unsigned int uiID;
    bool bAssumeSuccess;
    int eState;
};

// One line of dialogue: its text, the face animation it uses and its voice file.
class DialogueResponse
{
public:
    BSFixedStringCS cText;                  // 00
    BGSKeyword* pAnimFaceArchType;          // 08
    unsigned short uiPercent;               // 10
    BSFixedString strVoice;                 // 18
    TESIdleForm* pSpeakerIdle;              // 20
    TESIdleForm* pListenIdle;               // 28
    BGSSoundDescriptorForm* pVoiceSound;    // 30
    bool bUseEmotion;                       // 38
    bool bSoundLip;                         // 39
    bool bEndonSceneEnd;                    // 3a
};

struct DialogueItem
{
    char pad00[0x20];
    void* pTopic;   // 20
};

// The high-process data the voice code touches.
struct HighProcessData
{
    char pad000[0x26c];
    unsigned int uiEyeTrackingID;       // 26c
    char pad270[0x158];
    float fVoiceTimer;                  // 3c8
    BSSoundHandle VoiceHandle;          // 3cc
    char pad3d8[0x60];
    DialogueItem* pSayToDialogueItem;   // 438
    char pad440[0x12c];
    bool bSayToPending;                 // 56c
    char pad56d[3];
    bool bVoicePlaying;                 // 570
};

// The process data the voice code reads (layout as in AIProcess.h; declared here for the member function).
class AIProcess
{
public:
    void PlayVoiceFile(DialogueResponse* apResponse, Actor* apActor, BGSSoundOutput* apOutputModel, bool abPCapcall);

    void* pMiddleLow;          // 00
    void* pMiddleHigh;         // 08
    HighProcessData* pHigh;    // 10
    char pad18[0xd0];
};

extern SettingT<INISettingCollection> bBackgroundLoadLipFiles;
extern SettingT<GameSettingCollection> fEyeHoldTimeDuringSpeaking;

namespace EyeTrackingService
{
    void TrackTargetFor(unsigned int auiID, float afDuration);
}

const char* BSFixedString_QString(const BSFixedString* apString);   // BSFixedString::QString
const LipSynchAnim* GetLipAnim_Util_HighProcessData(HighProcessData& arHigh);   // GetLipAnim_Util, file-local
bool AIProcess_GetWaitingforLipFile(const AIProcess* apProcess);               // AIProcess::GetWaitingforLipFile

float Actor_SpeakSoundFunction(Actor* apActor, const char* apSound, BSSoundHandle& arHandle, BGSKeyword* apKeyword, int aiLength,
                               bool abAlways, BGSSoundOutput* apOutputModel, bool abBackgroundLoad, bool abSoundLip, bool abPCapcall);
void TESObjectREFR_SetSayToTopic(Actor* apActor, void* apTopic);
void TESObjectREFR_SetSayToTopicInfo(Actor* apActor, DialogueItem* apItem, BGSSoundOutput* apOutputModel, int aiFlags);

// src: PC_PDB_2019 0x140e495d0
// Starts the response's voice file on the actor and records its length; unless the player is speaking, also sets the
// actor's emotion flag, starts eye tracking once the lip file is ready and passes on any pending say-to topic.
void AIProcess::PlayVoiceFile(DialogueResponse* apResponse, Actor* apActor, BGSSoundOutput* apOutputModel, bool abPCapcall)
{
    if (!pHigh || !apResponse || !apActor)
        return;

    bool bBackgroundLoad = abPCapcall ? false : bBackgroundLoadLipFiles.uValue.b;
    bool bSoundLip = apResponse->bSoundLip;
    BGSKeyword* pKeyword = apResponse->pAnimFaceArchType;

    const char* pVoice = BSFixedString_QString(&apResponse->strVoice);
    int iLength = apResponse->cText.QLength();
    pHigh->fVoiceTimer = Actor_SpeakSoundFunction(apActor, pVoice, pHigh->VoiceHandle, pKeyword, iLength, true, apOutputModel, bBackgroundLoad, bSoundLip, abPCapcall);

    if (abPCapcall)
        return;

    unsigned int& uFlags = *reinterpret_cast<unsigned int*>(apActor->m_uFlags);
    if (apResponse->bUseEmotion)
        uFlags |= 0x20000000;
    else
        uFlags &= ~0x20000000;

    pHigh->bVoicePlaying = true;
    if (!GetLipAnim_Util_HighProcessData(*pHigh) && AIProcess_GetWaitingforLipFile(this))
        return;

    EyeTrackingService::TrackTargetFor(pHigh->uiEyeTrackingID, fEyeHoldTimeDuringSpeaking.uValue.f);
    uFlags &= ~0x100;

    if (pHigh->bSayToPending)
    {
        if (pHigh->pSayToDialogueItem)
        {
            TESObjectREFR_SetSayToTopic(apActor, pHigh->pSayToDialogueItem->pTopic);
            TESObjectREFR_SetSayToTopicInfo(apActor, pHigh->pSayToDialogueItem, apOutputModel, 0);
        }
        pHigh->bSayToPending = false;
    }
}
}   // namespace ns_AIProcess_PlayVoiceFile

// @f4 0x140e49f10
namespace ns_AIProcess_ForceMountToLand {
// src: PC_PDB_2019 0x140e49f10
// bool AIProcess::ForceMountToLand(Actor& arActor) (Game/AI/Process/AIProcess.cpp): an actor in combat is flagged
// to dismount instead; otherwise, when the running package is at its flying-mount procedure, the package is told to
// land and the call reports it.

class AIProcess;

// src: PC_PDB_2019 (TESPackage, reduced)
class TESPackage
{
public:
    char unk00[0x2A];
    unsigned short usPackFlags2;   // 2A
    char unk2C[0xC0 - 0x2C];
    int iPackageType;              // C0
};

// src: PC_PDB_2019 (Actor, reduced: the ActorState flags at +0x134, the process at +0x300)
class Actor
{
public:
    bool IsInActiveCombat() const;

    char unk000[0x134];
    unsigned int uiActorStateFlags;   // 134
    char unk138[0x300 - 0x138];
    AIProcess* pCurrentProcess;       // 300
};

// AIProcess::GetPackageThatIsRunning
TESPackage* AIProcess_GetPackageThatIsRunning_AIProcess_2(const AIProcess* apProcess);

// The procedure list of every package type (indexed by the procedure index).
extern int* Procedure_Action[];

class AIProcess
{
public:
    static bool ForceMountToLand(Actor& arActor);

    int GetProcedureIndexRunning() const;
};

bool AIProcess::ForceMountToLand(Actor& arActor)
{
    bool bLanding = false;
    if (arActor.IsInActiveCombat()) {
        arActor.uiActorStateFlags |= 0x20;
    } else {
        AIProcess* pProcess = arActor.pCurrentProcess;
        if (pProcess) {
            TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_AIProcess_2(pProcess);
            if (pPackage) {
                int iType = pPackage->iPackageType;
                if (Procedure_Action[iType][pProcess->GetProcedureIndexRunning()] == 0x35) {
                    pPackage->usPackFlags2 |= 0x800;
                    bLanding = true;
                }
            }
        }
    }
    return bLanding;
}
}   // namespace ns_AIProcess_ForceMountToLand

// @f4 0x140e49fc0
namespace ns_AIProcess_SetIdleChatterTimer {
// AIProcess_SetIdleChatterTimer: sets the float at +0x36C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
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
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint32_t unk368;  // 368
    float    value;  // 36C
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetIdleChatterTimer(float a_value);
};

void Object::AIProcess_SetIdleChatterTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetIdleChatterTimer

// @f4 0x140e49fe0
namespace ns_AIProcess_GetIdleChatterTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset36C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[219];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetIdleChatterTimer
