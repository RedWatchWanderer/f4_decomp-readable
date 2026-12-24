// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <type_traits>
#include "BSSpinLock.h"
#include <new>

// @f4 0x140c97240
namespace ns_BSTScatterTableScrapAllocator_ctor_TESAudio {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_TESAudio(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_TESAudio

// @f4 0x140c97280
namespace ns_BSTScrapHashMap_BGSScene_float_ctor {
void BSTScatterTableBase_ctor_TESAudio(void*);

void* BSTScrapHashMap_BGSScene_float_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_TESAudio(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BGSScene_float_ctor

// @f4 0x140c973c0
namespace ns_BSTSmallArray_BGSMusicType_2_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BGSMusicType_2_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BGSMusicType_2_ctor

// @f4 0x140c974e0
namespace ns_TESAudio_DuckingMgmt_AttenInstancedIni_ctor {
uint64_t TESAudio_DuckingMgmt_InstancedIni_BuildSettingName(uint64_t);
uint64_t SettingT_INISettingCollection_ctor_char_float(uint64_t, uint64_t, float);

extern unsigned char TESAudio_DuckingMgmt_InstancedIni_vftable[];
extern unsigned char TESAudio_DuckingMgmt_AttenInstancedIni_vftable[];

uint64_t TESAudio_DuckingMgmt_AttenInstancedIni_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x22) - 0x22) = reinterpret_cast<uintptr_t>(TESAudio_DuckingMgmt_InstancedIni_vftable);
    const uint64_t callResult1 = TESAudio_DuckingMgmt_InstancedIni_BuildSettingName((arg1 + 0x22));
    SettingT_INISettingCollection_ctor_char_float(arg1 + 0x8, callResult1, arg5);
    *reinterpret_cast<uint16_t*>(arg1 + 0x20) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(TESAudio_DuckingMgmt_AttenInstancedIni_vftable);
    return arg1;
}
}   // namespace ns_TESAudio_DuckingMgmt_AttenInstancedIni_ctor

// @f4 0x140c97530
namespace ns_AudioPrefSetting_ctor {
// One INI preference setting (src: RTTI: SettingT<INIPrefSettingCollection>).
struct UnkSettingInner
{
    void* vtable;      // 0x00
    float value;       // 0x08
    char* name;        // 0x10
};

struct UnkSetting
{
    void* vtable;                            // 0x00
    float value;                             // 0x08
    char* name;                              // 0x10
    UnkSettingInner innerSetting;  // 0x18
    char firstName[0x0F];                    // 0x30
    char secondName[0x10];                   // 0x3F
};

// The collection every INI preference setting registers itself with (src: RTTI).
struct UnkSettingCollection
{
    virtual void Unknown00();
    virtual void Register(UnkSetting* setting);
};

extern char SettingT_INIPrefSettingCollection_vftable;            // vtable of the setting type (src: RTTI)
extern UnkSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern char* AudioPrefSetting_pIDPrefixC;           // first name prefix
extern char* AudioPrefSetting_pValPrefixC;           // second name prefix
extern char* AudioPrefSetting_pCategoryNameC;           // name suffix
extern uint32_t AudioPrefSetting_uiCount;        // number woven into the generated names
extern float real_3f800000;           // default value of the inner setting
extern __declspec(thread) int32_t etMemContextS_2;  // this thread's allocation context

int BSsprintf_char_u_int64_char(char* buffer, uint32_t size, const char* format, ...);
void SettingT_INIPrefSettingCollection_InitCollection();
void SettingT_INIPrefSettingCollection_ctor_char_float(UnkSettingInner* setting, const char* name, float value);

// Builds a pref setting and the sub-setting that shares its generated name.
UnkSetting* AudioPrefSetting_ctor(UnkSetting* setting)
{
    char* generatedName = setting->firstName;
    BSsprintf_char_u_int64_char(generatedName, 0x0F, "%s%u%s", AudioPrefSetting_pIDPrefixC, AudioPrefSetting_uiCount, AudioPrefSetting_pCategoryNameC);
    setting->name = generatedName;
    setting->value = 0.0f;
    setting->vtable = &SettingT_INIPrefSettingCollection_vftable;

    int32_t previousContext = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Register(setting);
    etMemContextS_2 = previousContext;

    BSsprintf_char_u_int64_char(setting->secondName, 0x10, "%s%u%s", AudioPrefSetting_pValPrefixC, AudioPrefSetting_uiCount, AudioPrefSetting_pCategoryNameC);
    SettingT_INIPrefSettingCollection_ctor_char_float(&setting->innerSetting, setting->secondName, real_3f800000);
    ++AudioPrefSetting_uiCount;
    return setting;
}
}   // namespace ns_AudioPrefSetting_ctor

// @f4 0x140c97740
namespace ns_TESAudio_DuckingMgmt_DuckingAttenSettings_ctor {
extern int BSsprintf_char_u_int64_char(char* buffer, size_t capacity, const char* format, ...);

struct FloatIniSetting {
    void* dispatch;
    union {
        float number;
        const char* text;
    } value;
    const char* key;

