// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "Setting.h"
#include "TESForm.h"
#include <string.h>
#include <new>
#include <type_traits>
#include "BSPointerHandle.h"
#include <stdarg.h>
#include <stdio.h>
#include "TESObjectREFR.h"

// @f4 0x140c8bdf0
namespace ns_lambda_3917b636_operator_call_TESAudio {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_TESAudio(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_TESAudio

// @f4 0x140c8be40
namespace ns_lambda_4b841932_operator_call_TESAudio {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_TESAudio(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_TESAudio

// @f4 0x140c8d100
namespace ns_TESAudio_AudioThreadPostProc {
namespace BSResource {
class IEntryDB
{
public:
    bool LoadIfSameOrBetter(unsigned int priority, bool wait);
};
}
extern BSResource::IEntryDB* BSTSingletonSDMBase_pinstanceS_22;     // entry database served while the audio system waits

// Callback given to BSAudioManager::Initialize.
void TESAudio_AudioThreadPostProc()
{
    BSTSingletonSDMBase_pinstanceS_22->LoadIfSameOrBetter(1, true);
}
}   // namespace ns_TESAudio_AudioThreadPostProc

// @f4 0x140c8d120
namespace ns_TESAudio_HandleParentedSoundMarkers {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : raw(aRhs.raw) {}
    bool operator==(const BSPointerHandle& aRhs) const { return raw.iHandle == aRhs.raw.iHandle; }
    bool operator!=(const BSPointerHandle& aRhs) const { return raw.iHandle != aRhs.raw.iHandle; }

    Handle raw;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    BSPointerHandle<TESObjectREFR> GetAcousticParent() const;
};

namespace TESAudio {
    bool HandleParentedSoundMarkers(TESObjectREFR& arMarkerRef, bool aAttach);
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the null handle
extern BSPointerHandle<TESObjectREFR> hCurrentSpaceRef_2;   // hCurrentSpaceRef
extern BSSpinLock SpaceLock_2;                       // SpaceLock

void RegisterAcousticChildMarker_TESAudio(BSPointerHandle<TESObjectREFR> aSpaceHndl, BSPointerHandle<TESObjectREFR> aMarkerHndl);   // RegisterAcousticChildMarker
void UnregisterAcousticChildMarker_TESAudio(BSPointerHandle<TESObjectREFR> aSpaceHndl, BSPointerHandle<TESObjectREFR> aMarkerHndl);   // UnregisterAcousticChildMarker

// src: PC_PDB_2019 0x140c8d120
bool TESAudio::HandleParentedSoundMarkers(TESObjectREFR& arMarkerRef, bool aAttach)
{
    bool bResult = false;
    BSPointerHandle<TESObjectREFR> spaceHndl = arMarkerRef.GetAcousticParent();
    if (spaceHndl != BSUntypedPointerHandle_21_5_hNull) {
        if (aAttach) {
            RegisterAcousticChildMarker_TESAudio(spaceHndl, arMarkerRef.GetHandle());
            BSAutoLock<BSSpinLock> lock(SpaceLock_2);
            bResult = spaceHndl != hCurrentSpaceRef_2;
        } else {
            UnregisterAcousticChildMarker_TESAudio(spaceHndl, arMarkerRef.GetHandle());
        }
    }
    return bResult;
}
}   // namespace ns_TESAudio_HandleParentedSoundMarkers

// @f4 0x140c8d200
namespace ns_TESAudio_LockAcousticSpace {
void BSSpinLock_Lock(void* lock, const char* id);

extern unsigned char bLockAcousticSpace;
extern int SpaceLock_2;
extern long SpaceLock_uiLockCount;

void TESAudio_LockAcousticSpace(uint8_t value)
{
    BSSpinLock_Lock(&SpaceLock_2, 0);
    bLockAcousticSpace = value;
    int count = SpaceLock_uiLockCount;
    int remaining = count - 1;
    if (remaining == 0)
    {
        SpaceLock_2 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&SpaceLock_uiLockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&SpaceLock_uiLockCount);
    }
}
}   // namespace ns_TESAudio_LockAcousticSpace

// @f4 0x140c8d260
namespace ns_TESAudio_SetAcousticSpace {
extern "C" {
    void BSSoundHandle_Stop(void* p);
    void BSSoundHandle_Release(void* p, bool b);
    uint16_t BSAudioUtil_ClampFadeTimeSeconds(float f);
    void BSSoundHandle_FadeOutAndRelease(void* p, uint16_t v);
    void* BSAudioManager_QInstance();
    void BSAudioManager_ApplyReverbType(void* a, int b, void* c, uint32_t d);
    void BSAudioManager_GetSoundHandle(void* a, void* b, void* c, float d, int e, uint64_t f);
    void BSSoundHandle_FadeInPlay(void* p, uint16_t v);
    char* BGSAudio_QWeatherSoundCategory();
    void BSSoundCategoryHandle_ctor(void* dst, void* src);
    void BSSoundCategoryHandle_FadeTo(void* a, int b, uint16_t c, uint16_t d);

    extern BSSpinLock SpaceLock_2;
    extern void* pCurrentSpace;
    extern uint8_t AmbientLoop[];
    extern float fASFadeOutTime_uValue_str;
    extern float fReverbTransitionTime_uValue_str;
    extern float fASFadeInTime_uValue_str;
    extern void* pReverbOverride;
    extern uint16_t WeatherFadeOutMS;
    extern uint16_t WeatherFadeInMS;
    struct Mgr898 {
        uint64_t unk[0x3c]; // 0x1e0
        uint32_t val_1e0;
    };
    extern Mgr898* BSTSingletonSDMBase_pinstanceS_26;
}

struct Obj {
    uint64_t unk00[13]; // 0x68
    uint8_t* ptr_68;    // +0x68
    uint64_t unk70;
    uint8_t* ptr_78;    // +0x78
    uint16_t val_80;    // +0x80
};

void fn_140c8d260(Obj* self) {
    BSAutoLock<BSSpinLock> guard(SpaceLock_2);
    if (pCurrentSpace == self) {
        return;
    }
    if (BSTSingletonSDMBase_pinstanceS_26->val_1e0 > 0) {
        BSSoundHandle_Stop(AmbientLoop);
        BSSoundHandle_Release(AmbientLoop, true);
    } else {
        uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(fASFadeOutTime_uValue_str);
        BSSoundHandle_FadeOutAndRelease(AmbientLoop, v);
    }
    uint8_t* ptr78 = self->ptr_78;
    if (ptr78 && !pReverbOverride) {
        uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(fReverbTransitionTime_uValue_str);
        BSAudioManager_ApplyReverbType(BSAudioManager_QInstance(), 0, ptr78 + 0x20, v);
    }
    if (self->ptr_68) {
        BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), AmbientLoop, self->ptr_68 + 0x20, 0.0f, 0x82, 0);
        uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(fASFadeInTime_uValue_str);
        BSSoundHandle_FadeInPlay(AmbientLoop, v);
    }
    char* p = BGSAudio_QWeatherSoundCategory();
    if (p) {
        uint64_t tmp;
        BSSoundCategoryHandle_ctor(&tmp, p + 0x30);
        uint16_t a = self->val_80;
        uint16_t b = (a == 0) ? WeatherFadeInMS : WeatherFadeOutMS;
        BSSoundCategoryHandle_FadeTo(&tmp, 0, a, b);
    }
    pCurrentSpace = self;
}
}   // namespace ns_TESAudio_SetAcousticSpace

// @f4 0x140c8d3f0
namespace ns_TESAudio_ClearAcousticSpace {
class BSIReverbType {};
class BSISoundCategory {};
struct BSSoundHandle {
    uint8_t opaque;
};
struct BGSReverbParameters { uint8_t pad00[0x20]; BSIReverbType reverbType; };
struct UIPanel { uint8_t unk00[0x1e0]; uint32_t itemCount; };

extern void BSSoundHandle_Stop(void*);
extern bool BSSoundHandle_Release(void*, bool);
extern bool BSSoundHandle_FadeOutAndRelease(void*, unsigned short);
extern unsigned short BSAudioUtil_ClampFadeTimeSeconds(float);
extern void BSAudioManager_ApplyReverbType(void*, uint32_t, const BSIReverbType*, uint32_t);
extern void BSSoundCategoryHandle_ctor(void*, void*);
extern void BSSoundCategoryHandle_FadeTo(void*, uint32_t, uint32_t, uint32_t);

extern BSSpinLock SpaceLock_2;
extern bool bLockAcousticSpace;
extern void* pCurrentSpace;
extern unsigned short WeatherFadeInMS;
extern uint32_t hCurrentSpaceRef_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern const float fASFadeOutTime_uValue_str;
extern const float fReverbTransitionTime_uValue_str;
extern BSSoundHandle AmbientLoop;
extern UIPanel* BSTSingletonSDMBase_pinstanceS_26;
extern BGSReverbParameters* pReverbOverride;
extern "C" void* BGSAudio_QDefaultReverb();
extern "C" void* BSAudioManager_QInstance();
extern "C" void* BGSAudio_QWeatherSoundCategory();
extern "C" void UpdateAcousticChildMarkers_TESAudio(uint32_t*, bool);

// src: PC_PDB_2019 0x140c8d3f0
void TESAudio_ClearAcousticSpace(void* apSpace)
{
    unsigned int zero = 0;
    SpaceLock_2.Lock();
    if (!bLockAcousticSpace) {
        void* current = pCurrentSpace;
        if (current && (!apSpace || apSpace == current)) {
            UIPanel* panel = BSTSingletonSDMBase_pinstanceS_26;
            if (panel && panel->itemCount > zero) {
                BSSoundHandle_Stop(&AmbientLoop);
                BSSoundHandle_Release(&AmbientLoop, true);
            } else {
                unsigned short fade = BSAudioUtil_ClampFadeTimeSeconds(fASFadeOutTime_uValue_str);
                BSSoundHandle_FadeOutAndRelease(&AmbientLoop, fade);
            }
            BGSReverbParameters* reverb = pReverbOverride;
            if (!reverb) reverb = (BGSReverbParameters*)BGSAudio_QDefaultReverb();
            if (reverb) {
                const BSIReverbType* type = reverb ? &reverb->reverbType : 0;
                unsigned short fade = BSAudioUtil_ClampFadeTimeSeconds(fReverbTransitionTime_uValue_str);
                void* manager = BSAudioManager_QInstance();
                BSAudioManager_ApplyReverbType(manager, 0, type, fade);
            }
            void* category = BGSAudio_QWeatherSoundCategory();
            if (category) {
                uint64_t handle;
                BSSoundCategoryHandle_ctor(&handle, (char*)category + 0x30);
                BSSoundCategoryHandle_FadeTo(&handle, false, 0, WeatherFadeInMS);
            }
            uint32_t local = hCurrentSpaceRef_2;
            pCurrentSpace = (void*)zero;
            UpdateAcousticChildMarkers_TESAudio(&local, false);
            hCurrentSpaceRef_2 = BSUntypedPointerHandle_21_5_hNull;
        }
    }
    SpaceLock_2.Unlock();
}
}   // namespace ns_TESAudio_ClearAcousticSpace

// @f4 0x140c8d570
namespace ns_TESAudio_QCurrentAcousticSpace {
extern long SpaceLock_2;
extern long SpaceLock_uiLockCount;
extern void* pCurrentSpace;

void BSSpinLock_Lock(long*, int);

void* TESAudio_QCurrentAcousticSpace()
{
    BSSpinLock_Lock(&SpaceLock_2, 0);
    long count = SpaceLock_uiLockCount;
    void* object = pCurrentSpace;
    long remaining = count - 1;
    if (remaining == 0)
    {
        SpaceLock_2 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&SpaceLock_uiLockCount, remaining, count);
        return object;
    }
    else
    {
        _InterlockedDecrement(&SpaceLock_uiLockCount);
        return object;
    }
}
}   // namespace ns_TESAudio_QCurrentAcousticSpace

// @f4 0x140c8d5d0
namespace ns_TESAudio_QCurrentSpaceIsExterior {
extern BSSpinLock SpaceLock_2;
extern uint32_t SpaceLock_uiLockCount;
extern uint8_t* pCurrentSpace;

void BSSpinLock_Lock(BSSpinLock* lock, int flags);

bool TESAudio_QCurrentSpaceIsExterior()
{
    BSSpinLock_Lock(&SpaceLock_2, 0);

    bool result;
    if (pCurrentSpace != nullptr && pCurrentSpace[0x82] != 0)
        result = false;
    else
        result = true;

    uint32_t count = SpaceLock_uiLockCount;
    uint32_t next = count - 1;
    if (next == 0)
    {
        SpaceLock_2.owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&SpaceLock_uiLockCount, next, count);
    }
    else
    {
        _InterlockedDecrement((long*)&SpaceLock_uiLockCount);
    }

    return result;
}
}   // namespace ns_TESAudio_QCurrentSpaceIsExterior

// @f4 0x140c8d640
namespace ns_TESAudio_EnterAcousticSpaceBound {
struct Struct {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint64_t m_o18;
    uint64_t m_o20;
    uint64_t m_o28;
    uint64_t m_o30;
    uint64_t m_o38;
    uint64_t m_o40;
    uint64_t m_o48;
    uint64_t m_o50;
    uint64_t m_o58;
    uint64_t m_o60;
    uint64_t m_o68;
    uint64_t m_o70;
    uint64_t m_o78;
    uint64_t m_o80;
    uint64_t m_o88;
    uint64_t m_o90;
    uint64_t m_o98;
    uint64_t m_oa0;
    uint64_t m_oa8;
    uint64_t m_ob0;
    uint64_t m_ob8;
    uint64_t m_oc0;
    uint64_t m_oc8;
    uint64_t m_od0;
    uint64_t m_od8;
    void* m_oe0;
};

extern BSSpinLock SpaceLock_2;
extern uint32_t hCurrentSpaceRef_2;

void TESObjectREFR_GetHandle(void*, uint32_t*);
void TESAudio_SetAcousticSpace(void*);
void UpdateAcousticChildMarkers_TESAudio(uint32_t*, uint8_t);

void TESAudio_EnterAcousticSpaceBound(Struct* arg1) {
    SpaceLock_2.Lock(0);
    uint32_t val;
    TESObjectREFR_GetHandle(arg1, &val);
    if (hCurrentSpaceRef_2 != val && arg1->m_oe0) {
        TESAudio_SetAcousticSpace(arg1->m_oe0);
        hCurrentSpaceRef_2 = val;
        uint32_t copy = val;
        UpdateAcousticChildMarkers_TESAudio(&copy, 1);
    }
    SpaceLock_2.Unlock();
}
}   // namespace ns_TESAudio_EnterAcousticSpaceBound

// @f4 0x140c8d6e0
namespace ns_TESAudio_ExitAcousticSpaceBound {
extern BSSpinLock SpaceLock_2;
extern uint32_t hCurrentSpaceRef_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t SpaceLock_uiLockCount;

void TESObjectREFR_GetHandle(void* object, uint32_t* out);
void TESAudio_ClearAcousticSpace(void* ptr);

struct Owner
{
    uint8_t unk000[0xe0];
    void* target;
};

void TESAudio_ExitAcousticSpaceBound(Owner* owner)
{
    uint32_t out;
    TESObjectREFR_GetHandle(owner, &out);

    SpaceLock_2.Lock();

    if (hCurrentSpaceRef_2 == out)
    {
        void* target = owner->target;
        if (target != 0)
        {
            TESAudio_ClearAcousticSpace(target);
            hCurrentSpaceRef_2 = BSUntypedPointerHandle_21_5_hNull;
        }
    }

    uint32_t count = SpaceLock_uiLockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        SpaceLock_2.owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&SpaceLock_uiLockCount, (long)remaining, (long)count);
    }
    else
    {
        _InterlockedDecrement((long*)&SpaceLock_uiLockCount);
    }
}
}   // namespace ns_TESAudio_ExitAcousticSpaceBound

// @f4 0x140c8d770
namespace ns_TESAudio_SetReverbOverride {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flag);
extern "C" uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);
extern "C" void* BSAudioManager_QInstance();
extern "C" void BSAudioManager_ApplyReverbType(void* self, uint32_t a, void* b, uint32_t c);

extern "C" BSSpinLock SpaceLock_2;
extern "C" void* pReverbOverride;
extern "C" volatile long SpaceLock_uiLockCount;
extern "C" float fReverbTransitionTime_uValue_str;

extern "C" void TESAudio_SetReverbOverride(void* self)
{
    if (self == nullptr) {
        return;
    }
    BSSpinLock_Lock(&SpaceLock_2, 0);
    pReverbOverride = self;
    uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(fReverbTransitionTime_uValue_str);
    void* obj = BSAudioManager_QInstance();
    BSAudioManager_ApplyReverbType(obj, 0, reinterpret_cast<uint8_t*>(self) + 0x20, v);
    long old = SpaceLock_uiLockCount;
    long val = old - 1;
    if (val == 0) {
        SpaceLock_2.owningThread = static_cast<uint32_t>(val);
        _mm_mfence();
        _InterlockedCompareExchange(&SpaceLock_uiLockCount, val, old);
    } else {
        _InterlockedDecrement(&SpaceLock_uiLockCount);
    }
}
}   // namespace ns_TESAudio_SetReverbOverride

// @f4 0x140c8d800
namespace ns_TESAudio_ClearReverbOverride {
class TESForm {
public:
    virtual ~TESForm();
    uint64_t formData08;
    uint64_t formData10;
    uint64_t formData18;
};

class BSIReverbType {
public:
    virtual ~BSIReverbType();
};

class BGSReverbParameters : public TESForm, public BSIReverbType {
};

class BGSAcousticSpace {
public:
    uint64_t formHeader00;
    uint64_t formHeader08;
    uint64_t formHeader10;
    uint64_t formHeader18;
    uint64_t formHeader20;
    uint64_t formHeader28;
    uint64_t formHeader30;
    uint64_t formHeader38;
    uint64_t formHeader40;
    uint64_t formHeader48;
    uint64_t formHeader50;
    uint64_t formHeader58;
    uint64_t formHeader60;
    uint64_t formHeader68;
    uint64_t formHeader70;
    BGSReverbParameters* reverbParameters;
};

class BSAudioManager {
public:
    void ApplyReverbType(uint8_t slot, const BSIReverbType* reverbType, uint64_t fadeTimeMs);
};

namespace BSAudioUtil {
uint16_t ClampFadeTimeSeconds(float seconds);
}

extern BSSpinLock SpaceLock_2;
extern BGSAcousticSpace* pCurrentSpace;
extern BGSReverbParameters* pReverbOverride;
extern float fReverbTransitionTime_uValue_str;

BGSReverbParameters* BGSAudio_QDefaultReverb();
BSAudioManager* BSAudioManager_QInstance();

namespace TESAudio {

// src: PC_PDB_2019 0x140c8d800
void ClearReverbOverride() {
    SpaceLock_2.Lock();
    BGSAcousticSpace* currentSpace = pCurrentSpace;
    pReverbOverride = 0;

    BGSReverbParameters* reverb = currentSpace ? currentSpace->reverbParameters : 0;
    if (!reverb) {
        reverb = BGSAudio_QDefaultReverb();
    }
    if (reverb) {
        const BSIReverbType* reverbType = reverb;
        uint16_t fadeTimeMs = BSAudioUtil::ClampFadeTimeSeconds(fReverbTransitionTime_uValue_str);
        BSAudioManager* audioManager = BSAudioManager_QInstance();
        audioManager->ApplyReverbType(0, reverbType, fadeTimeMs);
    }

    SpaceLock_2.Unlock();
}

}  // namespace TESAudio
}   // namespace ns_TESAudio_ClearReverbOverride

// @f4 0x140c8d8b0
namespace ns_TESAudio_QCurrentReverbClass {
struct Node {
    uint8_t unk0[0x38];
    uint32_t m_38;
};

struct Holder {
    uint8_t unk0[0x78];
    Node* m_78;
};

extern "C" {
    Node* __fastcall BGSAudio_QDefaultReverb();
    extern BSSpinLock SpaceLock_2;
    extern Node* pReverbOverride;
    extern Holder* pCurrentSpace;
}

uint32_t __fastcall TESAudio_QCurrentReverbClass() {
    SpaceLock_2.Lock();
    Node* p = pReverbOverride;
    if (!p) {
        Holder* h = pCurrentSpace;
        if (!h || (p = h->m_78) == nullptr) {
            p = BGSAudio_QDefaultReverb();
        }
    }
    uint32_t ret = p ? p->m_38 : 0;
    SpaceLock_2.Unlock();
    return ret;
}
}   // namespace ns_TESAudio_QCurrentReverbClass

// @f4 0x140c8d940
namespace ns_TESAudio_GetAttackDescriptor {
struct Object
{
    bool TESAudio_GetAttackDescriptor(float distance, void** model, bool* near);

    uint8_t unk00[0x80];
    void*   farModel;  // 0x80
    uint8_t unk88[8];
    void*   nearModel; // 0x90
    float   nearRange; // 0x98
};

// Picks the near model within its range, otherwise the far one; true when one was found.
bool Object::TESAudio_GetAttackDescriptor(float distance, void** model, bool* near)
{
    void* m;
    bool n;
    if (nearModel && !(distance > nearRange))
    {
        m = nearModel;
        n = true;
    }
    else
    {
        m = farModel;
        n = false;
    }
    *model = m;
    *near = n;
    return *model != NULL;
}
}   // namespace ns_TESAudio_GetAttackDescriptor

// @f4 0x140c8d990
namespace ns_TESAudio_GetReverbDescriptor {
extern "C" uint32_t TESAudio_QCurrentReverbClass(void* self);
extern "C" void* BGSSoundKeywordMapping_GetReverbDescriptor(void* self, uint32_t id);
extern "C" bool TESAudio_QCurrentSpaceIsExterior();

struct Cls {
    uint8_t unk00[0x88];
    void* unk88;
};

extern "C" bool TESAudio_GetReverbDescriptor(Cls* self, void** out, bool* flag)
{
    bool dil = false;
    uint32_t id = TESAudio_QCurrentReverbClass(self);
    void* rbx = BGSSoundKeywordMapping_GetReverbDescriptor(self, id);
    if (rbx == nullptr) {
        if (TESAudio_QCurrentSpaceIsExterior()) {
            rbx = self->unk88;
            dil = (rbx != nullptr);
        }
    }
    *out = rbx;
    *flag = dil;
    return rbx != nullptr;
}
}   // namespace ns_TESAudio_GetReverbDescriptor

// @f4 0x140c8dbc0
namespace ns_TESAudio_PushCategorySnapshot {
// The smallest value accepted for the weight.  src: reasoned name
extern "C" const float TESAudio_SnapshotLoadGame_data;

// The derived and base vtables of the allocator functor.
// src: RTTI (BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>)
extern "C" char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" char BSTArrayBase_IAllocatorFunctor_vftable[];

// The global lock's acquire side.  src: traced callee
extern "C" void BSSpinLock_Lock(void* lock, uint32_t flags);

// Runs the post-append step for the new element.  src: traced callee
extern "C" void BSTBinaryHeap_MoveUp_TESAudio(BSTArrayHeapAllocator* allocator, uint32_t index);

// The stack functor handed to the array.  src: reasoned name
struct StackFunctor {
    void* vtable;                     // 0x00
    BSTArrayHeapAllocator* allocator; // 0x08
};

// One stored element: the owner pointer and its weight.  src: reasoned name
struct WeightedEntry {
    void* owner;    // 0x00
    float value;    // 0x08
    uint32_t pad;   // 0x0c
};

// The lock-guarded global array of weighted entries.  src: reasoned name
struct WeightedList {
    BSSpinLock lock;                  // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08
    BSTArrayBase base;                // 0x18
};

extern "C" WeightedList TESAudio_SnapshotLock;

// Appends the owner with its clamped weight under the global lock.
// src: reasoned name
void WeightedList_Add(void* owner, float value)
{
    float clamped = value > TESAudio_SnapshotLoadGame_data ? value : TESAudio_SnapshotLoadGame_data;

    BSSpinLock_Lock(&TESAudio_SnapshotLock.lock, 0);

    uint32_t capacity = TESAudio_SnapshotLock.allocator.capacity;

    WeightedEntry entry;
    entry.owner = owner;
    entry.value = clamped;

    StackFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &TESAudio_SnapshotLock.allocator;

    uint32_t index = TESAudio_SnapshotLock.base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, sizeof(WeightedEntry));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xFFFFFFFF) {
        WeightedEntry* element = (WeightedEntry*)
            ((char*)TESAudio_SnapshotLock.allocator.data + (uint64_t)index * sizeof(WeightedEntry));
        if (element != NULL)
            *element = entry;

        BSTBinaryHeap_MoveUp_TESAudio(&TESAudio_SnapshotLock.allocator, index);
    }

    TESAudio_SnapshotLock.lock.Unlock();
}
}   // namespace ns_TESAudio_PushCategorySnapshot

// @f4 0x140c8ddb0
namespace ns_TESAudio_QActiveCategorySnapshot {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
extern "C" BSSpinLock TESAudio_SnapshotLock;
extern "C" volatile long TESAudio_SnapshotLock_part;
extern "C" void* TESAudio_pCurrentSnapshot;

extern "C" void* TESAudio_QActiveCategorySnapshot()
{
    BSSpinLock_Lock(&TESAudio_SnapshotLock, 0);
    long count = TESAudio_SnapshotLock_part;
    void* result = TESAudio_pCurrentSnapshot;
    long next = count - 1;
    if (next == 0) {
        TESAudio_SnapshotLock.owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange(&TESAudio_SnapshotLock_part, next, count);
    } else {
        _InterlockedDecrement(&TESAudio_SnapshotLock_part);
    }
    return result;
}
}   // namespace ns_TESAudio_QActiveCategorySnapshot

// @f4 0x140c8de10
namespace ns_TESAudio_ActivateCategoryDucking {
// A reader/writer spin lock.  src: modding community
class BSReadWriteLock {
public:
    void UnlockWrite();

    uint32_t writerThread;
    volatile int32_t lockValue;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

extern BSReadWriteLock TESAudio_DuckingMgmt_DuckingLock;
extern bool TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;

void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(uint32_t state, bool flag);

// On state 2 sets the pending flag under the write lock; otherwise forwards the state.
void TESAudio_ActivateCategoryDucking(uint32_t state) {
    if (state == 2) {
        BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
        TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = true;
        TESAudio_DuckingMgmt_DuckingLock.UnlockWrite();
    } else {
        TESAudio_DuckingMgmt_AddRemoveCategoryDucking(state, true);
    }
}
}   // namespace ns_TESAudio_ActivateCategoryDucking

// @f4 0x140c8de50
namespace ns_TESAudio_DisableCategoryDucking {
extern unsigned char TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;
extern unsigned char TESAudio_DuckingMgmt_DuckingLock[];
void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(int, int);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void TESAudio_DisableCategoryDucking(int apArg1)
{
    if (apArg1 == 2)
    {
        BSReadWriteLock_LockForWrite(TESAudio_DuckingMgmt_DuckingLock);
        TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = 0;
        BSReadWriteLock_UnlockWrite(TESAudio_DuckingMgmt_DuckingLock);
    }
    TESAudio_DuckingMgmt_AddRemoveCategoryDucking(apArg1, 0);
}
}   // namespace ns_TESAudio_DisableCategoryDucking

// @f4 0x140c8de90
namespace ns_TESAudio_InitCategoryDucking {
extern unsigned char TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut[];
extern unsigned char TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn[];
extern unsigned char TESAudio_DuckingMgmt_DialogueAttenSettings[];
extern unsigned char TESAudio_DuckingMgmt_InterestingAttenSettings[];
extern unsigned char TESAudio_DuckingMgmt_HighlightAttenSettings[];
extern unsigned char TESAudio_DuckingMgmt_HolotapeAttenSettings[];
void TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange();
void TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange();
void TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(void*);
void SettingHandlerMap_InstallSettingHandler(void*, void (*)());

void TESAudio_InitCategoryDucking()
{
    SettingHandlerMap_InstallSettingHandler(TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut, TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange);
    SettingHandlerMap_InstallSettingHandler(TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn, TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange);
    TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(TESAudio_DuckingMgmt_DialogueAttenSettings);
    TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(TESAudio_DuckingMgmt_InterestingAttenSettings);
    TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(TESAudio_DuckingMgmt_HolotapeAttenSettings);
    TESAudio_DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(TESAudio_DuckingMgmt_HighlightAttenSettings);
}
}   // namespace ns_TESAudio_InitCategoryDucking

// @f4 0x140c8df00
namespace ns_TESAudio_UpdateCategoryDucking {
// src: PC_PDB_2019 0x140c8df00 — TESAudio::UpdateCategoryDucking

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int length, unsigned int seed);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

class BGSScene {
    char m_pad[0x28];
public:
    uint32_t m_flags;
};

class PlayerCharacter {
public:
    const BGSScene* QHoloTapeScene() const;
};

namespace TESAudio {
    enum CategoryDuckingType { kDucking = 1 };
    namespace DuckingMgmt {
        void AddRemoveCategoryDucking(CategoryDuckingType type, bool add);
    }
}

extern "C" {
    __declspec(dllimport) uint64_t GetTickCount64(void);

    extern uint64_t uiLastUpdate_TESAudio;                       // uiLastUpdate
    extern BSReadWriteLock TESAudio_DuckingMgmt_DuckingLock;                // audio read/write lock
    extern BSSimpleList<uint32_t>* TESAudio_DuckingMgmt_ActiveDuckingTypes_pTable;        // bucket array
    extern uint32_t TESAudio_DuckingMgmt_ActiveDuckingTypes_uiSize;                       // bucket count
    extern BSSimpleList<uint32_t>* TESAudio_DuckingMgmt_ActiveDuckingTypes_pTerminator;        // chain terminator
    extern PlayerCharacter* pPlayer_2;               // player character
}

namespace TESAudio {

void UpdateCategoryDucking() // src: PC_PDB_2019 0x140c8df00
{
    const uint64_t now = GetTickCount64();
    if (now - uiLastUpdate_TESAudio <= 500)
        return;
    uiLastUpdate_TESAudio = now;

    TESAudio_DuckingMgmt_DuckingLock.LockForRead();

    bool bDuckingOn;
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, 1, 0);

        BSSimpleList<uint32_t>* found = nullptr;
        BSSimpleList<uint32_t>* buckets = TESAudio_DuckingMgmt_ActiveDuckingTypes_pTable;
        if (buckets) {
            BSSimpleList<uint32_t>* node = buckets + (crc & (TESAudio_DuckingMgmt_ActiveDuckingTypes_uiSize - 1));
            if (node && node->m_pkNext) {
                BSSimpleList<uint32_t>* end = TESAudio_DuckingMgmt_ActiveDuckingTypes_pTerminator;
                do {
                    if (node->m_item == 1) {
                        found = node;
                        break;
                    }
                    node = node->m_pkNext;
                } while (node && node != end);
            }
        }
        bDuckingOn = found != nullptr;
    }

    TESAudio_DuckingMgmt_DuckingLock.UnlockRead();

    PlayerCharacter* player = pPlayer_2;
    bool holo = false;
    if (player) {
        const BGSScene* scene = player->QHoloTapeScene();
        if (scene && (uint8_t)(scene->m_flags & 1) && !(uint8_t)((scene->m_flags >> 2) & 1))
            holo = true;
    }

    if (holo) {
        if (!bDuckingOn)
            DuckingMgmt::AddRemoveCategoryDucking(kDucking, true);
    } else if (bDuckingOn) {
        DuckingMgmt::AddRemoveCategoryDucking(kDucking, false);
    }
}

} // namespace TESAudio
}   // namespace ns_TESAudio_UpdateCategoryDucking

// @f4 0x140c8e010
namespace ns_TESAudio_GetActiveDuckingTypes {
struct SoundDebugString {
    char* text;
    unsigned short length;
    unsigned short capacity;

    const char* c_str() const { return text ? text : ""; }
};

struct SoundDebugLine {
    char storage[128];
    SoundDebugString string;
};

struct VoiceStateEntry {
    unsigned key;
    VoiceStateEntry* next;
};

extern unsigned TESAudio_DuckingMgmt_ActiveDuckingTypes_uiSize;
extern VoiceStateEntry* TESAudio_DuckingMgmt_ActiveDuckingTypes_pTerminator;
extern VoiceStateEntry* TESAudio_DuckingMgmt_ActiveDuckingTypes_pTable;
extern BSSpinLock TESAudio_DuckingMgmt_DuckingLock;
extern unsigned short NonHighlightSpeech_usAttenuation_3;
extern unsigned short HighlightSpeech_usAttenuation_3;

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned*, unsigned, unsigned);
extern void BSReadWriteLock_LockForRead(BSSpinLock*);
extern void BSReadWriteLock_UnlockRead(BSSpinLock*);
extern void BSStringT_char_1_DynamicMemoryManagementPol_Set(SoundDebugString*, const char*, unsigned);
extern void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(SoundDebugString*, const char*);
extern void BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF(SoundDebugLine*, const char*, ...);

struct AudioCategoryInterface {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual unsigned short getAttenuation(unsigned);
};

struct AudioCategory {
    unsigned char form[0x30];
    AudioCategoryInterface category;
};

extern AudioCategory* BGSAudio_QFadeFXDuringDialogueSoundCategory();
extern AudioCategory* BGSAudio_QHolotapeSoundCategory();

template<unsigned key>
static bool hasVoiceState()
{
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    if (TESAudio_DuckingMgmt_ActiveDuckingTypes_pTable) {
        VoiceStateEntry* entry = &TESAudio_DuckingMgmt_ActiveDuckingTypes_pTable[hash & (TESAudio_DuckingMgmt_ActiveDuckingTypes_uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key)
                    return true;
                entry = entry->next;
            } while (entry && entry != TESAudio_DuckingMgmt_ActiveDuckingTypes_pTerminator);
        }
    }
    return false;
}

SoundDebugString TESAudio_GetActiveDuckingTypes()
{
    SoundDebugString result;
    result.text = 0;
    result.length = result.capacity = 0;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&result, "", 0);

    bool dialogue = false;
    bool interrupt = false;
    bool highlighted = false;
    bool holotape = false;
    BSReadWriteLock_LockForRead(&TESAudio_DuckingMgmt_DuckingLock);
    if (hasVoiceState<2>() || hasVoiceState<3>() || hasVoiceState<4>())
        dialogue = true;
    if (hasVoiceState<5>())
        interrupt = true;
    if (hasVoiceState<6>())
        highlighted = true;
    if (hasVoiceState<0>() || hasVoiceState<1>())
        holotape = true;
    BSReadWriteLock_UnlockRead(&TESAudio_DuckingMgmt_DuckingLock);

    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, dialogue ? "Dia " : "--- ");
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, interrupt ? "Int " : "--- ");
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, highlighted ? "HiLi " : "--- ");
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, holotape ? "Holo " : "--- ");
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, "\n");

    AudioCategory* music = BGSAudio_QFadeFXDuringDialogueSoundCategory();
    int musicLevel = music ? music->category.getAttenuation(3) : 0;
    AudioCategory* tape = BGSAudio_QHolotapeSoundCategory();
    int tapeLevel = tape ? tape->category.getAttenuation(3) : 0;
    unsigned normalLevel = NonHighlightSpeech_usAttenuation_3;
    unsigned highlightedLevel = HighlightSpeech_usAttenuation_3;
    if (normalLevel > 10000u)
        normalLevel = 10000;
    if (highlightedLevel > 10000u)
        highlightedLevel = 10000;

    SoundDebugLine line;
    line.string.text = 0;
    line.string.length = line.string.capacity = 0;
    BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF(&line, "BGFX/Mus\t-%0.1f\n", musicLevel * 0.01f);
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, line.string.c_str());
    BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF(&line, "Holotape\t\t-%0.1f\n", tapeLevel * 0.01f);
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, line.string.c_str());
    BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF(&line, "NHLVoices\t-%0.1f\n", static_cast<unsigned short>(normalLevel) * 0.01f);
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, line.string.c_str());
    BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF(&line, "HLVoices\t\t-%0.1f\n", static_cast<unsigned short>(highlightedLevel) * 0.01f);
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, line.string.c_str());
    return result;
}
}   // namespace ns_TESAudio_GetActiveDuckingTypes

// @f4 0x140c8e730
namespace ns_TESAudio_UnregisterRepeaterRef {
class TESBoundObject {
public:
    enum FormType { kSoundMarker = 0x12 };

    uint8_t formData[0x1a];
    uint8_t formType;
};

struct OBJ_REFR {
    float angle[3];
    float position[3];
    void* parent;
    TESBoundObject* objectReference;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();

    uint8_t referenceData[0xc0];
    OBJ_REFR data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

namespace TESAudio {
namespace {
class RepeaterData;
}
}

struct RepeaterEntry {
    ObjectRefHandle key;
    TESAudio::RepeaterData* value;
    RepeaterEntry* next;
};

extern "C" unsigned TESAudio_RegisterRepeaterRef_data;
extern "C" unsigned TESAudio_UnregisterRepeaterRef_data;
extern "C" RepeaterEntry* TESAudio_RegisterRepeaterRef_data_2;
extern "C" RepeaterEntry* TESAudio_RegisterRepeaterRef_data_3;
extern "C" void BSTScatterTableEntry_dtor_TESAudio_2(RepeaterEntry* entry);

namespace TESAudio {
// src: PC_PDB_2019 0x140c8e730
void UnregisterRepeaterRef(TESObjectREFR& arMarkerRef)
{
    if (arMarkerRef.data.objectReference && arMarkerRef.data.objectReference->formType == TESBoundObject::kSoundMarker) {
        const ObjectRefHandle markerHndl = arMarkerRef.GetHandle();
        unsigned hash;
        BSCRC32::GenerateCRC(hash, markerHndl.value, 0);
        RepeaterEntry* table = TESAudio_RegisterRepeaterRef_data_3;
        if (table) {
            RepeaterEntry* entry = table + (hash & (TESAudio_RegisterRepeaterRef_data - 1));
            if (entry->next) {
                RepeaterEntry* previous = nullptr;
                do {
                    if (entry->key.value == markerHndl.value) {
                        RepeaterEntry* next = entry->next;
                        if (next == TESAudio_RegisterRepeaterRef_data_2) {
                            if (previous)
                                previous->next = TESAudio_RegisterRepeaterRef_data_2;
                            BSTScatterTableEntry_dtor_TESAudio_2(entry);
                        } else {
                            BSTScatterTableEntry_dtor_TESAudio_2(entry);
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                        }
                        ++TESAudio_UnregisterRepeaterRef_data;
                        break;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != TESAudio_RegisterRepeaterRef_data_2);
            }
        }
    }
}
}
}   // namespace ns_TESAudio_UnregisterRepeaterRef

// @f4 0x140c8e830
namespace ns_TESAudio_UpdateRepeaterRefs {
struct Player
{
    char pad00[0x2a];
    bool flag2a;                      // 0x2a
    char pad2b[0x1d0 - 0x2b];
    bool flag1d0;                     // 0x1d0
};

struct Manager;

extern Player* appMain_2;
extern Manager* BSTSingletonSDMBase_pinstanceS_26;
extern float appTimer_fDelta;
extern char TESAudio_UpdateRepeaterRefs_data;

void* InterfaceStrings_QPipboyMenu();
bool UI_GetMenuOpen_BSFixedString(Manager* self, void* arg);

struct FloatRef
{
    float* value;
};

void BSTScatterTableBase_ConditionalRemoveImpl_lambda_cfc6498f(void* target, FloatRef* ref);

static bool IsAvailable()
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_26;
    return UI_GetMenuOpen_BSFixedString(manager, InterfaceStrings_QPipboyMenu());
}
static bool IsActive()
{
    Player* player = appMain_2;
    if (!player->flag2a && (!player->flag1d0 || IsAvailable()))
        return true;
    return false;
}
void TESAudio_UpdateRepeaterRefs()
{
    bool active = IsActive();
    float amount = appTimer_fDelta;
    if (active && amount > 0.0f)
    {
        FloatRef ref;
        ref.value = &amount;
        BSTScatterTableBase_ConditionalRemoveImpl_lambda_cfc6498f(&TESAudio_UpdateRepeaterRefs_data, &ref);
    }
}
}   // namespace ns_TESAudio_UpdateRepeaterRefs

// @f4 0x140c8e8c0
namespace ns_TESAudio_SetNoActivationSound {
// The global task owner.  src: reasoned name
extern "C" void* pNoActivationSound_2;

// The task owner getter.  src: traced callee
extern "C" void* BSAudioManager_QInstance();

// The task registration.  src: traced callee
extern "C" void BSAudioManager_PrecacheDescriptor(void* a1, void* a2, float a3, uint32_t a4, void* a5);

// The task owner.  src: reasoned name
struct TaskOwner {
    uint8_t m_pad000[0x20];
    uint8_t m_field20[4];   // +0x20
};

// Registers the owner with the task system.  src: reasoned name
void TESAudio_SetNoActivationSound(TaskOwner* self)
{
    pNoActivationSound_2 = self;
    if (!self)
        return;

    BSAudioManager_PrecacheDescriptor(BSAudioManager_QInstance(), &self->m_field20, 0.0f, 0x10, 0);
}
}   // namespace ns_TESAudio_SetNoActivationSound

// @f4 0x140c8e910
namespace ns_TESAudio_GetNoActivationSound {
// Returns the cached object (pNoActivationSound_2), fetching it on first use from +0x5c0 of the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance
// returns and registering its member at +0x20 with the manager from BSAudioManager_QInstance (BSAudioManager_PrecacheDescriptor). Real names
// unknown.

struct Cached
{
    char unk00[0x20];
    char registered[0x10];   // 20
};

struct Source
{
    char unk000[0x5c0];
    Cached* cached;   // 5c0
};

struct Manager;

extern Cached* pNoActivationSound_2;
Source* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
Manager* BSAudioManager_QInstance();
void BSAudioManager_PrecacheDescriptor(Manager* manager, void* entry, float delay, uint32_t flags, void* context);

Cached* GetCached()
{
    if (!pNoActivationSound_2) {
        pNoActivationSound_2 = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->cached;
        if (pNoActivationSound_2)
            BSAudioManager_PrecacheDescriptor(BSAudioManager_QInstance(), pNoActivationSound_2->registered, 0.0f, 0x10, 0);
    }
    return pNoActivationSound_2;
}
}   // namespace ns_TESAudio_GetNoActivationSound

// @f4 0x140c8e980
namespace ns_TESAudio_UpdatePlayerHeartbeatSound {
extern unsigned char hPlayerStatusSoundHandle[];
void UpdateHeartbeatSound_float_BSSoundHandle(void*, void*);

void TESAudio_UpdatePlayerHeartbeatSound(void* apArg1)
{
    UpdateHeartbeatSound_float_BSSoundHandle(apArg1, hPlayerStatusSoundHandle);
}
}   // namespace ns_TESAudio_UpdatePlayerHeartbeatSound

// @f4 0x140c8e9a0
namespace ns_TESAudio_StopPlayerHeartbeatSound {
extern uint32_t iPlayerHealthHeartbeatFadeMS_uValue_str;
extern unsigned char hPlayerStatusSoundHandle[];

void BSSoundHandle_FadeOutAndRelease(void*, uint32_t);
uint16_t BSAudioUtil_ClampFadeTimeMS(uint32_t);

void TESAudio_StopPlayerHeartbeatSound()
{
    BSSoundHandle_FadeOutAndRelease(hPlayerStatusSoundHandle, BSAudioUtil_ClampFadeTimeMS(iPlayerHealthHeartbeatFadeMS_uValue_str));
}
}   // namespace ns_TESAudio_StopPlayerHeartbeatSound

// @f4 0x140c8e9d0
namespace ns_TESAudio_SaveGame {
extern void* BSTSingletonSDMBase_pinstanceS_77;
extern void* pNoActivationSound_2;

void TESAudio_ScriptedMusicState_SaveGame(void*, void*);
void TESAudio_SnapshotSaveGame(void*);
void* BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(void*, void*, int);
void BGSAcousticSpaceListener_SaveGame(void*);
void BGSPlayerMusicChanger_SaveGame(void*, void*);

void TESAudio_SaveGame(void* object)
{
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(object, pNoActivationSound_2, 0);
    TESAudio_ScriptedMusicState_SaveGame(BSTSingletonSDMBase_pinstanceS_77, object);
    BGSPlayerMusicChanger_SaveGame(BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance(), object);
    TESAudio_SnapshotSaveGame(object);
    BGSAcousticSpaceListener_SaveGame(object);
}
}   // namespace ns_TESAudio_SaveGame

// @f4 0x140c8ea30
namespace ns_TESAudio_LoadGame {
extern "C" {
    extern uint8_t hPlayerStatusSoundHandle;
    extern uint8_t BGSSoundDescriptorForm_RTTI_Type_Descriptor;
    extern uint8_t TESForm_RTTI_Type_Descriptor;
    extern void* BSTSingletonSDMBase_pinstanceS_77;
    extern void* pNoActivationSound_2;

    void BSSoundHandle_Stop(void* allocator);
    void BSSoundHandle_Release(void* allocator, bool flag);
    void BGSLoadGameBuffer_LoadFormID(void* reader, uint32_t* value);
    void* TESForm_GetFormByNumericID(uint32_t formID);
    void* RTDynamicCast(void* object, int add, void* sourceType, void* targetType, int flags);
    void TESAudio_ScriptedMusicState_LoadGame(void* target, void* reader);
    void* BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
    void BGSPlayerMusicChanger_LoadGame(void* value, void* reader);
    void TESAudio_SnapshotLoadGame(void* reader);
    int BGSAcousticSpaceListener_LoadGame(void* reader);
}

inline void* ReadForm(void* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

extern "C" int TESAudio_LoadGame(void* reader)
{
    BSSoundHandle_Stop(&hPlayerStatusSoundHandle);
    BSSoundHandle_Release(&hPlayerStatusSoundHandle, true);

    void* form = ReadForm(reader);
    void* castResult = RTDynamicCast(form, 0, &TESForm_RTTI_Type_Descriptor, &BGSSoundDescriptorForm_RTTI_Type_Descriptor, 0);

    void* target = BSTSingletonSDMBase_pinstanceS_77;
    pNoActivationSound_2 = castResult;
    TESAudio_ScriptedMusicState_LoadGame(target, reader);

    void* value = BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
    BGSPlayerMusicChanger_LoadGame(value, reader);

    TESAudio_SnapshotLoadGame(reader);
    return BGSAcousticSpaceListener_LoadGame(reader);
}
}   // namespace ns_TESAudio_LoadGame

// @f4 0x140c8eae0
namespace ns_TESAudio_Revert {
struct EntryC8EAE0 {
    uint64_t m00;
    void* ptr;
    uint64_t flag;
};

struct Obj5A6B3C8 {
    void* ptr;
    uint64_t m08;
    uint32_t m10;
};

extern "C" {
    void BSSoundHandle_FadeOutAndRelease(void* p, uint32_t a2);
    void MemoryManager_UpdateInitState(void* a1, uint32_t* a2);
    void MemoryManager_Deallocate(void* a1, void* p, uint64_t a3);
    void TESAudio_ScriptedMusicState_Revert(void* p);
    void* BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
    void BGSPlayerMusicChanger_Revert(void* p);
    void BSTArrayHeapAllocator_Deallocate(Obj5A6B3C8* p);
    void RevertAcousticChildMarkers();
    void BGSAcousticSpaceListener_ClearStack();
    void TESAudio_ClearAcousticSpace(uint32_t a1);
    void RefrAudioUtils_RevertRefrLoopingSounds();
    void BGSAnimSoundStateManager_Revert();
    void BGSAddonNodeSoundHandleExtra_RevertLoopingSounds();
    extern EntryC8EAE0* CurrentRegionSounds_pTable;
    extern uint32_t CurrentRegionSounds_uiSize;
    extern uint32_t CurrentRegionSounds_uiFree;
    extern uint32_t CurrentRegionSounds_uiLastFree;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* BSTSingletonSDMBase_pinstanceS_77;
    extern BSSpinLock TESAudio_SnapshotLock;
    extern Obj5A6B3C8 TESAudio_SnapQueue;
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
    extern uint32_t hCurrentSpaceRef_2;
}

void Match() {
    EntryC8EAE0* arr = CurrentRegionSounds_pTable;
    if (arr) {
        uint32_t n = CurrentRegionSounds_uiSize;
        if (n != 0) {
            EntryC8EAE0* e = arr;
            do {
                --n;
                if (e->flag != 0) {
                    void* p = e->ptr;
                    if (p) {
                        BSSoundHandle_FadeOutAndRelease(p, 300);
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, 0);
                    }
                    e->flag = 0;
                }
                ++e;
            } while (n != 0);
        }
    } else {
        CurrentRegionSounds_uiSize = 0;
    }
    CurrentRegionSounds_uiFree = CurrentRegionSounds_uiSize;
    CurrentRegionSounds_uiLastFree = CurrentRegionSounds_uiSize;
    TESAudio_ScriptedMusicState_Revert(BSTSingletonSDMBase_pinstanceS_77);
    BGSPlayerMusicChanger_Revert(BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance());
    TESAudio_SnapshotLock.Lock();
    if (TESAudio_SnapQueue.ptr != 0) {
        BSTArrayHeapAllocator_Deallocate(&TESAudio_SnapQueue);
        TESAudio_SnapQueue.m10 = 0;
    }
    TESAudio_SnapshotLock.Unlock();
    RevertAcousticChildMarkers();
    BGSAcousticSpaceListener_ClearStack();
    hCurrentSpaceRef_2 = BSUntypedPointerHandle_21_5_hNull;
    TESAudio_ClearAcousticSpace(0);
    RefrAudioUtils_RevertRefrLoopingSounds();
    BGSAnimSoundStateManager_Revert();
    BGSAddonNodeSoundHandleExtra_RevertLoopingSounds();
}
}   // namespace ns_TESAudio_Revert

// @f4 0x140c8ec40
namespace ns_TESAudio_QMasterAudioVolumeSetting {
extern char TESAudio_fAudioMasterVolume;

class BGSProcedureRangeExecState
{
public:
    const void* TESAudio_QMasterAudioVolumeSetting() const;
};

const void* BGSProcedureRangeExecState::TESAudio_QMasterAudioVolumeSetting() const
{
    return &TESAudio_fAudioMasterVolume;
}
}   // namespace ns_TESAudio_QMasterAudioVolumeSetting

// @f4 0x140c8ec50
namespace ns_TESAudio_ApplyAllCategoryPrefSettings {
class BGSSoundCategory;

struct FormArrayIterator
{
    BGSSoundCategory** pCurrent;

    FormArrayIterator() : pCurrent(0) {}
    FormArrayIterator(BGSSoundCategory** apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const FormArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    FormArrayIterator& operator++() { ++pCurrent; return *this; }
    BGSSoundCategory*& operator*() const { return *pCurrent; }
};

struct FormPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    FormArrayIterator begin()
    {
        return FormArrayIterator(size == 0 ? 0 : static_cast<BGSSoundCategory**>(data));
    }

    FormArrayIterator end()
    {
        return FormArrayIterator(size == 0 ? 0 : static_cast<BGSSoundCategory**>(data) + size);
    }
};

struct TESDataHandler
{
    uint64_t uiHandlerState[12];
    void* pObjectList;
    FormPointerArray pFormArrayA[159];
};

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
    virtual bool Matches(const BSISoundCategory* apOther, bool abRecursive) const;
    virtual float GetCategoryVolume() const;
    virtual void SetCategoryVolume(float afVolume);
};

class TESFullName : public BaseFormComponent
{
public:
    void* pFullName;
};

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
public:
    void LoadVolumeFromSettings(float afVolume);

    bool IsInMenu() const { return ((uiAppFlags >> 1) & 1) != 0; }
    bool IsDeletedForm() const { return ((iFormFlags >> 5) & 1) != 0; }
    float GetDefaultMenuVolume() const { return static_cast<float>(usDefaultMenuValue) * (1.0f / 65535.0f); }

    BGSSoundCategory* pParentCategory;
    BGSSoundCategory* pSliderCategory;
    float fVolumeMult;
    float fSnapshotMult;
    float fCurrCompressionMult;
    float fFullyCompressedMult;
    float fFrequencyMult;
    float fMinFrequencyMult;
    uint32_t uiAppFlags;
    uint16_t usAttenuation[6];
    uint16_t usStateFlags;
    uint16_t usStaticMult;
    uint16_t usDefaultMenuValue;
};

struct AudioPrefSetting
{
    SettingT<INIPrefSettingCollection> uIDSetting;
    SettingT<INIPrefSettingCollection> fValueSetting;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

bool GetSliderSettingFor(uint32_t auiFormID, AudioPrefSetting*& arpSetting);

namespace TESAudio
{
    // src: PC_PDB_2019 0x140c8ec50
    void ApplyAllCategoryPrefSettings()
    {
        TESDataHandler* pHandler = BSTSingletonSDMBase_pinstanceS_17;
        if (!pHandler)
        {
            return;
        }

        FormPointerArray& rCategories = pHandler->pFormArrayA[134];
        for (BGSSoundCategory* pCategory : rCategories)
        {
            if (pCategory && !pCategory->IsDeletedForm() && pCategory->IsInMenu())
            {
                AudioPrefSetting* pSetting = 0;
                if (!GetSliderSettingFor(pCategory->iFormID, pSetting))
                {
                    pCategory->SetCategoryVolume(pCategory->GetDefaultMenuVolume());
                }
                else if (pSetting)
                {
                    pCategory->LoadVolumeFromSettings(pSetting->fValueSetting.uValue.f);
                }
            }
        }
    }
}
}   // namespace ns_TESAudio_ApplyAllCategoryPrefSettings

// @f4 0x140c8ed50
namespace ns_TESAudio_QRadioCategoryPaused {
extern uint32_t MenuModeHandler_RadioPauseCounter;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t TESAudio_QRadioCategoryPaused()
{
    uint32_t value1 = MenuModeHandler_RadioPauseCounter;
    bool value2 = value1 > 0;
    return value2;
}
}   // namespace ns_TESAudio_QRadioCategoryPaused

// @f4 0x140c8ee70
namespace ns_TESAudio_ScriptedMusicState_ctor {
extern void* BSTSingletonSDMBase_pinstanceS_77;
extern const void* const TESAudio_ScriptedMusicState_vftable[];

extern "C" void BSTArrayBase_ctor(void* a_array);

namespace TESAudio
{
class ScriptedMusicState
{
public:
	ScriptedMusicState();

	void* m_vtable;
	unsigned int m_header;
	unsigned int m_pad14;
	unsigned int m_pad18;
	unsigned int m_pad1c;
	void* m_array0;
	void* m_array1;
	unsigned int m_arraySize;
	unsigned int m_pad2c;
};
}

// src: PC_PDB_2019 0x140c8ee70
TESAudio::ScriptedMusicState::ScriptedMusicState()
{
	char* self = (char*)this;
	char* instance = self + 8;
	if (instance) {
		BSTSingletonSDMBase_pinstanceS_77 = instance - 8;
	} else {
		BSTSingletonSDMBase_pinstanceS_77 = 0;
	}
	((void**)self)[0] = (void*)TESAudio_ScriptedMusicState_vftable;
	char* base = self + 0x28;
	*(unsigned int*)(base - 0x18) = 0x80000000;
	BSTArrayBase_ctor(base);
}
}   // namespace ns_TESAudio_ScriptedMusicState_ctor

// @f4 0x140c8ef70
namespace ns_TESAudio_ScriptedMusicState_ProcessEvent {
enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

struct TESLoadGameEvent { };

template <class T> class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apEventSource);
};

class BGSMusicType
{
public:
    char pad00[0x20];
    char musicEvent[1];     // 0x20
};

struct BSMusicEvent
{
    const void* pMusicType;     // 0x00
    int iFlags;                 // 0x08
    const char* pName;          // 0x10

    BSMusicEvent(const void* apType, int aiFlags, const char* apName) : pMusicType(apType), iFlags(aiFlags), pName(apName) {}
    static void ProcessEvent(const BSMusicEvent& arEvent);
};

extern const char string_2[];

class TESAudio
{
public:
    class ScriptedMusicState : public BSTEventSink<TESLoadGameEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent&, BSTEventSource<TESLoadGameEvent>*);

        char pad08[8];                  // BSTSingletonSDM
        unsigned int uiCapacity;        // 0x10 (bit 31: local storage)
        unsigned int pad14;
        union
        {
            BGSMusicType* local[2];
            BGSMusicType** pData;
        };                              // 0x18
        unsigned int uiSize;            // 0x28

        BGSMusicType** begin()
        {
            if (!uiSize)
                return 0;
            return (uiCapacity & 0x80000000) ? local : pData;
        }
        BGSMusicType** end()
        {
            if (!uiSize)
                return 0;
            BGSMusicType** base = (uiCapacity & 0x80000000) ? local : pData;
            return base + uiSize;
        }
    };
};

// src: PC_PDB_2019 0x140c8ef70
BSEventNotifyControl TESAudio::ScriptedMusicState::ProcessEvent(const TESLoadGameEvent&, BSTEventSource<TESLoadGameEvent>*)
{
    BGSMusicType** it = begin();
    BGSMusicType** last = end();
    for (; it != last; ++it)
    {
        BGSMusicType* pType = *it;
        BSMusicEvent ev(pType ? pType->musicEvent : 0, 0, string_2);
        BSMusicEvent::ProcessEvent(ev);
    }
    return kContinue;
}
}   // namespace ns_TESAudio_ScriptedMusicState_ProcessEvent

// @f4 0x140c8f020
namespace ns_TESAudio_ScriptedMusicState_Add {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;      // top bit: elements are stored locally
    union
    {
        void* heap;
        char local[N];
    };

    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
};

class TESForm
{
public:
    virtual void FormVfunc();
    char pad[0x18];
};

class BSIMusicType
{
public:
    virtual void MusicVfunc();
    char pad[0x18];
};

class BGSMusicType : public TESForm, public BSIMusicType
{
public:
};

struct BSMusicEvent
{
    BSMusicEvent(BSIMusicType* apType, uint32_t aeType, const char* acName) : pMusicType(apType), eType(aeType), cName(acName) {}
    static void ProcessEvent(const BSMusicEvent& arEvent);

    BSIMusicType* pMusicType;
    uint32_t eType;
    const char* cName;
};

extern const char string_2[];

class BSTEventSink_TESLoadGameEvent
{
public:
    virtual void ProcessEvent();
};

struct SmallArray : public BSTSmallArrayHeapAllocator<16>
{
    BSTArrayBase base;          // 0x18 (0x28 in the owner)

    void push_back(BGSMusicType* const& item)
    {
        uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(this),
                                               capacity & 0x7fffffff, 8);
        if (index != 0xffffffff)
        {
            BGSMusicType** slot = (BGSMusicType**)GetData() + index;
            if (slot)
                *slot = item;
        }
    }
};

namespace TESAudio
{
class ScriptedMusicState : public BSTEventSink_TESLoadGameEvent
{
public:
    void Add(BGSMusicType* apToAdd);

    uint64_t singletonBase;     // 0x08
    SmallArray CurrentTypesA;   // 0x10
};

// src: PC_PDB_2019 0x140c8f020
void ScriptedMusicState::Add(BGSMusicType* apToAdd)
{
    CurrentTypesA.push_back(apToAdd);
    BSMusicEvent::ProcessEvent(BSMusicEvent(apToAdd, 0, string_2));
}
}
}   // namespace ns_TESAudio_ScriptedMusicState_Add

// @f4 0x140c8f0d0
namespace ns_TESAudio_ScriptedMusicState_Remove {
struct InlineArray {
    uint32_t flags;
    uint32_t unk04;
    void* heap;
    uint64_t unk10;
    uint32_t count;
    uint32_t unk1c;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    InlineArray array;
};

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSSpinLock lock;
};

struct Holder {
    RefCounted* ptr;
    uint32_t count;
    uint32_t unk0c;
    void* vtable;
};

extern "C" uint8_t string_2;

void EraseOrderedInlineRangeOfItemSize8(uint8_t* data, uint32_t index, uint32_t count);
void BSMusicEvent_ProcessEvent(Holder* holder);

void TESAudio_ScriptedMusicState_Remove(Container* container, void* item)
{
    InlineArray* array = &container->array;
    uint32_t found = UINT32_MAX;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i)
    {
        void** items;
        if (array->flags & 0x80000000)
            items = reinterpret_cast<void**>(&array->heap);
        else
            items = static_cast<void**>(array->heap);
        if (items[i] == item)
            found = i;
    }

    if (found != UINT32_MAX)
        EraseOrderedInlineRangeOfItemSize8(reinterpret_cast<uint8_t*>(array), found, 1);

    RefCounted* ref = 0;
    if (item != 0)
        ref = reinterpret_cast<RefCounted*>(static_cast<uint8_t*>(item) + 0x20);

    Holder holder;
    holder.ptr = ref;
    holder.count = 1;
    holder.vtable = &string_2;
    BSMusicEvent_ProcessEvent(&holder);
}
}   // namespace ns_TESAudio_ScriptedMusicState_Remove

// @f4 0x140c8f170
namespace ns_TESAudio_ScriptedMusicState_SaveGame {
// addr: 0x140c8f170
// src: reasoned name, PC_PDB_2019 0x140c8f170, scripted music state save

class TESForm;
class BGSMusicType;

class BGSSaveGameBuffer_140c8f170;

// BGSSaveGameBuffer::SaveVariableSizedValue
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(BGSSaveGameBuffer_140c8f170* apBuffer, unsigned int auiValue);
// BGSSaveGameBuffer::SaveFormID
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(BGSSaveGameBuffer_140c8f170* apBuffer, const TESForm* apForm, unsigned int auiFlags);

template <class T, unsigned int N>
struct BSTSmallArray
{
    unsigned int uiCapacity;    // +0x00, high bit set when using local storage
    union
    {
        T* pHeap;
        T aLocal[N];
    };                          // +0x08
    unsigned int uiSize;        // +0x18

    T* GetData() { return (uiCapacity & 0x80000000) ? aLocal : pHeap; }
    T& operator[](unsigned int i) { return GetData()[i]; }
};

template <class ARRAY>
__forceinline void SaveFormArray(BGSSaveGameBuffer_140c8f170* apBuffer, ARRAY* apArray, unsigned int uiCount)
{
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int(apBuffer, uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
        BGSSaveGameBuffer_SaveFormID_TESForm_u_int(apBuffer, (const TESForm*)(*apArray)[i], 0);
}

struct ScriptedMusicState
{
    char pad00[0x10];
    BSTSmallArray<BGSMusicType*, 2> Curr;   // +0x10

    void TESAudio_ScriptedMusicState_SaveGame(BGSSaveGameBuffer_140c8f170* apSaveGameBuffer);
};

// Writes the count of current music types, then each form id.
void ScriptedMusicState::TESAudio_ScriptedMusicState_SaveGame(BGSSaveGameBuffer_140c8f170* apSaveGameBuffer)
{
    SaveFormArray(apSaveGameBuffer, &Curr, &Curr ? Curr.uiSize : 0);
}
}   // namespace ns_TESAudio_ScriptedMusicState_SaveGame

// @f4 0x140c8f200
namespace ns_TESAudio_ScriptedMusicState_LoadGame {
// src: PC_PDB_2019 0x140c8f200

class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
};

class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSMusicType : public TESForm
{
public:
    uint8_t pad08[0x20];
    uint8_t ucFlags; // +0x28
};

class BGSMusicTypePtrArraySmall16
{
public:
    uint32_t uiAlloc;    // +0x00 (bit 31 = local storage)
    uint32_t pad04;
    union
    {
        BGSMusicType** pHeap;
        BGSMusicType* pLocal[2];
    };                   // +0x08
    BSTArrayBase base;   // +0x18

    bool SetSize(uint32_t auiSize);

    BGSMusicType** Data()
    {
        return (uiAlloc & 0x80000000) ? pLocal : pHeap;
    }

    void Remove(uint32_t auiIndex)
    {
        if (base.size == 1)
        {
            if (Data())
            {
                base.size = 0;
            }
        }
        else
        {
            uint32_t uiMoveCount = base.size - auiIndex - 1;
            base.MoveItems(Data(), auiIndex, auiIndex + 1, uiMoveCount, sizeof(BGSMusicType*));
            --base.size;
        }
    }
};

namespace TESAudio
{
    class ScriptedMusicState
    {
    public:
        uint8_t pad00[0x10];
        BGSMusicTypePtrArraySmall16 CurrentTypesA; // +0x10

        // src: PC_PDB_2019 0x140c8f200
        void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    };
}

// src: PC_PDB_2019 0x140c8f200
void TESAudio::ScriptedMusicState::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    CurrentTypesA.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        BGSMusicType*& pSlot = CurrentTypesA.Data()[i];
        uint32_t uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        pSlot = dynamic_cast<BGSMusicType*>(TESForm::GetFormByNumericID(uiFormID));
        if (!pSlot || (pSlot->ucFlags & 1))
        {
            CurrentTypesA.Remove(i);
            --uiCount;
            --i;
        }
    }
}
}   // namespace ns_TESAudio_ScriptedMusicState_LoadGame

// @f4 0x140c8f330
namespace ns_TESAudio_ScriptedMusicState_Revert {
// src: PC_PDB_2019 0x140c8f330 (TESAudio::ScriptedMusicState::Revert, Game/Audio/TESAudio.cpp)

class BSIMusicType;

class BGSMusicType
{
public:
    unsigned char unk00[0x20];
    BSIMusicType* AsMusicType() { return reinterpret_cast<BSIMusicType*>(unk00 + 0x20); }
};

extern const char string_2[];

struct BSMusicEvent
{
    enum MUSIC_MESSAGE_TYPE
    {
        MUSIC_TYPE_ADD = 0,
        MUSIC_TYPE_START = 1,
        MUSIC_TYPE_REMOVE = 2
    };

    BSMusicEvent(BSIMusicType* pType, MUSIC_MESSAGE_TYPE eType) : pMusicType(pType), eMsgType(eType), pName(string_2) {}

    static void ProcessEvent(const BSMusicEvent& kEvent);

    BSIMusicType* pMusicType;
    MUSIC_MESSAGE_TYPE eMsgType;
    const char* pName;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <class T, unsigned N>
class BSTSmallArray
{
public:
    T* GetBuffer() { return kCore.bLocal ? Local : pHeap; }
    T* begin() { return kBase.size == 0 ? 0 : GetBuffer(); }
    T* end() { return kBase.size == 0 ? 0 : GetBuffer() + kBase.size; }
    void clear()
    {
        if (GetBuffer())
        {
            kCore.Deallocate();
            kBase.size = 0;
        }
    }

    BSTSmallArrayHeapAllocatorCore kCore;
    union
    {
        T* pHeap;
        T Local[N];
    };
    BSTArrayBase kBase;
};

namespace TESAudio
{
    class ScriptedMusicState
    {
    public:
        void Revert();

        void* pSinkVtable;
        unsigned char unk08[0x8];
        BSTSmallArray<BGSMusicType*, 2> CurrentTypesA;
    };

    void ScriptedMusicState::Revert()
    {
        for (BGSMusicType** ppType = CurrentTypesA.begin(), **ppEnd = CurrentTypesA.end(); ppType != ppEnd; ++ppType)
        {
            if (*ppType)
                BSMusicEvent::ProcessEvent(BSMusicEvent((*ppType)->AsMusicType(), BSMusicEvent::MUSIC_TYPE_REMOVE));
        }
        CurrentTypesA.clear();
    }
}
}   // namespace ns_TESAudio_ScriptedMusicState_Revert

// @f4 0x140c8f400
namespace ns_HandleWeatherFadeOutIniChange {
struct ValueHolder
{
    uint8_t unknown000[8];
    float value;
};

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

extern uint16_t WeatherFadeOutMS;

void HandleWeatherFadeOutIniChange(ValueHolder* object)
{
    WeatherFadeOutMS = BSAudioUtil_ClampFadeTimeSeconds(object->value);
}
}   // namespace ns_HandleWeatherFadeOutIniChange

// @f4 0x140c8f420
namespace ns_HandleWeatherFadeInIniChange {
// Converts a duration in seconds to whole milliseconds, saturating at 0xffff.
unsigned short BSAudioUtil_ClampFadeTimeSeconds(float seconds);

extern unsigned short WeatherFadeInMS;

// Stores the settings object's third float, a duration in seconds, as the
// global timeout in milliseconds.
void HandleWeatherFadeInIniChange(const float* settings)
{
    WeatherFadeInMS = BSAudioUtil_ClampFadeTimeSeconds(settings[2]);
}
}   // namespace ns_HandleWeatherFadeInIniChange

// @f4 0x140c8f440
namespace ns_ApplyWeatherAtten {
class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
};

class CategoryBase
{
public:
    virtual ~CategoryBase();
    char pad8[0x28];
};

class BGSSoundCategory : public CategoryBase, public BSISoundCategory
{
};

class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void FadeTo(bool abImmediate, uint16_t ausVolume, uint16_t ausTime);
    void* pCategory;
};

BGSSoundCategory* BGSAudio_QWeatherSoundCategory();

extern uint16_t WeatherFadeOutMS;
extern uint16_t WeatherFadeInMS;

struct AcousticSpace
{
    char pad0[0x80];
    uint16_t usWeatherAttenuation;
};

namespace {
void ApplyWeatherAtten(AcousticSpace* apSpace)
{
    BGSSoundCategory* pCategory = BGSAudio_QWeatherSoundCategory();
    if (pCategory)
    {
        BSSoundCategoryHandle kHandle(pCategory);
        uint16_t usAtten = apSpace ? apSpace->usWeatherAttenuation : 0;
        kHandle.FadeTo(false, usAtten, !usAtten ? WeatherFadeInMS : WeatherFadeOutMS);
    }
}
}

void (*g_keep)(AcousticSpace*) = ApplyWeatherAtten;
}   // namespace ns_ApplyWeatherAtten

// @f4 0x140c8f4b0
namespace ns_RandomizeXZPosition {
float BSRandom_Float(float low, float high);
uint32_t BSRandom_UnsignedInt_void();

struct Offset2D
{
    float x;
    float y;

    void RandomizeXZPosition(float low, float high);
};

// Adds an independent random offset to each axis, flipping its sign about half of the time.
void Offset2D::RandomizeXZPosition(float low, float high)
{
    float deltaX = BSRandom_Float(low, high);
    if (BSRandom_UnsignedInt_void() < 0x7fffffff)
    {
        deltaX *= -1.0f;
    }
    x += deltaX;
    float deltaY = BSRandom_Float(low, low);
    if (BSRandom_UnsignedInt_void() < 0x7fffffff)
    {
        deltaY *= -1.0f;
    }
    y += deltaY;
}
}   // namespace ns_RandomizeXZPosition

// @f4 0x140c8f540
namespace ns_PauseUnpauseCategory {
extern "C" void BSSoundCategoryHandle_ctor(void* self);
extern "C" void BSSoundCategoryHandle_Pause(void* self, uint8_t a, uint16_t b);
extern "C" void BSSoundCategoryHandle_Unpause(void* self, uint8_t a, uint16_t b);

extern "C" void PauseUnpauseCategory_bool_BSISoundCategory_bool_u_short(uint8_t flag, void* arg, uint8_t a, uint16_t b)
{
    if (arg == nullptr) {
        return;
    }
    uint8_t local[8];
    BSSoundCategoryHandle_ctor(local);
    if (flag != 0) {
        BSSoundCategoryHandle_Pause(local, a, b);
    } else {
        BSSoundCategoryHandle_Unpause(local, a, b);
    }
}
}   // namespace ns_PauseUnpauseCategory

// @f4 0x140c8f7b0
namespace ns_MenuModeHandler_HandleMenuFadeOutIniChange {
struct ValueHolder
{
    uint8_t unknown000[8];
    float value;
};

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

extern uint16_t MenuModeHandler_MenuFadeOutMS;

void MenuModeHandler_HandleMenuFadeOutIniChange(ValueHolder* object)
{
    MenuModeHandler_MenuFadeOutMS = BSAudioUtil_ClampFadeTimeSeconds(object->value);
}
}   // namespace ns_MenuModeHandler_HandleMenuFadeOutIniChange

// @f4 0x140c8f7d0
namespace ns_MenuModeHandler_HandleMenuFadeInIniChange {
struct ValueHolder
{
    uint8_t unknown000[8];
    float value;
};

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

extern uint16_t MenuModeHandler_MenuFadeInMS;

void MenuModeHandler_HandleMenuFadeInIniChange(ValueHolder* object)
{
    MenuModeHandler_MenuFadeInMS = BSAudioUtil_ClampFadeTimeSeconds(object->value);
}
}   // namespace ns_MenuModeHandler_HandleMenuFadeInIniChange

// @f4 0x140c8fd80
namespace ns_lambda_7d06f4ab_operator_call {
struct _140c8fd80_Form {
    uint8_t pad00[0x10];
    uint32_t flags10;
    uint8_t pad14[0x4c];
    uint32_t flags60;
};

struct _140c8fd80_Entry {
    _140c8fd80_Form* key;
    _140c8fd80_Entry* next;
    __forceinline _140c8fd80_Entry(_140c8fd80_Form* k, _140c8fd80_Entry* n) : key(k), next(n) {}
};

extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
void BSTScatterTableBase_Rehash_TESAudio_2(void* pBase);
extern uint32_t MenuModeHandler_PausableUICats_at_8;
extern uint32_t MenuModeHandler_PausableUICats_uiSize;
extern uint32_t MenuModeHandler_PausableUICats_uiFree;
extern uint32_t MenuModeHandler_PausableUICats_uiLastFree;
extern _140c8fd80_Entry* MenuModeHandler_PausableUICats_pTerminator;
extern _140c8fd80_Entry* MenuModeHandler_PausableUICats_pTable;
}

static __forceinline uint32_t Hash(_140c8fd80_Form* k) {
    uint32_t uiHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&uiHash, (uint64_t)k, 0);
    return uiHash;
}

static __forceinline _140c8fd80_Entry* GetFreeEntry(_140c8fd80_Entry* pEntries) {
    _140c8fd80_Entry* pSpare = 0;
    if (MenuModeHandler_PausableUICats_uiFree) {
        uint32_t uiMask = MenuModeHandler_PausableUICats_uiSize - 1;
        do {
            MenuModeHandler_PausableUICats_uiLastFree = (MenuModeHandler_PausableUICats_uiLastFree - 1) & uiMask;
            _140c8fd80_Entry* pCand = &pEntries[MenuModeHandler_PausableUICats_uiLastFree];
            if (!pCand->next) {
                pSpare = pCand;
            }
        } while (!pSpare);
        --MenuModeHandler_PausableUICats_uiFree;
    }
    return pSpare;
}

static __forceinline int SetAtIfNotPresent(_140c8fd80_Entry* pEntries, uint32_t uiHash, _140c8fd80_Form* k) {
    int result = 0;
    if (pEntries) {
        _140c8fd80_Entry* pSlot = &pEntries[(MenuModeHandler_PausableUICats_uiSize - 1) & uiHash];
        if (!pSlot->next) {
            new (pSlot) _140c8fd80_Entry(k, MenuModeHandler_PausableUICats_pTerminator);
            --MenuModeHandler_PausableUICats_uiFree;
            result = 1;
        } else {
            _140c8fd80_Entry* pCur = pSlot;
            bool bFound = false;
            do {
                if (pCur->key == k) {
                    bFound = true;
                    break;
                }
                pCur = pCur->next;
            } while (pCur != MenuModeHandler_PausableUICats_pTerminator);
            if (bFound) {
                result = -1;
            } else {
                _140c8fd80_Entry* pSpare = GetFreeEntry(pEntries);
                if (pSpare) {
                    uint32_t uiHomeHash = Hash(pSlot->key);
                    _140c8fd80_Entry* pHome = &pEntries[(MenuModeHandler_PausableUICats_uiSize - 1) & uiHomeHash];
                    if (pSlot == pHome) {
                        new (pSpare) _140c8fd80_Entry(k, pSlot->next);
                        pSlot->next = pSpare;
                    } else {
                        _140c8fd80_Entry* pPrev = pHome;
                        while (pPrev->next != pSlot) {
                            pPrev = pPrev->next;
                        }
                        memcpy_s(pSpare, sizeof(_140c8fd80_Entry), pSlot, sizeof(_140c8fd80_Entry));
                        pPrev->next = pSpare;
                        new (pSlot) _140c8fd80_Entry(k, MenuModeHandler_PausableUICats_pTerminator);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}

// Filters a form by flags and inserts matching entries into the global scatter set.
// src: PC_PDB_2019 0x140c8fd80
uint32_t CollectForm(void* pSelf, _140c8fd80_Form* pForm) {
    (void)pSelf;
    if (!((uint8_t)(pForm->flags10 >> 5) & 1) && ((uint8_t)(pForm->flags60 >> 6) & 1)) {
        uint32_t uiHash = Hash(pForm);
        while (!SetAtIfNotPresent(MenuModeHandler_PausableUICats_pTable, uiHash, pForm)) {
            BSTScatterTableBase_Rehash_TESAudio_2(&MenuModeHandler_PausableUICats_at_8);
        }
    }
    return 1;
}
}   // namespace ns_lambda_7d06f4ab_operator_call

// @f4 0x140c8ff40
namespace ns_lambda_ea1aad2f_operator_call {
class BSFixedString;

void BSFixedString_ctor_BSFixedString(void* string, const BSFixedString& other); // copy constructor
void BSFixedString_dtor(void* string);                             // destructor

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_26;

bool UI_GetMenuOpen_BSFixedString(Manager* manager);

struct Event
{
    void* name; // 0x00, a BSFixedString
    bool  flag; // 0x08
};

struct Source;
extern Source MenuModeHandler_MenuListener;

void MenuModeHandler_MenuModeCounterListener_ProcessEvent(Source* source, Event* event, void* unk);

struct Sink
{
    uint32_t lambda_ea1aad2f_operator_call(const BSFixedString& name);
};

// Sends a named event with its flag set while the manager allows it; always asks to continue.
uint32_t Sink::lambda_ea1aad2f_operator_call(const BSFixedString& name)
{
    if (UI_GetMenuOpen_BSFixedString(BSTSingletonSDMBase_pinstanceS_26))
    {
        Event event;
        BSFixedString_ctor_BSFixedString(&event.name, name);
        event.flag = true;
        MenuModeHandler_MenuModeCounterListener_ProcessEvent(&MenuModeHandler_MenuListener, &event, NULL);
        BSFixedString_dtor(&event.name);
    }
    return 1;
}
}   // namespace ns_lambda_ea1aad2f_operator_call

// @f4 0x140c8ffa0
namespace ns_lambda_ea1aad2f_helper_func_cdecl {
uint8_t UI_GetMenuOpen_BSFixedString(char*, char*);
void BSFixedString_ctor_BSFixedString(void*, char*);
void MenuModeHandler_MenuModeCounterListener_ProcessEvent(char*, void*, uint32_t);
void BSFixedString_dtor(void*);
extern char MenuModeHandler_MenuListener[];
extern char* BSTSingletonSDMBase_pinstanceS_26;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_ea1aad2f_helper_func_cdecl(char* arg0)
{
    struct Local20 {
        uint64_t f0;
        uint8_t f8;
    };
    Local20 out1;
    char* value1 = BSTSingletonSDMBase_pinstanceS_26;
    uint8_t result2 = UI_GetMenuOpen_BSFixedString(value1, arg0);
    if (result2 != 0) {
        BSFixedString_ctor_BSFixedString(&out1, arg0);
        out1.f8 = 0x1;
        MenuModeHandler_MenuModeCounterListener_ProcessEvent(MenuModeHandler_MenuListener, &out1, 0);
        BSFixedString_dtor(&out1);
    }
    return 1;
}
}   // namespace ns_lambda_ea1aad2f_helper_func_cdecl

// @f4 0x140c90050
namespace ns_MenuModeHandler_IsSFXCategory {
// src: RTTI (class key)
class BGSSoundCategory;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

namespace BGSAudio {
// BGSAudio::QPlayerVoiceSoundCategory: the category of the player's voice.  src: modding community (Buffout 4 PDB)
BGSSoundCategory* QPlayerVoiceSoundCategory();
}

// One slot of the set of sound categories that menus leave alone.  src: reasoned (key, next: 16 bytes)
struct SoundCategoryEntry {
    const BGSSoundCategory* key;
    SoundCategoryEntry* next;
};

// A set of sound categories.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end marker at +0x18,
// the entries at +0x28)
struct SoundCategorySet {
    SoundCategoryEntry* Find(const BGSSoundCategory* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        SoundCategoryEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        do {
            if (entry->key == key) {
                return entry;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }

    bool Contains(const BGSSoundCategory* const& key) const { return Find(key) != 0; }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    SoundCategoryEntry* sentinel;
    uint64_t pad20;
    SoundCategoryEntry* entries;
};

// The sound categories that are not sound effects for the menu mode.  src: reasoned (read below)
extern SoundCategorySet MenuModeHandler_PausableUICats;

// `anonymous namespace'::MenuModeHandler::IsSFXCategory: whether a sound category counts as sound effects while a
// menu is open (not the player's voice and not in the excluded set).  src: modding community (Buffout 4 PDB); the
// placeholder name, because a name in an anonymous namespace cannot be written in another file
bool MenuModeHandler_IsSFXCategory(BGSSoundCategory* category)
{
    return category != BGSAudio::QPlayerVoiceSoundCategory() && !MenuModeHandler_PausableUICats.Contains(category);
}
}   // namespace ns_MenuModeHandler_IsSFXCategory

// @f4 0x140c900d0
namespace ns_MenuModeHandler_PauseUnpauseSFXCategories {
class BSISoundCategory;

extern void* BSTSingletonSDMBase_pinstanceS_17;
extern BSISoundCategory HighlightSpeech;
extern BSISoundCategory NonHighlightSpeech;

struct SoundCategoryConfig {
    uint64_t unk00[12];
    uint32_t uiFlags;

    bool IsBit3() const { return ((uiFlags >> 3) & 1) != 0; }
    bool IsBit4() const { return ((uiFlags >> 4) & 1) != 0; }
};

struct BSSoundCategoryHandle {
    void* pCategory;

    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, unsigned short ausFadeMS);
    void Unpause(bool abUnpause, unsigned short ausFadeMS);
};

struct PauseSFXFunctor {
    unsigned short* pFadeMS;
    bool* pPause;
};

void TESDataHandler_ForEachFormOfType_lambda_4fc26ab7(void* apDataHandler, uint32_t auiFormType, PauseSFXFunctor* apFunctor);
SoundCategoryConfig* BGSAudio_QNonDialogVoiceSoundCategory();

static inline void PauseOrUnpauseCategory(BSISoundCategory* apCategory, bool aPause, unsigned short aFadeMS)
{
    BSSoundCategoryHandle kHandle(apCategory);
    if (aPause) {
        kHandle.Pause(true, aFadeMS);
    } else {
        kHandle.Unpause(true, aFadeMS);
    }
}

namespace {

namespace MenuModeHandler {

// src: PC_PDB_2019 0x140c900d0
void PauseUnpauseSFXCategories(bool aPause, unsigned short aFadeMS)
{
    PauseSFXFunctor kFunctor;
    kFunctor.pFadeMS = &aFadeMS;
    kFunctor.pPause = &aPause;
    TESDataHandler_ForEachFormOfType_lambda_4fc26ab7(BSTSingletonSDMBase_pinstanceS_17, 0x86, &kFunctor);

    SoundCategoryConfig* pConfig = BGSAudio_QNonDialogVoiceSoundCategory();
    if (pConfig) {
        if (pConfig->IsBit3() || pConfig->IsBit4()) {
            unsigned short usFadeMS = pConfig->IsBit3() ? 0 : aFadeMS;
            PauseOrUnpauseCategory(&HighlightSpeech, aPause, usFadeMS);
            PauseOrUnpauseCategory(&NonHighlightSpeech, aPause, usFadeMS);
        }
    }
}

}
}
}   // namespace ns_MenuModeHandler_PauseUnpauseSFXCategories

// @f4 0x140c901f0
namespace ns_lambda_4fc26ab7_operator_call {
uint8_t PauseUnpauseCategory_bool_BSISoundCategory_bool_u_short(uint8_t, int64_t, uint8_t, uint16_t);
char MenuModeHandler_IsSFXCategory(int64_t);
inline bool bit_5(uint32_t f) { return (f >> 5) & 1; }
inline bool bit_4(uint32_t f) { return (f >> 4) & 1; }

uint64_t lambda_4fc26ab7_operator_call(uint64_t *a1,int64_t a2)
{
    char v1;
    uint8_t v2;
    uint16_t v3;

    if (!bit_5(*(uint32_t *)(a2 + 0x10))) {
        v1 = MenuModeHandler_IsSFXCategory(a2);
        if (v1 != '\0') {
            v2 = *(uint32_t *)(a2 + 0x60) >> 3;
            if (((v2 & 1) != 0) || (bit_4(*(uint32_t *)(a2 + 0x60)))) {
                if ((v2 & 1) != 0) {
                    v3 = 0;
                }
                else {
                    v3 = *(uint16_t *)*a1;
                }
                PauseUnpauseCategory_bool_BSISoundCategory_bool_u_short(*(uint8_t *)a1[1],a2 + 0x30,1,v3);
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_4fc26ab7_operator_call

// @f4 0x140c90280
namespace ns_lambda_2eb0e3dc_operator_call {
struct SceneOperationHandle {
  uintptr_t value;
};
extern void BSSoundCategoryHandle_ctor(SceneOperationHandle *handle, void *component);
extern void BSSoundCategoryHandle_Pause(SceneOperationHandle *handle, bool enabled,
                          void *context);
extern void BSSoundCategoryHandle_Unpause(SceneOperationHandle *handle, bool enabled,
                          void *context);
// src: reasoned — chooses one of two scene operations from a captured boolean.
uint32_t ApplyCapturedSceneOperation(const bool *enabled, void *object) {
  void *component = object ? static_cast<uint8_t *>(object) + 0x30 : 0;
  bool state = *enabled;
  if (component) {
    SceneOperationHandle handle;
    BSSoundCategoryHandle_ctor(&handle, component);
    if (state)
      BSSoundCategoryHandle_Pause(&handle, true, 0);
    else
      BSSoundCategoryHandle_Unpause(&handle, true, 0);
  }
  return 1;
}
}   // namespace ns_lambda_2eb0e3dc_operator_call

// @f4 0x140c902e0
namespace ns_PlayerOPMMgr_InitOPMArray {
extern unsigned char BSTSingletonSDMBase_pinstanceS_17[];
extern unsigned char PlayerOPMMgr_OPMArray[];
extern unsigned char PlayerOPMMgr_OPMArray_iSize[];
void TESDataHandler_ForEachFormOfType_lambda_4d886659(__int64, int, __int64);
void BSTArrayHeapAllocator_Deallocate(__int64);

void PlayerOPMMgr_InitOPMArray()
{
    if (*(__int64*)PlayerOPMMgr_OPMArray != 0)
    {
        __int64 arrayPtr = (__int64)PlayerOPMMgr_OPMArray;
        BSTArrayHeapAllocator_Deallocate(arrayPtr);
        *(int*)PlayerOPMMgr_OPMArray_iSize = 0;
    }
    __int64 manager = *(__int64*)BSTSingletonSDMBase_pinstanceS_17;
    __int64 cellAddr;
    {
        __int64 cell;
        cellAddr = (__int64)&cell;
    }
    return TESDataHandler_ForEachFormOfType_lambda_4d886659(manager, 135, cellAddr);
}
}   // namespace ns_PlayerOPMMgr_InitOPMArray

// @f4 0x140c90330
namespace ns_lambda_4d886659_operator_call {
uint64_t BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Add_BGSSoundOutput(uint64_t);

extern unsigned char PlayerOPMMgr_OPMArray[];

uint32_t lambda_4d886659_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 5)) & 1) != 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    if ((static_cast<uint8_t>((value2 >> 4)) & 1) == 0) {
        return 1;
    }
    BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Add_BGSSoundOutput(reinterpret_cast<uintptr_t>(PlayerOPMMgr_OPMArray));
    return 1;
}
}   // namespace ns_lambda_4d886659_operator_call

// @f4 0x140c90370
namespace ns_lambda_4d886659_helper_func_cdecl {
uint64_t BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Add_BGSSoundOutput(uint64_t, uint64_t);

extern unsigned char PlayerOPMMgr_OPMArray[];

uint32_t lambda_4d886659_helper_func_cdecl(uint64_t arg1)
{
    if (arg1 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 5)) & 1) != 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    if ((static_cast<uint8_t>((value2 >> 4)) & 1) == 0) {
        return 1;
    }
    BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Add_BGSSoundOutput(reinterpret_cast<uintptr_t>(PlayerOPMMgr_OPMArray), arg1);
    return 1;
}
}   // namespace ns_lambda_4d886659_helper_func_cdecl

// @f4 0x140c903c0
namespace ns_PlayerOPMMgr_SetSoundFrequencyMult {
struct AudioManager;
struct AudioSource;
struct AudioSourceList
{
    AudioSource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

struct AudioSourceIterator
{
    AudioSource** cursor;

    explicit AudioSourceIterator(AudioSource** cursor) : cursor(cursor) {}
    AudioSource* Get() const { return *cursor; }
    void Advance() { ++cursor; }
    bool operator!=(const AudioSourceIterator& other) const { return cursor != other.cursor; }
};

extern AudioSourceList PlayerOPMMgr_OPMArray;

AudioManager* BSAudioManager_QInstance();
void BSAudioManager_SetOPMFrequencyOverride(AudioManager* manager, AudioSource* source, float value);

void PlayerOPMMgr_SetSoundFrequencyMult(float value)
{
    AudioSource** entries = PlayerOPMMgr_OPMArray.entries;
    const uint32_t count = PlayerOPMMgr_OPMArray.count;
    AudioSource** end = 0;
    AudioSourceIterator current(count == 0 ? end : entries);
    if (count)
        end = entries + count;
    const AudioSourceIterator finish(end);
    for (; current != finish; current.Advance())
    {
        AudioSource* source = current.Get();
        BSAudioManager_SetOPMFrequencyOverride(BSAudioManager_QInstance(), source, value);
    }
}
}   // namespace ns_PlayerOPMMgr_SetSoundFrequencyMult

// @f4 0x140c90440
namespace ns_GetSliderSettingFor {
// One entry of the fixed eight-slot table; the id sits at +0x08.
// src: reasoned name
struct TableEntry {
    uint32_t m_hash;     // +0x00
    uint32_t m_pad04;
    uint32_t m_id;       // +0x08
    uint8_t m_pad0c[0x44];
};

// The engine's fixed table.  src: reasoned name
extern "C" TableEntry AudioVolumeSettings[];

// Finds the entry for a key, or claims an empty slot for it.  src: reasoned name
bool InsertEntry(int32_t key, TableEntry** out)
{
    bool found = false;
    int32_t result = -1;
    *out = NULL;

    for (uint32_t i = 0; i < 8 && *out == NULL; ++i) {
        uint32_t id = AudioVolumeSettings[i].m_id;
        if (result < 0 && id == 0) {
            result = i;
        } else if (id == key) {
            found = true;
            *out = &AudioVolumeSettings[i];
        }
    }

    if (*out == NULL && result >= 0) {
        *out = &AudioVolumeSettings[result];
        AudioVolumeSettings[result].m_id = key;
    }

    return found;
}
}   // namespace ns_GetSliderSettingFor

// @f4 0x140c90500
namespace ns_ScrubSettings {
// Validates the eight global slots: any slot whose form is missing, not of type 0x86 or lacks flag bit 1 is reset to
// no form with a scale of 1.0.

struct SlotForm
{
	bool IsFlag1Set() const { return ((flags60 >> 1) & 1) != 0; }

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint16_t unk18;     // 18
	uint8_t formType;   // 1A
	uint8_t unk1B;      // 1B
	uint32_t unk1C;     // 1C
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint32_t flags60;   // 60
};

SlotForm* TESForm_GetFormByNumericID(uint32_t a_formID);  // looks up a form by id

struct GlobalSlot
{
	uint32_t formID;  // 00
	uint32_t unk04;   // 04
	uint64_t unk08;   // 08
	uint64_t unk10;   // 10
	float scale;      // 18
	uint32_t unk1C;   // 1C
	uint64_t unk20;   // 20
	uint64_t unk28;   // 28
	uint64_t unk30;   // 30
	uint64_t unk38;   // 38
	uint64_t unk40;   // 40
	uint64_t unk48;   // 48
};

extern GlobalSlot AudioVolumeSettings_0_uIDSetting_uValue_str[8];

void ScrubSettings_void()
{
	GlobalSlot* slot = AudioVolumeSettings_0_uIDSetting_uValue_str;
	for (int64_t i = 8; i != 0; --i) {
		SlotForm* form = TESForm_GetFormByNumericID(slot->formID);
		if (!form || form->formType != 0x86 || !form->IsFlag1Set()) {
			slot->formID = 0;
			slot->scale = 1.0f;
		}
		++slot;
	}
}
}   // namespace ns_ScrubSettings

// @f4 0x140c90570
namespace ns_TESAudio_VoiceCategoryMgmt_InitVoiceCategorizer {
extern unsigned char TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs[];
extern unsigned char TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs[];
extern unsigned char TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs[];
extern unsigned char TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs[];
void TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI();
void TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI();
void TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI();
void TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI();
void SettingHandlerMap_InstallSettingHandler(void*, void (*)());

void TESAudio_VoiceCategoryMgmt_InitVoiceCategorizer()
{
    SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs, TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI);
    SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs, TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI);
    SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs, TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI);
    SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs, TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI);
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_InitVoiceCategorizer

// @f4 0x140c905d0
namespace ns_lambda_cb8c165d_operator_call {
struct TableEntry
{
    char pad[0x20];
    float weight;           // 0x20
};

struct Notifier
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetValue(float value);     // 0x18
};

struct Object
{
    char pad00[0x10];
    uint32_t flags10;                       // 0x10
    int tableKey;                           // 0x14
    char pad18[0x30 - 0x18];
    Notifier notifier;            // 0x30
    char pad38[0x60 - 0x38];
    uint32_t flags60;                       // 0x60
    char pad64[0x74 - 0x64];
    uint16_t count;                         // 0x74

    bool IsX() const { return ((flags10 >> 5) & 1) == 1; }
    bool IsY() const { return ((flags60 >> 1) & 1) == 1; }
};

extern float real_37800080;

bool InsertEntry(int key, TableEntry** out);
void BGSSoundCategory_LoadVolumeFromSettings(Object* obj, float weight);

int lambda_cb8c165d_operator_call(void* unused, Object* obj)
{
    if (obj && !obj->IsX() && obj->IsY())
    {
        TableEntry* entry = 0;
        if (!InsertEntry(obj->tableKey, &entry))
        {
            obj->notifier.SetValue((float)obj->count * real_37800080);
            return 1;
        }
        if (entry)
            BGSSoundCategory_LoadVolumeFromSettings(obj, entry->weight);
    }
    return 1;
}
}   // namespace ns_lambda_cb8c165d_operator_call

// @f4 0x140c90680
namespace ns_TESAudio_SnapshotSaveGame {
// src: PC_PDB_2019 (BGSSaveGameBuffer: the data at 0x8, its capacity at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = uiPosition + sizeof(T);
        if (uiNewPosition > uiCapacity)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&pData[uiPosition]) = kValue;
        uiPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* pData;                // 0x08
    unsigned int uiCapacity;    // 0x10
    unsigned int uiPosition;    // 0x14
};

namespace TESAudio
{
    namespace
    {
        struct SnapshotEntry;   // one active sound snapshot
    }
}

// The lambda that saves each snapshot to the buffer it captures.
struct SaveSnapshotFunctor
{
    explicit SaveSnapshotFunctor(BGSSaveGameBuffer*& arpSaveGameBuffer) : ppBuffer(&arpSaveGameBuffer) {}

    BGSSaveGameBuffer** ppBuffer;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void ForEach(const SaveSnapshotFunctor& arFunctor) throw();   // BSTArray<...>::ForEach<lambda>: saves each snapshot
};

extern BSSpinLock TESAudio_SnapshotLock;                        // the snapshot list's lock
extern BSTArray<TESAudio::SnapshotEntry> TESAudio_SnapQueue;       // the active sound snapshots

// src: PC_PDB_2019 (TESAudio)
namespace TESAudio
{
    void SnapshotSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
}

// Saves the active sound snapshots: their count, then each one.
// src: PC_PDB_2019 0x140c90680
void TESAudio::SnapshotSaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    BSAutoLock<BSSpinLock> kLock(TESAudio_SnapshotLock);
    const unsigned int uiCount = TESAudio_SnapQueue.size;
    apSaveGameBuffer->SaveData(uiCount);
    TESAudio_SnapQueue.ForEach(SaveSnapshotFunctor(apSaveGameBuffer));
}
}   // namespace ns_TESAudio_SnapshotSaveGame