    void SettingT_INISettingCollection_ctor_char_float(const char* name, float initial);
};

namespace TESAudio {
namespace DuckingMgmt {

class InstancedIni {
public:
    virtual void Apply(const FloatIniSetting& setting) = 0;

    InstancedIni(const char* prefix, const char* suffix, const char* section, float initial)
    {
        char* key = name;
        if (prefix && strlen(prefix) + strlen(suffix) + strlen(section) < sizeof(name))
            BSsprintf_char_u_int64_char(key, sizeof(name), "%s%s%s", prefix, suffix, section);
        setting.SettingT_INISettingCollection_ctor_char_float(key, initial);
        state = 0;
    }

private:
    FloatIniSetting setting;
    unsigned short state;
    char name[64];
};

class AttenInstancedIni : public InstancedIni {
public:
    virtual void Apply(const FloatIniSetting& setting);
    AttenInstancedIni(const char* prefix, const char* suffix, const char* section, float initial)
        : InstancedIni(prefix, suffix, section, initial) {}
};

struct AttenuationSettings {
    AttenInstancedIni background, holotape, normalVoice, highVoice;
};

}
}

using TESAudio::DuckingMgmt::AttenuationSettings;

AttenuationSettings TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(const char* prefix, float background, float holotape,
                                 float normalVoice, float highVoice)
{
    using TESAudio::DuckingMgmt::AttenInstancedIni;
    AttenuationSettings settings = {
        AttenInstancedIni(prefix, "BGFXAtten", ":Audio", background),
        AttenInstancedIni(prefix, "HoloAtten", ":Audio", holotape),
        AttenInstancedIni(prefix, "NHLVAtten", ":Audio", normalVoice),
        AttenInstancedIni(prefix, "HLVAtten", ":Audio", highVoice)
    };
    return settings;
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenSettings_ctor

// @f4 0x140c979b0
namespace ns_TESAudio_DuckingMgmt_InstancedIni_ctor {
uint64_t TESAudio_DuckingMgmt_InstancedIni_BuildSettingName(uint64_t);
uint64_t SettingT_INISettingCollection_ctor_char_float(uint64_t, uint64_t, float);

extern unsigned char TESAudio_DuckingMgmt_InstancedIni_vftable[];

uint64_t TESAudio_DuckingMgmt_InstancedIni_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x22) - 0x22) = reinterpret_cast<uintptr_t>(TESAudio_DuckingMgmt_InstancedIni_vftable);
    const uint64_t callResult1 = TESAudio_DuckingMgmt_InstancedIni_BuildSettingName((arg1 + 0x22));
    SettingT_INISettingCollection_ctor_char_float(arg1 + 0x8, callResult1, arg5);
    *reinterpret_cast<uint16_t*>(arg1 + 0x20) = static_cast<uint16_t>(0);
    return arg1;
}
}   // namespace ns_TESAudio_DuckingMgmt_InstancedIni_ctor