// @f4 0x140c90730
namespace ns_TESAudio_SnapshotLoadGame {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// A sound category snapshot form.  src: RTTI
class BGSSoundCategorySnapshot : public TESForm {
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// A save game buffer being read.
class Unknown_Stream;

void BGSLoadGameBuffer_LoadDataEndian(Unknown_Stream* stream, void* data, uint32_t size, uint32_t count);
void BGSLoadGameBuffer_LoadFormID(Unknown_Stream* stream, uint32_t* formID);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// An active snapshot and its value.
struct Unknown_Entry {
    BGSSoundCategorySnapshot* snapshot;
    float value;
};

static const uint32_t kUnknown_EntrySize = sizeof(Unknown_Entry);

// The active snapshots, kept in order by BSTBinaryHeap_MoveUp_TESAudio.
struct Unknown_Queue {
    void BSTBinaryHeap_MoveUp_TESAudio(uint32_t index);

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Push(const Unknown_Entry& entry)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown_EntrySize);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Entry*>(allocator.data) + index) Unknown_Entry(entry);
            BSTBinaryHeap_MoveUp_TESAudio(index);
        }
    }

    bool Top(Unknown_Entry& entry) const
    {
        if (base.size == 0) {
            return false;
        }
        entry = *static_cast<Unknown_Entry*>(allocator.data);
        return true;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern BSSpinLock TESAudio_SnapshotLock;
extern Unknown_Queue TESAudio_SnapQueue;
extern float TESAudio_SnapshotLoadGame_data;

void TESAudio_TransitionActiveSnapshot(BGSSoundCategorySnapshot* snapshot, float fade);

// Reads the active sound category snapshots from the save and applies the first one.
void TESAudio_SnapshotLoadGame(Unknown_Stream* stream)
{
    BSSpinLock_Lock(&TESAudio_SnapshotLock, nullptr);
    TESAudio_SnapQueue.Clear();
    uint32_t count = 0;
    BGSLoadGameBuffer_LoadDataEndian(stream, &count, 4, 4);
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(stream, &formID);
        Unknown_Entry entry;
        entry.snapshot = dynamic_cast<BGSSoundCategorySnapshot*>(TESForm_GetFormByNumericID(formID));
        BGSLoadGameBuffer_LoadDataEndian(stream, &entry.value, 4, 4);
        TESAudio_SnapQueue.Push(entry);
    }
    Unknown_Entry top;
    TESAudio_TransitionActiveSnapshot(!TESAudio_SnapQueue.Top(top) ? nullptr : top.snapshot, TESAudio_SnapshotLoadGame_data);
    uint32_t lockCount = TESAudio_SnapshotLock.lockCount;
    if (lockCount - 1 == 0) {
        TESAudio_SnapshotLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&TESAudio_SnapshotLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&TESAudio_SnapshotLock.lockCount);
    }
}
}   // namespace ns_TESAudio_SnapshotLoadGame

// @f4 0x140c90920
namespace ns_TESAudio_SnapshotRevert {
extern BSSpinLock TESAudio_SnapshotLock;
extern BSTArrayHeapAllocator TESAudio_SnapQueue;
extern uint32_t TESAudio_SnapQueue_part;

void BSSpinLock_Lock(BSSpinLock* lock, int flags);

void TESAudio_SnapshotRevert()
{
    BSSpinLock_Lock(&TESAudio_SnapshotLock, 0);

    if (TESAudio_SnapQueue.data != nullptr)
    {
        TESAudio_SnapQueue.Deallocate();
        TESAudio_SnapQueue_part = 0;
    }

    uint32_t count = TESAudio_SnapshotLock.lockCount;
    uint32_t next = count - 1;
    if (next == 0)
    {
        TESAudio_SnapshotLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&TESAudio_SnapshotLock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&TESAudio_SnapshotLock.lockCount);
    }
}
}   // namespace ns_TESAudio_SnapshotRevert

// @f4 0x140c92000
namespace ns_TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange {
struct Setting
{
    char pad00[8];
    float value;            // 0x08
};

extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

void TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange(Setting* setting)
{
    TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS = BSAudioUtil_ClampFadeTimeSeconds(setting->value);
}
}   // namespace ns_TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange

// @f4 0x140c92020
namespace ns_TESAudio_DuckingMgmt_FadeCategory {
// A handle to an object, built from its pointer.
struct Handle {
    void* value;
};
void BSSoundCategoryHandle_ctor(Handle* handle, void* object);
void BSSoundCategoryHandle_FadeTo(Handle* handle, uint8_t kind, uint16_t first, uint16_t second);

// Send (kind, first, second) to `object` through a handle, when there is an object.
void TESAudio_DuckingMgmt_FadeCategory(void* object, uint16_t first, uint16_t second, uint8_t kind)
{
    if (object != NULL)
    {
        Handle handle;
        BSSoundCategoryHandle_ctor(&handle, object);
        BSSoundCategoryHandle_FadeTo(&handle, kind, first, second);
    }
}
}   // namespace ns_TESAudio_DuckingMgmt_FadeCategory

// @f4 0x140c92080
namespace ns_TESAudio_DuckingMgmt_AddRemoveCategoryDucking {
namespace TESAudio {
enum CategoryDuckingType : int;
}
using TESAudio::CategoryDuckingType;
class BSReadWriteLock;
extern "C" BSReadWriteLock TESAudio_DuckingMgmt_DuckingLock;
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned &, unsigned, unsigned);
struct DuckingEntry {
  CategoryDuckingType key;
  DuckingEntry *next;
};
inline bool IsEmpty(DuckingEntry *cur, DuckingEntry *end) {
  return cur < end && !cur->next;
}
struct ActiveRange {
  DuckingEntry *cur;
  DuckingEntry *end;
  ActiveRange() : cur(0), end(0) {}
};
struct DuckingSet {
  unsigned reserved, size, freeCount, lastFree;
  DuckingEntry *sentinel;
  void *allocator;
  DuckingEntry *entries;
  void insert(CategoryDuckingType &key, CategoryDuckingType value);
};
extern "C" DuckingSet TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8;
extern bool BSTScatterTableKernel_SetAt_TESAudio_8(DuckingSet *, DuckingEntry *, unsigned,
                          const CategoryDuckingType &,
                          const CategoryDuckingType &, void *);
extern void BSTScatterTableBase_Rehash_TESAudio_8(DuckingSet *);
inline void DuckingSet::insert(CategoryDuckingType &key,
                               CategoryDuckingType value) {
  unsigned crc;
  BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, value, 0);
  unsigned hash = crc;
  struct NoOp {
  } previous;
  while (!BSTScatterTableKernel_SetAt_TESAudio_8(this, entries, hash, key, key, &previous))
    BSTScatterTableBase_Rehash_TESAudio_8(this);
}
class BSISoundCategory {};
class BGSSoundCategory {
public:
  char formHeader[0x30];
  BSISoundCategory category;
};
extern BGSSoundCategory *BGSAudio_QHolotapeSoundCategory();
class BSSoundCategoryHandle {
  BSISoundCategory *pCategory;

public:
  BSSoundCategoryHandle(BSISoundCategory *);
  void FadeTo(bool, unsigned short, unsigned short);
};
extern "C" BSISoundCategory NonHighlightSpeech, HighlightSpeech;
extern "C" BSISoundCategory *NonDialogSubCategory_pNonDialogVoiceCategory;
extern "C" unsigned short TESAudio_DuckingMgmt_BGFXAttenMgr, TESAudio_DuckingMgmt_HolotapeAttenMgr, TESAudio_DuckingMgmt_NHLVAttenMgr,
    TESAudio_DuckingMgmt_HLVAttenMgr, TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS, TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
extern "C" unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal;
extern "C" unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal;
struct FadeVoices {};
extern void lambda_1b69ba95_operator_call(const FadeVoices &, unsigned short, unsigned short);
// The captures of the lambda in AddRemoveCategoryDucking: the four attenuations it raises.
struct LevelsClosure {
  unsigned short *pHLVoices, *pHolo, *pNHLVoices, *pBGFX;
};
// That lambda's body, which the game compiled as its own function: raises each attenuation to the level
// the ducking type sets for it.
static int lambda_1472f570_operator_call(const LevelsClosure *apLevels, CategoryDuckingType type) {
    switch (type) {
    case 2:
    case 3:
    case 4:
      (*apLevels->pHLVoices) =
          TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal > (*apLevels->pHLVoices) ? TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal > (*apLevels->pHolo) ? TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal > (*apLevels->pNHLVoices) ? TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal > (*apLevels->pBGFX) ? TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal : (*apLevels->pBGFX);
      break;
    case 5:
      (*apLevels->pHLVoices) =
          TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal > (*apLevels->pHLVoices) ? TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal > (*apLevels->pHolo) ? TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal > (*apLevels->pNHLVoices) ? TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal > (*apLevels->pBGFX) ? TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal : (*apLevels->pBGFX);
      break;
    case 0:
    case 1:
      (*apLevels->pHLVoices) =
          TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal > (*apLevels->pHLVoices) ? TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal > (*apLevels->pHolo) ? TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal > (*apLevels->pNHLVoices) ? TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal > (*apLevels->pBGFX) ? TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal : (*apLevels->pBGFX);
      break;
    case 6:
      (*apLevels->pHLVoices) =
          TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal > (*apLevels->pHLVoices) ? TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal > (*apLevels->pHolo) ? TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal > (*apLevels->pNHLVoices) ? TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal > (*apLevels->pBGFX) ? TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal : (*apLevels->pBGFX);
      break;
    }
    return 1;
  }
namespace TESAudio {
namespace DuckingMgmt {
// src: PC_PDB_2019 0x140c92080
void AddRemoveCategoryDucking(CategoryDuckingType aParamType, bool aAdd) {
  CategoryDuckingType value = aParamType;
  BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
  if (aAdd)
    TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.insert(aParamType, value);
  else {
    unsigned crc;
    const CategoryDuckingType key = value;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, key, 0);
    if (!TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.entries)
      goto erased;
    DuckingEntry *entry = TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.entries +
                          (static_cast<size_t>(crc) & (TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.size - 1));
    if (!entry->next)
      goto erased;
    DuckingEntry *prev = 0;
    do {
      if (entry->key == key) {
        DuckingEntry *next = entry->next;
        if (next == TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.sentinel) {
          if (prev)
            prev->next = TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.sentinel;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.freeCount;
        goto erased;
      }
      prev = entry;
      entry = entry->next;
    } while (entry != TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.sentinel);
  }
erased:
  unsigned short attenHLVoices = 0, attenHolo = 0, attenNHLVoices = 0,
                 attenBGFX = 0;
  LevelsClosure levels = {&attenHLVoices, &attenHolo, &attenNHLVoices,
                          &attenBGFX};

  DuckingEntry *first = TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.entries;
  ActiveRange range;
  if (first) {
    range.end = first + TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.size;
    range.cur = first;
    while (IsEmpty(range.cur, range.end))
      ++range.cur;
  }
  DuckingEntry *last =
      TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.entries ? TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.entries + TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8.size : 0;
  int result = 1;
  while (range.cur != last && result == 1) {
    result = lambda_1472f570_operator_call(&levels, range.cur->key);
    do {
      ++range.cur;
    } while (range.cur < range.end && !range.cur->next);
  }
  {
    unsigned short level = attenHLVoices;
    if (TESAudio_DuckingMgmt_BGFXAttenMgr != level) {
      FadeVoices fade;
      lambda_1b69ba95_operator_call(fade, level,
                    level > TESAudio_DuckingMgmt_BGFXAttenMgr ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS);
      TESAudio_DuckingMgmt_BGFXAttenMgr = level;
    }
  }
  {
    unsigned short level = attenHolo;
    if (TESAudio_DuckingMgmt_HolotapeAttenMgr != level) {
      unsigned short time =
          level > TESAudio_DuckingMgmt_HolotapeAttenMgr ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
      BGSSoundCategory *holo = BGSAudio_QHolotapeSoundCategory();
      BSISoundCategory *category = holo ? &holo->category : 0;
      if (category) {
        BSSoundCategoryHandle handle(category);
        handle.FadeTo(false, level, time);
      }
      TESAudio_DuckingMgmt_HolotapeAttenMgr = level;
    }
  }
  {
    unsigned short level = attenNHLVoices;
    if (TESAudio_DuckingMgmt_NHLVAttenMgr != level) {
      unsigned short time =
          level > TESAudio_DuckingMgmt_NHLVAttenMgr ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
      {
        BSSoundCategoryHandle handle(&NonHighlightSpeech);
        handle.FadeTo(false, level, time);
      }
      if (NonDialogSubCategory_pNonDialogVoiceCategory) {
        BSSoundCategoryHandle handle(NonDialogSubCategory_pNonDialogVoiceCategory);
        handle.FadeTo(true, level, time);
      }
      TESAudio_DuckingMgmt_NHLVAttenMgr = level;
    }
  }
  {
    unsigned short level = attenBGFX;
    if (TESAudio_DuckingMgmt_HLVAttenMgr != level) {
      unsigned short time =
          level > TESAudio_DuckingMgmt_HLVAttenMgr ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
      {
        BSSoundCategoryHandle handle(&HighlightSpeech);
        handle.FadeTo(false, level, time);
      }
      TESAudio_DuckingMgmt_HLVAttenMgr = level;
    }
  }
  BSReadWriteLock_UnlockWrite(&TESAudio_DuckingMgmt_DuckingLock);
}
} // namespace DuckingMgmt
} // namespace TESAudio
}   // namespace ns_TESAudio_DuckingMgmt_AddRemoveCategoryDucking

// @f4 0x140c92410
namespace ns_lambda_1472f570_operator_call {
extern uint16_t TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal;
extern uint16_t TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal;

// Four values that are raised to per-mode minimums.
struct UnkMinimumTargets
{
    uint16_t* first;
    uint16_t* second;
    uint16_t* third;
    uint16_t* fourth;
};

inline void RaiseTo(uint16_t* value, uint16_t minimum)
{
    *value = minimum > *value ? minimum : *value;
}

int lambda_1472f570_operator_call(UnkMinimumTargets* targets, int mode)
{
    switch (mode)
    {
    case 2:
    case 3:
    case 4:
        RaiseTo(targets->first, TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(targets->second, TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(targets->third, TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(targets->fourth, TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal);
        return 1;
    case 5:
        RaiseTo(targets->first, TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(targets->second, TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(targets->third, TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(targets->fourth, TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal);
        return 1;
    case 0:
    case 1:
        RaiseTo(targets->first, TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(targets->second, TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(targets->third, TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(targets->fourth, TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal);
        return 1;
    case 6:
        RaiseTo(targets->first, TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(targets->second, TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(targets->third, TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(targets->fourth, TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal);
        break;
    }
    return 1;
}
}   // namespace ns_lambda_1472f570_operator_call

// @f4 0x140c92600
namespace ns_lambda_1b69ba95_operator_call {
struct Notifier
{
    void* handle;

    void BSSoundCategoryHandle_ctor(void* source);                                                  // binds to the source
    void BSSoundCategoryHandle_FadeTo(void* unused, uint32_t a, uint32_t b);                          // sends the change
};

char* BGSAudio_QFadeFXDuringDialogueSoundCategory();
char* BGSAudio_QPipboyRadioSoundCategory();
char* BGSAudio_QMusicCategory();

static void Notify(char* object, uint16_t a, uint16_t b)
{
    if (object)
    {
        char* source = object + 0x30;
        if (source)
        {
            Notifier notifier;
            notifier.BSSoundCategoryHandle_ctor(source);
            notifier.BSSoundCategoryHandle_FadeTo(0, a, b);
        }
    }
}

void lambda_1b69ba95_operator_call(void* unused, uint16_t a, uint16_t b)
{
    Notify(BGSAudio_QFadeFXDuringDialogueSoundCategory(), a, b);
    Notify(BGSAudio_QPipboyRadioSoundCategory(), a, b);
    Notify(BGSAudio_QMusicCategory(), a, b);
}
}   // namespace ns_lambda_1b69ba95_operator_call

// @f4 0x140c926f0
namespace ns_lambda_71af7551_operator_call {
struct Result0;
struct Local20;

struct Member30_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x30];
	Member30_Result0 k30;
};

struct Local20
{
	char pad00[0x8];
};

Result0* BGSAudio_QHolotapeSoundCategory();
void BSSoundCategoryHandle_ctor(void*, void*);
void BSSoundCategoryHandle_FadeTo(void*, unsigned int, unsigned int, unsigned int);

void lambda_71af7551_operator_call(void*, unsigned short auiArg1, unsigned short auiArg2)
{
	Local20 kLocal20;
	Result0* r0 = BGSAudio_QHolotapeSoundCategory();
	if (r0)
	{
	if (&r0->k30)
	{
	BSSoundCategoryHandle_ctor(&kLocal20, &r0->k30);
	BSSoundCategoryHandle_FadeTo(&kLocal20, 0, (unsigned short)((unsigned short)auiArg1), (unsigned short)((unsigned short)auiArg2));
	}
	}
}
}   // namespace ns_lambda_71af7551_operator_call

// @f4 0x140c92750
namespace ns_lambda_71af7551_helper_func_cdecl {
// The provider returned by the thread-local lookup: a fixed header followed by the item block.  src: reasoned name
struct Provider {
    char pad00[0x30];
    char items[0x10];  // 0x30
};

// A one-word token that names the item block a queued operation applies to.  src: reasoned name
struct QueueToken {
    void* items;  // 0x00
};

extern "C" Provider* BGSAudio_QHolotapeSoundCategory();
extern "C" void BSSoundCategoryHandle_ctor(QueueToken* token, void* items);
extern "C" void BSSoundCategoryHandle_FadeTo(QueueToken* token, bool reversed, uint16_t first, uint16_t second);

// Queues the pair of values against the current provider's item block.  src: reasoned name
void Provider_AddPair(uint16_t first, uint16_t second)
{
    Provider* provider = BGSAudio_QHolotapeSoundCategory();
    if (provider != NULL && provider->items != NULL) {
        QueueToken token;
        BSSoundCategoryHandle_ctor(&token, provider->items);
        BSSoundCategoryHandle_FadeTo(&token, false, first, second);
    }
}
}   // namespace ns_lambda_71af7551_helper_func_cdecl

// @f4 0x140c927c0
namespace ns_lambda_32a83c72_operator_call {
struct Packet
{
    uint64_t data;
};

extern char NonHighlightSpeech;
extern void* NonDialogSubCategory_pNonDialogVoiceCategory;

void BSSoundCategoryHandle_ctor(Packet* packet, const void* source);
void BSSoundCategoryHandle_FadeTo(Packet* packet, bool flag, uint16_t a, uint16_t b);

void lambda_32a83c72_operator_call(void* unused, uint16_t a, uint16_t b)
{
    Packet packet;
    BSSoundCategoryHandle_ctor(&packet, &NonHighlightSpeech);
    BSSoundCategoryHandle_FadeTo(&packet, false, a, b);
    if (NonDialogSubCategory_pNonDialogVoiceCategory)
    {
        BSSoundCategoryHandle_ctor(&packet, NonDialogSubCategory_pNonDialogVoiceCategory);
        BSSoundCategoryHandle_FadeTo(&packet, true, a, b);
    }
}
}   // namespace ns_lambda_32a83c72_operator_call

// @f4 0x140c92840
namespace ns_lambda_32a83c72_helper_func_cdecl {
// Sends the two 16-bit values to the default target (NonHighlightSpeech) and, when the optional second target
// (NonDialogSubCategory_pNonDialogVoiceCategory) exists, to that one too with the flag set. Real names unknown.

struct Target;
extern Target NonHighlightSpeech;
extern Target* NonDialogSubCategory_pNonDialogVoiceCategory;

struct Sender
{
    void* target;
};

void BSSoundCategoryHandle_ctor(Sender* sender, Target* target);
void BSSoundCategoryHandle_FadeTo(Sender* sender, bool secondary, uint16_t first, uint16_t second);

void lambda_32a83c72_helper_func_cdecl(uint16_t first, uint16_t second)
{
    Sender sender;
    BSSoundCategoryHandle_ctor(&sender, &NonHighlightSpeech);
    BSSoundCategoryHandle_FadeTo(&sender, false, first, second);
    if (NonDialogSubCategory_pNonDialogVoiceCategory) {
        BSSoundCategoryHandle_ctor(&sender, NonDialogSubCategory_pNonDialogVoiceCategory);
        BSSoundCategoryHandle_FadeTo(&sender, true, first, second);
    }
}
}   // namespace ns_lambda_32a83c72_helper_func_cdecl

// @f4 0x140c928c0
namespace ns_lambda_51baddc5_operator_call {
extern unsigned char HighlightSpeech[];

// src: PDB 1.10.155
void BSSoundCategoryHandle_ctor(void* handle, const void* category);
// src: PDB 1.10.155
void BSSoundCategoryHandle_FadeTo(void* handle, bool immediate, unsigned short fadeMS, unsigned short targetVolume);

// src: PDB 1.10.155
struct BSSoundCategoryHandle {
    void* data;
};

void lambda_51baddc5_operator_call(void*, unsigned short aFadeMS, unsigned short a3)
{
    BSSoundCategoryHandle category;
    BSSoundCategoryHandle_ctor(&category, &HighlightSpeech);
    BSSoundCategoryHandle_FadeTo(&category, false, aFadeMS, a3);
}
}   // namespace ns_lambda_51baddc5_operator_call

// @f4 0x140c92910
namespace ns_lambda_51baddc5_helper_func_cdecl {
struct ResourceSet;
extern ResourceSet HighlightSpeech;

struct ResourceAccess {
    void BSSoundCategoryHandle_ctor(ResourceSet* resources);
    void BSSoundCategoryHandle_FadeTo(uint32_t flags, uint16_t first, uint16_t second);

    void* resources;
};

// Links two resource ids.
void lambda_51baddc5_helper_func_cdecl(uint16_t first, uint16_t second) {
    ResourceAccess access;
    access.BSSoundCategoryHandle_ctor(&HighlightSpeech);
    access.BSSoundCategoryHandle_FadeTo(0, first, second);
}
}   // namespace ns_lambda_51baddc5_helper_func_cdecl

// @f4 0x140c92970
namespace ns_TESAudio_DuckingMgmt_SetDialogueDuckingQueued {
extern uint8_t TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;
extern unsigned char TESAudio_DuckingMgmt_DuckingLock[];

void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void TESAudio_DuckingMgmt_SetDialogueDuckingQueued(uint8_t value)
{
    BSReadWriteLock_LockForWrite(TESAudio_DuckingMgmt_DuckingLock);
    TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = value;
    BSReadWriteLock_UnlockWrite(TESAudio_DuckingMgmt_DuckingLock);
}
}   // namespace ns_TESAudio_DuckingMgmt_SetDialogueDuckingQueued

// @f4 0x140c92c10
namespace ns_lambda_9f9cf601_operator_call {
struct Resource;
struct ResourceCache {};

struct ResourceManager
{
    std::aligned_storage<0x200, 8>::type registry;
    ResourceCache cache;
};

struct RequestPriority
{
    uint32_t value;
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(ResourceCache* cache, Resource* resource, uint32_t priority);

bool lambda_9f9cf601_operator_call(const RequestPriority& priority, Resource* const& reference)
{
    Resource* resource = reference;
    if (resource)
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->cache, resource, priority.value);
    return false;
}
}   // namespace ns_lambda_9f9cf601_operator_call

// @f4 0x140c92c90
namespace ns_lambda_a0d07c4f_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_a0d07c4f_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_a0d07c4f_operator_call

// @f4 0x140c92d20
namespace ns_lambda_8861b397_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_8861b397_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_8861b397_operator_call

// @f4 0x140c92d40
namespace ns_lambda_8861b397_helper_func_cdecl {
struct EventSource;

extern EventSource* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, void* sink);

// Registers the sink with the global event source; always succeeds.
bool lambda_8861b397_helper_func_cdecl(void* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, sink);
    return true;
}
}   // namespace ns_lambda_8861b397_helper_func_cdecl

// @f4 0x140c92d90
namespace ns_lambda_9ded3bbf_operator_call {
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
bool lambda_9ded3bbf_operator_call(void* context, Entry** item)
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
}   // namespace ns_lambda_9ded3bbf_operator_call

// @f4 0x140c92de0
namespace ns_lambda_9ded3bbf_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9ded3bbf_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_9ded3bbf_helper_func_cdecl

// @f4 0x140c92ec0
namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Add_BGSSoundOutput {
// The base of every game form: a vtable and 24 bytes of form data.  src: PC_PDB_2019 0x140c92ec0
class TESForm {
public:
	virtual ~TESForm();

	char formData[24];
};

// The interface a sound output model offers to the audio system.  src: PC_PDB_2019 0x140c92ec0
class BSISoundOutputModel {
public:
	virtual ~BSISoundOutputModel();
};

// A sound output model form: TESForm at 0, BSISoundOutputModel at 32.  src: PC_PDB_2019 0x140c92ec0
class BGSAudioEffectChain;

class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
public:
	struct DynamicAttenuationCharacteristics;
	struct SpeakerArrays;
	enum SPEAKER_OUTPUT_MODE {};

	DynamicAttenuationCharacteristics* pAttenuation;
	SpeakerArrays* pSpeakerOutputArrays;
	BGSAudioEffectChain* pEffectChain;
	unsigned int uiFlags;
	SPEAKER_OUTPUT_MODE eMode;
	unsigned short uiStaticAttenuation;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140c92ec0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	uint32_t Add(P0 aP0);

	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			new (item) T(aP0);
		}
	}
};

// Appends one element converted from aP0 and returns its index, or 0xFFFFFFFF when the array
// cannot grow.  src: PC_PDB_2019 0x140c92ec0
template <class T, class Allocator>
template <class P0>
uint32_t BSTArray<T, Allocator>::Add(P0 aP0)
{
	BSTArrayAllocatorFunctor<Allocator> functor(this);

	const uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
	if (index != static_cast<uint32_t>(-1)) {
		ConstructItems(index, 1, aP0);
	}
	return index;
}

template uint32_t BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>::Add<BGSSoundOutput*>(BGSSoundOutput*);
}   // namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Add_BGSSoundOutput

// @f4 0x140c92f40
namespace ns_BSCRC32_CRC_Setting_Setting_u_int {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const char* key, uint32_t seed);

// src: reasoned name (hashes a string key with a seed)
uint32_t HashCStringKey(const char* const& key, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_Setting_Setting_u_int

// @f4 0x140c92f60
namespace ns_BSCRC32_CRC_Setting_Setting_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

// Hashes the value the source points at and returns the result.
uint32_t BSCRC32_CRC_Setting(uint64_t* source, uint32_t seed, uint32_t count)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *source, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_Setting_Setting_u_int_BSIntToType_8

// @f4 0x140c92f80
namespace ns_BSCRC32_CRC_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType_u_int {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType_u_int(const uint32_t* id, int flags)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, *id, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType_u_int

// @f4 0x140c92fa0
namespace ns_BSCRC32_CRC_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType_u_int_BSIntToType_4 {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType_u_int_BSIntToType_4(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace ns_BSCRC32_CRC_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType_u_int_BSIntToType_4

// @f4 0x140c93210
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESAudio {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESAudio

// @f4 0x140c932e0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_2 {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_2

// @f4 0x140c933b0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_3 {
struct ScatterTableEntry
{
    uint32_t key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_3

// @f4 0x140c93470
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_4 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_6(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_6(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_6(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_4

// @f4 0x140c93560
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_5 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor_TESAudio_2(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor_TESAudio_2(entry);
                    } else {
                        BSTScatterTableEntry_dtor_TESAudio_2(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_5

// @f4 0x140c93650
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_6 {
struct ScatterTableEntry
{
    uint32_t key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_6

// @f4 0x140c93710
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_cfc6498f {
class TESObjectREFR;
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 0x140c98f90
namespace TESAudio
{
namespace
{
class RepeaterData
{
public:
    long refCount; // src: reasoned from the intrusive reference increment
};
}
}

template <>
class BSTSmartPointer<TESAudio::RepeaterData, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }

    BSTSmartPointer(TESAudio::RepeaterData* repeater) : pPtr(repeater)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }

    TESAudio::RepeaterData* Get() const { return pPtr; }

    ~BSTSmartPointer();
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);

    TESAudio::RepeaterData* pPtr; // src: shared smart pointer layout
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RepeaterHandle;
typedef BSTSmartPointer<TESAudio::RepeaterData, BSTSmartPointerIntrusiveRefCount> RepeaterPtr;

struct BSTScatterTableDefaultKVStorage;

// src: PC_PDB_2019 0x140c98790
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry();

    Key GetKey() const { return key; }

    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

typedef BSTScatterTableEntry<RepeaterHandle, RepeaterPtr, BSTScatterTableDefaultKVStorage> RepeaterEntry;

// src: reasoned from the callback's loop continuation test
enum ConditionalRemoveResult
{
    kStop = 0,
    kContinue = 1
};

struct RepeaterPredicate // src: reasoned name for the removal predicate
{
    ConditionalRemoveResult lambda_cfc6498f_operator_call(const RepeaterHandle& handle,
        RepeaterPtr repeater, bool& shouldDelete) const;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// src: reasoned from the iterator's current position and table boundary
struct RepeaterIterator
{
    RepeaterEntry* entry;
    const RepeaterEntry* const end;

    // Q14: Share the occupancy test between the initial scan and the scan after removal.
    static bool IsUnoccupied(RepeaterEntry* entry, const RepeaterEntry* end)
    {
        return entry < end && !entry->next;
    }

    static RepeaterEntry* FindOccupied(RepeaterEntry* entry, const RepeaterEntry* end)
    {
        while (IsUnoccupied(entry, end))
            ++entry;
        return entry;
    }

    void SkipEmpty()
    {
        entry = FindOccupied(entry, end);
    }

    void Advance()
    {
        do
            ++entry;
        while (entry < end && !entry->next);
    }

    RepeaterEntry& operator*() const { return *entry; }
};

// src: PC_PDB_2019 0x140c93710, with field names reasoned from their uses
class RepeaterTable
{
public:
    void BSTScatterTableBase_ConditionalRemoveImpl_lambda_cfc6498f(const RepeaterPredicate& aFunctor);

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeSearchPosition;
    RepeaterEntry* sentinel;
    size_t allocatorData;
    RepeaterEntry* pTable;
};

// src: PC_PDB_2019 0x140c93710
void RepeaterTable::BSTScatterTableBase_ConditionalRemoveImpl_lambda_cfc6498f(const RepeaterPredicate& aFunctor)
{
    RepeaterEntry* first = 0;
    RepeaterEntry* tableEnd = 0;
    if (pTable)
    {
        first = pTable;
        tableEnd = pTable + capacity;
        first = RepeaterIterator::FindOccupied(first, tableEnd);
    }
    RepeaterIterator curr = { first, tableEnd };

    RepeaterEntry* end = pTable ? pTable + capacity : 0;
    ConditionalRemoveResult result = kContinue;
    while (curr.entry != end && result == kContinue)
    {
        TESAudio::RepeaterData* repeater = curr.entry->value.Get();
        RepeaterPtr& currentValue = curr.entry->value;
        bool bshouldDelete = false;
        result = aFunctor.lambda_cfc6498f_operator_call(curr.entry->GetKey(), repeater, bshouldDelete);
        if (bshouldDelete)
        {
            RepeaterEntry*& entry = curr.entry;
            RepeaterEntry* next = entry->next;
            if (next)
            {
                if (next == sentinel)
                {
                    unsigned int hash;
                    BSCRC32::GenerateCRC(hash, entry->key.iBits, 0);
                    RepeaterEntry* head = pTable + (hash & (capacity - 1));
                    if (head != entry)
                    {
                        while (head->next != entry)
                            head = head->next;
                        head->next = sentinel;
                    }
                    next = entry;
                    ++entry;
                }
                else
                {
                    entry->key = next->key;
                    currentValue = next->value;
                    entry->next = next->next;
                    if (next < entry)
                        ++entry;
                }
                next->~BSTScatterTableEntry();
                ++freeCount;
            }
            curr.SkipEmpty();
        }
        else
        {
            curr.Advance();
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_cfc6498f

// @f4 0x140c93a00
namespace ns_Find_TESAudio {
struct Node
{
    uint8_t unknown000[0x14];
    uint32_t value;
};

struct Entry
{
    Node* node;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

int Find_TESAudio(SearchArray* array, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = array->entries[index];
        if (entry->node->value == target->value)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace ns_Find_TESAudio

// @f4 0x140c93a60
namespace ns_Find_TESAudio_2 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESAudio_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESAudio_2

// @f4 0x140c93ab0
namespace ns_Find_TESAudio_3 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_TESAudio_3(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESAudio_3

// @f4 0x140c93b00
namespace ns_Find_TESAudio_4 {
uint32_t Find_TESAudio_4(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_TESAudio_4

// @f4 0x140c93b70
namespace ns_BSTSetBase_ForEach_lambda_1472f570 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace TESAudio
{
    // src: PC_PDB_2019 (TESAudio::CategoryDuckingType; values not needed here)
    enum CategoryDuckingType
    {
    };
}

// src: PC_PDB_2019 (BSTScatterTable<CategoryDuckingType, CategoryDuckingType, BSTSetKeyValuePolicy, ...>: the capacity at
// 0x04, the free count at 0x08, the entries at 0x20; entry = key, next)
class DuckingTypeScatterTable
{
public:
    struct Entry
    {
        TESAudio::CategoryDuckingType eKey;   // 0x00
        Entry* pNext;          // 0x08
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}

        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Calls the functor on every key until it asks to stop.
    template <class Functor>
    __forceinline void ForEach(const Functor& arFunctor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->eKey);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    char cTableData[0x20 - 0xc];
    Entry* pEntries;           // 0x20
};

// src: PC_PDB_2019 (BSTSetBase<BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
// BSTScatterTableHeapAllocator>>, 48 bytes: the traits base at 0x00, the scatter table at 0x08)
struct DuckingTypeSet
{
    char cTraits00[0x8];
    DuckingTypeScatterTable kTable;   // 0x08
};

extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal;

// The ForEach lambda: raises four counts to the minimums set for each ducking type (the settings are unnamed in the
// symbols).
struct RaiseToMinimums
{
    BSContainer::ForEachResult operator()(TESAudio::CategoryDuckingType aeType) const;

    unsigned short* pCountA;   // 0x00
    unsigned short* pCountB;   // 0x08
    unsigned short* pCountC;   // 0x10
    unsigned short* pCountD;   // 0x18
};

static void RaiseTo(unsigned short* apCount, unsigned short ausMinimum)
{
    *apCount = ausMinimum > *apCount ? ausMinimum : *apCount;
}

// The lambda's body, compiled on its own.
static BSContainer::ForEachResult lambda_1472f570_operator_call(const RaiseToMinimums* apClosure, TESAudio::CategoryDuckingType aeType)
{
    switch (aeType)
    {
    case 0:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    case 1:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    case 2:
    case 4:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    case 3:
    case 5:
    case 6:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}

BSContainer::ForEachResult RaiseToMinimums::operator()(TESAudio::CategoryDuckingType aeType) const
{
    return lambda_1472f570_operator_call(this, aeType);
}

// BSTSetBase<...CategoryDuckingType...>::ForEach<lambda>: calls the lambda on every ducking type in the set (the
// lambda's type name cannot be spelled, so the function keeps its placeholder name).
// src: PC_PDB_2019 0x140c93b70
void BSTSetBase_ForEach_lambda_1472f570(const DuckingTypeSet* apSet, const RaiseToMinimums& arFunctor)
{
    apSet->kTable.ForEach(arFunctor);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_1472f570

// @f4 0x140c93c00
namespace ns_BSTSetBase_ForEach_lambda_34daa4db {
void BSTScatterTableBase_ForEachImpl_TESAudio_2(void* self, void** value);

void BSTSetBase_ForEach_lambda_34daa4db(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_TESAudio_2((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_34daa4db

// @f4 0x140c93c30
namespace ns_BSTSetBase_ForEach_lambda_5856d309 {
void BSTScatterTableBase_ForEachImpl_TESAudio_3(void* self, void** value);

void BSTSetBase_ForEach_lambda_5856d309(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_TESAudio_3((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_5856d309

// @f4 0x140c93ce0
namespace ns_BSTArray_ForEach_lambda_c2931b7d {
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(void*, void*, int);
extern "C" void* BGSSaveGameBuffer_ExpandBuffer(void*, int);

struct SaveBufferLayout {
    void* pVTable;
    char* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiPosition;
};

class BGSSaveGameBuffer : public SaveBufferLayout {
public:
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = uiPosition + auiSize;
        if (uiNewPos > uiCapacity)
            BGSSaveGameBuffer_ExpandBuffer(this, uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }
};

struct SnapshotEntry {
    void* pForm;
    float fValue;
};

struct SaveFormFunctor {
    BGSSaveGameBuffer** ppBuffer;
};

struct SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        SnapshotEntry* p;
        iterator(SnapshotEntry* apEntry) : p(apEntry) {}
        bool operator!=(const iterator& arOther) const { return p != arOther.p; }
        void operator++() { ++p; }
        SnapshotEntry* operator->() const { return p; }
    };
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<SnapshotEntry*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<SnapshotEntry*>(data) + size); }

    int BSTArray_ForEach_lambda_c2931b7d(SaveFormFunctor& arFunctor);
};

int SnapshotEntryArray::BSTArray_ForEach_lambda_c2931b7d(SaveFormFunctor& arFunctor)
{
    for (iterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter) {
        BGSSaveGameBuffer_SaveFormID_TESForm_u_int(arFunctor.ppBuffer[0], iter->pForm, 0);
        arFunctor.ppBuffer[0]->Put(iter->fValue, sizeof(float));
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_c2931b7d

// @f4 0x140c93db0
namespace ns_BSTSetBase_ForEach_lambda_2eb0e3dc {
void BSTScatterTableBase_ForEachImpl_TESAudio_4(void* self, void** value);

void BSTSetBase_ForEach_lambda_2eb0e3dc(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_TESAudio_4((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_2eb0e3dc

// @f4 0x140c93dd0
namespace ns_TESDataHandler_ForEachFormOfType_lambda_b8533e12 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_b8533e12_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_b8533e12(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_b8533e12_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_b8533e12

// @f4 0x140c93e40
namespace ns_TESDataHandler_ForEachFormOfType_lambda_4d886659 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A form.  src: RTTI (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
};

// The part of the form that is collected.
class Unknown_Part {
public:
    virtual ~Unknown_Part();

    void* unk08;
    void* unk10;
    void* unk18;
};

// A form of the type walked here.
class Unknown_Form : public TESForm {
public:
    Unknown_Part part;
    uint32_t flags;

    bool IsMarked() const { return (flags >> 4) & 1; }
};

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return Unknown_Iterator<T>(first);
    }
    Unknown_Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return Unknown_Iterator<T>(last);
    }
};

// The parts collected from the forms.
extern Unknown_Array<Unknown_Part*> PlayerOPMMgr_OPMArray;

// The event source the data handler starts with.  src: PC_PDB_2019 (BSTEventSource layout)
class Unknown_EventSource {
public:
    BSSpinLock lock;
    Unknown_Array<void*> sinks;
    Unknown_Array<void*> pendingRegisters;
    Unknown_Array<void*> pendingUnregisters;
    int8_t notifying;
};

// src: PC_PDB_2019 (BSTSingletonSDM)
class Unknown_Singleton {
};

class TESObjectList;

// The function object passed in: it has no state.
struct Unknown_Lambda {
};

// The game's form tables.  src: PC_PDB_2019 0x140c93e40 (TESDataHandler layout)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<lambda>  src: PC_PDB_2019 0x140c93e40
    void ForEachFormOfType(int aeType, const Unknown_Lambda& arFunc);

    Unknown_EventSource hotloadEvents;
    Unknown_Singleton singleton;
    TESObjectList* pObjectList;
    Unknown_Array<TESForm*> pFormArrayA[159];
};

// Collects the part of every form of the type whose flags mark it, skipping deleted forms.
void TESDataHandler::ForEachFormOfType(int aeType, const Unknown_Lambda& arFunc)
{
    (void)arFunc;
    for (auto& entry : pFormArrayA[aeType]) {
        Unknown_Form* form = static_cast<Unknown_Form*>(entry);
        if (form && !form->IsDeleted() && form->IsMarked()) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &PlayerOPMMgr_OPMArray;
            uint32_t index = PlayerOPMMgr_OPMArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), PlayerOPMMgr_OPMArray.capacity, sizeof(Unknown_Part*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != (uint32_t)-1) {
                Unknown_Part** slot = static_cast<Unknown_Part**>(PlayerOPMMgr_OPMArray.data) + index;
                if (slot) {
                    *slot = &form->part;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_4d886659

// @f4 0x140c93f30
namespace ns_TESDataHandler_ForEachFormOfType_lambda_7d06f4ab {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_7d06f4ab_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_7d06f4ab(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_7d06f4ab_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_7d06f4ab

// @f4 0x140c93fa0
namespace ns_TESDataHandler_ForEachFormOfType_lambda_cb8c165d {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_cb8c165d_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_cb8c165d(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_cb8c165d_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_cb8c165d

// @f4 0x140c94100
namespace ns_BSTScatterTableBase_ForEachImpl_NotInRegionFinder {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int NotInRegionFinder_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_NotInRegionFinder(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = NotInRegionFinder_operator_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_NotInRegionFinder

// @f4 0x140c941a0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_40257349 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// src: reasoned names (only the field at +0x4c is used here)
class BGSSoundCategory
{
public:
    char cFormData[0x4c];
    float fCurrentVolume;
};
namespace TESAudio
{
    namespace
    {
        // src: reasoned names
        struct SnapTransitionData
        {
            float fStartVolume;
            float fTargetVolume;
        };

        // The lambda passed to ForEach: snap each category to its target volume.
        struct SnapToTargetFunctor
        {
            BSContainer::ForEachResult operator()(BGSSoundCategory* const& arpCategory, const SnapTransitionData& arData) const
            {
                arpCategory->fCurrentVolume = arData.fTargetVolume;
                return BSContainer::kContinue;
            }
        };
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSoundCategory*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<TESAudio::SnapToTargetFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x140c941a0
void BSTScatterTableBase_ForEachImpl_lambda_40257349(const TargetTable* apTable, const TESAudio::SnapToTargetFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_40257349

// @f4 0x140c94220
namespace ns_BSTBinaryHeap_ForEachImpl {
void BSTArray_ForEach_lambda_c2931b7d();

void BSTBinaryHeap_ForEachImpl(void)
{
    BSTArray_ForEach_lambda_c2931b7d();
    return;
}
}   // namespace ns_BSTBinaryHeap_ForEachImpl

// @f4 0x140c94230
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f1e205ac {
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{

};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        bool operator==(const const_iterator& rhs) const { return pEntry == rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

// src: reasoned names (only the field at +0x4c is used here)
class BGSSoundCategory
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint32_t unk48;
    float fCurrentVolume;
};
namespace TESAudio
{
    namespace
    {
        // src: reasoned names
        struct SnapTransitionData
        {
            float fVolumeRate;
            float fTargetVolume;
        };

        // The lambda passed to ForEach (captures the elapsed time by reference): step each category's volume.
        struct StepTransitionFunctor
        {
            const float& rfTimeDelta;
        };
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSoundCategory*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// src: PC_PDB_2019 0x140c94230
void BSTScatterTableBase_ForEachImpl_lambda_f1e205ac(const TargetTable* apTable, const TESAudio::StepTransitionFunctor& aFunctor)
{
    TargetTable::const_iterator it = apTable->begin();
    TargetTable::const_iterator itEnd = apTable->end();
    if (it == itEnd) return;
    const float& delta = aFunctor.rfTimeDelta;
    do {
        BGSSoundCategory* category = it->kKey;
        category->fCurrentVolume += it->kValue.fVolumeRate * delta;
        ++it;
    } while (it != itEnd);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f1e205ac

// @f4 0x140c942b0
namespace ns_BSTScatterTableBase_ForEachImpl_TESAudio {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace TESAudio
{
    // src: PC_PDB_2019 (TESAudio::CategoryDuckingType; values not needed here)
    enum CategoryDuckingType
    {
    };
}

// src: PC_PDB_2019 (BSTScatterTable<CategoryDuckingType, CategoryDuckingType, BSTSetKeyValuePolicy, ...>: the capacity at
// 0x04, the free count at 0x08, the entries at 0x20; entry = key, next)
class DuckingTypeScatterTable
{
public:
    struct Entry
    {
        TESAudio::CategoryDuckingType eKey;   // 0x00
        Entry* pNext;          // 0x08
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}

        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pTable)
        {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pTable ? pTable + uiCapacity : 0;
        return it;
    }

    // Calls the functor on every key until it asks to stop.
    template <class Functor>
    __forceinline void ForEach(const Functor& arFunctor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->eKey);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    char cTableData[0x20 - 0xc];
    Entry* pTable;           // 0x20
};

// src: PC_PDB_2019 (BSTSetBase<BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
// BSTScatterTableHeapAllocator>>, 48 bytes: the traits base at 0x00, the scatter table at 0x08)
struct DuckingTypeSet
{
    char cTraits00[0x8];
    DuckingTypeScatterTable kTable;   // 0x08
};

extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal;
extern unsigned short TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal;

// The ForEach lambda: raises four counts to the minimums set for each ducking type (the settings are unnamed in the
// symbols).
struct RaiseToMinimums
{
    BSContainer::ForEachResult operator()(TESAudio::CategoryDuckingType aeType) const;

    unsigned short* pCountA;   // 0x00
    unsigned short* pCountB;   // 0x08
    unsigned short* pCountC;   // 0x10
    unsigned short* pCountD;   // 0x18
};

static void RaiseTo(unsigned short* apCount, unsigned short ausMinimum)
{
    *apCount = ausMinimum > *apCount ? ausMinimum : *apCount;
}

// The lambda's body, compiled on its own.
static BSContainer::ForEachResult lambda_1472f570_operator_call(const RaiseToMinimums* apClosure, TESAudio::CategoryDuckingType aeType)
{
    switch (aeType)
    {
    case 0:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_DialogueAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_DialogueAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_DialogueAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_DialogueAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    case 1:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_InterestingAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_InterestingAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_InterestingAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_InterestingAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    case 2:
    case 4:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_HolotapeAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_HolotapeAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_HolotapeAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_HolotapeAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    case 3:
    case 5:
    case 6:
        RaiseTo(apClosure->pCountA, TESAudio_DuckingMgmt_HighlightAttenSettings_BGFXAttenII_CachedVal);
        RaiseTo(apClosure->pCountB, TESAudio_DuckingMgmt_HighlightAttenSettings_HoloAttenII_CachedVal);
        RaiseTo(apClosure->pCountC, TESAudio_DuckingMgmt_HighlightAttenSettings_NHLVAttenII_CachedVal);
        RaiseTo(apClosure->pCountD, TESAudio_DuckingMgmt_HighlightAttenSettings_HLVAttenII_CachedVal);
        return BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}

BSContainer::ForEachResult RaiseToMinimums::operator()(TESAudio::CategoryDuckingType aeType) const
{
    return lambda_1472f570_operator_call(this, aeType);
}

// src: PC_PDB_2019 (BSTSetBase<...CategoryDuckingType...>::SetForEachConstShimFunctor<lambda>: passes each key on to
// the lambda it points at)
struct DuckingTypeSetForEachConstShim
{
    BSContainer::ForEachResult operator()(TESAudio::CategoryDuckingType aeType) const { return (*pFunctor)(aeType); }

    const RaiseToMinimums* pFunctor;
};

// BSTScatterTableBase<...CategoryDuckingType...>::ForEachImpl<SetForEachConstShimFunctor<lambda>>: calls the shim on
// every ducking type in the table (the lambda's type name cannot be spelled, so the function keeps its placeholder
// name).
// src: PC_PDB_2019 0x140c942b0
void BSTScatterTableBase_ForEachImpl_TESAudio(const DuckingTypeScatterTable* apTable, const DuckingTypeSetForEachConstShim& aFunctor)
{
    apTable->ForEach(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_TESAudio

// @f4 0x140c94340
namespace ns_BSTScatterTableBase_ForEachImpl_TESAudio_2 {
struct TESObjectREFR;
struct HandleManager;

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned int& aHandle, NiPointer<TESObjectREFR>& aOut) throw();
extern "C" void RefrAudioUtils_ControlParentedMarkers(TESObjectREFR* aRef, unsigned char aMarker, bool aFirst) throw();

static inline void releaseRef(TESObjectREFR* p) throw()
{
    BSHandleRefObject* rc = (BSHandleRefObject*)((char*)p + 0x20);
    long previous = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((previous - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T>
struct BSTScatterTableEntry {
    unsigned int key;
    unsigned int value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableTraits {
    typedef Entry EntryType;
};

template <class T> struct FWrap { T value; };

struct ParentMarkerFunctor {
    void* m_parent;

    void operator()(unsigned int const& aKey, unsigned int const&) const throw()
    {
        unsigned int key = aKey;
        void* parent = m_parent;
        NiPointer<TESObjectREFR> sp;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(key, sp);
        FWrap<TESObjectREFR*> ref = { sp.m_pObject };
        if (ref.value) {
            void* vtable = *(void**)parent;
            unsigned char marker = *(unsigned char*)vtable;
            RefrAudioUtils_ControlParentedMarkers(ref.value, marker, false);
            releaseRef(ref.value);
        }
    }
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::EntryType Entry;
    unsigned char pad0[4];
    unsigned int uiSize;
    unsigned char pad1[0x18];
    Entry* pTable;

    template <class F>
    void ForEachImpl(F const& aFunctor) const
    {
        Entry* p = 0;
        Entry* end1 = 0;
        if (pTable) {
            end1 = pTable + uiSize;
            p = pTable;
            bool done = false;
            do {
                if (p >= end1) { done = true; break; }
                if (p->next != 0) { done = true; break; }
                p += 1;
            } while (!done);
        }
        Entry* end2 = pTable ? pTable + uiSize : 0;
        if (p != end2) {
            do {
                aFunctor(p->key, p->value);
                do { p += 1; } while (p < end1 && p->next == 0);
            } while (p != end2);
        }
    }
};

typedef BSTScatterTableEntry<ParentMarkerFunctor> TargetEntry;
typedef BSTScatterTableTraits<TargetEntry> TargetTraits;

// src: PC_PDB_2019 0x140c94340
template void BSTScatterTableBase<TargetTraits>::ForEachImpl<ParentMarkerFunctor>(
    ParentMarkerFunctor const& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_TESAudio_2

// @f4 0x140c94430
namespace ns_BSTScatterTableBase_ForEachImpl_TESAudio_3 {
// src: PC_PDB_2019 0x140c94430
// Iterates occupied TESObjectREFR pointer handles in a set and disables parented audio markers.

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    BSHandleRefObject refCountObj;
};

struct ObjectRefHandle
{
    uint32_t uiHandle;
};

struct ObjectRefPtr
{
    TESObjectREFR* ptr;

    ObjectRefPtr() : ptr(0) {}
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, ObjectRefPtr& outPtr);
extern void RefrAudioUtils_ControlParentedMarkers(TESObjectREFR& refr, bool enable, bool stop);

struct ObjectRefHolder
{
    TESObjectREFR* ptr;

    void Release()
    {
        if (ptr)
            ptr->refCountObj.DecRefCount();
    }
};

struct AudioMarkerFunctor
{
    void operator()(ObjectRefHandle handle) const
    {
        ObjectRefPtr refPtr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, refPtr);
        ObjectRefHolder holder = { refPtr.ptr };
        if (holder.ptr)
        {
            RefrAudioUtils_ControlParentedMarkers(*holder.ptr, false, true);
            holder.Release();
        }
    }
};

struct RefHandleSetEntry
{
    ObjectRefHandle key;
    RefHandleSetEntry* next;
};

struct RefHandleScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RefHandleSetEntry* sentinel;
    uint64_t pad18;
    RefHandleSetEntry* entries;

    struct Iterator
    {
        RefHandleSetEntry* current;
        RefHandleSetEntry* end;

        Iterator() : current(0), end(0) {}

        void Start(RefHandleSetEntry* first, RefHandleSetEntry* last)
        {
            current = first;
            end = last;
            bool found = false;
            while (!found && current < end)
            {
                if (current->next)
                    found = true;
                else
                    ++current;
            }
        }

        void Advance()
        {
            do
                ++current;
            while (current < end && !current->next);
        }
    };

    void BSTScatterTableBase_ForEachImpl_TESAudio_3(const AudioMarkerFunctor& aFunctor) const;
};

void RefHandleScatterTable::BSTScatterTableBase_ForEachImpl_TESAudio_3(const AudioMarkerFunctor& aFunctor) const
{
    Iterator it;
    if (entries)
        it.Start(entries, entries + capacity);
    RefHandleSetEntry* stop = entries ? (entries + capacity) : 0;
    for (; it.current != stop; it.Advance())
        aFunctor(it.current->key);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_TESAudio_3

// @f4 0x140c94510
namespace ns_BSTScatterTableBase_ForEachImpl_TESAudio_4 {
// Pauses or unpauses every sound category kept in a hash table.

class BSISoundCategory;

// src: PC_PDB_2019 0x141aee0e0
class BSSoundCategoryHandle {
public:
    BSSoundCategoryHandle(BSISoundCategory* category);
    void Pause(bool immediate, uint16_t fadeMs);
    void Unpause(bool immediate, uint16_t fadeMs);

    BSISoundCategory* category;
};

// The form part that comes before the sound category interface.  src: reasoned name
class SoundCategoryFormPart {
public:
    virtual ~SoundCategoryFormPart();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

// src: RTTI
class BGSSoundCategory : public SoundCategoryFormPart, public BSISoundCategory {
};

// One slot of the table; `next` is null while the slot is free.
struct Entry {
    BGSSoundCategory* value;
    Entry* next;
};

// Walks the used slots of the table.
struct Iterator {
    Iterator(Entry* first, uint32_t count) : current(0), end(0)
    {
        if (first) {
            current = first;
            end = first + count;
            SkipFree();
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }
    void SkipFree()
    {
        while (OnFreeSlot()) {
            ++current;
        }
    }
    Iterator& operator++()
    {
        do {
            ++current;
        } while (OnFreeSlot());
        return *this;
    }

    Entry* current;
    Entry* end;
};

class CategoryTable {
public:
    Iterator begin() { return Iterator(entries, capacity); }
    Entry* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

// What the walk applies: the pause flag it reads.  src: reasoned name
struct PauseVisitor {
    static void Apply(BSISoundCategory* category, const bool* pause)
    {
        bool shouldPause = *pause;
        if (category) {
            BSSoundCategoryHandle handle(category);
            if (shouldPause) {
                handle.Pause(true, 0);
            } else {
                handle.Unpause(true, 0);
            }
        }
    }

    void operator()(BGSSoundCategory* form) const { const bool* p = pause; Apply(form, p); }

    bool* pause;
};
void BSTScatterTableBase_ForEachImpl_TESAudio_4(CategoryTable* table, PauseVisitor* visitor)
{
    Iterator it = table->begin();
    Entry* last = table->end();
    for (; it.current != last; ++it) {
        (*visitor)(it.current->value);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_TESAudio_4

// @f4 0x140c946a0
namespace ns_BSTScatterTableKernel_GetAt_TESAudio {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_TESAudio(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio

// @f4 0x140c94710
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_2 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_TESAudio_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_TESAudio_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_2

// @f4 0x140c94780
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_3 {
extern "C" void BSTSmartPointer_operator_assign_TESAudio(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_TESAudio_3(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_TESAudio(outVal, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_3

// @f4 0x140c947f0
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_4 {
extern "C" void BSTSmartPointer_operator_assign_TESAudio_2(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_TESAudio_4(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_TESAudio_2(outVal, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_4

// @f4 0x140c948c0
namespace ns_IsInArray_TESAudio {
struct Found {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t key;
};

struct Wrapper {
    Found* inner;
};

struct Table {
    Wrapper** entries;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

bool IsInArray_TESAudio(Table* table, uint32_t* key)
{
    int found = -1;
    uint32_t i = 0;
    while (i < table->count) {
        if (found != -1)
            break;
        Found* item = table->entries[i]->inner;
        if (item->key == *key)
            found = (int)i;
        ++i;
    }
    return found != -1;
}
}   // namespace ns_IsInArray_TESAudio

// @f4 0x140c94930
namespace ns_IsInArray_TESAudio_2 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MenuModeCounterChangedEvent>*, BSTEventSink<MenuModeCounterChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkMenuModeCounterChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkMenuModeCounterChangedEvent* a, const BSTEventSinkMenuModeCounterChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMenuModeCounterChangedEventPtrArray& array, BSTEventSinkMenuModeCounterChangedEvent*& key, BSTEventSinkMenuModeCounterChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMenuModeCounterChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESAudio_2

// @f4 0x140c94990
namespace ns_IsInArray_TESAudio_3 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMenuModeCounterChangedEventPtrArray& array, BSTEventSinkMenuModeCounterChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMenuModeCounterChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESAudio_3

// @f4 0x140c949f0
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSSoundHandle_bool {
struct BSTScatterTableBase_KillTable_void_u_int_BSSoundHandle_bool_Entry {
    uint64_t key;
    uint64_t value;
    BSTScatterTableBase_KillTable_void_u_int_BSSoundHandle_bool_Entry* next;
};

struct BSTScatterTableBase_KillTable_void_u_int_BSSoundHandle_bool_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t count;
    uint32_t freeCount;
    uint8_t pad[0x10];
    BSTScatterTableBase_KillTable_void_u_int_BSSoundHandle_bool_Entry* entries;
};

void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Runs the callback on every used entry, empties the table and optionally releases its storage.
void BSTScatterTableBase_KillTable_void_u_int_BSSoundHandle_bool(BSTScatterTableBase_KillTable_void_u_int_BSSoundHandle_bool_Table* table, void (*callback)(BSTScatterTableBase_KillTable_void_u_int_BSSoundHandle_bool_Entry*, uint64_t*), bool release)
{
    BSTScatterTableBase_KillTable_void_u_int_BSSoundHandle_bool_Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->capacity;
        if (remaining) {
            do {
                --remaining;
                if (entry->next) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining);
        }
        if (release) {
            BSTScatterTableBase_KillTable_void_u_int_BSSoundHandle_bool_Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->count = table->capacity;
    table->freeCount = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BSSoundHandle_bool

// @f4 0x140c94ab0
namespace ns_BSTScatterTableBase_KillTable_void_BGSSoundCategory_BGSSoundCategory_bool {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_void_BGSSoundCategory_BGSSoundCategory_bool(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BGSSoundCategory_BGSSoundCategory_bool

// @f4 0x140c94b70
namespace ns_BSTScatterTableBase_KillTable_void_BGSSoundCategory_TESAudio_SnapTransitionData_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_BGSSoundCategory_TESAudio_SnapTransitionData_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BGSSoundCategory_TESAudio_SnapTransitionData_bool

// @f4 0x140c94c30
namespace ns_BSTScatterTableBase_KillTable_void_BGSScene_float_bool_TESAudio {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_void_BGSScene_float_bool_TESAudio(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BGSScene_float_bool_TESAudio

// @f4 0x140c94cd0
namespace ns_BSTScatterTableBase_KillTable_void_Setting_TESAudio_DuckingMgmt_InstancedIni_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_Setting_TESAudio_DuckingMgmt_InstancedIni_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_Setting_TESAudio_DuckingMgmt_InstancedIni_bool

// @f4 0x140c94d90
namespace ns_BSTScatterTableBase_KillTable_TESAudio {
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,
//     BSTSmartPointer<ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>, ...>, 8>::KillTable
// src: PDB 1.10.155

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,...>, BSTSmartPointer<ChildMarkerSet,...>,
//     BSTScatterTableDefaultKVStorage> // src: PDB 1.10.155
struct KillTableEntry
{
    uint32_t     key;      // +0: BSPointerHandle stores as 32-bit handle
    void        *value;    // +8: BSTSmartPointer pPtr
    KillTableEntry *pNext; // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char                   pad_0;    // +0
    unsigned int           uiSize;   // +4
    unsigned int           uiFree;   // +8
    unsigned int           uiLastFree; // +0xC
    char                   pad_10[0x10]; // +0x10
    KillTableEntry        *pTable;  // +0x20
};

typedef void (__fastcall *KillTableFunctor)(uint32_t *key, void *const *value);

// MemoryManager globals // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager::Instance
extern unsigned      MemoryManager_Instance_uiinitFence;   // MemoryManager::Instance::uiinitFence

void __fastcall BSTScatterTableBase_dtor_PipboyMapData(void *pObj); // ChildMarkerSet destructor // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(unsigned char *pInstance, void *pMemory, bool aFree); // MemoryManager::Deallocate // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(unsigned char *pInstance, void *pInitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155

void __fastcall BSTScatterTableBase_KillTable_TESAudio(KillTableScatterTable *pThis, KillTableFunctor functor, bool abFreeMemory)
{
    KillTableEntry *pTable = pThis->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = pThis->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                uint32_t key = pTable->key;
                functor(&key, &pTable->value);
                void *pPtr = pTable->value;
                pTable->pNext = nullptr;
                if (pPtr != nullptr && _InterlockedDecrement((long *)pPtr) == 0)
                {
                    BSTScatterTableBase_dtor_PipboyMapData((char *)pPtr + 0x10);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, (char *)&MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, false);
                }
            }
        }
        if (abFreeMemory)
        {
            KillTableEntry *pOldTable = pThis->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, (char *)&MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pOldTable, false);
            pThis->uiSize = 0;
            pThis->pTable = nullptr;
        }
    }
    else
    {
        pThis->uiSize = 0;
    }
    unsigned int uiSize = pThis->uiSize;
    pThis->uiFree = uiSize;
    pThis->uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESAudio

// @f4 0x140c94ea0
namespace ns_BSTScatterTableBase_KillTable_TESAudio_2 {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void BSSoundHandle_FadeOutAndRelease(int* handle, uint16_t timeout);

struct Counted {
    int refCount;
    int handle;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Counted* value;
    uint64_t used;
};

typedef void (*EntryCallback)(uint32_t* key, Counted** value);

struct Table {
    uint32_t pad00;
    uint32_t count;
    uint32_t savedCount;
    uint32_t savedCount2;
    uint8_t pad10[0x10];
    Entry* entries;
};

uint32_t BSTScatterTableBase_KillTable_TESAudio_2(Table* t, EntryCallback callback, bool freeStorage)
{
    Entry* e = t->entries;
    if (e) {
        uint32_t n = t->count;
        if (n) {
            do {
                --n;
                if (e->used) {
                    uint32_t key = e->key;
                    callback(&key, &e->value);
                    Counted* obj = e->value;
                    e->used = 0;
                    if (obj) {
                        if (_InterlockedDecrement((long*)&obj->refCount) == 0) {
                            if (obj->handle != -1)
                                BSSoundHandle_FadeOutAndRelease(&obj->handle, 500);
                            if (MemoryManager_Instance_uiinitFence != 2)
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            MemoryManager_Instance_cbuffer.Deallocate(obj, false);
                        }
                    }
                }
                ++e;
            } while (n);
        }
        if (freeStorage) {
            Entry* block = t->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(block, false);
            t->count = 0;
            t->entries = 0;
        }
    } else {
        t->count = 0;
    }
    uint32_t c = t->count;
    t->savedCount = c;
    t->savedCount2 = c;
    return c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESAudio_2

// @f4 0x140c94fc0
namespace ns_BSTScatterTableBase_KillTable_TESAudio_3 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_TESAudio_3(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESAudio_3

// @f4 0x140c95080
namespace ns_BSTScatterTableBase_KillTable_KillEmAll_bool {
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, int value);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

extern "C" void BSTScatterTableBase_KillTable_KillEmAll_bool(Cls* self, uint8_t* flag, uint8_t freeAll)
{
    void* block = self->unk20;
    if (block != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            uint8_t* p = static_cast<uint8_t*>(block) + 0x10;
            do {
                --count;
                if (*reinterpret_cast<void**>(p) != nullptr) {
                    void* item = *reinterpret_cast<void**>(p - 8);
                    if (item != nullptr) {
                        if (*flag != 0) {
                            BSSoundHandle_FadeOutAndRelease(item, 0x12c);
                        }
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, item, false);
                    }
                    *reinterpret_cast<void**>(p) = nullptr;
                }
                p += 0x18;
            } while (count != 0);
        }
        if (freeAll != 0) {
            void* blk = self->unk20;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, blk, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace ns_BSTScatterTableBase_KillTable_KillEmAll_bool

// @f4 0x140c95190
namespace ns_BSTScatterTableBase_KillTable_lambda_f0a1b286_bool {
struct RefCountedObject
{
    long refCount;
    uint64_t unk08;
    uint64_t unk10;
};

struct RefTableEntry
{
    uint64_t unk00;
    RefCountedObject* object;
    int64_t unk10;
};

struct RefTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    RefTableEntry* entries;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableBase_ForEachImpl_TESAudio_3(void*, void**);
void BSTScatterTableBase_dtor_PipboyMapData(void*);
void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*, void*, int);

int BSTScatterTableBase_KillTable_lambda_f0a1b286_bool(RefTable* self, void* unused, bool freeAll)
{
    RefTableEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                RefCountedObject* object = entry->object;
                struct FlagBox { uint8_t f; };
                FlagBox box = {};
                void* holder = &box.f;
                BSTScatterTableBase_ForEachImpl_TESAudio_3(&object->unk10, &holder);
                entry->unk10 = 0;
                object = entry->object;
                if (object != nullptr && _InterlockedDecrement(&object->refCount) == 0)
                {
                    BSTScatterTableBase_dtor_PipboyMapData(&object->unk10);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
                }
            }
            ++entry;
        }
        if (freeAll)
        {
            RefTableEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_f0a1b286_bool

// @f4 0x140c952a0
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSSoundCategorySnapshot {
// src: RTTI
class BGSSoundCategorySnapshot : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSSoundCategorySnapshot; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSSoundCategorySnapshot(Reader* reader, BGSSoundCategorySnapshot** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSSoundCategorySnapshot*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSSoundCategorySnapshot

// @f4 0x140c95300
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSMusicType {
// src: RTTI
class BGSMusicType : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSMusicType; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSMusicType(Reader* reader, BGSMusicType** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSMusicType*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSMusicType

// @f4 0x140c95370
namespace ns_BSTBinaryHeap_RemoveAtImpl_lambda_5d249701 {
namespace BSTArrayInternal
{
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, unsigned int auiSize);
}

namespace TESAudio
{
    namespace
    {
        struct SnapshotEntry
        {
            const void* pSnapshot;
            float fPriority;
            uint32_t uiOrder;
        };

        struct SnapshotCompareFunctor
        {
        };

        // Matches the entry that refers to the captured snapshot.
        struct SnapshotMatch
        {
            bool operator()(const SnapshotEntry& arEntry) const { return arEntry.pSnapshot == *ppSnapshot; }

            const void* const* ppSnapshot;
        };
    }
}

class SnapshotEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    TESAudio::SnapshotEntry& operator[](uint32_t auiIndex) { return static_cast<TESAudio::SnapshotEntry*>(data)[auiIndex]; }
};

class SnapshotHeap : public TESAudio::SnapshotCompareFunctor
{
public:
    bool BSTBinaryHeap_RemoveAtImpl_lambda_5d249701(const TESAudio::SnapshotMatch& arFunctor);
    void BSTBinaryHeap_MoveDown_TESAudio(uint32_t auiIndex);

    SnapshotEntryArray HeapArray;
};

// Removes the first entry the functor matches, keeping the heap ordered.
bool SnapshotHeap::BSTBinaryHeap_RemoveAtImpl_lambda_5d249701(const TESAudio::SnapshotMatch& arFunctor)
{
    bool removed = false;
    uint32_t count = HeapArray.size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (arFunctor(HeapArray[i]))
        {
            uint32_t last = count - 1;
            if (i == last)
            {
                HeapArray.size = last;
            }
            else
            {
                char temp[sizeof(TESAudio::SnapshotEntry)];
                BSTArrayInternal::SwapElements(&HeapArray[i], &HeapArray[last], temp, sizeof(TESAudio::SnapshotEntry));
                --HeapArray.size;
                BSTBinaryHeap_MoveDown_TESAudio(i);
            }
            removed = true;
            count = HeapArray.size;
            i = count;
        }
    }

    return removed;
}
}   // namespace ns_BSTBinaryHeap_RemoveAtImpl_lambda_5d249701

// @f4 0x140c95420
namespace ns_RemoveFirstEqual_TESAudio {
void EraseOrderedInlineRangeOfItemSize8(uint8_t* arr, uint32_t idx, uint32_t count);

struct InlineArr {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint64_t* ptr;
        uint64_t inlineBuf[2];
    };
    uint32_t size;
};

bool target(InlineArr* self, const uint64_t& val) {
    int32_t found = -1;
    for (uint32_t i = 0; i < self->size && found == -1; ++i) {
        uint64_t* p = (self->flags & 0x80000000u) ? self->inlineBuf : self->ptr;
        if (p[i] == val) {
            found = (int32_t)i;
        }
    }
    if (found != -1) {
        EraseOrderedInlineRangeOfItemSize8((uint8_t*)self, (uint32_t)found, 1);
    }
    return found != -1;
}
}   // namespace ns_RemoveFirstEqual_TESAudio

// @f4 0x140c95490
namespace ns_RemoveFirstEqual_BGSMusicType_BSTSmallArrayHeapAllocator_16_BGSMusicType {
void EraseOrderedInlineRangeOfItemSize8(uint8_t* arr, uint32_t idx, uint32_t count);

struct InlineArr {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint64_t* ptr;
        uint64_t inlineBuf[2];
    };
    uint32_t size;
};

bool RemoveFirstEqual_BGSMusicType_BSTSmallArrayHeapAllocator_16_BGSMusicType(InlineArr* self, const uint64_t& val) {
    int32_t found = -1;
    for (uint32_t i = 0; i < self->size && found == -1; ++i) {
        uint64_t* p = (self->flags & 0x80000000u) ? self->inlineBuf : self->ptr;
        if (p[i] == val) {
            found = (int32_t)i;
        }
    }
    if (found != -1) {
        EraseOrderedInlineRangeOfItemSize8((uint8_t*)self, (uint32_t)found, 1);
    }
    return found != -1;
}
}   // namespace ns_RemoveFirstEqual_BGSMusicType_BSTSmallArrayHeapAllocator_16_BGSMusicType

// @f4 0x140c95500
namespace ns_BSTScatterTableKernel_SetAt_TESAudio {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESAudio(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESAudio(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESAudio(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio

// @f4 0x140c95670
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_2 {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESAudio_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_2

// @f4 0x140c957a0
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_3 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_3(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESAudio_3(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESAudio_3(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESAudio_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_3

// @f4 0x140c95910
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_4 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_4(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESAudio_4(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESAudio_4(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_4

// @f4 0x140c95a80
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_5 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_5(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESAudio_5(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESAudio_5(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESAudio_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_5

// @f4 0x140c95bf0
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_6 {
struct RefObj {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t member10;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTScatterTableBase_dtor_PipboyMapData(uint64_t* m);
}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTScatterTableBase_dtor_PipboyMapData(&old->member10);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x140c95bf0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESAudio_6(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_6

// @f4 0x140c95dd0
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_7 {
struct RefCounted {
    volatile long refCount;
};

struct SmartPtr {
    RefCounted* ptr;

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_TESAudio_2(SmartPtr* dst, const SmartPtr* src);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_operator_assign_TESAudio_2(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_7

// @f4 0x140c95f60
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_8 {
struct ScatterEntry {
    uint32_t key;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_8(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x140c95f60
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESAudio_8(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_8

// @f4 0x140c96090
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESAudio(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_TESAudio(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESAudio(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESAudio(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_TESAudio(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio

// @f4 0x140c96120
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESAudio_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESAudio_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESAudio_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESAudio_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESAudio_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_2

// @f4 0x140c961b0
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_3 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESAudio_3(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESAudio_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESAudio_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESAudio_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESAudio_3(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_3

// @f4 0x140c96240
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_4 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESAudio_4(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESAudio_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESAudio_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESAudio_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESAudio_4(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_4

// @f4 0x140c962d0
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_5 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESAudio_5(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESAudio_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESAudio_5(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESAudio_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESAudio_5(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_5

// @f4 0x140c96360
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_6 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESAudio_6(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_TESAudio_6(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESAudio_6(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESAudio_6(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_TESAudio_6(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_6

// @f4 0x140c963f0
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_7 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESAudio_7(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_TESAudio_7(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESAudio_7(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESAudio_7(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_TESAudio_7(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_7

// @f4 0x140c96480
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_8 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESAudio_8(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_TESAudio_8(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESAudio_8(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESAudio_8(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_TESAudio_8(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_8

// @f4 0x140c96510
namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_1b69ba95 {
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
void lambda_1b69ba95_operator_call(void* target, uint16_t value, uint16_t extra);

void TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_1b69ba95(uint16_t* current, uint16_t value, void* target)
{
    if (*current != value)
    {
        uint16_t extra = value > *current ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
        lambda_1b69ba95_operator_call(target, value, extra);
        *current = value;
    }
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_1b69ba95

// @f4 0x140c96560
namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_32a83c72 {
extern "C" uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
extern "C" uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
extern "C" void lambda_32a83c72_operator_call(void* self, uint16_t value, uint16_t limit);

extern "C" void TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_32a83c72(uint16_t* self, uint16_t value, void* arg)
{
    uint16_t current = *self;
    if (current != value) {
        uint16_t limit = TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
        if (value > current) {
            limit = TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
        }
        lambda_32a83c72_operator_call(arg, value, limit);
        *self = value;
    }
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_32a83c72

// @f4 0x140c965b0
namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_51baddc5 {
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;   // id used when the value rises
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;   // id used when the value falls
extern char HighlightSpeech;

struct Notifier
{
    void* handle;

    void BSSoundCategoryHandle_ctor(void* source);                                 // binds to the source
    void BSSoundCategoryHandle_FadeTo(void* unused, uint32_t value, uint32_t id);    // sends the change
};

// Sets the 16-bit value; a change is reported with the rising or falling id.
void TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_51baddc5(uint16_t* current, uint16_t value)
{
    if (*current == value)
        return;
    uint16_t id = value > *current ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
    Notifier notifier;
    notifier.BSSoundCategoryHandle_ctor(&HighlightSpeech);
    notifier.BSSoundCategoryHandle_FadeTo(0, value, id);
    *current = value;
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_51baddc5

// @f4 0x140c96620
namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_71af7551 {
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
uint64_t BGSAudio_QHolotapeSoundCategory(void);
void BSSoundCategoryHandle_ctor(uint64_t, uint64_t);
void BSSoundCategoryHandle_FadeTo(uint64_t, uint64_t, uint64_t, uint64_t);

void TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_71af7551(uint16_t *arg1,uint16_t arg2)
{
  int64_t value1;
  uint16_t value2;
  uint8_t value3 [8];

  if (*arg1 != arg2) {
    value2 = TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
    if (arg2 > *arg1) {
      value2 = TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
    }
    value1 = BGSAudio_QHolotapeSoundCategory();
    if ((value1 != 0) && (value1 + 0x30 != 0)) {
      BSSoundCategoryHandle_ctor((uint64_t)(value3), (uint64_t)(value1 + 0x30));
      BSSoundCategoryHandle_FadeTo((uint64_t)(value3), (uint64_t)(0), (uint64_t)(arg2), (uint64_t)(value2));
    }
    *arg1 = arg2;
  }
  return;
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenManager_Update_lambda_71af7551

// @f4 0x140c96720
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_ctor

// @f4 0x140c96750
namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_ctor

// @f4 0x140c96770
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_ctor

// @f4 0x140c967d0
namespace ns_BSTArray_ctor_TESAudio {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_TESAudio(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_ctor_TESAudio

// @f4 0x140c968c0
namespace ns_BSTBinaryHeap_ctor_TESAudio {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace ns_BSTBinaryHeap_ctor_TESAudio

// @f4 0x140c96920
namespace ns_BSTDefaultBinaryHeap_ctor_TESAudio {
// Internal helpers of the array/allocator pair, called by placeholder address.
extern "C" {
void BSTArrayHeapAllocator_ctor(void* base);
void BSTArrayBase_ctor(void* allocator);
bool BSTArrayBase_InitialReserve(void* allocator, BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t count, uint32_t itemSize);
}

// Layout of the array object: the base fields precede the embedded allocator.
struct HeapArrayObject {
    uint32_t size;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    BSTArrayHeapAllocator allocator;
};

// src: unknown; the name is a placeholder for 0x140c96920.
void* BSTDefaultBinaryHeap_ctor_TESAudio(void* array, uint32_t count)
{
    HeapArrayObject* self = (HeapArrayObject*)array;
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->allocator);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(
        (BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve(&self->allocator, functor, count, sizeof(BSTArrayHeapAllocator));
    return self;
}
}   // namespace ns_BSTDefaultBinaryHeap_ctor_TESAudio

// @f4 0x140c96a20
namespace ns_BSTDefaultScrapScatterTable_BGSScene_float_ctor {
void BSTScatterTableBase_ctor_TESAudio(void* apThis);

void* BSTDefaultScrapScatterTable_BGSScene_float_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_TESAudio(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BGSScene_float_ctor

// @f4 0x140c96b70
namespace ns_BSTHashMapBase_ctor_TESAudio {
void BSTScatterTableBase_ctor_TESAudio(void*);

void* BSTHashMapBase_ctor_TESAudio(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_TESAudio(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_TESAudio

// @f4 0x140c96bf0
namespace ns_BSTPriorityQueue_ctor_TESAudio {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace ns_BSTPriorityQueue_ctor_TESAudio

// @f4 0x140c96d90
namespace ns_BSTScatterTableBase_ctor_TESAudio {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_206;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_206),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_TESAudio

// @f4 0x140c980c0
namespace ns_BSTPriorityQueue_dtor_TESAudio {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTPriorityQueue_dtor_TESAudio(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTPriorityQueue_dtor_TESAudio

// @f4 0x140c98170
namespace ns_BSTScatterTableBase_dtor_TESAudio {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BSSoundHandle(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESAudio(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BSSoundHandle(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESAudio

// @f4 0x140c98230
namespace ns_BSTScatterTableBase_dtor_TESAudio_2 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_BGSSoundCategory(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_TESAudio_2(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_BGSSoundCategory(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESAudio_2

// @f4 0x140c982f0
namespace ns_BSTScatterTableBase_dtor_TESAudio_3 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_TESAudio_SnapTransitionData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESAudio_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSSoundCategory_TESAudio_SnapTransitionData(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESAudio_3

// @f4 0x140c983b0
namespace ns_BSTScatterTableBase_dtor_TESAudio_4 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSScene_float_TESAudio(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_TESAudio_4(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BGSScene_float_TESAudio(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESAudio_4

// @f4 0x140c98450
namespace ns_BSTScatterTableBase_dtor_TESAudio_5 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_Setting_TESAudio_DuckingMgmt_InstancedIni(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESAudio_5(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_Setting_TESAudio_DuckingMgmt_InstancedIni(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESAudio_5

// @f4 0x140c98530
namespace ns_BSTScatterTableBase_dtor_TESAudio_6 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_TESAudio_6(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESAudio_6

// @f4 0x140c98610
namespace ns_BSTScatterTableDefaultKVStorage_dtor_TESAudio {
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Holder {
    uint64_t unk00;
    void* ptr;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_TESAudio(Holder* self)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(p)) == 0) {
            BSTScatterTableBase_dtor_PipboyMapData(reinterpret_cast<uint8_t*>(p) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_TESAudio

// @f4 0x140c98670
namespace ns_BSTScatterTableDefaultKVStorage_dtor_TESAudio_2 {
// src: reasoned (refcounted block: count at 0x00, handle at 0x04)
struct SharedBlock
{
    volatile long refCount; // 0x00
    int32_t       handle;   // 0x04, -1 when unset
};

extern uint8_t MemoryManager_Instance_cbuffer[];   // the block allocator
extern int32_t MemoryManager_Instance_uiinitFence;     // its init state, 2 once ready

void BSSoundHandle_FadeOutAndRelease(int32_t* handle, uint32_t timeoutMs);
void MemoryManager_UpdateInitState(void* allocator, int32_t* state);
void MemoryManager_Deallocate(void* allocator, void* block, int flags);

// src: reasoned
struct Holder
{
    void BSTScatterTableDefaultKVStorage_dtor_TESAudio_2();

    void*                  unk00;
    SharedBlock* block; // 0x08
};

// Drops the holder's reference; the last reference closes the handle and frees the block.
void Holder::BSTScatterTableDefaultKVStorage_dtor_TESAudio_2()
{
    SharedBlock* b = block;
    if (b && _InterlockedDecrement(&b->refCount) == 0)
    {
        if (b->handle != -1)
        {
            BSSoundHandle_FadeOutAndRelease(&b->handle, 500);
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, b, 0);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_TESAudio_2

// @f4 0x140c98730
namespace ns_BSTScatterTableEntry_dtor_TESAudio {
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct BSTScatterTableEntry_dtor_TESAudio_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct BSTScatterTableEntry_dtor_TESAudio_Ref
{
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_dtor_TESAudio(BSTScatterTableEntry_dtor_TESAudio_Struct* self)
{
    BSTScatterTableEntry_dtor_TESAudio_Ref* p = reinterpret_cast<BSTScatterTableEntry_dtor_TESAudio_Ref*>(self->unk08);
    self->unk10 = 0;
    if (p != nullptr)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
        {
            BSTScatterTableBase_dtor_PipboyMapData(reinterpret_cast<uint8_t*>(p) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_TESAudio

// @f4 0x140c98790
namespace ns_BSTScatterTableEntry_dtor_TESAudio_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_TESAudio_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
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
}   // namespace ns_BSTScatterTableEntry_dtor_TESAudio_2

// @f4 0x140c988d0
namespace ns_BSTScatterTableKernel_dtor_TESAudio {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_TESAudio()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_TESAudio

// @f4 0x140c988e0
namespace ns_BSTScatterTableKernel_dtor_TESAudio_2 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_TESAudio_2()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_TESAudio_2

// @f4 0x140c988f0
namespace ns_BSTScatterTableKernel_dtor_TESAudio_3 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_TESAudio_3()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_TESAudio_3

// @f4 0x140c98900
namespace ns_BSTScatterTableScrapAllocator_dtor_TESAudio {
// Does nothing (an empty override or callback).
void BSTScatterTableScrapAllocator_dtor_TESAudio()
{
}
}   // namespace ns_BSTScatterTableScrapAllocator_dtor_TESAudio

// @f4 0x140c98910
namespace ns_BSTScrapHashMap_BGSScene_float_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_TESAudio_4(void*);

void BSTScrapHashMap_BGSScene_float_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_TESAudio_4(&apArg1->m8);
}
}   // namespace ns_BSTScrapHashMap_BGSScene_float_dtor

// @f4 0x140c98920
namespace ns_BSTSet_BGSSoundCategory_BSTScatterTableDefaultHashPolicy_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_TESAudio_2(void*);

void BSTSet_BGSSoundCategory_BSTScatterTableDefaultHashPolicy_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_TESAudio_2(&apArg1->m8);
}
}   // namespace ns_BSTSet_BGSSoundCategory_BSTScatterTableDefaultHashPolicy_dtor

// @f4 0x140c98930
namespace ns_BSTSet_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_TESAudio_6(void*);

void BSTSet_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_TESAudio_6(&apArg1->m8);
}
}   // namespace ns_BSTSet_dtor

// @f4 0x140c98940
namespace ns_BSTSetBase_dtor_TESAudio {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_TESAudio_2(void*);

void BSTSetBase_dtor_TESAudio(Object* apArg1)
{
    BSTScatterTableBase_dtor_TESAudio_2(&apArg1->m8);
}
}   // namespace ns_BSTSetBase_dtor_TESAudio

// @f4 0x140c98950
namespace ns_BSTSetBase_dtor_TESAudio_2 {
// src: PC_PDB_2019 0x140c98950
namespace TESAudio
{
    enum CategoryDuckingType : int;
}

struct BSTSetKeyValuePolicy;
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class Policy> struct BSTScatterTableEntry;

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    // src: reasoned from heap-backed entry storage
    size_t allocationSize;
    Entry* entries;
};

template <class Key, class Value, class Policy, class Hash, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits
{
    typedef Hash HashPolicy;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;
};

template <class Traits>
class BSTScatterTableBase : public Traits
{
protected:
    ~BSTScatterTableBase();

    // src: reasoned from scatter table storage and free slot tracking
    typename Traits::HashPolicy hash;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    typename Traits::Entry* sentinel;
    typename Traits::AllocatorType allocator;
};

template <class Key, class Value, class Policy, template <class> class Hash,
          template <class> class Allocator, unsigned Alignment>
class BSTScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Policy, Hash<Key>,
          Allocator<BSTScatterTableEntry<Key, Value, Policy> >, Alignment> >
{};

template <class Key, template <class> class Hash, template <class> class Allocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<Key, Key, BSTSetKeyValuePolicy, Hash, Allocator, 8> Table;
};

template <class Traits>
class BSTSetBase : public Traits, public Traits::Table
{
public:
    ~BSTSetBase();
};

typedef BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
                     BSTScatterTableHeapAllocator> DuckingTraits;

static_assert(sizeof(BSTSetBase<DuckingTraits>) == 48, "Unexpected ducking set size");

// src: PC_PDB_2019 0x140c98950
template <>
BSTSetBase<DuckingTraits>::~BSTSetBase()
{
}
}   // namespace ns_BSTSetBase_dtor_TESAudio_2

// @f4 0x140c98960
namespace ns_BSTSetKeyValuePolicy_BGSSoundCategory_BGSSoundCategory_dtor {
// Does nothing (an empty override or callback).
void BSTSetKeyValuePolicy_BGSSoundCategory_BGSSoundCategory_dtor()
{
}
}   // namespace ns_BSTSetKeyValuePolicy_BGSSoundCategory_BGSSoundCategory_dtor

// @f4 0x140c98970
namespace ns_BSTSetKeyValuePolicy_dtor_TESAudio {
// Does nothing (an empty override or callback).
void BSTSetKeyValuePolicy_dtor_TESAudio()
{
}
}   // namespace ns_BSTSetKeyValuePolicy_dtor_TESAudio

// @f4 0x140c98980
namespace ns_BSTSingletonImplicit_BGSPlayerMusicChanger_dtor {
// Does nothing (an empty override or callback).
void BSTSingletonImplicit_BGSPlayerMusicChanger_dtor()
{
}
}   // namespace ns_BSTSingletonImplicit_BGSPlayerMusicChanger_dtor

// @f4 0x140c98990
namespace ns_BSTSingletonSDM_dtor_TESAudio {
extern void* BSTSingletonSDMBase_pinstanceS_77;

void BSTSingletonSDM_dtor_TESAudio()
{
    BSTSingletonSDMBase_pinstanceS_77 = 0;
}
}   // namespace ns_BSTSingletonSDM_dtor_TESAudio

// @f4 0x140c989a0
namespace ns_BSTSingletonSDMBase_dtor_TESAudio {
extern void* BSTSingletonSDMBase_pinstanceS_77;

void BSTSingletonSDMBase_dtor_TESAudio()
{
    BSTSingletonSDMBase_pinstanceS_77 = 0;
}
}   // namespace ns_BSTSingletonSDMBase_dtor_TESAudio

// @f4 0x140c989b0
namespace ns_BSTSingletonSDMOpStaticBuffer_TESAudio_ScriptedMusicState_dtor {
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_TESAudio_ScriptedMusicState_dtor()
{
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_TESAudio_ScriptedMusicState_dtor

// @f4 0x140c989c0
namespace ns_BSTSmallArray_BGSMusicType_2_dtor {
// BSTSmallArray_BGSMusicType_2_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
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
    void BSTSmallArray_BGSMusicType_2_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTSmallArray_BGSMusicType_2_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BGSMusicType_2_dtor

// @f4 0x140c98a00
namespace ns_BSTSmartPointer_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_PipboyMapData(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTScatterTableBase_dtor_PipboyMapData((value1 + 0x10));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_ChildMarkerSet_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x140c98a60
namespace ns_BSTSmartPointer_dtor_TESAudio {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_TESAudio(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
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
}   // namespace ns_BSTSmartPointer_dtor_TESAudio

// @f4 0x140c98ac0
namespace ns_BSTSmartPointer_dtor_TESAudio_2 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void BSTSmartPointer_dtor_TESAudio_2(void** self)
{
    long* ptr = reinterpret_cast<long*>(*self);
    if (ptr != nullptr) {
        if (_InterlockedDecrement(ptr) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        }
    }
}
}   // namespace ns_BSTSmartPointer_dtor_TESAudio_2

// @f4 0x140c98b20
namespace ns_TESAudio_DuckingMgmt_AttenInstancedIni_dtor {
void SettingT_INISettingCollection_InitCollection(char*);
void Setting_dtor(char*);
extern char SettingT_INISettingCollection_vftable[];
extern char* SettingT_INISettingCollection_pCollection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void TESAudio_DuckingMgmt_AttenInstancedIni_dtor(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection(arg0);
    char* value2 = SettingT_INISettingCollection_pCollection;
    char* value3 = *reinterpret_cast<char**>(value2);
    (*reinterpret_cast<void (***)(char*, char*)>(value2))[2](value2, (arg0 + 0x8));
    Setting_dtor((arg0 + 0x8));
}
}   // namespace ns_TESAudio_DuckingMgmt_AttenInstancedIni_dtor

// @f4 0x140c98b60
namespace ns_AudioPrefSetting_dtor {
uint64_t SettingT_INIPrefSettingCollection_InitCollection();
class DispatchInterface_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t Setting_dtor(uint64_t);
class DispatchInterface_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
extern uint64_t SettingT_INIPrefSettingCollection_pCollection;

uint64_t AudioPrefSetting_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(SettingT_INIPrefSettingCollection_vftable);
    SettingT_INIPrefSettingCollection_InitCollection();
    const uint64_t value3 = SettingT_INIPrefSettingCollection_pCollection;
    reinterpret_cast<DispatchInterface_30*>(value3)->Invoke(arg1 + 0x18);
    Setting_dtor(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(SettingT_INIPrefSettingCollection_vftable);
    SettingT_INIPrefSettingCollection_InitCollection();
    const uint64_t value9 = SettingT_INIPrefSettingCollection_pCollection;
    reinterpret_cast<DispatchInterface_51*>(value9)->Invoke(arg1);
    return Setting_dtor(arg1);
}
}   // namespace ns_AudioPrefSetting_dtor

// @f4 0x140c98c80
namespace ns_TESAudio_DuckingMgmt_DuckingAttenSettings_dtor {
// An INI setting entry.  src: RTTI (SettingT<INISettingCollection>)
struct IniSetting {
    void* vtable;          // 0x00
    uint8_t unk08[0x60];
};

// The collection that settings register with.  src: RTTI
struct IniSettingCollection {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(IniSetting* setting);   // 0x10
};

struct IniSettingGroup {
    uint8_t unk00[8];
    IniSetting settings[4];   // 0x08, stride 0x68
};

extern void* SettingT_INISettingCollection_vftable[];
extern IniSettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(IniSetting* setting);

static inline void Destroy(IniSetting* setting)
{
    setting->vtable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->unk10(setting);
    Setting_dtor(setting);
}

void TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(IniSettingGroup* group)
{
    Destroy(&group->settings[3]);
    Destroy(&group->settings[2]);
    Destroy(&group->settings[1]);
    Destroy(&group->settings[0]);
}
}   // namespace ns_TESAudio_DuckingMgmt_DuckingAttenSettings_dtor

// @f4 0x140c98d60
namespace ns_TESAudio_DuckingMgmt_InstancedIni_dtor {
void SettingT_INISettingCollection_InitCollection(char*);
void Setting_dtor(char*);
extern char SettingT_INISettingCollection_vftable[];
extern char* SettingT_INISettingCollection_pCollection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void TESAudio_DuckingMgmt_InstancedIni_dtor(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection(arg0);
    char* value2 = SettingT_INISettingCollection_pCollection;
    char* value3 = *reinterpret_cast<char**>(value2);
    (*reinterpret_cast<void (***)(char*, char*)>(value2))[2](value2, (arg0 + 0x8));
    Setting_dtor((arg0 + 0x8));
}
}   // namespace ns_TESAudio_DuckingMgmt_InstancedIni_dtor

// @f4 0x140c98de0
namespace ns_NotInRegionFinder_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void NotInRegionFinder_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::NotInRegionFinder_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_NotInRegionFinder_dtor

// @f4 0x140c98e30
namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_dtor {
// Does nothing (an empty override or callback).
void TESAudio_VoiceCategoryMgmt_SpeechEntry_dtor()
{
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_dtor

// @f4 0x140c98e40
namespace ns_TESAudioInitialLoadListener_dtor {
// Object whose vtable is installed here (src: RTTI BSTEventSink<MainStatus::StageEvent>).
struct BSTEventSink_MainStatus_StageEvent {
    const void* const* vtable;
};

// vtable of BSTEventSink<MainStatus::StageEvent> (src: RTTI .?AV?$BSTEventSink@UStageEvent@MainStatus@@@@)
extern const void* const BSTEventSink_MainStatus_StageEvent_vftable[];

// src: RTTI (constructor of BSTEventSink<MainStatus::StageEvent> with nothing to do but install its vtable)
void ConstructBSTEventSink_MainStatus_StageEvent(BSTEventSink_MainStatus_StageEvent* object)
{
    object->vtable = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_TESAudioInitialLoadListener_dtor

// @f4 0x140c98e50
namespace ns_BSTArrayIterator_operator_assign {
struct Object
{
    Object& BSTArrayIterator_operator_assign(const Object& other);

    void* value; // 0x00
};

// Assignment.
Object& Object::BSTArrayIterator_operator_assign(const Object& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_BSTArrayIterator_operator_assign

// @f4 0x140c98e60
namespace ns_BSTScatterTableEntry_operator_assign_TESAudio {
void BSTSmartPointer_operator_assign_TESAudio_2(uint32_t*, uint32_t*);

void* BSTScatterTableEntry_operator_assign_TESAudio(void* apArg1, void* apArg2)
{
    uint32_t value = *(uint32_t*)(apArg2);
    *(uint32_t*)(apArg1) = value;
    BSTSmartPointer_operator_assign_TESAudio_2((uint32_t*)((uint8_t*)apArg1 + 8), (uint32_t*)((uint8_t*)apArg2 + 8));
    *(void**)((uint8_t*)apArg1 + 0x10) = *(void**)((uint8_t*)apArg2 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_TESAudio

// @f4 0x140c98ea0
namespace ns_BSTSmartPointer_operator_assign_TESAudio {
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    RefCounted* ptr;
};

extern "C" Cls* BSTSmartPointer_operator_assign_TESAudio(Cls* self, RefCounted** src)
{
    RefCounted* rax = *src;
    RefCounted* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&rdi->refCount) == 0) {
                BSTScatterTableBase_dtor_PipboyMapData(reinterpret_cast<uint8_t*>(rdi) + 0x10);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TESAudio

// @f4 0x140c98f20
namespace ns_BSTSmartPointer_operator_assign_ChildMarkerSet {
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    RefCounted* ptr;
};

extern "C" Cls* BSTSmartPointer_operator_assign_ChildMarkerSet(Cls* self, RefCounted* value)
{
    RefCounted* old = self->ptr;
    if (value != old) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->ptr = value;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                BSTScatterTableBase_dtor_PipboyMapData(reinterpret_cast<uint8_t*>(old) + 0x10);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ChildMarkerSet

// @f4 0x140c98f90
namespace ns_BSTSmartPointer_operator_assign_TESAudio_2 {
extern "C" {
    void BSSoundHandle_FadeOutAndRelease(void* a, uint32_t size);
    void MemoryManager_Deallocate(void* a, void* b, void* c);
    void MemoryManager_UpdateInitState(void* a, void* b);
}

extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct RefObj {
    volatile long refCount;
    int32_t unk04;
};

struct RefPtr {
    RefObj* ptr;
};

RefPtr& BSTSmartPointer_operator_assign_TESAudio_2(RefPtr* self, const RefPtr& other) {
    RefObj* newPtr = other.ptr;
    RefObj* oldPtr = self->ptr;
    if (newPtr != oldPtr) {
        if (newPtr)
            _InterlockedIncrement(&newPtr->refCount);
        self->ptr = newPtr;
        if (oldPtr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                if (oldPtr->unk04 != -1)
                    BSSoundHandle_FadeOutAndRelease(&oldPtr->unk04, 0x1F4);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldPtr, 0);
            }
        }
    }
    return *self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TESAudio_2

// @f4 0x140c99010
namespace ns_BSTSmartPointer_operator_assign_TESAudio_RepeaterData {
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, uint32_t value);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* ptr;
};

struct RefCounted {
    volatile long refCount;
    uint32_t unk04;
};

extern "C" Cls* BSTSmartPointer_operator_assign_TESAudio_RepeaterData(Cls* self, RefCounted* value)
{
    RefCounted* old = static_cast<RefCounted*>(self->ptr);
    if (value != old) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->ptr = value;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                if (old->unk04 != 0xFFFFFFFFU) {
                    BSSoundHandle_FadeOutAndRelease(&old->unk04, 0x1f4);
                }
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TESAudio_RepeaterData

// @f4 0x140c99410
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_34daa4db_operator_call {
// The handle reference count part of a reference.  src: modding community (BSHandleRefObject)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

class TESObjectREFR : public TESForm, public HandleRefObject {
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, TESObjectREFR** ref);
void RefrAudioUtils_ControlParentedMarkers(TESObjectREFR* ref, uint8_t mode, void* unused);

struct ModeVisitor {
    uint8_t** mode;
};

// Visitor: applies the mode to the reference behind handle; always continues.
uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_34daa4db_operator_call(ModeVisitor* visitor, const uint32_t* handlePointer) {
    uint8_t** mode = visitor->mode;
    uint32_t handle = *handlePointer;
    TESObjectREFR* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &found);
    TESObjectREFR* ref = found;
    if (ref) {
        RefrAudioUtils_ControlParentedMarkers(ref, **mode, 0);
        ref->DecRefHandle();
    }
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_34daa4db_operator_call

// @f4 0x140c99500
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_2eb0e3dc_operator_call {
struct Arg1;
struct Object;
struct Type2_0;
struct Local8;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned char u0;
};

struct Local8
{
	char pad00[0x8];
};

void BSSoundCategoryHandle_ctor(void*, unsigned __int64);
void BSSoundCategoryHandle_Pause(void*, unsigned char, unsigned int);
void BSSoundCategoryHandle_Unpause(void*, unsigned char, unsigned int);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_2eb0e3dc_operator_call(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	unsigned __int64 v0 = apArg1->u0;
	Type2_0* v1 = apThis->p0;
	unsigned __int64 v2;
	v2 = v0;
	if (v0)
	{
	v2 = v0 + 0x30;
	}
	unsigned char v3 = v1->u0;
	if (v2)
	{
	BSSoundCategoryHandle_ctor(&kLocal8, v2);
	if ((unsigned char)v3)
	{
	BSSoundCategoryHandle_Pause(&kLocal8, 1, 0);
	return 1;
	}
	BSSoundCategoryHandle_Unpause(&kLocal8, 1, 0);
	}
	return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_2eb0e3dc_operator_call

// @f4 0x140c995c0
namespace ns_KillEmAll_operator_call {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void KillEmAll_operator_call(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        uint8_t value1 = *reinterpret_cast<uint8_t*>(arg0);
        if (value1 != 0) {
            BSSoundHandle_FadeOutAndRelease(arg2, 0x12C);
        }
        int value3 = MemoryManager_Instance_uiinitFence;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(arg2, false);
    }
}
}   // namespace ns_KillEmAll_operator_call

// @f4 0x140c99620
namespace ns_NotInRegionFinder_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BSSoundHandle
{
public:
    bool FadeOutAndRelease(unsigned short ausFadeTime);

    unsigned int iSoundID;      // 0x00
    bool bAssumeSuccess;        // 0x04
    unsigned char eState;       // 0x05
};

namespace BSAudioUtil
{
unsigned short ClampFadeTimeSeconds(float afSeconds);
}

class TESForm
{
public:
    char pad00[0x14];
    uint32_t formID;            // 0x14
};

// region sound entry: first member is the sound form
struct RegionSoundEntry
{
    TESForm* pSound;            // 0x00
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) const { return ((T*)data)[i]; }
};

class BSScrapArrayAllocator
{
public:
    void* pHeap;                // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

struct NotInRegionFinder_140c99620
{
    BSTArray<unsigned int, BSScrapArrayAllocator> NotFoundA;               // 0x00
    BSTArray<RegionSoundEntry*, BSTArrayHeapAllocator>* pSounds; // 0x20

    BSContainer::ForEachResult NotInRegionFinder_operator_call(unsigned int auiID, BSSoundHandle* apValue);
};

// `anonymous namespace'::NotInRegionFinder::operator() (Game/Audio/TESAudio.cpp); anonymous namespace type, so
// the target keeps its placeholder name.
// src: PC_PDB_2019 0x140c99620
BSContainer::ForEachResult NotInRegionFinder_140c99620::NotInRegionFinder_operator_call(unsigned int auiID, BSSoundHandle* apValue)
{
    if (pSounds) {
        uint32_t uiFound = 0xffffffff;
        for (uint32_t i = 0; i < pSounds->size && uiFound == 0xffffffff; ++i) {
            if ((*pSounds)[i]->pSound->formID == auiID)
                uiFound = i;
        }
        if (uiFound == 0xffffffff) {
            apValue->FadeOutAndRelease(BSAudioUtil::ClampFadeTimeSeconds(8.0f));
            uint32_t uiCapacity = NotFoundA.capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&NotFoundA);
            uint32_t uiIndex = NotFoundA.AddUninitialized(functor, uiCapacity, sizeof(unsigned int));
            if (uiIndex != 0xffffffff)
                new ((unsigned int*)NotFoundA.data + uiIndex) unsigned int(auiID);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_NotInRegionFinder_operator_call

// @f4 0x140c99750
namespace ns_BSTEventSink_BGSActorDeathEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BGSActorDeathEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSActorDeathEvent@@@@)
template <>
class BSTEventSink<BGSActorDeathEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSActorDeathEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSActorDeathEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSActorDeathEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BGSActorDeathEvent_scalar_deleting_dtor

// @f4 0x140c997a0
namespace ns_BSTEventSink_BGSHotloadCompletedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BGSHotloadCompletedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSHotloadCompletedEvent@@@@)
template <>
class BSTEventSink<BGSHotloadCompletedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSHotloadCompletedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSHotloadCompletedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSHotloadCompletedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BGSHotloadCompletedEvent_scalar_deleting_dtor

// @f4 0x140c997f0
namespace ns_BSTEventSink_scalar_deleting_dtor_TESAudio {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BGSSoundCategoryUtils {
    struct MenuCategoryVolumeChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UMenuCategoryVolumeChangedEvent@BGSSoundCategoryUtils@@@@)
template <>
class BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_TESAudio

// @f4 0x140c99840
namespace ns_BSTEventSink_TESLoadGameEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct TESLoadGameEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UTESLoadGameEvent@@@@)
template <>
class BSTEventSink<TESLoadGameEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESLoadGameEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESLoadGameEvent>* object, unsigned int flags)
{
    object->BSTEventSink<TESLoadGameEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_TESLoadGameEvent_scalar_deleting_dtor

// @f4 0x140c99890
namespace ns_BSTEventSink_MenuModeCounterChangedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MenuModeCounterChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VMenuModeCounterChangedEvent@@@@)
template <>
class BSTEventSink<MenuModeCounterChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<MenuModeCounterChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<MenuModeCounterChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<MenuModeCounterChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_MenuModeCounterChangedEvent_scalar_deleting_dtor

// @f4 0x140c998e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESAudio(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio

// @f4 0x140c99930
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_2(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_2

// @f4 0x140c99980
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_3 {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_3(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_3(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_3

// @f4 0x140c999d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_4 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_4(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_4

// @f4 0x140c99a20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_5 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_5(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_5

// @f4 0x140c99a70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_6 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_dtor_PipboyMapData(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_6(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m10 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            BSTScatterTableBase_dtor_PipboyMapData(&value->m10, apArg2);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_6

// @f4 0x140c99b20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_7 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_TESAudio_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_7(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_TESAudio_2(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_7

// @f4 0x140c99b80
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_8 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_8(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESAudio_8

// @f4 0x140c99bd0
namespace ns_BSTSmartPointer_scalar_deleting_dtor_TESAudio {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

Object* BSTSmartPointer_scalar_deleting_dtor_TESAudio(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
        value2 = value;
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_TESAudio

// @f4 0x140c99c70
namespace ns_BGSPlayerMusicChanger_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BGSActorCellEvent_vftable[];
extern uint8_t BSTEventSink_BGSActorDeathEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BGSPlayerMusicChanger_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[1] = BSTEventSink_BGSActorDeathEvent_vftable;
    self[0] = BSTEventSink_BGSActorCellEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BGSPlayerMusicChanger_scalar_deleting_dtor

// @f4 0x140c99cd0
namespace ns_CategoryPrefSettingApplier_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BGSSoundCategoryUtils {
    struct MenuCategoryVolumeChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UMenuCategoryVolumeChangedEvent@BGSSoundCategoryUtils@@@@)
template <>
class BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVCategoryPrefSettingApplier@?A0x001ea148@@; in an anonymous namespace in the original)
class CategoryPrefSettingApplier : public BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual ~CategoryPrefSettingApplier() {}
};

// src: RTTI (slot 0 of CategoryPrefSettingApplier's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CategoryPrefSettingApplier* object, unsigned int flags)
{
    object->CategoryPrefSettingApplier::~CategoryPrefSettingApplier();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CategoryPrefSettingApplier_scalar_deleting_dtor

// @f4 0x140c99d20
namespace ns_CellAcousticSpaceListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BGSActorCellEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSActorCellEvent@@@@)
template <>
class BSTEventSink<BGSActorCellEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVCellAcousticSpaceListener@?A0x001ea148@@; in an anonymous namespace in the original)
class CellAcousticSpaceListener : public BSTEventSink<BGSActorCellEvent> {
public:
    virtual ~CellAcousticSpaceListener() {}
};

// src: RTTI (slot 0 of CellAcousticSpaceListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CellAcousticSpaceListener* object, unsigned int flags)
{
    object->CellAcousticSpaceListener::~CellAcousticSpaceListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CellAcousticSpaceListener_scalar_deleting_dtor

// @f4 0x140c99d70
namespace ns_ChildMarkerSet_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_PipboyMapData(void*);

void* ChildMarkerSet_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_PipboyMapData((char*)apArg1 + 0x10);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ChildMarkerSet_scalar_deleting_dtor

// @f4 0x140c99dd0
namespace ns_PlayerOPMMgr_HotloadRefresher_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSHotloadCompletedEvent;

// src: RTTI (BSTEventSink<BGSHotloadCompletedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* PlayerOPMMgr_HotloadRefresher_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSHotloadCompletedEvent>::PlayerOPMMgr_HotloadRefresher_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_PlayerOPMMgr_HotloadRefresher_scalar_deleting_dtor

// @f4 0x140c99e20
namespace ns_MenuModeHandler_MenuModeCounterListener_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MenuModeCounterChangedEvent;

// src: RTTI (BSTEventSink<MenuModeCounterChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* MenuModeHandler_MenuModeCounterListener_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<MenuModeCounterChangedEvent>::MenuModeHandler_MenuModeCounterListener_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MenuModeHandler_MenuModeCounterListener_scalar_deleting_dtor

// @f4 0x140c99e70
namespace ns_NonDialogSubCategory_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSISoundCategory@@)
class BSISoundCategory {
public:
    virtual ~BSISoundCategory() {}
};

// src: RTTI (.?AUNonDialogSubCategory@?A0x001ea148@@; in an anonymous namespace in the original)
struct NonDialogSubCategory : public BSISoundCategory {
public:
    virtual ~NonDialogSubCategory() {}
};

// src: RTTI (slot 0 of NonDialogSubCategory's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NonDialogSubCategory* object, unsigned int flags)
{
    object->NonDialogSubCategory::~NonDialogSubCategory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NonDialogSubCategory_scalar_deleting_dtor

// @f4 0x140c99ec0
namespace ns_TESAudio_RepeaterData_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

struct Object2
{
    int m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSoundHandle_FadeOutAndRelease(Object2*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESAudio_RepeaterData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)&apArg1->m4;
    if (sub->m0 != -1)
    {
        BSSoundHandle_FadeOutAndRelease(sub, 0x1f4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_TESAudio_RepeaterData_scalar_deleting_dtor

// @f4 0x140c99f30
namespace ns_TESAudio_ScriptedMusicState_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace TESAudio {
    class ScriptedMusicState;
}

void TESAudio_ScriptedMusicState_dtor(TESAudio::ScriptedMusicState* object);  // TESAudio::ScriptedMusicState's destructor

// src: RTTI (slot 0 of TESAudio::ScriptedMusicState's vtable, .?AVScriptedMusicState@TESAudio@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TESAudio::ScriptedMusicState* object, unsigned int flags)
{
    TESAudio_ScriptedMusicState_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_TESAudio_ScriptedMusicState_scalar_deleting_dtor

// @f4 0x140c99f90
namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESAudio_VoiceCategoryMgmt_SpeechEntry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_scalar_deleting_dtor

// @f4 0x140c99fe0
namespace ns_TESAudioInitialLoadListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace MainStatus {
    struct StageEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UStageEvent@MainStatus@@@@)
template <>
class BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVTESAudioInitialLoadListener@?A0x001ea148@@; in an anonymous namespace in the original)
class TESAudioInitialLoadListener : public BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~TESAudioInitialLoadListener() {}
};

// src: RTTI (slot 0 of TESAudioInitialLoadListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TESAudioInitialLoadListener* object, unsigned int flags)
{
    object->TESAudioInitialLoadListener::~TESAudioInitialLoadListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_TESAudioInitialLoadListener_scalar_deleting_dtor

// @f4 0x140c9a060
namespace ns_BSTArray_Add_BSTEventSink_MenuModeCounterChangedEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_MenuModeCounterChangedEvent(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_MenuModeCounterChangedEvent

// @f4 0x140c9a0c0
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<16> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 2 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x18
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Add(SmallPointerArray* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Add

// @f4 0x140c9a140
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Add {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Add(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Add

// @f4 0x140c9a1b0
namespace ns_BSTArray_Add_TESAudio {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace TESAudio {
namespace VoiceCategoryMgmt {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class SpeechEntry : public BSIntrusiveRefCounted {
};
}
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> TESAudio_VoiceCategoryMgmt_SpeechEntryPtr;

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct TESAudio_VoiceCategoryMgmt_SpeechEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const TESAudio_VoiceCategoryMgmt_SpeechEntryPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESAudio_VoiceCategoryMgmt_SpeechEntryPtrArray::Add(const TESAudio_VoiceCategoryMgmt_SpeechEntryPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESAudio_VoiceCategoryMgmt_SpeechEntryPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESAudio_VoiceCategoryMgmt_SpeechEntryPtr*>(data)[index]) TESAudio_VoiceCategoryMgmt_SpeechEntryPtr(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_TESAudio

// @f4 0x140c9a240
namespace ns_BSTArray_AddUninitialized_TESAudio {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMenuModeCounterChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMenuModeCounterChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESAudio

// @f4 0x140c9a280
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_AddUninitialized

// @f4 0x140c9a2c0
namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_AddUninitialized {
struct BSISoundOutputModel;  // BSISoundOutputModel

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSISoundOutputModelPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSISoundOutputModel*));
}
}   // namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140c9a300
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_AddUninitialized {
struct TESAudio_Anonymous_namespace_SnapshotEntry;  // TESAudio::`anonymous_namespace'::SnapshotEntry

// BSTArray<TESAudio::`anonymous_namespace'::SnapshotEntry, BSTArrayHeapAllocator>
struct TESAudio_Anonymous_namespace_SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESAudio_Anonymous_namespace_SnapshotEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(TESAudio::`anonymous_namespace'::SnapshotEntry) */);
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140c9a340
namespace ns_BSTArray_AddUninitialized_TESAudio_2 {
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESAudio_2

// @f4 0x140c9a380
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESAudio(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio

// @f4 0x140c9a3d0
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESAudio_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_2

// @f4 0x140c9a420
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_3 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESAudio_3(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_3

// @f4 0x140c9a470
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_4 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESAudio_4(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_4

// @f4 0x140c9a4c0
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_5 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESAudio_5(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_5

// @f4 0x140c9a510
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_6 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESAudio_6(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_6

// @f4 0x140c9a560
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_7 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESAudio_7(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESAudio_7

// @f4 0x140c9a760
namespace ns_AudioPrefSetting_BuildSettingName {
extern "C" int BSsprintf_char_u_int64_char(char* buffer, uint64_t size, const char* format, ...);

extern "C" char* AudioPrefSetting_BuildSettingName(char* buffer, uint32_t value, const char* str, uint32_t extra, uint64_t arg)
{
    BSsprintf_char_u_int64_char(buffer, static_cast<uint64_t>(value), "%s%u%s", str, extra, arg);
    return buffer;
}
}   // namespace ns_AudioPrefSetting_BuildSettingName

// @f4 0x140c9a7a0
namespace ns_TESAudio_DuckingMgmt_InstancedIni_BuildSettingName {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

char* TESAudio_DuckingMgmt_InstancedIni_BuildSettingName(char* buffer, const char* a, const char* b, const char* c)
{
    if (a && b && c)
    {
        size_t la = strlen(a);
        size_t lb = strlen(b);
        size_t lc = strlen(c);
        if (la + lb + lc < 0x40)
            FormatTextBuffer(buffer, 0x40, "%s%s%s", a, b, c);
    }
    return buffer;
}
}   // namespace ns_TESAudio_DuckingMgmt_InstancedIni_BuildSettingName

// @f4 0x140c9a820
namespace ns_NonDialogSubCategory_CategoryMute {
extern "C" void* NonDialogSubCategory_pNonDialogVoiceCategory;

struct NonDialogSubCategory_CategoryMute_Struct {
    uint8_t unk00[0x1e];
    uint8_t unk1e;
    uint8_t unk1f;
};

extern "C" bool NonDialogSubCategory_CategoryMute(NonDialogSubCategory_CategoryMute_Struct* self)
{
    if (self->unk1e != 0 || self->unk1f != 0) {
        return true;
    }
    void* obj = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (obj != nullptr) {
        typedef bool (*Func)(void*);
        bool result = (*reinterpret_cast<Func**>(obj))[0x50 / 8](obj);
        if (result) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_NonDialogSubCategory_CategoryMute

// @f4 0x140c9a860
namespace ns_NonDialogSubCategory_CategoryPaused {
extern "C" void* NonDialogSubCategory_pNonDialogVoiceCategory;

struct Cls {
    uint8_t unk00[0x1c];
    uint8_t b1c;
    uint8_t b1d;
};

extern "C" bool NonDialogSubCategory_CategoryPaused(Cls* self)
{
    if (self->b1c != 0 || self->b1d != 0) {
        return true;
    }
    void* obj = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef bool (*Fn)(void*);
        if (reinterpret_cast<Fn>(vtable[8])(obj)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_NonDialogSubCategory_CategoryPaused

// @f4 0x140c9a8a0
namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_CheckExpired {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u10;
};

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
unsigned char BSSoundHandle_IsValid(void*);

unsigned char TESAudio_VoiceCategoryMgmt_SpeechEntry_CheckExpired(Object* apThis)
{
	unsigned __int64 r0 = GetTickCount64();
	unsigned __int64 v0 = r0 - apThis->u10;
	unsigned char r1 = BSSoundHandle_IsValid(&apThis->k8);
	if (!(unsigned char)r1)
	{
	if ((__int64)v0 >= 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_SpeechEntry_CheckExpired

// @f4 0x140c9a8f0
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Clear {
// BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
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

struct SmallArray {
    void BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Clear

// @f4 0x140c9a930
namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Clear {
struct BSISoundOutputModel;  // BSISoundOutputModel

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSISoundOutputModelPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_Clear

// @f4 0x140c9a960
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Clear {
struct TESAudio_Anonymous_namespace_SnapshotEntry;  // TESAudio::`anonymous_namespace'::SnapshotEntry

// BSTArray<TESAudio::`anonymous_namespace'::SnapshotEntry, BSTArrayHeapAllocator>
struct TESAudio_Anonymous_namespace_SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESAudio_Anonymous_namespace_SnapshotEntryArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Clear

// @f4 0x140c9a990
namespace ns_BSTArray_Clear_TESAudio {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_Clear_TESAudio(Object* apArg1, unsigned char apArg2)
{
    Object2* value8 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value7 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value6;
            do
            {
                value6 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                    }
                    value6 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
}
}   // namespace ns_BSTArray_Clear_TESAudio

// @f4 0x140c9aa60
namespace ns_BSTPriorityQueue_Clear_TESAudio {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTPriorityQueue_Clear_TESAudio(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTPriorityQueue_Clear_TESAudio

// @f4 0x140c9aab0
namespace ns_BSTBinaryHeap_ClearImpl_TESAudio {
// src: REASONED; Clears the array and optionally frees its storage.
void BSTBinaryHeap_ClearImpl_TESAudio(void* array, bool releaseStorage) {
    if (static_cast<BSTArrayHeapAllocator*>(array)->data) {
        if (releaseStorage) {
            static_cast<BSTArrayHeapAllocator*>(array)->Deallocate();
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTBinaryHeap_ClearImpl_TESAudio

// @f4 0x140c9ac70
namespace ns_BSTSingletonSDMOpStaticBuffer_TESAudio_ScriptedMusicState_Create {
// src: PC_PDB_2019 0x140c9ac70 (declaration types; members are read and written at byte offsets)

extern uint32_t cBuffer_16_TESAudio;
extern uint64_t BSTSingletonSDMBase_pinstanceS_77;
extern uint8_t TESAudio_ScriptedMusicState_vftable[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_155[];
extern uint8_t cBuffer_40_TESAudio[];
void BSTArrayBase_ctor(uint8_t*);

uint8_t* BSTSingletonSDMOpStaticBuffer_TESAudio_ScriptedMusicState_Create()
{
    cBuffer_16_TESAudio = 0x80000000u;
    BSTSingletonSDMBase_pinstanceS_77 = (uint64_t)BSTSingletonSDMOpStaticBuffer_cBuffer_155;
    *(uint64_t*)BSTSingletonSDMOpStaticBuffer_cBuffer_155 = (uint64_t)TESAudio_ScriptedMusicState_vftable;
    BSTArrayBase_ctor(cBuffer_40_TESAudio);
    return BSTSingletonSDMOpStaticBuffer_cBuffer_155;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_TESAudio_ScriptedMusicState_Create

// @f4 0x140c9acc0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESAudio(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio

// @f4 0x140c9ad00
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESAudio_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_2

// @f4 0x140c9ad40
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESAudio_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_3

// @f4 0x140c9ad80
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESAudio_4(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_4

// @f4 0x140c9adc0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESAudio_5(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_5

// @f4 0x140c9ae00
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESAudio_6(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_6

// @f4 0x140c9ae40
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESAudio_7(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESAudio_7

// @f4 0x140c9af50
namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_DestructItems

// @f4 0x140c9af60
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_DestructItems

// @f4 0x140c9af70
namespace ns_BSTArray_DestructItems_TESAudio {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

namespace TESAudio { namespace VoiceCategoryMgmt {
class SpeechEntry {
public:
    long refCount;
    static void operator delete(void* storage) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
};
}}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> SpeechPtr;

template<>
// src: PC_PDB_2019 0x140c9af70
void BSTArray<SpeechPtr, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    SpeechPtr* next = static_cast<SpeechPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~SpeechPtr();
}
}   // namespace ns_BSTArray_DestructItems_TESAudio

// @f4 0x140c9b170
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_5 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_TESAudio_5(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_TESAudio_5(Entry* entries, uint32_t hash, const uint32_t& key)
{
    Entry* result = NULL;
    if (entries != NULL)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_5

// @f4 0x140c9b220
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_6 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_TESAudio_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESAudio_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_6

// @f4 0x140c9b280
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_7 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_TESAudio_7(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESAudio_7(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_7

// @f4 0x140c9b2e0
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_8 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_TESAudio_8(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESAudio_8(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_8

// @f4 0x140c9b340
namespace ns_BSTScatterTableKernel_GetAt_TESAudio_9 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_TESAudio_9(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESAudio_9(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESAudio_9

// @f4 0x140c9b3f0
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSSoundHandle {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_u_int_BSSoundHandle(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSSoundHandle

// @f4 0x140c9b480
namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundCategory_BGSSoundCategory {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _140c9b480_Entry {
    uint64_t val;
    _140c9b480_Entry* next;
};

struct _140c9b480_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _140c9b480_Entry* sentinel;
    uint64_t f18;
    _140c9b480_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find(const uint64_t* key, uint64_t* out);
};

bool _140c9b480_Table::Find(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, *key, 0);
    _140c9b480_Entry* found = 0;
    if (entries) {
        _140c9b480_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundCategory_BGSSoundCategory

// @f4 0x140c9b510
namespace ns_BSTScatterTableBase_GetAtImpl_BGSScene_float_TESAudio {
struct BGSScene;

struct SceneScatterEntry {
    const BGSScene* key;
    float value;
    SceneScatterEntry* next;
};

struct SceneScatterTable {
    uint8_t pad00[0x4];
    uint32_t capacity;
    uint8_t pad08[0x8];
    SceneScatterEntry* sentinel;
    uint8_t pad18[0x8];
    SceneScatterEntry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* hash, uint64_t key, unsigned int seed);

struct SceneScatterTableBase {
    bool GetAtImpl(BGSScene const* const& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x140c9b510
bool SceneScatterTableBase::GetAtImpl(BGSScene const* const& aKey, float& aValue) const
{
    unsigned int hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (uint64_t)aKey, 0);
    SceneScatterEntry* result = 0;
    SceneScatterEntry* entries = ((const SceneScatterTable*)this)->entries;
    if (entries) {
        SceneScatterEntry* entry = &entries[hash & (((const SceneScatterTable*)this)->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != ((const SceneScatterTable*)this)->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSScene_float_TESAudio

// @f4 0x140c9b5b0
namespace ns_BSTScatterTableBase_GetAtImpl_Setting_TESAudio_DuckingMgmt_InstancedIni {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_Setting_TESAudio_DuckingMgmt_InstancedIni(HashMap* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Setting_TESAudio_DuckingMgmt_InstancedIni

// @f4 0x140c9b650
namespace ns_BSTScatterTableBase_GetAtImpl_TESAudio {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_TESAudio(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_TESAudio(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_TESAudio(destination, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESAudio

// @f4 0x140c9b6f0
namespace ns_BSTScatterTableBase_GetAtImpl_TESAudio_2 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_TESAudio_2(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_TESAudio_2(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_TESAudio_2(destination, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESAudio_2

// @f4 0x140c9b790
namespace ns_BSTScatterTableBase_GetAtImpl_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType

// @f4 0x140c9b820
namespace ns_NonDialogSubCategory_GetBlockSpeedChange {
extern char* NonDialogSubCategory_pNonDialogVoiceCategory;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool NonDialogSubCategory_GetBlockSpeedChange()
{
    char* value1 = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[13](value1);
    }
    return false;
}
}   // namespace ns_NonDialogSubCategory_GetBlockSpeedChange

// @f4 0x140c9b840
namespace ns_NonDialogSubCategory_GetCategoryAttenuation {
namespace BSISoundCategoryUtils { enum FadeType { kFadeCount = 6 }; }

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual unsigned short GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const;   // slot 6
};

class SoundCategoryFormBase
{
public:
    virtual ~SoundCategoryFormBase();
    char pad08[0x28];
};

// A set of flag bits stored in an integer of type U.
template <class E, class U>
class BSTEnumSet
{
public:
    bool IsSet(E aeFlag) const { return (uiBits & aeFlag) != 0; }

    U uiBits;
};

namespace BSISoundCategoryFlags
{
enum Flag { kMuted = 1, kMutedINI = 2, kPaused = 4, kPausedINI = 8 };
}

class BGSSoundCategory : public SoundCategoryFormBase, public BSISoundCategory
{
public:
    BGSSoundCategory* pNext;   // 0x38
    char pad40[0x30];
    BSTEnumSet<BSISoundCategoryFlags::Flag, unsigned short> kFlags;   // 0x70
};

extern BSISoundCategory* NonDialogSubCategory_pNonDialogVoiceCategory;

namespace
{
class NonDialogSubCategory : public BSISoundCategory
{
public:
    virtual unsigned short GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const;

    char pad08[8];
    unsigned short usAttenuation[6];   // 0x10
    bool bFade0;
    bool bFade1;
    bool bFade2;
    bool bFade3;
};
}

// src: PC_PDB_2019 0x140c9b840
unsigned short NonDialogSubCategory::GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const
{
    unsigned int uiTotal = 0;
    if (aeType < BSISoundCategoryUtils::kFadeCount)
    {
        uiTotal = usAttenuation[static_cast<unsigned int>(aeType)];
    }
    else if (aeType == BSISoundCategoryUtils::kFadeCount)
    {
        if (bFade0 || bFade2 || bFade1 || bFade3)
        {
            uiTotal = 4000;
        }
        else
        {
            const unsigned short* pIter = usAttenuation;
            const unsigned short* pEnd = pIter + 6;
            for (; pIter != pEnd; ++pIter)
                uiTotal += *pIter;
            for (BGSSoundCategory* pCategory = static_cast<BGSSoundCategory*>(NonDialogSubCategory_pNonDialogVoiceCategory); uiTotal < 4000 && pCategory; pCategory = pCategory->pNext)
            {
                if (pCategory->kFlags.IsSet(BSISoundCategoryFlags::kPaused) || pCategory->kFlags.IsSet(BSISoundCategoryFlags::kMuted))
                {
                    uiTotal = 4000;
                    break;
                }
                for (unsigned int i = 0; i < 6; ++i)
                {
                    if (i > 2)
                        uiTotal += pCategory->GetCategoryAttenuation(static_cast<BSISoundCategoryUtils::FadeType>(i));
                }
            }
        }
    }
    if (uiTotal > 10000)
        return 10000;
    return static_cast<unsigned short>(uiTotal);
}
}   // namespace ns_NonDialogSubCategory_GetCategoryAttenuation

// @f4 0x140c9b940
namespace ns_NonDialogSubCategory_GetCategoryFrequency {
extern char* NonDialogSubCategory_pNonDialogVoiceCategory;
extern float real_3f800000;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float NonDialogSubCategory_GetCategoryFrequency()
{
    char* value1 = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[4](value1);
    }
    float value2 = real_3f800000;
    return value2;
}
}   // namespace ns_NonDialogSubCategory_GetCategoryFrequency

// @f4 0x140c9b960
namespace ns_NonDialogSubCategory_GetCategoryVolume {
extern char* NonDialogSubCategory_pNonDialogVoiceCategory;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float NonDialogSubCategory_GetCategoryVolume()
{
    char* value1 = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[2](value1);
    }
    return 0.0f;
}
}   // namespace ns_NonDialogSubCategory_GetCategoryVolume

// @f4 0x140c9b980
namespace ns_NonDialogSubCategory_GetDebugID {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* NonDialogSubCategory_GetDebugID(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_NonDialogSubCategory_GetDebugID

// @f4 0x140c9b990
namespace ns_BSTArray_GetIndex_TESAudio {
int64_t BSTArray_GetIndex_TESAudio(const uint64_t *const *left,
                      const uint64_t *const *right) {
  return *right - *left;
}
}   // namespace ns_BSTArray_GetIndex_TESAudio

// @f4 0x140c9b9a0
namespace ns_BSTSetBase_GetIsElement_BGSSoundCategory {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains(Owner* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_BGSSoundCategory

// @f4 0x140c9ba30
namespace ns_BSTSetBase_GetIsElement_TESAudio_CategoryDuckingType {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_TESAudio_CategoryDuckingType

// @f4 0x140c9bad0
namespace ns_NonDialogSubCategory_GetMinFrequencyMult {
extern char* NonDialogSubCategory_pNonDialogVoiceCategory;
extern float real_3dcccccd;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float NonDialogSubCategory_GetMinFrequencyMult()
{
    char* value1 = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[12](value1);
    }
    float value2 = real_3dcccccd;
    return value2;
}
}   // namespace ns_NonDialogSubCategory_GetMinFrequencyMult

// @f4 0x140c9baf0
namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio {
// BSTScatterTableEntry<uint, BSSoundHandle*>: one slot of the hash table.
struct UintBSSoundHandleEntry {
    uint32_t key;
    void* value;
    UintBSSoundHandleEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSSoundHandle*: the counts of a hash table.
struct UintBSSoundHandleEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSSoundHandleEntry* GetNewEntry(UintBSSoundHandleEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSSoundHandleEntry* UintBSSoundHandleEntryKernel::GetNewEntry(UintBSSoundHandleEntry* entries)
{
    UintBSSoundHandleEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio

// @f4 0x140c9bb50
namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_2 {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_2(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_2

// @f4 0x140c9bba0
namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_3 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_3(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_TESAudio_3(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_3

// @f4 0x140c9bc00
namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_4 {
// BSTScatterTableEntry<BGSScene*, float>: one slot of the hash table.
struct BGSSceneFloatEntry {
    void* key;
    float value;
    BGSSceneFloatEntry* next;
};

// BSTScatterTableKernel for keys BGSScene* and values float: the counts of a hash table.
struct BGSSceneFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSSceneFloatEntry* GetNewEntry(BGSSceneFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSSceneFloatEntry* BGSSceneFloatEntryKernel::GetNewEntry(BGSSceneFloatEntry* entries)
{
    BGSSceneFloatEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_4

// @f4 0x140c9bc60
namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_5 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_5(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_5

// @f4 0x140c9bcc0
namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_6 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<`anonymous_namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_6

// @f4 0x140c9bd20
namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_7 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<TESAudio::`anonymous_namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<TESAudio::`anonymous_namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_7

// @f4 0x140c9bd80
namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_8 {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_8(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESAudio_8

// @f4 0x140c9bdd0
namespace ns_BSTScatterTableKernel_GetOccupied_TESAudio {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_TESAudio(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESAudio

// @f4 0x140c9bdf0
namespace ns_BSTScatterTableKernel_GetOccupied_TESAudio_2 {
// BSTScatterTableKernel_GetOccupied_TESAudio_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_TESAudio_2(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESAudio_2

// @f4 0x140c9be10
namespace ns_BSTScatterTableKernel_GetOccupied_TESAudio_3 {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_TESAudio_3(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESAudio_3

// @f4 0x140c9be30
namespace ns_BSTScatterTableKernel_GetOccupied_TESAudio_4 {
// BSTScatterTableKernel_GetOccupied_TESAudio_4: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_TESAudio_4(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESAudio_4

// @f4 0x140c9be50
namespace ns_BSTScatterTableKernel_GetOccupied_TESAudio_5 {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_TESAudio_5(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESAudio_5

// @f4 0x140c9be70
namespace ns_BSTScatterTableKernel_GetOccupied_TESAudio_6 {
// BSTScatterTableKernel_GetOccupied_TESAudio_6: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_TESAudio_6(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESAudio_6

// @f4 0x140c9be90
namespace ns_BGSAcousticSpace_GetRegion {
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
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void* BGSAcousticSpace_GetRegion(UnkObject* self) {
    return self->unk70;
}
}   // namespace ns_BGSAcousticSpace_GetRegion

// @f4 0x140c9bea0
namespace ns_BGSAcousticSpace_GetReverbType {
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* BGSAcousticSpace_GetReverbType(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_BGSAcousticSpace_GetReverbType

// @f4 0x140c9beb0
namespace ns_NonDialogSubCategory_GetSkipOPMOverrides {
extern char* NonDialogSubCategory_pNonDialogVoiceCategory;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool NonDialogSubCategory_GetSkipOPMOverrides()
{
    char* value1 = NonDialogSubCategory_pNonDialogVoiceCategory;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[14](value1);
    }
    return false;
}
}   // namespace ns_NonDialogSubCategory_GetSkipOPMOverrides

// @f4 0x140c9bfb0
namespace ns_BSTScatterTableDefaultHashPolicy_Setting_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Setting_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Setting_Hash

// @f4 0x140c9bfd0
namespace ns_BSTScatterTableDefaultHashPolicy_TESAudio_CategoryDuckingType_Hash {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_TESAudio_CategoryDuckingType_Hash(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESAudio_CategoryDuckingType_Hash

// @f4 0x140c9d490
namespace ns_BSTEventSource_BGSHotloadCompletedEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BGSHotloadCompletedEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSHotloadCompletedEvent_RegisterSink

// @f4 0x140c9d640
namespace ns_BSTEventSource_MenuModeCounterChangedEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_MenuModeCounterChangedEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_MenuModeCounterChangedEvent_RegisterSink

// @f4 0x140c9d7f0
namespace ns_BSTScatterTableBase_Rehash_TESAudio {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESAudio_9(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESAudio();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESAudio() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESAudio_9(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESAudio

// @f4 0x140c9d900
namespace ns_BSTScatterTableBase_Rehash_TESAudio_2 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_TESAudio_2
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_TESAudio_2* next;
};

struct Table_BSTScatterTableBase_Rehash_TESAudio_2
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_TESAudio_2* entries;
};

void BSTScatterTableKernel_SetAt_TESAudio_10(Table_BSTScatterTableBase_Rehash_TESAudio_2* table, Entry_BSTScatterTableBase_Rehash_TESAudio_2* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_TESAudio_2* source);

void BSTScatterTableBase_Rehash_TESAudio_2(Table_BSTScatterTableBase_Rehash_TESAudio_2* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_TESAudio_2* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_TESAudio_2* entries = (Entry_BSTScatterTableBase_Rehash_TESAudio_2*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_TESAudio_2), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_TESAudio_2* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_TESAudio_10(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESAudio_2

// @f4 0x140c9da10
namespace ns_BSTScatterTableBase_Rehash_TESAudio_3 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESAudio_11(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESAudio_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESAudio_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESAudio_11(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESAudio_3

// @f4 0x140c9db20
namespace ns_BSTScatterTableBase_Rehash_TESAudio_4 {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_TESAudio_4();
};

extern void* ScrapHeap_Allocate_u_int64_u_int64(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_TESAudio_12(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_TESAudio_4()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate_u_int64_u_int64(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_TESAudio_12(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESAudio_4

// @f4 0x140c9dbf0
namespace ns_BSTScatterTableBase_Rehash_TESAudio_5 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESAudio_13(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESAudio_5();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESAudio_5() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESAudio_13(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESAudio_5

// @f4 0x140c9dd00
namespace ns_BSTScatterTableBase_Rehash_TESAudio_6 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESAudio_14(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESAudio_6();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESAudio_6() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESAudio_14(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESAudio_6

// @f4 0x140c9de10
namespace ns_BSTScatterTableBase_Rehash_TESAudio_7 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESAudio_15(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESAudio_7();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESAudio_7() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESAudio_15(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESAudio_7

// @f4 0x140c9df20
namespace ns_BSTScatterTableBase_Rehash_TESAudio_8 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_TESAudio_8
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_TESAudio_8* next;
};

struct Table_BSTScatterTableBase_Rehash_TESAudio_8
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_TESAudio_8* entries;
};

void BSTScatterTableKernel_SetAt_TESAudio_16(Table_BSTScatterTableBase_Rehash_TESAudio_8* table, Entry_BSTScatterTableBase_Rehash_TESAudio_8* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_TESAudio_8* source);

void BSTScatterTableBase_Rehash_TESAudio_8(Table_BSTScatterTableBase_Rehash_TESAudio_8* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_TESAudio_8* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_TESAudio_8* entries = (Entry_BSTScatterTableBase_Rehash_TESAudio_8*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_TESAudio_8), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_TESAudio_8* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_TESAudio_16(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESAudio_8

// @f4 0x140c9e030
namespace ns_BSTSmartPointerIntrusiveRefCount_ChildMarkerSet_Release {
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_ChildMarkerSet_Release(RefCounted* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        BSTScatterTableBase_dtor_PipboyMapData(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_ChildMarkerSet_Release

// @f4 0x140c9e080
namespace ns_BSTSmartPointerIntrusiveRefCount_TESAudio_RepeaterData_Release {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_TESAudio_RepeaterData_Release(char* arg0)
{
    if (arg0 != 0) {
        long value1 = _InterlockedDecrement(reinterpret_cast<long*>(arg0));
        if (value1 == 0) {
            uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x4));
            if (value2 != 0xFFFFFFFF) {
                BSSoundHandle_FadeOutAndRelease((arg0 + 0x4), 0x1F4);
            }
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(arg0, false);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_TESAudio_RepeaterData_Release

// @f4 0x140c9e0e0
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_TESAudio_VoiceCategoryMgmt_SpeechEntry {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release_TESAudio_VoiceCategoryMgmt_SpeechEntry(RefCounted* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_TESAudio_VoiceCategoryMgmt_SpeechEntry

// @f4 0x140c9e140
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Remove {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize8(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x8);
    entries->size -= count;
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_Remove

// @f4 0x140c9e1c0
namespace ns_BSTArray_Remove_TESAudio {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

namespace TESAudio { namespace VoiceCategoryMgmt {
class SpeechEntry {
public:
    long refCount;
    static void operator delete(void* storage) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
};
}}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> SpeechPtr;

extern void BSTArray_DestructItems_TESAudio(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x140c9e1c0
void BSTArray<SpeechPtr, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        SpeechPtr* next = static_cast<SpeechPtr*>(data);
        if (next) {
            for (unsigned i = 0, count = size; i < count; ++i, ++next)
                next->~SpeechPtr();
            size = 0;
        }
    } else {
        BSTArray_DestructItems_TESAudio(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(SpeechPtr));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_TESAudio

// @f4 0x140c9e290
namespace ns_BSTHashMapBase_Remove_u_int_TESAudio {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_2(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_u_int_TESAudio(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_2(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_u_int_TESAudio

// @f4 0x140c9e2e0
namespace ns_BSTHashMapBase_Remove_TESAudio {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_4(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_TESAudio(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_4(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESAudio

// @f4 0x140c9e330
namespace ns_BSTHashMapBase_Remove_TESAudio_2 {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_5(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_TESAudio_2(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_5(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESAudio_2

// @f4 0x140c9e380
namespace ns_BSTScatterTableKernel_Remove_TESAudio {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_TESAudio(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_2(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESAudio

// @f4 0x140c9e3a0
namespace ns_BSTScatterTableKernel_Remove_TESAudio_2 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_3(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_TESAudio_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_3(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESAudio_2

// @f4 0x140c9e3c0
namespace ns_BSTScatterTableKernel_Remove_TESAudio_3 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_4(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_TESAudio_3(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_4(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESAudio_3

// @f4 0x140c9e3e0
namespace ns_BSTScatterTableKernel_Remove_TESAudio_4 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_5(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_TESAudio_4(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_5(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESAudio_4

// @f4 0x140c9e400
namespace ns_BSTScatterTableKernel_Remove_TESAudio_5 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_6(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_TESAudio_5(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_6(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESAudio_5

// @f4 0x140c9e420
namespace ns_BSTArray_RemoveAt_TESAudio {
namespace TESAudio {
namespace VoiceCategoryMgmt {
class SpeechEntry;
}
}

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140c9e420
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace ns_BSTArray_RemoveAt_TESAudio

// @f4 0x140c9e490
namespace ns_BSTHashMapBase_RemoveAt_u_int_BSSoundHandle {
// BSTHashMapBase_RemoveAt_u_int_BSSoundHandle: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_TESAudio(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_u_int_BSSoundHandle(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_u_int_BSSoundHandle(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_TESAudio(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_u_int_BSSoundHandle

// @f4 0x140c9e4f0
namespace ns_BSTScatterTableKernel_RemoveAt_TESAudio {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_TESAudio(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_TESAudio(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_TESAudio(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_TESAudio

// @f4 0x140c9e520
namespace ns_BSTScatterTableBase_RemoveAtImpl_u_int_BSSoundHandle {
// BSTScatterTableBase_RemoveAtImpl_u_int_BSSoundHandle: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_TESAudio(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_u_int_BSSoundHandle(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_u_int_BSSoundHandle(const uint32_t& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_TESAudio(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_u_int_BSSoundHandle

// @f4 0x140c9e580
namespace ns_BSTScatterTableBase_RemoveAtImpl_TESAudio {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<RefAnimSounds>, ...>
struct ScatterEntry
{
    unsigned int Key;      // +0
    void* Value;           // +8
    ScatterEntry* pNext;   // +0x10
};

// BSTScatterTableBase for animation-sound references
struct ScatterTable
{
    unsigned char gap0;
    unsigned int uiSize;               // +4
    unsigned int uiFree;               // +8
    unsigned int uiLastFree;           // +0xC
    ScatterEntry* pTerminator;         // +0x10
    unsigned char gap18;
    ScatterEntry* pTable;              // +0x20
};

// Iterator of the same table
struct ScatterIterator
{
    ScatterEntry* pCurr;
    ScatterEntry* pEnd;
};

static bool IsEmpty(const ScatterEntry* entry, const ScatterEntry* end)
{
    return entry < end && entry->pNext == nullptr;
}

extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* aiCRC, unsigned int key, int seed);
extern "C" void BSTSmartPointer_operator_assign_TESAudio_2(void* destination, const void* source);
extern "C" void BSTScatterTableEntry_dtor_TESAudio_2(ScatterEntry* entry);

// BSTScatterTableBase<...>::RemoveAtImpl  // src: PC_PDB_2019 0x140170950
ScatterIterator* BSTScatterTableBase_RemoveAtImpl_TESAudio(ScatterTable* table, ScatterIterator* result, const ScatterIterator* where)
{
    ScatterEntry* pCurr = where->pCurr;
    if (pCurr != nullptr)
    {
        ScatterEntry* pNext = pCurr->pNext;
        if (pNext != nullptr)
        {
            if (pNext == table->pTerminator)
            {
                unsigned int aiCRC;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&aiCRC, pCurr->Key, 0);
                ScatterEntry* bucket = &table->pTable[aiCRC & (unsigned __int64)(table->uiSize - 1)];
                if (bucket != pCurr)
                {
                    ScatterEntry* predecessor = bucket;
                    ScatterEntry** link = &bucket->pNext;
                    if (predecessor->pNext != pCurr)
                    {
                        do
                        {
                            predecessor = *link;
                            link = &predecessor->pNext;
                        } while (predecessor->pNext != pCurr);
                    }
                    predecessor->pNext = table->pTerminator;
                }
                pNext = pCurr;
                ++pCurr;
            }
            else
            {
                pCurr->Key = pNext->Key;

                BSTSmartPointer_operator_assign_TESAudio_2(&pCurr->Value, &pNext->Value);
                pCurr->pNext = pNext->pNext;
                if (pNext < pCurr)
                    ++pCurr;
            }
            BSTScatterTableEntry_dtor_TESAudio_2(pNext);
            ++table->uiFree;
        }
        while (IsEmpty(pCurr, where->pEnd))
            ++pCurr;
    }
    ScatterEntry* pEnd = where->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_TESAudio

// @f4 0x140c9e670
namespace ns_BSTSetBase_RemoveElement_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5 {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_3(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_3(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x140c9e6c0
namespace ns_BSTSetBase_RemoveElement_TESAudio_CategoryDuckingType {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_6(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement_TESAudio_CategoryDuckingType(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_6(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_TESAudio_CategoryDuckingType

// @f4 0x140c9e710
namespace ns_BSTArray_RemoveFast_TESAudio {
void BSTArray_RemoveFast_TESAudio(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_TESAudio

// @f4 0x140c9e770
namespace ns_BSTArray_RemoveFast_TESAudio_2 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_RemoveFast_TESAudio_3(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_TESAudio_2(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_TESAudio_2(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_TESAudio_3(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveFast_TESAudio_2

// @f4 0x140c9e7e0
namespace ns_BSTArray_RemoveFast_TESAudio_3 {
extern void BSTArray_DestructItems_TESAudio(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_TESAudio_3(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_DestructItems_TESAudio(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_TESAudio_3

// @f4 0x140c9e860
namespace ns_BSTScatterTableBase_RemoveImpl_u_int_TESAudio {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_2(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_u_int_TESAudio(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_2(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_u_int_TESAudio

// @f4 0x140c9e8b0
namespace ns_BSTScatterTableBase_RemoveImpl_TESAudio {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_3(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_TESAudio(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_3(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESAudio

// @f4 0x140c9e900
namespace ns_BSTScatterTableBase_RemoveImpl_TESAudio_2 {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_4(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_TESAudio_2(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_4(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESAudio_2

// @f4 0x140c9e950
namespace ns_BSTScatterTableBase_RemoveImpl_TESAudio_3 {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_5(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_TESAudio_3(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_5(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESAudio_3

// @f4 0x140c9e9a0
namespace ns_BSTScatterTableBase_RemoveImpl_TESAudio_CategoryDuckingType {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_6(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_TESAudio_CategoryDuckingType(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESAudio_6(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESAudio_CategoryDuckingType

// @f4 0x140c9ea30
namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF {
// BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF: variadic wrapper that forwards its arguments as a va_list.
void BSStringT_char_128_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list args);

void BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_char_128_FixedLengthMemoryManagementPol_VSPrintF(target, format, args);
}
}   // namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x140c9ea80
namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_Set {
struct _140c9ea80_StaticString {
    char buf[0x80];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool _140c9ea80_StaticString::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x80;
        if (maxLen > 0x80) {
            maxLen = 0x80;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_Set

// @f4 0x140c9ec00
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_9 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESAudio(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESAudio_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESAudio(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_9

// @f4 0x140c9ed50
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_10 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_TESAudio_10(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_10

// @f4 0x140c9eef0
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_11 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESAudio_11(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_TESAudio_3(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESAudio_11(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_TESAudio_3(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_11

// @f4 0x140c9f040
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_12 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESAudio_12(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_TESAudio_4(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESAudio_12(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_TESAudio_4(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_12

// @f4 0x140c9f190
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_13 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESAudio_13(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_TESAudio_5(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESAudio_13(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_TESAudio_5(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_13

// @f4 0x140c9f2e0
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_14 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESAudio_14(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESAudio_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_14

// @f4 0x140c9f430
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_15 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_7(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESAudio_15(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESAudio_7(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_15

// @f4 0x140c9f580
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_16 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_TESAudio_16(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_16

// @f4 0x140c9f710
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSSoundHandle {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9f710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESAudio(HashMap_140c9f710* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESAudio(HashMap_140c9f710* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BSSoundHandle(HashMap_140c9f710* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESAudio(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_TESAudio(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSSoundHandle

// @f4 0x140c9f7a0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundCategory_BGSSoundCategory {
struct HashMap_140c9f7a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESAudio_2(HashMap_140c9f7a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESAudio_2(HashMap_140c9f7a0* map);

void BSTScatterTableBase_SetAtImpl_BGSSoundCategory_BGSSoundCategory(HashMap_140c9f7a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESAudio_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TESAudio_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundCategory_BGSSoundCategory

// @f4 0x140c9f830
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundCategory_TESAudio_SnapTransitionData {
struct HashMap_140c9f830
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESAudio_3(HashMap_140c9f830* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESAudio_3(HashMap_140c9f830* map);

void BSTScatterTableBase_SetAtImpl_BGSSoundCategory_TESAudio_SnapTransitionData(HashMap_140c9f830* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESAudio_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TESAudio_3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundCategory_TESAudio_SnapTransitionData

// @f4 0x140c9f8c0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_float_TESAudio {
struct HashMap_140c9f8c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESAudio_4(HashMap_140c9f8c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESAudio_4(HashMap_140c9f8c0* map);

void BSTScatterTableBase_SetAtImpl_BGSScene_float_TESAudio(HashMap_140c9f8c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESAudio_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TESAudio_4(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSScene_float_TESAudio

// @f4 0x140c9f950
namespace ns_BSTScatterTableBase_SetAtImpl_Setting_TESAudio_DuckingMgmt_InstancedIni {
struct HashMap_140c9f950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESAudio_5(HashMap_140c9f950* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESAudio_5(HashMap_140c9f950* map);

void BSTScatterTableBase_SetAtImpl_Setting_TESAudio_DuckingMgmt_InstancedIni(HashMap_140c9f950* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESAudio_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TESAudio_5(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Setting_TESAudio_DuckingMgmt_InstancedIni

// @f4 0x140c9f9e0
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_9 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9f9e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESAudio_6(HashMap_140c9f9e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESAudio_6(HashMap_140c9f9e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESAudio_9(HashMap_140c9f9e0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESAudio_6(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_TESAudio_6(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_9

// @f4 0x140c9fa70
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_10 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9fa70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESAudio_7(HashMap_140c9fa70* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESAudio_7(HashMap_140c9fa70* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESAudio_10(HashMap_140c9fa70* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESAudio_7(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_TESAudio_7(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_10

// @f4 0x140c9fb00
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9fb00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESAudio_8(HashMap_140c9fb00* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESAudio_8(HashMap_140c9fb00* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType(HashMap_140c9fb00* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESAudio_8(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_TESAudio_8(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_CategoryDuckingType_TESAudio_CategoryDuckingType

// @f4 0x140c9fb90
namespace ns_NonDialogSubCategory_SetCategoryAttenuation {
// Reasoned: six 16-bit slots at 0x10; sets one when the index is in range.
struct NonDialogSubCategory_SetCategoryAttenuation_Object
{
    void NonDialogSubCategory_SetCategoryAttenuation(int32_t index, uint16_t value);

    uint8_t  unk00[0x10];
    uint16_t slots[6]; // 0x10
};

void NonDialogSubCategory_SetCategoryAttenuation_Object::NonDialogSubCategory_SetCategoryAttenuation(int32_t index, uint16_t value)
{
    if (index < 6)
        slots[(uint32_t)index] = value;
}
}   // namespace ns_NonDialogSubCategory_SetCategoryAttenuation

// @f4 0x140c9fba0
namespace ns_NonDialogSubCategory_SetCategoryFrequency {
// Does nothing (an empty override or callback).
void NonDialogSubCategory_SetCategoryFrequency()
{
}
}   // namespace ns_NonDialogSubCategory_SetCategoryFrequency

// @f4 0x140c9fbb0
namespace ns_NonDialogSubCategory_SetCategoryMute {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void NonDialogSubCategory_SetCategoryMute(char* arg0, uint8_t arg1, uint8_t arg2)
{
    if (arg2 != 0) {
        *reinterpret_cast<uint8_t*>((arg0 + 0x1E)) = arg1;
        return;
    }
    *reinterpret_cast<uint8_t*>((arg0 + 0x1F)) = arg1;
}
}   // namespace ns_NonDialogSubCategory_SetCategoryMute

// @f4 0x140c9fbc0
namespace ns_NonDialogSubCategory_SetCategoryPaused {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void NonDialogSubCategory_SetCategoryPaused(char* arg0, uint8_t arg1, uint8_t arg2)
{
    if (arg2 != 0) {
        *reinterpret_cast<uint8_t*>((arg0 + 0x1C)) = arg1;
        return;
    }
    *reinterpret_cast<uint8_t*>((arg0 + 0x1D)) = arg1;
}
}   // namespace ns_NonDialogSubCategory_SetCategoryPaused

// @f4 0x140c9fbd0
namespace ns_NonDialogSubCategory_SetCategoryVolume {
// Does nothing (an empty override or callback).
void NonDialogSubCategory_SetCategoryVolume()
{
}
}   // namespace ns_NonDialogSubCategory_SetCategoryVolume

// @f4 0x140c9fbe0
namespace ns_TESAudio_VoiceCategoryMgmt_DuckingModeManager_SetCooldownMS {
// The state the setter stores into.
struct UnkState_140c9fbe0 {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
};

void TESAudio_VoiceCategoryMgmt_DuckingModeManager_SetCooldownMS(UnkState_140c9fbe0 *state, int32_t value)
{
    state->unk08 = value;
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_DuckingModeManager_SetCooldownMS

// @f4 0x140c9fbf0
namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_SetLength {
struct Object_141d306b0 {
    char unk00[0x88];
    unsigned short width;   // 18
    unsigned short height;  // 1a
};

// src: reasoned; stores the width, capped at 0xffff. Name unknown.
void BSStringT_char_128_FixedLengthMemoryManagementPol_SetLength(Object_141d306b0* object, unsigned long long width)
{
    object->width = (unsigned short)(width <= 0xffff ? width : 0xffff);
}
}   // namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_SetLength

// @f4 0x140c9fc10
namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_SetMaxLength {
// Reasoned: a 16-bit count at 0x8a, clamped.
struct BSStringT_char_128_FixedLengthMemoryManagementPol_SetMaxLength_Object
{
    void BSStringT_char_128_FixedLengthMemoryManagementPol_SetMaxLength(uint64_t count);

    uint8_t  unk00[0x8a];
    uint16_t count; // 0x8a
};

void BSStringT_char_128_FixedLengthMemoryManagementPol_SetMaxLength_Object::BSStringT_char_128_FixedLengthMemoryManagementPol_SetMaxLength(uint64_t value)
{
    count = (uint16_t)(value <= 0xFFFF ? value : 0xFFFF);
}
}   // namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_SetMaxLength

// @f4 0x140c9fc30
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_SetSize {
struct BGSMusicType;  // BGSMusicType

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BGSMusicType*, BSTSmallArrayHeapAllocator<16>>
struct BGSMusicTypePtrArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSMusicTypePtrArraySmall16::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, sizeof(BGSMusicType*));
            } else {
                result = Reallocate(newSize, size, 0, 0, sizeof(BGSMusicType*));
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_SetSize

// @f4 0x140c9fe70
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Swap {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Swap

// @f4 0x140c9feb0
namespace ns_BSTArrayInternal_SwapItems_TESAudio_SnapshotEntry_16_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_TESAudio_SnapshotEntry_16_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_TESAudio_SnapshotEntry_16_Swap

// @f4 0x140c9fed0
namespace ns_BSTEventSource_BGSHotloadCompletedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_TESDataHandler(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_BGSHotloadCompletedEvent_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_BGSHotloadCompletedEvent_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_TESDataHandler(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BGSHotloadCompletedEvent_UnregisterSink

// @f4 0x140ca0070
namespace ns_BSTEventSource_MenuModeCounterChangedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_TESAudio(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_TESAudio(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_MenuModeCounterChangedEvent_UnregisterSink

// @f4 0x140ca0210
namespace ns_TESAudio_VoiceCategoryMgmt_DuckingModeManager_Update {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64(void);

extern bool TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;

extern BSSpinLock TESAudio_DuckingMgmt_DuckingLock;

struct BSActiveTimeState
{
    uint64_t startTime;   // 00
    uint32_t timeout;     // 08
    uint32_t mode;        // 0C
    bool active;          // 10
};

void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);
void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(uint32_t mode, bool active);

void TESAudio_VoiceCategoryMgmt_DuckingModeManager_Update(BSActiveTimeState* state, int32_t force)
{
    bool active = force != 0;
    if (active) {
        if (state->startTime != 0)
            state->startTime = 0;
    } else {
        if (state->startTime == 0) {
            state->startTime = GetTickCount64();
            active = true;
        } else if (state->active) {
            uint64_t elapsed = GetTickCount64() - state->startTime;
            if (elapsed < state->timeout)
                active = true;
        }
    }

    if (state->active == active)
        return;

    if (active) {
        if (state->mode == 2) {
            BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
            TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = true;
            BSReadWriteLock_UnlockWrite(&TESAudio_DuckingMgmt_DuckingLock);
        } else {
            TESAudio_DuckingMgmt_AddRemoveCategoryDucking(state->mode, true);
        }
    } else {
        uint32_t mode = state->mode;
        if (mode == 2) {
            BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
            TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = false;
            BSReadWriteLock_UnlockWrite(&TESAudio_DuckingMgmt_DuckingLock);
        }
        TESAudio_DuckingMgmt_AddRemoveCategoryDucking(mode, false);
    }
    state->active = active;
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_DuckingModeManager_Update

// @f4 0x140ca0310
namespace ns_TESAudio_DuckingMgmt_AttenInstancedIni_UpdateCachedVal {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	float f8;
};

struct Object
{
	char pad00[0x20];
	unsigned short u20;
};

unsigned short BSAudioUtil_ClampAttenDecibels(float);

void TESAudio_DuckingMgmt_AttenInstancedIni_UpdateCachedVal(Object* apThis, Arg1* apArg1)
{
	float v0 = apArg1->f8 * -1.0f;
	unsigned short r0 = BSAudioUtil_ClampAttenDecibels(v0);
	unsigned __int64 v1 = r0;
	apThis->u20 = (unsigned short)v1;
}
}   // namespace ns_TESAudio_DuckingMgmt_AttenInstancedIni_UpdateCachedVal

// @f4 0x140ca0340
namespace ns_UpdateHeartbeatSound {
// src: PC_PDB_2019 layout and sound handle methods
class BSSoundHandle {
public:
    bool IsPlaying() const;
    bool FadeOutAndRelease(unsigned short fadeTimeMS);
    bool Release(bool stopPlayback);
    bool Play();

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

bool BSSoundHandle_Stop(BSSoundHandle* handle); // src: PC_PDB_2019 BSSoundHandle::Stop

// src: RTTI and the sound descriptor form's two virtual tables
class BSISoundDescriptor {
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};

class BGSDefaultObjectManager;

// src: PC_PDB_2019 singleton accessor
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public TESForm,
                               public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    // src: reasoned names for the default objects selected by the two health bands
    enum DefaultObject {
        kHeartbeatFast = 176,
        kHeartbeatSlow = 177
    };

    // src: reasoned name for the default form table
    TESForm* objects[kHeartbeatSlow + 1];
};

// src: PC_PDB_2019 sound handle lookup
class BSAudioManager {
public:
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor,
                        float frequencyShift, unsigned int flags,
                        BSISoundDescriptor::ExtraResolutionData* resolution);
};

BSAudioManager* BSAudioManager_QInstance(); // src: PC_PDB_2019 BSAudioManager::QPlatformInstance

namespace BSAudioUtil {
    unsigned short ClampFadeTimeMS(unsigned int fadeTimeMS); // src: PC_PDB_2019
}

// src: PC_PDB_2019 setting symbols
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow;
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast;
extern SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS;

extern float flastHealthRatio_2; // src: PC_PDB_2019 flastHealthRatio

namespace {

// src: PC_PDB_2019 0x140ca0340
void UpdateHeartbeatSound(float afHealthRatio, BSSoundHandle& arHandle)
{
    if (!(afHealthRatio > 0.0f && !(afHealthRatio > fPlayerHealthHeartbeatSlow.uValue.f)) &&
        arHandle.IsPlaying()) {
        arHandle.FadeOutAndRelease(
            BSAudioUtil::ClampFadeTimeMS(static_cast<unsigned int>(iPlayerHealthHeartbeatFadeMS.uValue.i)));
    } else {
        BGSSoundDescriptorForm* sound = nullptr;
        if (afHealthRatio > fPlayerHealthHeartbeatFast.uValue.f &&
            !(afHealthRatio > fPlayerHealthHeartbeatSlow.uValue.f) &&
            (!(flastHealthRatio_2 > fPlayerHealthHeartbeatFast.uValue.f &&
               !(flastHealthRatio_2 > fPlayerHealthHeartbeatSlow.uValue.f)) || !arHandle.IsPlaying())) {
            sound = static_cast<BGSSoundDescriptorForm*>(
                BGSDefaultObjectManager::QInstance().objects[BGSDefaultObjectManager::kHeartbeatSlow]);
        } else if (afHealthRatio > 0.0f && !(afHealthRatio > fPlayerHealthHeartbeatFast.uValue.f) &&
                   (!(flastHealthRatio_2 > 0.0f && !(flastHealthRatio_2 > fPlayerHealthHeartbeatFast.uValue.f)) ||
                    !arHandle.IsPlaying())) {
            sound = static_cast<BGSSoundDescriptorForm*>(
                BGSDefaultObjectManager::QInstance().objects[BGSDefaultObjectManager::kHeartbeatFast]);
        }

        if (sound) {
            BSSoundHandle_Stop(&arHandle);
            arHandle.Release(true);
            BSAudioManager_QInstance()->GetSoundHandle(arHandle, *sound, 0.0f, 0, nullptr);
            arHandle.bAssumeSuccess = true;
            arHandle.Play();
        }
    }

    flastHealthRatio_2 = afHealthRatio;
}

} // namespace
}   // namespace ns_UpdateHeartbeatSound

// @f4 0x140ca0490
namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_VSPrintF {
struct _140ca0490_BSString {
    uint8_t inlineBuf[0x80];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format(char* fmt, va_list args);
};

int _140ca0490_BSString::Format(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x80;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x142a99640
namespace ns_init_TESAudio_DuckingMgmt_InstancedIni_IILookupLock {
extern int TESAudio_DuckingMgmt_InstancedIni_IILookupLock_uiLockCount;

void init_TESAudio_DuckingMgmt_InstancedIni_IILookupLock()
{
    TESAudio_DuckingMgmt_InstancedIni_IILookupLock_uiLockCount = 0;
}
}   // namespace ns_init_TESAudio_DuckingMgmt_InstancedIni_IILookupLock

// @f4 0x142a99650
namespace ns_init_TESAudio_DuckingMgmt_InstancedIni_IILookupMap {
void atexit_TESAudio_DuckingMgmt_InstancedIni_IILookupMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TESAudio_DuckingMgmt_InstancedIni_IILookupMap()
{
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_InstancedIni_IILookupMap);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_InstancedIni_IILookupMap

// @f4 0x142a99660
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESAudio {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESAudio

// @f4 0x142a996b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAudio {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESAudio()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAudio

// @f4 0x142a996c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_2

// @f4 0x142a996d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_3

// @f4 0x142a996e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_4