// @f4 0x140c97a10
namespace ns_MenuModeCounterChangedEvent_ctor {
extern "C" {
    void BSFixedString_ctor_BSFixedString(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* MenuModeCounterChangedEvent_ctor(BSFixedString* self, void* arg_rdx, uint8_t arg_r8b) {
    BSFixedString_ctor_BSFixedString(self);
    self->unk_field_8 = arg_r8b;
    return self;
}
}   // namespace ns_MenuModeCounterChangedEvent_ctor

// @f4 0x140c97a80
namespace ns_NotInRegionFinder_ctor {
void BSTArrayBase_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* NotInRegionFinder_ctor(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = 0;
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((arg0 + 0x18) - 0x8)) = 0;
    BSTArrayBase_ctor((arg0 + 0x18));
    *reinterpret_cast<char**>((arg0 + 0x20)) = arg1;
    return arg0;
}
}   // namespace ns_NotInRegionFinder_ctor

// @f4 0x140c97ae0
namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_ctor {
template<int, int> class BSUntypedPointerHandle;
template<class Object, class Handle> class BSPointerHandle { unsigned handle; };
class TESObjectREFR {
public:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > Handle;
    Handle GetHandle();
};
class BSSoundHandle { unsigned iSoundID; bool bAssumeSuccess; unsigned char eState; };
class BGSScene;
class TESTopic {
public:
    char formAndFullName[48];
    unsigned char dialogueFlags, category;
    unsigned short subtype;
    static bool PlayerTopicInteresting(TESTopic* topic) {
        if (!topic || (topic->dialogueFlags & 6) == 2) return false;
        int type = topic->subtype;
        if (type >= 25 && type <= 45) return false;
        bool interesting = true;
        if (type >= 105 && (type <= 107 || unsigned(type - 110) <= 2)) interesting = false;
        return interesting;
    }
};
class BGSSoundOutput {
public:
    char formAndInterface[40];
    void *pAttenuation, *pSpeakerOutputArrays, *pEffectChain;
    unsigned uiFlags, eMode;
    bool AvoidsDucking() const { return static_cast<bool>((uiFlags >> 7) & 1); }
    bool Dialogue() const { return static_cast<bool>((uiFlags >> 6) & 1); }
};
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
namespace TESAudio { namespace VoiceCategoryMgmt {
bool IsInterestingScene(BGSScene*);
bool TopicIsNotInteresting(const TESTopic*);
class SpeechEntry {
    unsigned refs;
    TESObjectREFR::Handle SpeakerRef;
    BSSoundHandle VoiceSound;
    unsigned __int64 GraceEndTime;
    bool TreatAsDialogue, SceneInteresting, DoNotHighlight, AvoidsDucking, AtListener;
public:
    SpeechEntry(TESObjectREFR&, BSSoundHandle, BGSScene*, TESTopic*, const BGSSoundOutput*);
};
// src: PC_PDB_2019 0x140c97ae0
SpeechEntry::SpeechEntry(TESObjectREFR& arSpeakerRef, BSSoundHandle aVoiceSound, BGSScene* apVoiceScene, TESTopic* apTopic, const BGSSoundOutput* apOutputModel)
    : refs(0), SpeakerRef(arSpeakerRef.GetHandle()), VoiceSound(aVoiceSound), GraceEndTime(GetTickCount64() + 1000),
      TreatAsDialogue(false), SceneInteresting(false), DoNotHighlight(false), AvoidsDucking(apOutputModel && apOutputModel->AvoidsDucking()), AtListener(false) {
    if (&arSpeakerRef == TESObjectREFR_pPlayerRefr) DoNotHighlight = !TESTopic::PlayerTopicInteresting(apTopic);
    else if ((apOutputModel && ((apOutputModel->eMode == 1 && !(apOutputModel->uiFlags & 1)) || apOutputModel->Dialogue())) || (apTopic && (apTopic->dialogueFlags & 6) == 4)) TreatAsDialogue = true;
    else if (IsInterestingScene(apVoiceScene) || (apTopic && (apTopic->dialogueFlags & 6) == 6)) SceneInteresting = true;
    else DoNotHighlight = TopicIsNotInteresting(apTopic);
}
}}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_ctor

// @f4 0x140c97c30
namespace ns_HandleDetail_AsKeyStorage_dtor_TESAudio {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTScatterTableBase_dtor_PipboyMapData(void* self) throw();

struct Shared
{
    volatile long refCount;
    long pad[3];
    char body[8];
};

struct Holder
{
    void* pad;
    Shared* shared;

    void HandleDetail_AsKeyStorage_dtor_TESAudio();
};

void Holder::HandleDetail_AsKeyStorage_dtor_TESAudio()
{
        Shared* p = shared;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            BSTScatterTableBase_dtor_PipboyMapData(p->body);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_TESAudio

// @f4 0x140c97c90
namespace ns_HandleDetail_AsKeyStorage_dtor_TESAudio_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HandleDetail_AsKeyStorage_dtor_TESAudio_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
            if (value3 != 0xFFFFFFFF) {
                BSSoundHandle_FadeOutAndRelease((value1 + 0x4), 0x1F4);
            }
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_TESAudio_2

// @f4 0x140c97d00
namespace ns_BSStaticStringT_128_dtor {
struct BSStaticStringT_128_dtor_Target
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
    uint64_t unk80;
};

extern "C" void BSStaticStringT_128_dtor(BSStaticStringT_128_dtor_Target* self)
{
    if (self->unk80 != 0)
    {
        self->unk80 = 0;
    }
}
}   // namespace ns_BSStaticStringT_128_dtor

// @f4 0x140c97d20
namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_dtor {
struct BSStaticStringT_128_dtor_Target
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
    uint64_t unk80;
};

extern "C" void BSStringT_char_128_FixedLengthMemoryManagementPol_dtor(BSStaticStringT_128_dtor_Target* self)
{
    if (self->unk80 != 0)
    {
        self->unk80 = 0;
    }
}
}   // namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_dtor

// @f4 0x140c97d40
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_dtor {
// BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_dtor

// @f4 0x140c97d80
namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_dtor {
struct BSISoundOutputModel;  // BSISoundOutputModel
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSISoundOutputModelPtrArray::BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_dtor

// @f4 0x140c97dc0
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_dtor {
struct TESAudio_Anonymous_namespace_SnapshotEntry;  // TESAudio::`anonymous_namespace'::SnapshotEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESAudio::`anonymous_namespace'::SnapshotEntry, BSTArrayHeapAllocator>
struct TESAudio_Anonymous_namespace_SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESAudio_Anonymous_namespace_SnapshotEntryArray::BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_dtor

// @f4 0x140c97e00
namespace ns_BSTArray_dtor_TESAudio {
void BSTArray_Clear_TESAudio(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_TESAudio(void* apArg1)
{
    BSTArray_Clear_TESAudio(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_TESAudio

// @f4 0x140c97ea0
namespace ns_BSTBinaryHeap_dtor_TESAudio {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTBinaryHeap_dtor_TESAudio(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTBinaryHeap_dtor_TESAudio

// @f4 0x140c97ee0
namespace ns_BSTDefaultBinaryHeap_dtor_TESAudio {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTDefaultBinaryHeap_dtor_TESAudio(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTDefaultBinaryHeap_dtor_TESAudio

// @f4 0x140c9c2c0
namespace ns_BSTSingletonSDM_InitSDM_TESAudio {
extern "C" void* TESAudio_ScriptedMusicState_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_77;
extern "C" void* BSTSingletonSDMOpStaticBuffer_cBuffer_155;
extern "C" uint32_t cBuffer_16_TESAudio;
extern "C" char cBuffer_40_TESAudio;
extern "C" void BSTArrayBase_ctor(void* self);

extern "C" void BSTSingletonSDM_InitSDM_TESAudio()
{
    if (BSTSingletonSDMBase_pinstanceS_77 != nullptr) {
        return;
    }
    void* vtable = &TESAudio_ScriptedMusicState_vftable;
    void* obj = &BSTSingletonSDMOpStaticBuffer_cBuffer_155;
    cBuffer_16_TESAudio = 0x80000000U;
    BSTSingletonSDMBase_pinstanceS_77 = obj;
    BSTSingletonSDMOpStaticBuffer_cBuffer_155 = vtable;
    BSTArrayBase_ctor(&cBuffer_40_TESAudio);
    BSTSingletonSDMBase_pinstanceS_77 = obj;
}
}   // namespace ns_BSTSingletonSDM_InitSDM_TESAudio

// @f4 0x140c9c320
namespace ns_BSTSingletonSDMBase_InitSDM_TESAudio {
extern "C" void* TESAudio_ScriptedMusicState_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_77;
extern "C" void* BSTSingletonSDMOpStaticBuffer_cBuffer_155;
extern "C" uint32_t cBuffer_16_TESAudio;
extern "C" char cBuffer_40_TESAudio;
extern "C" void BSTArrayBase_ctor(void* self);

extern "C" void BSTSingletonSDMBase_InitSDM_TESAudio()
{
    if (BSTSingletonSDMBase_pinstanceS_77 != nullptr) {
        return;
    }
    void* vtable = &TESAudio_ScriptedMusicState_vftable;
    void* obj = &BSTSingletonSDMOpStaticBuffer_cBuffer_155;
    cBuffer_16_TESAudio = 0x80000000U;
    BSTSingletonSDMBase_pinstanceS_77 = obj;
    BSTSingletonSDMOpStaticBuffer_cBuffer_155 = vtable;
    BSTArrayBase_ctor(&cBuffer_40_TESAudio);
    BSTSingletonSDMBase_pinstanceS_77 = obj;
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TESAudio

// @f4 0x140c9c380
namespace ns_TESAudio_DuckingMgmt_InstancedIni_InitSettingHandler {
void TESAudio_DuckingMgmt_InstancedIni_RegisterII(char*, char*);
void SettingHandlerMap_InstallSettingHandler(char*, char*);
extern char TESAudio_DuckingMgmt_InstancedIni_HandleINIChange_address[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void TESAudio_DuckingMgmt_InstancedIni_InitSettingHandler(char* arg0)
{
    TESAudio_DuckingMgmt_InstancedIni_RegisterII((arg0 + 0x8), arg0);
    SettingHandlerMap_InstallSettingHandler((arg0 + 0x8), TESAudio_DuckingMgmt_InstancedIni_HandleINIChange_address);
}
}   // namespace ns_TESAudio_DuckingMgmt_InstancedIni_InitSettingHandler

// @f4 0x140c9c3b0
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140c9c3f0
namespace ns_BSTArray_InitialReserve_TESAudio {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_TESAudio(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_TESAudio(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace ns_BSTArray_InitialReserve_TESAudio

// @f4 0x140c9c530
namespace ns_TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers {
extern void TESAudio_DuckingMgmt_InstancedIni_HandleINIChange(void* target);
extern void TESAudio_DuckingMgmt_InstancedIni_RegisterII(void* target, void* owner);
extern void SettingHandlerMap_InstallSettingHandler(void* target, void (*callback)(void*));

struct AudioCallbackEntry {
    void Register() {
        TESAudio_DuckingMgmt_InstancedIni_RegisterII(&unk08, this);
        SettingHandlerMap_InstallSettingHandler(&unk08, TESAudio_DuckingMgmt_InstancedIni_HandleINIChange);
    }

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
};

// src: reasoned
void RegisterAudioCallbackEntries(AudioCallbackEntry* entries) {
    entries[0].Register();
    entries[1].Register();
    entries[2].Register();
    entries[3].Register();
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers

// @f4 0x140c9c5e0
namespace ns_BSTSingletonSDM_KillSDM_TESAudio {
// TESAudio::ScriptedMusicState: the singleton object (destroyed through its virtual destructor).
class TESAudio_ScriptedMusicState {
public:
    virtual ~TESAudio_ScriptedMusicState();
};

extern TESAudio_ScriptedMusicState* BSTSingletonSDMBase_pinstanceS_77_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer>
struct TESAudio_ScriptedMusicStateSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void TESAudio_ScriptedMusicStateSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_77_global) {
        BSTSingletonSDMBase_pinstanceS_77_global->~TESAudio_ScriptedMusicState();
        BSTSingletonSDMBase_pinstanceS_77_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_TESAudio

// @f4 0x140c9c610
namespace ns_BSTSingletonSDMBase_KillSDM_TESAudio {
// TESAudio::ScriptedMusicState: the singleton object (destroyed through its virtual destructor).
class TESAudio_ScriptedMusicState {
public:
    virtual ~TESAudio_ScriptedMusicState();
};

extern TESAudio_ScriptedMusicState* BSTSingletonSDMBase_pinstanceS_77_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState>>>
struct TESAudio_ScriptedMusicStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void TESAudio_ScriptedMusicStateSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_77_global) {
        BSTSingletonSDMBase_pinstanceS_77_global->~TESAudio_ScriptedMusicState();
        BSTSingletonSDMBase_pinstanceS_77_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_TESAudio

// @f4 0x140c9c650
namespace ns_NonDialogSubCategory_Matches {
struct Callback
{
    virtual void unknown000();
    virtual bool unknown008();
};

extern Callback* NonDialogSubCategory_pNonDialogVoiceCategory;

bool NonDialogSubCategory_Matches(const void* first, const void* second)
{
    if (second != first)
    {
        Callback* callback = NonDialogSubCategory_pNonDialogVoiceCategory;
        if (callback != NULL && callback->unknown008())
            return true;
        return false;
    }
    return true;
}
}   // namespace ns_NonDialogSubCategory_Matches

// @f4 0x140c9c680
namespace ns_BSTBinaryHeap_MoveDown_TESAudio {
// BSTBinaryHeap::MoveDown  // src: PDB 1.10.155

namespace TESAudio {

struct Snapshot;

// One heap element: the snapshot it orders and one opaque word.
struct SnapshotEntry {
    Snapshot* snapshot;
    uint64_t unk08;
};

struct Snapshot {
    uint8_t unk00[0x50];
    uint8_t priority;
};

struct SnapshotCompareFunctor {
    bool operator()(const SnapshotEntry& left, const SnapshotEntry& right) const {
        return left.snapshot->priority > right.snapshot->priority;
    }
};

} // namespace TESAudio

struct Heap {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    TESAudio::SnapshotCompareFunctor compare;
};

uint32_t BSTBinaryHeap_MoveDown_TESAudio(Heap* heap, uint32_t index) {
    if (index >= heap->base.size / 2)
        return index;

    TESAudio::SnapshotEntry temp;
    memcpy_s(&temp, sizeof(temp),
        &static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[index],
        sizeof(temp));

    uint32_t original = index;
    while (index < heap->base.size / 2) {
        uint32_t child = index * 2 + 1;
        if (child < heap->base.size - 1
            && heap->compare(static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child],
                static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child + 1]))
            ++child;
        if (heap->compare(static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child], temp))
            break;
        memcpy_s(&static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[index], sizeof(temp),
            &static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child], sizeof(temp));
        index = child;
    }

    if (index != original)
        memcpy_s(&static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[index], sizeof(temp),
            &temp, sizeof(temp));
    return index;
}
}   // namespace ns_BSTBinaryHeap_MoveDown_TESAudio

// @f4 0x140c9c790
namespace ns_BSTArray_MoveItems_TESAudio {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMenuModeCounterChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMenuModeCounterChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_TESAudio

// @f4 0x140c9c7c0
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_MoveItems {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_MoveItems

// @f4 0x140c9c800
namespace ns_BSTArray_MoveItems_TESAudio_2 {
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_TESAudio_2

// @f4 0x140c9c830
namespace ns_BSTBinaryHeap_MoveUp_TESAudio {
extern "C" __declspec(dllimport) errno_t __cdecl memcpy_s(
    void* destination, size_t destinationSize, const void* source, size_t count);

// src: RTTI
class BGSSoundCategorySnapshot {
    std::aligned_storage<0x50, 8>::type formData;

public:
    uint8_t priority;  // src: reasoned from the snapshot heap comparison
};

namespace TESAudio {
namespace {

// src: PC_PDB_2019 0x140c9c830
struct SnapshotEntry {
    const BGSSoundCategorySnapshot* snapshot;  // src: TESAudio::PushCategorySnapshot
    float transitionSeconds;                   // src: TESAudio::PushCategorySnapshot
};

// src: PC_PDB_2019 0x140c9c830
struct SnapshotCompareFunctor {
    bool operator()(const SnapshotEntry& parent, const SnapshotEntry& entry) const
    {
        return parent.snapshot->priority > entry.snapshot->priority;
    }
};

}  // namespace
}  // namespace TESAudio

// src: PC_PDB_2019 0x140c9c830
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 0x140c9c830
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : private Compare {
protected:
    uint32_t MoveUp(uint32_t aiIndex);

private:
    BSTArray<T, Allocator> HeapArray;
};

// src: PC_PDB_2019 0x140c9c830
template <>
uint32_t BSTBinaryHeap<TESAudio::SnapshotEntry, TESAudio::SnapshotCompareFunctor,
                       BSTArrayHeapAllocator>::MoveUp(uint32_t aiIndex)
{
    if (aiIndex == 0)
        return 0;

    TESAudio::SnapshotEntry tempBuffer;
    memcpy_s(&tempBuffer, sizeof tempBuffer, &HeapArray[aiIndex], sizeof tempBuffer);

    const uint32_t originalIndex = aiIndex;
    while (aiIndex > 0) {
        const uint32_t parentIndex = (aiIndex - 1) / 2;
        if (!(*this)(HeapArray[parentIndex], tempBuffer))
            break;

        memcpy_s(&HeapArray[aiIndex], sizeof tempBuffer, &HeapArray[parentIndex],
                 sizeof tempBuffer);
        aiIndex = parentIndex;
    }

    if (aiIndex != originalIndex)
        memcpy_s(&HeapArray[aiIndex], sizeof tempBuffer, &tempBuffer, sizeof tempBuffer);

    return aiIndex;
}
}   // namespace ns_BSTBinaryHeap_MoveUp_TESAudio

// @f4 0x140c9c900
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSSoundHandle {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BSSoundHandle()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSSoundHandle

// @f4 0x140c9c910
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_BGSSoundCategory {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_BGSSoundCategory()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_BGSSoundCategory

// @f4 0x140c9c920
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_TESAudio_SnapTransitionData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_TESAudio_SnapTransitionData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_TESAudio_SnapTransitionData

// @f4 0x140c9c930
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSScene_float_TESAudio {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSScene_float_TESAudio()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSScene_float_TESAudio

// @f4 0x140c9c940
namespace ns_BSTScatterTableKernel_NoOpFunctor_Setting_TESAudio_DuckingMgmt_InstancedIni {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Setting_TESAudio_DuckingMgmt_InstancedIni()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Setting_TESAudio_DuckingMgmt_InstancedIni

// @f4 0x140c9c950
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESAudio {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESAudio()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESAudio

// @f4 0x140c9c960
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESAudio_2 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESAudio_2()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESAudio_2

// @f4 0x140c9c970
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType

// @f4 0x140c9c980
namespace ns_BSTPriorityQueue_Peek_TESAudio_SnapshotEntry {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" bool BSTPriorityQueue_Peek_TESAudio_SnapshotEntry(TargetStruct* self, uint64_t* dest)
{
    if (self->unk10 == 0)
    {
        return false;
    }

    TargetStruct* ptr = (TargetStruct*)self->unk00;
    dest[0] = ptr->unk00;
    dest[1] = ptr->unk08;

    return true;
}
}   // namespace ns_BSTPriorityQueue_Peek_TESAudio_SnapshotEntry

// @f4 0x140c9c9a0
namespace ns_BSTBinaryHeap_PeekImpl_TESAudio_SnapshotEntry {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" bool BSTBinaryHeap_PeekImpl_TESAudio_SnapshotEntry(TargetStruct* self, uint64_t* dest)
{
    if (self->unk10 == 0)
    {
        return false;
    }

    TargetStruct* ptr = (TargetStruct*)self->unk00;
    dest[0] = ptr->unk00;
    dest[1] = ptr->unk08;

    return true;
}
}   // namespace ns_BSTBinaryHeap_PeekImpl_TESAudio_SnapshotEntry

// @f4 0x140c9c9c0
namespace ns_CategoryPrefSettingApplier_ProcessEvent {
// Resolves the object described by an id into an out parameter.
// src: reasoned name
extern "C" bool GetSliderSettingFor(int32_t id, void** result);

// The lookup request: the object to resolve and a caller word.
// src: reasoned name
struct Request {
    void* object;      // 0x00
    uint32_t word08;   // 0x08
};

// The resolved object: its lookup id and the field written here.
// src: reasoned name
struct Resolved {
    uint8_t pad00[0x14];
    int32_t id;        // 0x14
    uint8_t pad18[0x08];
    uint32_t field20;  // 0x20
};

// Copies the request word onto the resolved object.
// src: reasoned name
int32_t Request_Resolve(void* self, Request* request)
{
    void* result = NULL;
    if (request->object != NULL
        && GetSliderSettingFor(((Resolved*)request->object)->id, &result)
        && result != NULL) {
        ((Resolved*)result)->field20 = request->word08;
    }
    return 0;
}
}   // namespace ns_CategoryPrefSettingApplier_ProcessEvent

// @f4 0x140c9ca10
namespace ns_CellAcousticSpaceListener_ProcessEvent {
struct Arg_c9ca10 {
    uint32_t unk00;
    uint32_t id;
    uint32_t unk08;
};

struct Form_c9ca10 {
    uint8_t unk00[0x1a];
    uint8_t type;
    uint8_t unk1b[0x40 - 0x1b];
    uint8_t flags;
};

struct Obj_c9ca10 {
    uint8_t unk00[8];
    uint32_t state;
};

extern BSSpinLock SpaceLock_2;
extern void* pCurrentCellSpace;
extern uint32_t hCurrentSpaceRef_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

extern "C" Form_c9ca10* __fastcall TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* __fastcall TESObjectCELL_GetAcousticSpace(Form_c9ca10* form);
extern "C" void __fastcall TESAudio_ClearAcousticSpace(void* p);
extern "C" void __fastcall BGSAcousticSpaceListener_ClearStack();
extern "C" void __fastcall BGSAcousticSpaceListener_EnableDelayedRemoval(uint8_t flag);

uint64_t __fastcall target(Obj_c9ca10* self, Arg_c9ca10* arg) {
    Form_c9ca10* raw = TESForm_GetFormByNumericID(arg->id);
    Form_c9ca10* obj = (raw->type == 0x3f) ? raw : 0;
    if (!obj) {
        return 0;
    }
    void* r = TESObjectCELL_GetAcousticSpace(obj);
    SpaceLock_2.Lock();
    if (arg->unk08 == 0) {
        if (self->state == 1 || (self->state == 2 && (obj->flags & 1))) {
            TESAudio_ClearAcousticSpace(0);
            BGSAcousticSpaceListener_ClearStack();
        }
        self->state = 0;
        pCurrentCellSpace = r;
        BGSAcousticSpaceListener_EnableDelayedRemoval(1);
    } else {
        pCurrentCellSpace = 0;
        if (r && hCurrentSpaceRef_2 == BSUntypedPointerHandle_21_5_hNull) {
            TESAudio_ClearAcousticSpace(r);
        }
        self->state = (obj->flags & 1) ? 1 : 2;
        BGSAcousticSpaceListener_EnableDelayedRemoval(0);
        if (obj->flags & 1) {
            BGSAcousticSpaceListener_ClearStack();
        }
    }
    SpaceLock_2.Unlock();
    return 0;
}
}   // namespace ns_CellAcousticSpaceListener_ProcessEvent

// @f4 0x140c9cb30
namespace ns_PlayerOPMMgr_HotloadRefresher_ProcessEvent {
// The global array's allocator.  src: reasoned name
extern "C" BSTArrayHeapAllocator PlayerOPMMgr_OPMArray;

// The global array's element count.  src: reasoned name
extern "C" unsigned int PlayerOPMMgr_OPMArray_iSize;

// The table of event listeners.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_17;

// Notifies the listeners for one event.  src: reasoned name
extern "C" void TESDataHandler_ForEachFormOfType_lambda_4d886659(void* aTable, int aEvent, void* aContext);

// Releases the global array and reports the event.
// src: reasoned name
int PlayerOPMMgr_HotloadRefresher_ProcessEvent(void* a1, void* a2, void* a3)
{
    if (PlayerOPMMgr_OPMArray.data)
    {
        PlayerOPMMgr_OPMArray.Deallocate();
        PlayerOPMMgr_OPMArray_iSize = 0;
    }

    void* context;
    TESDataHandler_ForEachFormOfType_lambda_4d886659(BSTSingletonSDMBase_pinstanceS_17, 0x87, &context);
    return 0;
}
}   // namespace ns_PlayerOPMMgr_HotloadRefresher_ProcessEvent

// @f4 0x140c9cd30
namespace ns_BSTBinaryHeap_PushImpl_TESAudio_SnapshotEntry {
struct PairEntry
{
    void* first;
    void* second;
};

struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTBinaryHeap_MoveUp_TESAudio(PairEntryArray* array, uint32_t index);

bool BSTBinaryHeap_PushImpl_TESAudio_SnapshotEntry(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    bool added = index != uint32_t(-1);
    if (added)
        BSTBinaryHeap_MoveUp_TESAudio(array, index);
    return added;
}
}   // namespace ns_BSTBinaryHeap_PushImpl_TESAudio_SnapshotEntry

// @f4 0x140c9ce60
namespace ns_BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance {
// What an event sink decides after it has handled an event.
enum BSEventNotifyControl : int;

// A sink for one kind of game event; an event source hands the events to its sinks.
template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual BSEventNotifyControl ProcessEvent(const Event& a_event, BSTEventSource<Event>* a_source) = 0;
};

struct BGSActorCellEvent;
struct BGSActorDeathEvent;

class Actor;
class BGSMusicType;

// Something only one of exists: the first caller constructs it, other threads wait for it.
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Changes the music that follows the player.
class BGSPlayerMusicChanger : public BSTEventSink<BGSActorCellEvent>, public BSTEventSink<BGSActorDeathEvent>, public BSTSingletonImplicit<BGSPlayerMusicChanger>
{
public:
    BGSPlayerMusicChanger()
        : pPlayer(0), pLastCellMusic(0)
    {
    }

    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& a_event, BSTEventSource<BGSActorCellEvent>* a_source) override;
    virtual BSEventNotifyControl ProcessEvent(const BGSActorDeathEvent& a_event, BSTEventSource<BGSActorDeathEvent>* a_source) override;

private:
    Actor* pPlayer;                 // 0x10
    BGSMusicType* pLastCellMusic;   // 0x18
};

extern long BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_initBarrier;                         // initBarrier: 0 not built, 1 being built, 2 built
extern BGSPlayerMusicChanger BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_instance;        // instance
extern unsigned int BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_local_static_guard;                 // instance's constructed flag
extern void atexit_BSTSingletonImplicit_instance_TESAudio();                       // destroys the instance at exit

// src: PC_PDB_2019 0x140c9ce60
template <class T>
T& BSTSingletonImplicit<T>::QInstance()
{
    long state = BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_initBarrier;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_initBarrier, 1, 0);
        if (state == 1)
        {
            // Another thread is still constructing the instance: let it run.
            unsigned int spin = 0;
            for (;;)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                    Sleep(1);
                const long newState = BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_initBarrier;
                state = newState;
                if (newState != 1)
                    break;
            }
        }
    }

    unsigned int flags = BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_local_static_guard;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_local_static_guard = flags;
        new (&BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_instance) BGSPlayerMusicChanger();
        atexit(atexit_BSTSingletonImplicit_instance_TESAudio);
    }

    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_initBarrier = 2;
    }
    return BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_instance;
}

template class BSTSingletonImplicit<BGSPlayerMusicChanger>;
}   // namespace ns_BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance
