// Functions of game/interface/UIUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiAVObject.h"
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x1412be2b0
namespace ns_UIUtils_PlayPipboySound {
// src: modding community (BSSoundHandle)
struct SoundHandle
{
    uint32_t id;    // 0x00
    bool     unk04;
    uint8_t  state; // 0x05
};

struct AudioManager
{
    void BSAudioManager_GetSoundHandle(SoundHandle* handle, void* sound, float unk, uint32_t flags, void* unk2);
};

AudioManager* BSAudioManager_QInstance();
void                    BSSoundHandle_Play(SoundHandle* handle);

struct SoundOwner
{
    uint8_t unk00[0x20];
    uint8_t sound[1]; // 0x20
};

struct Object
{
    SoundOwner* BGSAudio_GetSoundDescriptor_char();
    void                  UIUtils_PlayPipboySound();
};

// Plays the object's sound, when it has one.
void Object::UIUtils_PlayPipboySound()
{
    SoundOwner* owner = BGSAudio_GetSoundDescriptor_char();
    if (owner)
    {
        SoundHandle handle;
        handle.id = 0xFFFFFFFF;
        handle.unk04 = false;
        handle.state = 0;
        BSAudioManager_QInstance()->BSAudioManager_GetSoundHandle(&handle, owner->sound, 0.0f, 0x12, NULL);
        BSSoundHandle_Play(&handle);
    }
}
}   // namespace ns_UIUtils_PlayPipboySound

// @f4 0x1412be320
namespace ns_UIUtils_PlayMenuSound_char {
class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
};

class BGSSoundDescriptor
{
public:
    virtual ~BGSSoundDescriptor();
};

class BGSSoundDescriptorForm : public TESForm, public BGSSoundDescriptor
{
};

class BGSMusicType
{
public:
    virtual ~BGSMusicType();
};

class BGSMusicTypeForm : public TESForm, public BGSMusicType
{
};

class FollowTargetBase
{
public:
    virtual ~FollowTargetBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class FollowTarget : public FollowTargetBase, public NiAVObject
{
};

struct BSSoundHandle
{
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    bool BSSoundHandle_SetOutputModel(NiAVObject* node);
    bool BSSoundHandle_Play();
};

class BSAudioManager
{
public:
    bool BSAudioManager_GetSoundHandle(BSSoundHandle* handle, BGSSoundDescriptor* descriptor, float delay, uint32_t flags, void* extra);
};

struct MusicRequest
{
    BGSMusicType* type;
    uint32_t priority;
    const char* name;
};

BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor_char(const char* name);
BSAudioManager* BSAudioManager_QInstance();
FollowTarget* BGSAudio_QUIOutputModel();
TESForm* TESForm_GetFormByEditorID_char(const char* name);
void BSMusicEvent_ProcessEvent(MusicRequest* request);

// Plays the sound descriptor with this editor ID at the listener, or queues the music type with that ID.
void UIUtils_PlayMenuSound_char(const char* name)
{
    BGSSoundDescriptorForm* sound = BGSAudio_GetSoundDescriptor_char(name);
    if (sound)
    {
        BSSoundHandle handle;
        BSAudioManager_QInstance()->BSAudioManager_GetSoundHandle(&handle, sound, 0.0f, 0x12, 0);
        handle.BSSoundHandle_SetOutputModel(BGSAudio_QUIOutputModel());
        handle.BSSoundHandle_Play();
    }
    else
    {
        TESForm* form = TESForm_GetFormByEditorID_char(name);
        if (form && form->formType == 0x71)
        {
            MusicRequest request = { static_cast<BGSMusicTypeForm*>(form), 0, "" };
            BSMusicEvent_ProcessEvent(&request);
        }
    }
}
}   // namespace ns_UIUtils_PlayMenuSound_char

// @f4 0x1412be3f0
namespace ns_UIUtils_PlayMenuSound_BGSSoundDescriptorForm {
// src: Bethesda's BSSoundHandle
struct LocalBSSoundHandle
{
    LocalBSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    void BSSoundHandle_SetOutputModel(void* followObject); // SetObjectToFollow
    bool BSSoundHandle_Play();                   // Play

    uint32_t soundID;       // 0x00
    bool     assumeSuccess; // 0x04
    uint8_t  state;         // 0x05
};

// src: Bethesda's BSAudioManager
struct LocalBSAudioManager
{
    static LocalBSAudioManager* BSAudioManager_QInstance(); // GetSingleton
    bool BSAudioManager_GetSoundHandle(LocalBSSoundHandle* handle, void* descriptor, float delay, uint32_t flags, void* extra);
};

struct UIUtils_PlayMenuSound_BGSSoundDescriptorForm_Node
{
    uint8_t unk00[0x20];
    uint8_t object[8]; // 0x20, the scene object
};

UIUtils_PlayMenuSound_BGSSoundDescriptorForm_Node* BGSAudio_QUIOutputModel(); // the player's node

struct UIUtils_PlayMenuSound_BGSSoundDescriptorForm_Sound
{
    uint8_t unk00[0x20];
    uint8_t descriptor[8]; // 0x20
};

// Reasoned: plays a sound descriptor, optionally following the player.
void UIUtils_PlayMenuSound_BGSSoundDescriptorForm(UIUtils_PlayMenuSound_BGSSoundDescriptorForm_Sound* sound, bool followPlayer)
{
    if (sound)
    {
        LocalBSSoundHandle handle;
        LocalBSAudioManager::BSAudioManager_QInstance()->BSAudioManager_GetSoundHandle(&handle, sound->descriptor, 0.0f, 0x12, NULL);
        if (followPlayer)
        {
            UIUtils_PlayMenuSound_BGSSoundDescriptorForm_Node* node = BGSAudio_QUIOutputModel();
            handle.BSSoundHandle_SetOutputModel(node ? node->object : NULL);
        }
        handle.BSSoundHandle_Play();
    }
}
}   // namespace ns_UIUtils_PlayMenuSound_BGSSoundDescriptorForm

// @f4 0x1412be490
namespace ns_UIUtils_PlayMenuSound_PreESM {
extern bool Main_bGameDataLoaded;

// A handle to a playing sound.  src: modding community (BSSoundHandle)
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

// A file path built into a fixed buffer.
struct SoundPath {
    char buffer[0x104];
    const char* text;
};

// A resource id built from a path.
struct ResourceID {
    uint32_t file;
    uint32_t extension;
    uint32_t directory;
};

// The part of the listener that sounds can follow.
struct SoundAnchor {
    uint64_t unknown00;
};

// The object returned as the current listener.
struct Listener {
    uint8_t unknown00[0x30];
};

struct AnchoredListener : Listener, SoundAnchor {
};

const char* BSResource_PrepareName(char* buffer, uint32_t size, const char* name, const char* folder);
void BSResource_ID_ctor_char_BSResourceID(ResourceID* id, const char* path);
void* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandleByFile(void* manager, BSSoundHandle* handle, const ResourceID* id, uint32_t flags, uint8_t priority, const char* name);
bool BSSoundHandle_IsValid(BSSoundHandle* handle);
void BSSoundHandle_SetStaticAttenuation(BSSoundHandle* handle, uint16_t value);
AnchoredListener* BGSAudio_QMainMenuSoundCategory();
void BSSoundHandle_SetSoundCategory(BSSoundHandle* handle, SoundAnchor* anchor, uint32_t delay);
void BSSoundHandle_Play(BSSoundHandle* handle);

// Plays a sound file from the sound folder, following the listener when that option is on.
void UIUtils_PlayMenuSound_PreESM(const char* name, uint32_t value)
{
    BSSoundHandle handle;
    SoundPath path;
    path.text = BSResource_PrepareName(path.buffer, sizeof(path.buffer), name, "sound\\");
    ResourceID id;
    BSResource_ID_ctor_char_BSResourceID(&id, path.text);
    BSAudioManager_GetSoundHandleByFile(BSAudioManager_QInstance(), &handle, &id, 0x12, 0x80, name);
    if (BSSoundHandle_IsValid(&handle)) {
        BSSoundHandle_SetStaticAttenuation(&handle, static_cast<uint16_t>(value));
        if (Main_bGameDataLoaded) {
            BSSoundHandle_SetSoundCategory(&handle, BGSAudio_QMainMenuSoundCategory(), 1000);
        }
        BSSoundHandle_Play(&handle);
    }
}
}   // namespace ns_UIUtils_PlayMenuSound_PreESM

// @f4 0x1412be590
namespace ns_UIUtils_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool UIUtils_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UIUtils_lambda_3917b636_operator_call

// @f4 0x1412be5e0
namespace ns_UIUtils_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UIUtils_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_UIUtils_lambda_4b841932_operator_call

// @f4 0x1412be980
namespace ns_UIUtils_GetButtonFromUserEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;

bool BSInputDeviceManager_QUsingGamepad(void* object);
bool ControlMap_GetButtonNameFromUserEvent(void* manager, void* arg, uint32_t mode, uint32_t flags, void* extra);
int BSFixedStringCS_QLength(void* object);

bool UIUtils_GetButtonFromUserEvent(void* arg, void* object, uint32_t flags)
{
    bool result = BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager);
    if (result)
    {
        ControlMap_GetButtonNameFromUserEvent(BSTSingletonSDMBase_pinstanceS_ControlMap, arg, 2, flags, object);
    }
    else
    {
        if (!ControlMap_GetButtonNameFromUserEvent(BSTSingletonSDMBase_pinstanceS_ControlMap, arg, 0, flags, object))
            ControlMap_GetButtonNameFromUserEvent(BSTSingletonSDMBase_pinstanceS_ControlMap, arg, 1, flags, object);
    }
    return BSFixedStringCS_QLength(object) != 0;
}
}   // namespace ns_UIUtils_GetButtonFromUserEvent

// @f4 0x1412bea10
namespace ns_UIUtils_GetButtonHTMLFromUserEvent {
struct FixedString {
    const char* text;
};

struct IconEntry {
    FixedString name;
    char glyph;
    IconEntry* next;
};

struct ControllerIconMap {
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const IconEntry* chainEnd;
    size_t allocatorState;
    IconEntry* entries;
};

struct IconKeyPolicy {};
struct InputDeviceManager;
struct ControlMap;
struct LabelOutput;
struct MemoryManager;

extern ControllerIconMap UIUtils_ButtonCodeToCharMap_at_8;
extern InputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

FixedString* BSFixedStringCS_ctor_char(FixedString* name, const char* text);
FixedString* BSFixedStringCS_ctor_2(FixedString* name, const FixedString* source);
void BSFixedStringCS_dtor(FixedString* name);
void BSFixedStringCS_ctor(FixedString* name);
void BSFixedStringCS_operator_assign_2(FixedString* name, const FixedString* source);
const char* BSFixedStringCS_QString(const FixedString* name);
uint32_t BSFixedStringCS_QLength(const FixedString* name);
FixedString* BSFixedString_ctor_char(FixedString* name, const char* text);
void BSFixedString_dtor(FixedString* name);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(ControllerIconMap* map, IconEntry* entries, uint32_t hash,
                   const FixedString& key, const char& glyph, const IconKeyPolicy& policy);
void BSTScatterTableBase_Rehash_BSFixedStringCS_char(ControllerIconMap* map);
void UIUtils_UpdateGamepadDependentButtonCodes(bool gamepad);
bool BSInputDeviceManager_QUsingGamepad(InputDeviceManager* devices);
bool ControlMap_GetButtonNameFromUserEvent(ControlMap* mappings, const FixedString* action, int32_t device, int32_t binding, FixedString* result);
void BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(LabelOutput* output, const char* format, ...);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct LabelBuffer {
    union {
        char local[16];
        char* heap;
    } text;
    size_t length;
    size_t capacity;

    void Initialize()
    {
        capacity = sizeof(text.local) - 1;
        length = 0;
        text.local[0] = '\0';
    }

    const char* Data() const
    {
        return capacity >= sizeof(text.local) ? text.heap : text.local;
    }

    size_t Find(const char* needle, size_t start, size_t count) const
    {
        if (!count && start <= length)
            return start;
        size_t remaining;
        if (start < length && count <= (remaining = length - start)) {
            remaining -= count - 1;
            const char* cursor = Data() + start;
            const char* found;
            while ((found = std::char_traits<char>::find(cursor, remaining, *needle)) != 0) {
                if (!std::char_traits<char>::compare(found, needle, count))
                    return found - Data();
                remaining -= found - cursor + 1;
                cursor = found + 1;
            }
        }
        return static_cast<size_t>(-1);
    }
    void ReleaseHeap() const
    {
        if (capacity >= sizeof(text.local)) {
            char* storage = text.heap;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
        }
    }
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(LabelBuffer* text, const char* data, size_t length);
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(LabelBuffer* result, const LabelBuffer* source, size_t offset, size_t count);

bool UIUtils_GetButtonHTMLFromUserEvent(const FixedString* action, LabelOutput* label, uint32_t fontSize)
{
    if ((UIUtils_ButtonCodeToCharMap_at_8.capacity - UIUtils_ButtonCodeToCharMap_at_8.freeCount) == 0) {
        {
            const char glyph = 'A';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_A");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'B';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_B");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'C';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_X");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'D';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_Y");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'E';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_Select");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'F';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_LS");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'G';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_L1");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'H';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_L3");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'I';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_L2");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'K';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_RS");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'L';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_R1");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'M';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_R3");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'N';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_R2");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'O';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "Xenon_Start");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'a';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_A");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'b';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_Y");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'c';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_X");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'd';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_B");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'f';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_L3");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'g';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_L1");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'i';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_LS");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'j';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_L2");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'l';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_R3");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'm';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_R1");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'n';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_RS");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'o';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_R2");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'p';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_Start");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 's';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "_Dpad_None");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 't';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "DPad_Left");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'u';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "DPad_Right");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'v';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "DPad_Down");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'w';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "DPad_Up");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        {
            const char glyph = 'z';
            FixedString name;
            const FixedString* key = BSFixedStringCS_ctor_char(&name, "PSN_Select");
            IconKeyPolicy policy;
            uint32_t hash;
            BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
            const uint32_t keyHash = hash;
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.entries, keyHash, *key, glyph, policy))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&name);
        }
        UIUtils_UpdateGamepadDependentButtonCodes(BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager));
    }

    FixedString actionName;
    BSFixedStringCS_ctor_2(&actionName, action);
    const char* text = BSFixedStringCS_QString(action);
    LabelBuffer fullName;
    fullName.Initialize();
    const size_t textLength = *text == '\0' ? 0 : strlen(text);
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(&fullName, text, textLength);
    const char separatorChar = ':';
    const size_t separator = fullName.Find(&separatorChar, 0, 1);
    uint32_t bindingIndex = UINT32_MAX;
    if (separator != static_cast<size_t>(-1)) {
        LabelBuffer suffix;
        suffix.Initialize();
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(&suffix, &fullName, separator + 1, static_cast<size_t>(-1));
        bindingIndex = atoi(suffix.Data());

        LabelBuffer prefix;
        prefix.Initialize();
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(&prefix, &fullName, 0, separator);
        FixedString prefixName;
        BSFixedStringCS_operator_assign_2(&actionName, BSFixedStringCS_ctor_char(&prefixName, prefix.Data()));
        BSFixedStringCS_dtor(&prefixName);
        prefix.ReleaseHeap();
        suffix.ReleaseHeap();
    }

    FixedString resolvedName;
    BSFixedStringCS_ctor(&resolvedName);
    char glyph = '\0';
    bool resolved;
    {
        FixedString lookupName;
        const FixedString* lookup = BSFixedStringCS_ctor_char(&lookupName, BSFixedStringCS_QString(&actionName));
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, lookup->text, 0);
        IconEntry* initialIcon = nullptr;
        IconEntry* entries = UIUtils_ButtonCodeToCharMap_at_8.entries;
        if (entries) {
            const size_t bucket = static_cast<size_t>(UIUtils_ButtonCodeToCharMap_at_8.capacity - 1) & hash;
            IconEntry* entry = entries + bucket;
            if (entry && entry->next) {
                const char* key = lookup->text;
                const IconEntry* chainEnd = UIUtils_ButtonCodeToCharMap_at_8.chainEnd;
                do {
                    if (entry->name.text == key) {
                        initialIcon = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        resolved = initialIcon != nullptr;
        if (resolved)
            glyph = initialIcon->glyph;
        BSFixedStringCS_dtor(&lookupName);
    }

    if (!resolved) {
        FixedString controlName;
        const FixedString* control = BSFixedString_ctor_char(&controlName, BSFixedStringCS_QString(&actionName));
        if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
            ControlMap_GetButtonNameFromUserEvent(BSTSingletonSDMBase_pinstanceS_ControlMap, control, 2, bindingIndex, &resolvedName);
        } else if (!ControlMap_GetButtonNameFromUserEvent(BSTSingletonSDMBase_pinstanceS_ControlMap, control, 0, bindingIndex, &resolvedName)) {
            ControlMap_GetButtonNameFromUserEvent(BSTSingletonSDMBase_pinstanceS_ControlMap, control, 1, bindingIndex, &resolvedName);
        }
        resolved = BSFixedStringCS_QLength(&resolvedName) != 0;
        BSFixedString_dtor(&controlName);
        if (!resolved)
            BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(label, "[%s]", BSFixedStringCS_QString(&actionName));
    }

    if (resolved) {
        char glyphPattern[260] = { '\0', '\0' };
        if (fontSize)
            strcat_s(glyphPattern, sizeof(glyphPattern), "<font face='$Controller_Buttons_Inverted' size='%u'>%c</font>");
        else
            strcat_s(glyphPattern, sizeof(glyphPattern), "<font face='$Controller_Buttons_Inverted' size='26'>%c</font>");
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, resolvedName.text, 0);
        auto findIcon = [&]() -> IconEntry* {
            IconEntry* found = nullptr;
            IconEntry* entries = UIUtils_ButtonCodeToCharMap_at_8.entries;
            if (entries) {
                const size_t bucket = static_cast<size_t>(UIUtils_ButtonCodeToCharMap_at_8.capacity - 1) & hash;
                IconEntry* entry = entries + bucket;
                if (entry && entry->next) {
                    const char* key = resolvedName.text;
                    const IconEntry* chainEnd = UIUtils_ButtonCodeToCharMap_at_8.chainEnd;
                    do {
                        if (entry->name.text == key) {
                            found = entry;
                            break;
                        }
                        entry = entry->next;
                    } while (entry && entry != chainEnd);
                }
            }
            return found;
        };
        IconEntry* resolvedIcon = findIcon();
        if (resolvedIcon) glyph = resolvedIcon->glyph;
        if (glyph) {
            if (fontSize)
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(label, glyphPattern, fontSize, static_cast<int>(glyph));
            else
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(label, glyphPattern, static_cast<int>(glyph));
        } else {
            BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(label, "[%s]", BSFixedStringCS_QString(&resolvedName));
        }
    }

    BSFixedStringCS_dtor(&resolvedName);
    fullName.ReleaseHeap();
    fullName.Initialize();
    BSFixedStringCS_dtor(&actionName);
    return resolved;
}
}   // namespace ns_UIUtils_GetButtonHTMLFromUserEvent

// @f4 0x1412c05b0
namespace ns_UIUtils_UpdateGamepadDependentButtonCodes {
struct FixedString { const char* data; };
struct DirectionEntry;
struct ReplaceExisting {};
struct DirectionMap {
    uint32_t allocator;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    DirectionEntry* sentinel;
    void* storage;
    DirectionEntry* buckets;
};

extern DirectionMap UIUtils_ButtonCodeToCharMap_at_8;
FixedString* BSFixedStringCS_ctor_char(FixedString* storage, const char* name);
void BSFixedStringCS_dtor(FixedString* storage);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* internedName, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(DirectionMap* map, DirectionEntry* buckets, uint32_t hash, const FixedString* name, const uint8_t* value, const ReplaceExisting* replace);
void BSTScatterTableBase_Rehash_BSFixedStringCS_char(DirectionMap* map);

inline uint32_t HashDirection(const FixedString& name) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, name.data, 0);
    return hash;
}

void UIUtils_UpdateGamepadDependentButtonCodes(bool alternate) {
    if (!(UIUtils_ButtonCodeToCharMap_at_8.capacity - UIUtils_ButtonCodeToCharMap_at_8.freeCount))
        return;
    if (alternate) {
        {
            FixedString key;
            uint8_t code = 0x74;
            const FixedString* direction = BSFixedStringCS_ctor_char(&key, "Left");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x75;
            const FixedString* direction = BSFixedStringCS_ctor_char(&key, "Right");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x76;
            const FixedString* direction = BSFixedStringCS_ctor_char(&key, "Down");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x77;
            const FixedString* direction = BSFixedStringCS_ctor_char(&key, "Up");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&key);
        }
    } else {
        {
            FixedString key;
            uint8_t code = 0x54;
            const FixedString* direction = BSFixedStringCS_ctor_char(&key, "Left");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x55;
            const FixedString* direction = BSFixedStringCS_ctor_char(&key, "Right");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x56;
            const FixedString* direction = BSFixedStringCS_ctor_char(&key, "Down");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&key);
        }
        {
            FixedString key;
            uint8_t code = 0x57;
            const FixedString* direction = BSFixedStringCS_ctor_char(&key, "Up");
            ReplaceExisting replace;
            const uint32_t keyHash = HashDirection(*direction);
            while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(&UIUtils_ButtonCodeToCharMap_at_8, UIUtils_ButtonCodeToCharMap_at_8.buckets, keyHash, direction, &code, &replace))
                BSTScatterTableBase_Rehash_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8);
            BSFixedStringCS_dtor(&key);
        }
    }
}
}   // namespace ns_UIUtils_UpdateGamepadDependentButtonCodes

// @f4 0x1412c0af0
namespace ns_UIUtils_GetAllButtonsForUserEvent {
extern uint64_t BSTSingletonSDMBase_pinstanceS_ControlMap;
uint64_t ControlMap_GetButtonNameFromUserEvent(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

void UIUtils_GetAllButtonsForUserEvent(uint64_t argument1,uint64_t argument2,uint64_t argument3)

{
  char value1;

  value1 = (char)(ControlMap_GetButtonNameFromUserEvent((uint64_t)(BSTSingletonSDMBase_pinstanceS_ControlMap),(uint64_t)(argument1),(uint64_t)(0),(uint32_t)(0xffffffff),(uint64_t)(argument2)));
  if (value1 == '\0') {
    ControlMap_GetButtonNameFromUserEvent((uint64_t)(BSTSingletonSDMBase_pinstanceS_ControlMap),(uint64_t)(argument1),(uint64_t)(1),(uint32_t)(0xffffffff),(uint64_t)(argument2));
  }
  ControlMap_GetButtonNameFromUserEvent((uint64_t)(BSTSingletonSDMBase_pinstanceS_ControlMap),(uint64_t)(argument1),(uint64_t)(2),(uint32_t)(0xffffffff),(uint64_t)(argument3));
  return;
}
}   // namespace ns_UIUtils_GetAllButtonsForUserEvent

// @f4 0x1412c0b80
namespace ns_UIUtils_KillScreenEffects {
class TESImageSpaceModifier : public TESForm
{
public:
    virtual ~TESImageSpaceModifier();
};

extern void* pPlayer_2;
extern char TESImageSpaceModifier_bAllowGetHit;
extern TESImageSpaceModifier* TESImageSpaceModifier_pGetHit;

void PlayerCharacter_StopLowHealthIMod(void* p);
void ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(TESImageSpaceModifier* m);
void ScreenSplatter_Clear();
TESForm* TESForm_GetFormByNumericID(uint32_t id);

static TESImageSpaceModifier* GetModifier()
{
    if (!TESImageSpaceModifier_bAllowGetHit)
        return 0;
    if (!TESImageSpaceModifier_pGetHit)
        TESImageSpaceModifier_pGetHit = dynamic_cast<TESImageSpaceModifier*>(TESForm_GetFormByNumericID(0x162));
    return TESImageSpaceModifier_pGetHit;
}

void UIUtils_KillScreenEffects()
{
    if (pPlayer_2) {
        PlayerCharacter_StopLowHealthIMod(pPlayer_2);
        ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(GetModifier());
        ScreenSplatter_Clear();
    }
}
}   // namespace ns_UIUtils_KillScreenEffects

// @f4 0x1412c1220
namespace ns_UIUtils_ShowTrainingMenu {
// Does nothing (an empty override or callback).
void UIUtils_ShowTrainingMenu()
{
}
}   // namespace ns_UIUtils_ShowTrainingMenu

// @f4 0x1412c14a0
namespace ns_UIUtils_GetSPECIALActorValueInfo {
extern void* pSPECIAL_ActorValues[]; // a global table of pointers

// Reasoned: entry i of the global table.
void* UIUtils_GetSPECIALActorValueInfo(uint32_t index)
{
    return pSPECIAL_ActorValues[index];
}
}   // namespace ns_UIUtils_GetSPECIALActorValueInfo

// @f4 0x1412c14c0
namespace ns_UIUtils_GetSPECIALActorValueInfoByFormID {
extern "C" {
    extern void* pSPECIAL_ActorValues[];
}

struct UIUtils_GetSPECIALActorValueInfoByFormID_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void* UIUtils_GetSPECIALActorValueInfoByFormID(uint32_t ecx)
{
    void** array = pSPECIAL_ActorValues;
    uint32_t idx = 0xFFFFFFFFU;
    uint32_t i = 0;

    do {
        if (idx != 0xFFFFFFFFU) {
            break;
        }

        UIUtils_GetSPECIALActorValueInfoByFormID_Struct* item = reinterpret_cast<UIUtils_GetSPECIALActorValueInfoByFormID_Struct*>(array[i]);
        if (item->unk14 == ecx) {
            idx = i;
        }

        ++i;
    } while (i < 7);

    return array[idx];
}
}   // namespace ns_UIUtils_GetSPECIALActorValueInfoByFormID

// @f4 0x1412c1500
namespace ns_UIUtils_GetSPECIALIndex {
extern void* pSPECIAL_ActorValues[];

int UIUtils_GetSPECIALIndex(void* object)
{
    int result = -1;
    void** array = pSPECIAL_ActorValues;
    uint32_t i = 0;
    do
    {
        if (result != -1)
            break;
        if (*array == object)
            result = i;
        ++i;
        ++array;
    } while (i < 7);
    return result;
}
}   // namespace ns_UIUtils_GetSPECIALIndex

// @f4 0x1412c1680
namespace ns_UIUtils_GetPlayerHPGain {
// UIUtils::GetPlayerHPGain: the health the player's active effects will still restore, summed over the effects whose
// conditions hold.

class Actor;
class MagicItem;

class TESObjectREFR;

class TESCondition
{
public:
    bool IsTrue(TESObjectREFR* apSubject, TESObjectREFR* apTarget) const;
};

class EffectSetting
{
public:
    bool CheckConditions(TESObjectREFR* apSubject, TESObjectREFR* apTarget);

    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x70); }
    bool QHideInUI() const { return ((QFlags() >> 15) & 1) != 0; }
};

class EffectItem
{
public:
    EffectSetting* QEffectSetting() const { return *reinterpret_cast<EffectSetting* const*>(reinterpret_cast<const char*>(this) + 0x10); }
    const TESCondition& QConditions() const { return *reinterpret_cast<const TESCondition*>(reinterpret_cast<const char*>(this) + 0x20); }
};

class ActiveEffect
{
public:

    MagicItem* QSpell() const { return *reinterpret_cast<MagicItem* const*>(reinterpret_cast<const char*>(this) + 0x48); }
    EffectItem* QEffect() const { return *reinterpret_cast<EffectItem* const*>(reinterpret_cast<const char*>(this) + 0x50); }
    float QMagnitude() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x78); }
    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x84); }
    bool QDispelled() const { return ((QFlags() >> 18) & 1) != 0; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    struct iterator
    {
        T* p;
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& r) const { return p != r.p; }
    };
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;   // 00
    unsigned char ucIterating;                                               // 18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

};

class PlayerCharacter
{
public:
    MagicTarget& QMagicTarget() { return *reinterpret_cast<MagicTarget*>(reinterpret_cast<char*>(this) + 0x110); }
    TESObjectREFR* QRef() { return reinterpret_cast<TESObjectREFR*>(this); }
};

extern PlayerCharacter* pPlayer_2;   // the player

namespace UIUtils
{
    float GetEffectHPGain(MagicItem* apSpell, EffectItem* apEffect, float afMagnitude);
    float GetPlayerHPGain();
}

// src: PC_PDB_2019 0x1412c1680
float UIUtils::GetPlayerHPGain()
{
    float fTotal = 0.0f;
    ActiveEffectList* pList = pPlayer_2->QMagicTarget().GetActiveEffectList();
    if (pList)
    {
        ++pList->ucIterating;
        typedef BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::iterator It;
        for (It it = pList->DataA.ibegin(), itEnd = pList->DataA.iend(); it != itEnd; ++it)
        {
            EffectItem* pItem = it->get() ? it->get()->QEffect() : 0;
            if (pItem && !pItem->QEffectSetting()->QHideInUI()
                && pItem->QConditions().IsTrue(pPlayer_2->QRef(), pPlayer_2->QRef())
                && pItem->QEffectSetting()->CheckConditions(pPlayer_2->QRef(), pPlayer_2->QRef()))
            {
                fTotal += GetEffectHPGain(it->get()->QSpell(), pItem, it->get()->QMagnitude());
            }
        }
        --pList->ucIterating;
    }
    return fTotal;
}
}   // namespace ns_UIUtils_GetPlayerHPGain

// @f4 0x1412c1780
namespace ns_UIUtils_GetMouseScreenPos {
extern void* UIUtils_pScreenTarget;
extern void* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern uint8_t UIUtils_bMouseOverScreen;
extern float UIUtils_fMouseScreenX;
extern float UIUtils_fMouseScreenY;

uint8_t UIUtils_GetMouseScreenPos(uint32_t* a, uint32_t* b) {
    *b = 0;
    *a = 0;
    if (UIUtils_pScreenTarget == nullptr) {
        return 0;
    }
    void* host = BSTSingletonSDMBase_pinstanceS_MenuCursor;
    if (*(uint32_t*)((uint8_t*)host + 0x50) > 0) {
        *(float*)a = UIUtils_fMouseScreenX;
        *(float*)b = UIUtils_fMouseScreenY;
        return UIUtils_bMouseOverScreen;
    }
    return 0;
}
}   // namespace ns_UIUtils_GetMouseScreenPos

// @f4 0x1412c17d0
namespace ns_UIUtils_GetRefractionOffset {
extern void* UIUtils_pScreenTarget;
extern void* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern uint8_t UIUtils_bMouseOverScreen;
extern float UIUtils_fRefractionOffsetX;
extern float UIUtils_fRefractionOffsetY;

uint8_t UIUtils_GetRefractionOffset(uint32_t* a, uint32_t* b) {
    *b = 0;
    *a = 0;
    if (UIUtils_pScreenTarget == nullptr) {
        return 0;
    }
    void* host = BSTSingletonSDMBase_pinstanceS_MenuCursor;
    if (*(uint32_t*)((uint8_t*)host + 0x50) > 0) {
        *(float*)a = UIUtils_fRefractionOffsetX;
        *(float*)b = UIUtils_fRefractionOffsetY;
        return UIUtils_bMouseOverScreen;
    }
    return 0;
}
}   // namespace ns_UIUtils_GetRefractionOffset

// @f4 0x1412c1820
namespace ns_UIUtils_SetScreenGeometry {
extern void* UIUtils_pScreenTarget;

void UIUtils_SetScreenGeometry(void* rcx)
{
    UIUtils_pScreenTarget = rcx;
}
}   // namespace ns_UIUtils_SetScreenGeometry

// @f4 0x1412c1ce0
namespace ns_UIUtils_ShouldShowModSlot {
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// Operator() of the two capture objects used below.
extern "C" int UIUtils_lambda_c394edef_operator_call(void* captures, const void* element);
extern "C" int UIUtils_lambda_bf8b45bd_operator_call(void* captures, const void* form);

// Array of loose-mod container references: src: reasoned
struct LooseModArray {
    char pad0[8];
    const void** pBuffer;
    char pad10[8];
    uint32_t iSize;

    bool empty() const { return iSize == 0; }
    const void** begin() const { return empty() ? nullptr : pBuffer; }
    const void** end() const { return empty() ? nullptr : pBuffer + iSize; }
};

// One form array inside the data handler: src: reasoned
struct FormArray {
    void* pBuffer;
    uint32_t capacity;
    char padC[4];
    uint32_t iSize;

    bool empty() const { return iSize == 0; }
    const void** begin() const { return empty() ? nullptr : (const void**)pBuffer; }
    const void** end() const { return empty() ? nullptr : (const void**)pBuffer + iSize; }
};

struct DataHandler {
    char pad0[0xdd0];
    FormArray forms;
};

// References captured for the two scan helpers: src: reasoned
struct ModSlotCaptures {
    void* firstRef;
    void* secondRef;
    void* thirdRef;
    void* resultRef;
};

// UIUtils::ShouldShowModSlot  // src: PDB 1.10.155
bool UIUtils_ShouldShowModSlot(const void* apKeyword, const void* apItem, const void* apStack,
                   const LooseModArray* arLooseModContainersA)
{
    bool result = false;
    bool bretVal = false;

    ModSlotCaptures captures;
    captures.firstRef = (void*)&apItem;
    captures.secondRef = (void*)&bretVal;
    captures.thirdRef = (void*)&apKeyword;

    const void** pMod = arLooseModContainersA->begin();
    const void** pModEnd = arLooseModContainersA->end();
    if (pMod != pModEnd) {
        do {
            if (UIUtils_lambda_c394edef_operator_call(&captures, pMod) != 1)
                break;
            ++pMod;
        } while (pMod != pModEnd);
        result = bretVal;
        if (result)
            goto done;
    }

    captures.firstRef = (void*)&apStack;
    captures.secondRef = (void*)&apKeyword;
    captures.thirdRef = (void*)&apItem;
    captures.resultRef = (void*)&bretVal;

    DataHandler* handler = (DataHandler*)BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    const void** pForm = handler->forms.begin();
    const void** pFormEnd = handler->forms.end();
    if (pForm != pFormEnd) {
        do {
            if (*pForm != nullptr && UIUtils_lambda_bf8b45bd_operator_call(&captures, *pForm) == 0)
                break;
            ++pForm;
        } while (pForm != pFormEnd);
        return bretVal;
    }

done:
    return result;
}
}   // namespace ns_UIUtils_ShouldShowModSlot

// @f4 0x1412c2120
namespace ns_UIUtils_lambda_a7279062_operator_call {
uint8_t UIUtils_ShouldShowModSlot(char*, char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t UIUtils_lambda_a7279062_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value3 = *reinterpret_cast<char**>((value2 + 0x8));
    uint8_t result4 = UIUtils_ShouldShowModSlot(arg1, value2, value3, value1);
    char* value5 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint8_t*>(value5) = result4;
    char* value6 = *reinterpret_cast<char**>(arg0);
    uint8_t value7 = *reinterpret_cast<uint8_t*>(value6);
    bool value8 = value7 == 0;
    return value8;
}
}   // namespace ns_UIUtils_lambda_a7279062_operator_call

// @f4 0x1412c2160
namespace ns_PlayerHasWeapons {
struct Query {
    bool* found;
    void** value;
};

struct Task {
    void* object;
    Query* query;
};

struct Context {
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[0x18];
    void* unk78;
};

struct Manager {
    uint8_t unk00[0xf8];
    Context* context;
};

extern Manager* pPlayer_2;

void BSReadWriteLock_LockForRead(void* listener);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd(void* notifier, Query* query);
void BSReadWriteLock_UnlockRead(void* listener);
void* TESObjectREFR_HasContainer(Manager* manager);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_b99633af(void* object, Task* task);

bool PlayerHasWeapons(void* param)
{
    bool found = false;
    Query query = { &found, &param };

    Manager* manager = pPlayer_2;
    Context* context = manager->context;
    if (context)
    {
        void* listener = &context->unk78;
        BSReadWriteLock_LockForRead(listener);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd(&context->unk58, &query);
        if (listener)
            BSReadWriteLock_UnlockRead(listener);
    }
    else
    {
        void* object = TESObjectREFR_HasContainer(manager);
        if (object)
        {
            Task task;
            task.object = BGSInventoryItem_GetScratchItem();
            task.query = &query;
            TESContainer_ForEachContainerObject_lambda_b99633af(object, &task);
        }
    }
    return found;
}
}   // namespace ns_PlayerHasWeapons

// @f4 0x1412c2240
namespace ns_UIUtils_lambda_d5ef2ffd_operator_call {
uint64_t TESForm_GetFormComponent_2(uint64_t, uint32_t, bool);
uint64_t HasNullMods(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t pPlayer_2;

bool UIUtils_lambda_d5ef2ffd_operator_call(uint64_t arg1, uint64_t arg2)
{
    bool result;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value191 = *reinterpret_cast<const uint8_t*>(value101 + 0x1a);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value231) = static_cast<uint8_t>(value191 == 0x2b);
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value361 = *reinterpret_cast<const uint8_t*>(value331);
    if (!(value361 == 0)) {
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult491 = TESForm_GetFormComponent_2(value411, 0x41505041, value191 == 0x2b);
        if (!(callResult491 == 0)) {
            const uint32_t value591 = *reinterpret_cast<const uint32_t*>(callResult491 + 0x10);
            if (!(value591 == 0)) {
                const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value691 = pPlayer_2;
                const uint64_t value791 = *reinterpret_cast<const uint64_t*>(value651);
                const uint64_t callResult851 = HasNullMods(value791, value691, arg2, callResult491);
                const uint64_t value901 = *reinterpret_cast<const uint64_t*>(arg1);
                *reinterpret_cast<uint8_t*>(value901) = static_cast<uint8_t>(callResult851);
            } else {
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1);
                *reinterpret_cast<uint8_t*>(value971) = 0;
            }
        } else {
            const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1);
            *reinterpret_cast<uint8_t*>(value971) = 0;
        }
    }
    const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value1131 = *reinterpret_cast<const uint8_t*>(value1031);
    result = value1131 == static_cast<uint8_t>(0);
    return result;
}
}   // namespace ns_UIUtils_lambda_d5ef2ffd_operator_call

// @f4 0x1412c22d0
namespace ns_ReferenceHasArmor {
// src: reasoned names from the inventory entry layout and armor form type.
struct ArmorQuery;
struct FormProperty;
struct InventorySource;
struct ArmorComponent {
    virtual void Unresolved();
    virtual bool Matches(ArmorQuery* query, bool useDefault);
};

struct InventoryObject {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint16_t unknown18;
    uint8_t formType;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t unknown0F8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;
    uint64_t unknown1C8;
    uint64_t unknown1D0;
    uint64_t unknown1D8;
    uint64_t unknown1E0;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    uint64_t unknown1F8;
    uint64_t unknown200;
    uint64_t unknown208;

    ArmorComponent armorComponent;
};

struct InventoryEntry {
    InventoryObject* object;
    void* stacks;
};

// src: reasoned name for the inventory entry iterator.
struct InventoryIterator {
    InventoryEntry* entry;

    bool operator!=(const InventoryIterator& other) const { return entry != other.entry; }
    InventoryEntry& operator*() const { return *entry; }
    InventoryIterator& operator++()
    {
        ++entry;
        return *this;
    }
};

// src: reasoned name for the inventory entry range.
struct InventoryRange {
    InventoryIterator first;
    InventoryIterator last;

    InventoryIterator begin() const { return first; }
    InventoryIterator end() const { return last; }
};

struct AttachParentData {
    uint64_t unknown00;
    uint64_t unknown08;
    uint32_t count;
};

struct InventoryList {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    uint32_t unknown6C;
    uint64_t unknown70;
    BSSpinLock lock;
};

struct InventoryOwner {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    uint64_t unknownC0;
    uint64_t unknownC8;
    uint64_t unknownD0;
    uint64_t unknownD8;
    uint64_t unknownE0;
    uint64_t unknownE8;
    uint64_t unknownF0;

    InventoryList* inventory;
};

AttachParentData* TESForm_GetFormComponent_2(InventoryObject* object, uint32_t tag);
FormProperty* BGSInventoryItem_GetScratchItem();
ArmorQuery* PowerArmor_GetArmorKeyword();
InventorySource* TESObjectREFR_HasContainer(InventoryOwner* owner);
bool HasNullMods(FormProperty* property, InventoryOwner* owner, InventoryEntry* entry,
                  AttachParentData* parents);
void TESContainer_ForEachContainerObject_lambda_486639bd(InventorySource* source, const void* visitor);
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// src: modding community for the form type and record tag.
static const uint8_t armorFormType = 0x1D;
static const uint32_t attachParentArrayTag = 0x41505041;

// src: reasoned name for a search through armor entries.
bool ReferenceHasArmor(InventoryOwner* owner, bool expected, FormProperty* property)
{
    bool found = false;
    auto visit = [&found, &property, &owner, &expected](InventoryEntry& entry) {
        found = entry.object->formType == armorFormType;
        if (found) {
            AttachParentData* parents = TESForm_GetFormComponent_2(entry.object, attachParentArrayTag);
            if (parents && parents->count)
                found = HasNullMods(property, owner, &entry, parents);
            else
                found = false;
        } else {
            found = false;
        }

        if (found) {
            InventoryObject* object = entry.object;
            const bool actual = object->armorComponent.Matches(PowerArmor_GetArmorKeyword(), false);
            const bool matches = expected == actual;
            found = matches;
            if (matches)
                return true;
        }
        return false;
    };

    InventoryList* inventory = owner->inventory;
    if (inventory) {
        struct LockState {
            BSSpinLock* lock;
        };
        LockState guard = {&inventory->lock};
        BSReadWriteLock_LockForRead(guard.lock);
        InventoryRange range;
        uint32_t count = inventory->entries.size;
        range.last.entry = nullptr;
        range.first = range.last;
        if (count) {
            range.first.entry = static_cast<InventoryEntry*>(inventory->allocator.data);
            range.last.entry = range.first.entry + count;
        }
        for (InventoryEntry& entry : range) {
            if (visit(entry))
                break;
        }
        if (guard.lock)
            BSReadWriteLock_UnlockRead(guard.lock);
    } else {
        InventorySource* source = TESObjectREFR_HasContainer(owner);
        if (source) {
            struct FallbackVisitor {
                FormProperty* property;
                decltype(visit)* visitEntry;
            };
            FallbackVisitor fallback = {BGSInventoryItem_GetScratchItem(), &visit};
            TESContainer_ForEachContainerObject_lambda_486639bd(source, &fallback);
        }
    }
    return found;
}
}   // namespace ns_ReferenceHasArmor

// @f4 0x1412c2490
namespace ns_UIUtils_lambda_94c0b251_operator_call {
struct VObj { void* vt; };
struct Form { char pad[0x1a]; unsigned char formType; char pad2[0x210 - 0x1b]; VObj* comp; };
struct Comp { void* vt; };
struct CompVT { void* v0; char (*Get)(Form**, void*, int); };
struct Data { char pad[0x10]; int count; };
Data* TESForm_GetFormComponent_2(Form*, unsigned int);
void* PowerArmor_GetArmorKeyword();
bool HasNullMods(void*, void*, Form**, Data*);
struct Caps {
    bool* result; void** a; void** b; char* want;
    bool UIUtils_lambda_94c0b251_operator_call(Form** form);
};
bool Caps::UIUtils_lambda_94c0b251_operator_call(Form** form) {
    *result = (*form)->formType == 0x1d;
    Data* d;
    if (*result && (d = TESForm_GetFormComponent_2(*form, 0x41505041)) != 0 && d->count) {
        *result = HasNullMods(*a, *b, form, d);
    } else {
        *result = false;
    }
    if (*result) {
        Form* f = *form;
        void** vt = (void**)f->comp;
        char v = ((char (*)(void*, void*, int))vt[1])(&f->comp, PowerArmor_GetArmorKeyword(), 0);
        *result = *want == v;
    }
    return !*result;
}
}   // namespace ns_UIUtils_lambda_94c0b251_operator_call

// @f4 0x1412c26b0
namespace ns_UIUtils_lambda_bf8b45bd_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;

struct Object
{
    uint8_t pad0[0x10];
    unsigned int m10;
    uint8_t pad14[0x6];
    unsigned char m1a;
    uint8_t pad1b[0x3d];
    unsigned char m58;
    uint8_t pad59[0x7];
    Object2* m60;
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
    uint8_t pad1b[0x95];
    unsigned char mb0;
    uint8_t padb1[0xf];
    unsigned short mc0;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
    Object7* m10;
    Object11* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    void* m0;
    Object9* m8;
};

struct Object9
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object10
{
    uint8_t pad0[0xb18];
    void* mb18;
};

struct Object11
{
    unsigned char m0;
};

extern void* pPlayer_2;
extern void* nsUIUtils_pModdedObject;
extern void* nsUIUtils_pModdedInstanceData;
Object10* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void* BGSInventoryItem_GetInstanceData(void*, int);
unsigned char BGSMod_Attachment_Mod_CanBeUsedOnForm(void*, void*, void*);
unsigned char BGSTypedKeywordValueArray_4_HasKeyword(void*, void*);
void* BGSKeyword_GetTypedKeywordByIndex(int, int);
void* ConditionCheckParams_ctor_TESForm(void*, void*, void*, int);
unsigned char TESCondition_IsTrueForAllButFunction(Object6*, void*, int);

unsigned int UIUtils_lambda_bf8b45bd_operator_call(Object3* apArg1, Object* apArg2)
{
    unsigned char tmp[112];
    if (apArg2 != 0 && apArg2->m1a == 0x8f)
    {
        if ((((uint8_t)(apArg2->m10 >> 5) & 1)) == 0)
        {
            void* value15 = apArg2->m60;
            if ((value15 != 0 && apArg2->m60->m1a == 0x90) && apArg1->m0->m0 != 0)
            {
                Object2* value = apArg2->m60;
                void* result = BGSKeyword_GetTypedKeywordByIndex(0 + 2, apArg2->m60->mc0);
                if ((void*)result == (void*)apArg1->m8->m0)
                {
                    Object6* sub = (Object6*)&apArg2->m58;
                    unsigned char value8 = 1;
                    if (sub->m0 != 0)
                    {
                        nsUIUtils_pModdedObject = apArg1->m10->m0->m0;
                        void* result2 = BGSInventoryItem_GetInstanceData(apArg1->m10->m0, 0);
                        nsUIUtils_pModdedInstanceData = result2;
                        ConditionCheckParams_ctor_TESForm(tmp, pPlayer_2, pPlayer_2, 0);
                        value8 = TESCondition_IsTrueForAllButFunction(sub, tmp, 0x11c0);
                        nsUIUtils_pModdedObject = 0;
                        nsUIUtils_pModdedInstanceData = 0;
                    }
                    void* hoist0 = apArg1->m10->m0->m8->m18;
                    unsigned char result5 = BGSMod_Attachment_Mod_CanBeUsedOnForm(value, apArg1->m10->m0->m0, hoist0);
                    Object10* result6 = (Object10*)BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
                    unsigned char result7 = BGSTypedKeywordValueArray_4_HasKeyword(&value->mb0, result6->mb18);
                    if ((value8 != 0 && result5 != 0) && result7 == 0)
                    {
                        apArg1->m18->m0 = 1;
                    }
                }
            }
        }
    }
    return (apArg1->m18->m0 == 0);
}
}   // namespace ns_UIUtils_lambda_bf8b45bd_operator_call

// @f4 0x1412c2850
namespace ns_UIUtils_lambda_e897b703_operator_call {
inline bool QFormFlag7(const TESForm* apForm) { return ((apForm->iFormFlags >> 7) & 1) != 0; }

class ExtraDataList;
class TESObjectMISC;

class BGSKeyword
{
public:
    enum KeywordType { kAttachPoint = 2 };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

namespace BGSMod {
namespace Attachment {
class Mod
{
public:
    bool CanBeUsedOnForm(TESForm* apForm, const ExtraDataList& arExtraData) const;
    TESObjectMISC* GetLooseMod() const;

    char pad000[0xc0];
    unsigned short attachPointIndex;
};
}
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

class TESDataHandler
{
public:
    template <class Visitor>
    __forceinline void ForEachMod(const Visitor& arVisitor)
    {
        objectMods.ForEach(arVisitor);
    }

    char pad000[0xde8];
    BSTArray<BGSMod::Attachment::Mod*> objectMods;
};

extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

template <class T>
class BSTSmartPointer
{
public:
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }
    T* pObject;
};

struct InventoryStack
{
    char pad000[0x18];
    BSTSmartPointer<ExtraDataList> extraData;
};

struct InventoryItem
{
    TESForm* form;
    InventoryStack* stack;
};

struct LooseModVisitor
{
    InventoryItem*& item;
    bool& found;
    BGSKeyword*& point;
    TESForm* looseMod;

    __forceinline bool operator()(BGSMod::Attachment::Mod* apMod) const
    {
        const bool canUse = apMod->CanBeUsedOnForm(item->form, *item->stack->extraData);
        found = apMod->GetLooseMod() == reinterpret_cast<TESObjectMISC*>(looseMod) &&
            BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint, apMod->attachPointIndex) == point;
        return !(canUse && found);
    }
};

class lambda_e897b7032234fdf5e4fb1febde4e09fb
{
public:
    int operator()(const InventoryItem& arItem) const;

    InventoryItem** targetItem;
    bool* foundLooseMod;
    BGSKeyword** attachPoint;
};

// src: PC_PDB_2019 0x1412c2850
int lambda_e897b7032234fdf5e4fb1febde4e09fb::operator()(const InventoryItem& arItem) const
{
    const unsigned char kMiscForm = 0x23;
    const unsigned int kLooseModFlag = 1u << 7;
    TESForm* looseMod = arItem.form;
    if (!looseMod || looseMod->cFormType != kMiscForm || !QFormFlag7(looseMod))
        return 0;

    const LooseModVisitor visitor = { *targetItem, *foundLooseMod, *attachPoint, looseMod };
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachMod(visitor);
    return !*foundLooseMod;
}
}   // namespace ns_UIUtils_lambda_e897b703_operator_call

// @f4 0x1412c29d0
namespace ns_UIUtils_lambda_e4d29559_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0; // +0x0
    Object8* m8; // +0x8
    Object5* m10; // +0x10
    Object7* m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0xc0];
    unsigned short mc0; // +0xc0
};

struct Object7
{
    void* m0; // +0x0
};

struct Object8
{
    unsigned char m0; // +0x0
};

unsigned char BGSMod_Attachment_Mod_CanBeUsedOnForm(void*, void*, void*);
void* BGSMod_Attachment_Mod_GetLooseMod(void*);
void* BGSKeyword_GetTypedKeywordByIndex(int, int);

int UIUtils_lambda_e4d29559_operator_call(Object* apArg1, Object6* apArg2)
{
    int ret_p2;
    void* value5;
    unsigned char result;
    void* result2;
    void* result3;
    void* value8;
    void* hoist0 = apArg1->m0->m0->m8->m18;
    void* hoist1 = apArg1->m0->m0->m0;
    result = BGSMod_Attachment_Mod_CanBeUsedOnForm(apArg2, hoist1, hoist0);
    result2 = BGSMod_Attachment_Mod_GetLooseMod(apArg2);
    int value6;
    if ((void*)result2 == (void*)apArg1->m10->m0)
    {
        result3 = BGSKeyword_GetTypedKeywordByIndex(2, apArg2->mc0);
        if ((void*)result3 != (void*)apArg1->m18->m0)
        {
            value5 = apArg1->m18;
            goto L_63;
        }
        value6 = 1;
    }
    else
    {
        value5 = apArg1->m10;
        L_63: ;
        value6 = 0;
    }
    value8 = apArg1->m8;
    apArg1->m8->m0 = value6;
    if (result != 0 && apArg1->m8->m0 != 0)
    {
        { ret_p2 = 0; goto exit_p2; }
    }
    ret_p2 = 1;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_UIUtils_lambda_e4d29559_operator_call

// @f4 0x1412c2a80
namespace ns_InitSpecialActorValuePointers_UIUtils {
extern void* pSPECIAL_ActorValues;
extern void* pSPECIAL_ActorValues_1;
extern void* pSPECIAL_ActorValues_2;
extern void* pSPECIAL_ActorValues_3;
extern void* pSPECIAL_ActorValues_4;
extern void* pSPECIAL_ActorValues_5;
extern void* pSPECIAL_ActorValues_6;
void* BSTSingletonImplicit_ActorValue_QInstance();

void InitSpecialActorValuePointers_UIUtils()
{
    void* ptr1 = BSTSingletonImplicit_ActorValue_QInstance();
    pSPECIAL_ActorValues = *(void**)((uint8_t*)ptr1 + 0x248);
    void* ptr2 = BSTSingletonImplicit_ActorValue_QInstance();
    pSPECIAL_ActorValues_1 = *(void**)((uint8_t*)ptr2 + 0x170);
    void* ptr3 = BSTSingletonImplicit_ActorValue_QInstance();
    pSPECIAL_ActorValues_2 = *(void**)((uint8_t*)ptr3 + 0xc0);
    void* ptr4 = BSTSingletonImplicit_ActorValue_QInstance();
    pSPECIAL_ActorValues_3 = *(void**)((uint8_t*)ptr4 + 0x88);
    void* ptr5 = BSTSingletonImplicit_ActorValue_QInstance();
    pSPECIAL_ActorValues_4 = *(void**)((uint8_t*)ptr5 + 0x100);
    void* ptr6 = BSTSingletonImplicit_ActorValue_QInstance();
    pSPECIAL_ActorValues_5 = *(void**)((uint8_t*)ptr6 + 0x18);
    void* ptr7 = BSTSingletonImplicit_ActorValue_QInstance();
    pSPECIAL_ActorValues_6 = *(void**)((uint8_t*)ptr7 + 0x140);
}
}   // namespace ns_InitSpecialActorValuePointers_UIUtils

// @f4 0x1412c2b30
namespace ns_UIUtils_lambda_6a784c46_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool UIUtils_lambda_6a784c46_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_UIUtils_lambda_6a784c46_operator_call

// @f4 0x1412c2bb0
namespace ns_UIUtils_lambda_5574676c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool UIUtils_lambda_5574676c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UIUtils_lambda_5574676c_operator_call

// @f4 0x1412c2c30
namespace ns_UIUtils_lambda_0e71b73a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool UIUtils_lambda_0e71b73a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UIUtils_lambda_0e71b73a_operator_call

// @f4 0x1412c2cb0
namespace ns_UIUtils_lambda_10caed8b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool UIUtils_lambda_10caed8b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UIUtils_lambda_10caed8b_operator_call

// @f4 0x1412c2d30
namespace ns_UIUtils_lambda_d7c043bc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool UIUtils_lambda_d7c043bc_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UIUtils_lambda_d7c043bc_operator_call

// @f4 0x1412c2dc0
namespace ns_UIUtils_lambda_7404a474_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool UIUtils_lambda_7404a474_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_UIUtils_lambda_7404a474_operator_call

// @f4 0x1412c2de0
namespace ns_UIUtils_lambda_7404a474_helper_func_cdecl {
struct UIUtils_lambda_7404a474_helper_func_cdecl_Target;
struct UIUtils_lambda_7404a474_helper_func_cdecl_Manager;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(UIUtils_lambda_7404a474_helper_func_cdecl_Manager* manager, UIUtils_lambda_7404a474_helper_func_cdecl_Target* target);

extern UIUtils_lambda_7404a474_helper_func_cdecl_Manager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// Forwards the target to the global manager and reports success.
bool UIUtils_lambda_7404a474_helper_func_cdecl(UIUtils_lambda_7404a474_helper_func_cdecl_Target* target)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, target);
    return true;
}
}   // namespace ns_UIUtils_lambda_7404a474_helper_func_cdecl

// @f4 0x1412c2e30
namespace ns_UIUtils_lambda_0726dc07_operator_call {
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
bool UIUtils_lambda_0726dc07_operator_call(void* context, Entry** item)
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
}   // namespace ns_UIUtils_lambda_0726dc07_operator_call

// @f4 0x1412c2e80
namespace ns_UIUtils_lambda_0726dc07_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UIUtils_lambda_0726dc07_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_UIUtils_lambda_0726dc07_helper_func_cdecl

// @f4 0x1412c2ee0
namespace ns_UIUtils_lambda_c387a612_operator_call {
struct Object
{
    const void* dispatch;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct ObjectRegistry
{
    uint8_t storage;
};

struct RegistryOwner
{
    uint8_t ownerState[0x100];
    ObjectRegistry registry;
};

extern RegistryOwner* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(ObjectRegistry* registry, Object* object);

bool UIUtils_lambda_c387a612_operator_call(void*, Object* const& entry)
{
    Object* object = entry;
    RegistryOwner* owner = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t state = object->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&owner->registry, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace ns_UIUtils_lambda_c387a612_operator_call

// @f4 0x1412c2f30
namespace ns_UIUtils_lambda_c387a612_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UIUtils_lambda_c387a612_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_UIUtils_lambda_c387a612_helper_func_cdecl

// @f4 0x1412c2f90
namespace ns_UIUtils_lambda_1dac9fbb_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool UIUtils_lambda_1dac9fbb_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_UIUtils_lambda_1dac9fbb_operator_call

// @f4 0x1412c2fb0
namespace ns_UIUtils_lambda_1dac9fbb_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool UIUtils_lambda_1dac9fbb_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, item);
    return true;
}
}   // namespace ns_UIUtils_lambda_1dac9fbb_helper_func_cdecl

// @f4 0x1412c2fe0
namespace ns_UIUtils_lambda_ecb1a0ce_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool UIUtils_lambda_ecb1a0ce_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_UIUtils_lambda_ecb1a0ce_operator_call

// @f4 0x1412c3000
namespace ns_UIUtils_lambda_ecb1a0ce_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool UIUtils_lambda_ecb1a0ce_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, item);
    return true;
}
}   // namespace ns_UIUtils_lambda_ecb1a0ce_helper_func_cdecl

// @f4 0x1412c31d0
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Add_TESObjectREFR {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    uint64_t unk08[4];
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointer_Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Add_TESObjectREFR(ObjectPointer_Array* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Add_TESObjectREFR

// @f4 0x1412c32b0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd {
struct Form { char pad[0x1a]; unsigned char formType; };
struct Data { char pad[0x10]; int count; };
struct Entry { Form* form; void* extra; };
extern void* pPlayer_2;
Data* TESForm_GetFormComponent_2(Form*, unsigned int);
bool HasNullMods(void*, void*, Entry*, Data*);
struct Caps { unsigned char* result; void** a; };
struct EntryArray {
    Entry* data; char pad[8]; unsigned int size;
    int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd(Caps* caps);
};
int EntryArray::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd(Caps* caps) {
    Entry* it = size == 0 ? 0 : data;
    Entry* end = size == 0 ? 0 : data + size;
    int r = 1;
    if (it != end) {
    do {
        *caps->result = it->form->formType == 0x2b;
        if (*caps->result) {
            Data* d = TESForm_GetFormComponent_2(it->form, 0x41505041);
            if (d && d->count) {
                int ok = HasNullMods(*caps->a, pPlayer_2, it, d);
                *caps->result = (unsigned char)ok;
            } else {
                *caps->result = false;
            }
        }
        r = !*caps->result;
        if (r != 1) break;
        ++it;
    } while (it != end);
    }
    return r;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd

// @f4 0x1412c3390
namespace ns_BGSInventoryList_ForEach_lambda_d5ef2ffd {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_d5ef2ffd(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_d5ef2ffd(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d5ef2ffd(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_d5ef2ffd

// @f4 0x1412c33e0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_94c0b251 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t UIUtils_lambda_94c0b251_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_94c0b251(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = UIUtils_lambda_94c0b251_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_94c0b251

// @f4 0x1412c3450
namespace ns_BGSInventoryList_ForEach_lambda_94c0b251 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_94c0b251(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_94c0b251(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_94c0b251 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_94c0b251(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_94c0b251(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_94c0b251

// @f4 0x1412c34a0
namespace ns_BSTArray_ForEach_lambda_c394edef {
struct VisitedItemc34a0;

// The visitor call for one element; it returns 1 to go on.
int UIUtils_lambda_c394edef_operator_call(void* a_visitor, VisitedItemc34a0** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArrayc34a0
{
	void*               unk00;       // 00
	VisitedItemc34a0**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItemc34a0** begin() { return empty() ? 0 : m_data; }
	VisitedItemc34a0** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_ForEach_lambda_c394edef(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArrayc34a0::BSTArray_ForEach_lambda_c394edef(void* a_visitor)
{
	int result = 1;
	for (VisitedItemc34a0*& item : *this) {
		result = UIUtils_lambda_c394edef_operator_call(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_c394edef

// @f4 0x1412c3510
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e897b703 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t UIUtils_lambda_e897b703_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e897b703(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = UIUtils_lambda_e897b703_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e897b703

// @f4 0x1412c3580
namespace ns_BGSInventoryList_ForEach_lambda_e897b703 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_e897b703(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e897b703(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e897b703 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_e897b703(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e897b703(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e897b703

// @f4 0x1412c35d0
namespace ns_BSTArray_ForEach_UpdateHPGainFunctor {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int UpdateHPGainFunctor_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_UpdateHPGainFunctor(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = UpdateHPGainFunctor_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_UpdateHPGainFunctor

// @f4 0x1412c3640
namespace ns_ActiveEffectList_ForEach_UpdateHPGainFunctor {
class TESObjectREFR;

void BSTArray_ForEach_UpdateHPGainFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_UpdateHPGainFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_UpdateHPGainFunctor()
{
    unk18++;
    BSTArray_ForEach_UpdateHPGainFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_UpdateHPGainFunctor

// @f4 0x1412c3660
namespace ns_MagicTarget_ForEachActiveEffect_UpdateHPGainFunctor {
void BSTArray_ForEach_UpdateHPGainFunctor(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicTarget_ForEachActiveEffect_UpdateHPGainFunctor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[7](arg0);
    if (result2 != 0) {
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) += 1;
        BSTArray_ForEach_UpdateHPGainFunctor(result2, arg1);
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) -= 1;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_UpdateHPGainFunctor

// @f4 0x1412c36a0
namespace ns_TESContainer_ForEachContainerObject_lambda_30b8e011 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t UIUtils_lambda_e897b703_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = UIUtils_lambda_e897b703_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_30b8e011(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_30b8e011

// @f4 0x1412c3730
namespace ns_TESContainer_ForEachContainerObject_lambda_b99633af {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class TESObjectREFR;
template<unsigned int Bits,unsigned int Flags>class BSUntypedPointerHandle {public:unsigned int value;};
template<class T,class Handle>class BSPointerHandle:public Handle {
public:BSPointerHandle(){}BSPointerHandle(const BSPointerHandle& other){value=other.value;}
 BSPointerHandle& operator=(const BSPointerHandle& other){value=other.value;return *this;}
};
class ExtraDataList {
public:
 void GetUniqueID(unsigned short&,unsigned int&)const;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetOriginalReference()const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;} T* get()const{return pPtr;}};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {
public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
};
class TESBoundObject:public TESForm {};
class BGSNote:public TESBoundObject {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};

template<unsigned int Kind>class BGSTypedKeywordValue;
template<unsigned int Kind>class BGSTypedKeywordValueArray {
public:BGSTypedKeywordValue<Kind>* pArray;unsigned int uiSize;
};
class BGSAttachParentArray:public BaseFormComponent,public BGSTypedKeywordValueArray<2> {};
// TESForm::GetFormComponent; current map has no complete decorated binding.
BaseFormComponent* TESForm_GetFormComponent_2(TESForm*,unsigned int);
// The anonymous-namespace HasNullMods helper.
bool HasNullMods(TESObjectREFR*,TESObjectREFR*,const BGSInventoryItem&,BGSAttachParentArray*);
extern TESObjectREFR* pPlayer_2;
struct NullModVisitor {
 bool& found;TESObjectREFR*& workbench;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  found=item.pObject->cFormType==0x2b;
  if(found) {
   BGSAttachParentArray* parents=static_cast<BGSAttachParentArray*>(TESForm_GetFormComponent_2(item.pObject,0x41505041));
   if(parents&&parents->uiSize!=0)found=HasNullMods(workbench,pPlayer_2,item,parents);
   else found=false;
  }
  return found?BSContainer::kStop:BSContainer::kContinue;
 }
};
struct ContainerNullModVisitor {
 BGSInventoryItem& item;NullModVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x1412c3730
// src: reasoned names for the null-modification visitor and captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerNullModVisitor>(const ContainerNullModVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_b99633af

// @f4 0x1412c3840
namespace ns_TESContainer_ForEachContainerObject_lambda_486639bd {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t UIUtils_lambda_94c0b251_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = UIUtils_lambda_94c0b251_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_486639bd(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_486639bd

// @f4 0x1412c38d0
namespace ns_TESDataHandler_ForEachFormOfType_lambda_bf8b45bd {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int UIUtils_lambda_bf8b45bd_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_bf8b45bd(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && UIUtils_lambda_bf8b45bd_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_bf8b45bd

// @f4 0x1412c3940
namespace ns_TESDataHandler_ForEachFormOfType_lambda_e4d29559 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int UIUtils_lambda_e4d29559_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_e4d29559(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && UIUtils_lambda_e4d29559_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_e4d29559

// @f4 0x1412c3ad0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_e897b703 {
struct Component;
struct ComponentVisitor;
struct VisitContext;

struct ComponentArray
{
    Component* entries;
    void* allocator;
    uint32_t count;
    uint32_t capacity;
};

struct ComponentLock
{
    uint32_t writerThread;
    uint32_t lockState;
};

struct AttachedComponents
{
    std::aligned_storage<0x58, 8>::type ownerState;
    ComponentArray components;
    void* registry;
    ComponentLock lock;
};

struct ComponentOwner
{
    std::aligned_storage<0xf8, 8>::type ownerState;
    AttachedComponents* attached;
};

struct DeferredVisitor
{
    VisitContext* context;
    ComponentVisitor* visitor;
};

void BSReadWriteLock_LockForRead(ComponentLock* lock);
void BSReadWriteLock_UnlockRead(ComponentLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e897b703(ComponentArray* components, ComponentVisitor* visitor);
Component* TESObjectREFR_HasContainer(ComponentOwner* owner);
VisitContext* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_30b8e011(Component* component, DeferredVisitor* visitor);

struct ComponentReadAccess
{
    ComponentLock* lock;

    void Enter(ComponentLock* sharedLock)
    {
        lock = sharedLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
        {
            return BSReadWriteLock_UnlockRead(lock);
        }
    }
};

void TESObjectREFR_ForEachInventoryItem_lambda_e897b703(ComponentOwner* owner, ComponentVisitor* visitor, bool attachedOnly)
{
    AttachedComponents* attached = owner->attached;
    if (attached)
    {
        ComponentReadAccess access;
        access.Enter(&attached->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e897b703(&attached->components, visitor);
        return access.Leave();
    }

    if (!attachedOnly)
    {
        Component* component = TESObjectREFR_HasContainer(owner);
        if (component)
        {
            DeferredVisitor deferred = { BGSInventoryItem_GetScratchItem(), visitor };
            TESContainer_ForEachContainerObject_lambda_30b8e011(component, &deferred);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_e897b703

// @f4 0x1412c3b60
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_a7279062 {
struct Source {
    uint16_t* items;
    uint32_t count;
};

struct Context {
    uint64_t unk00;
    void* unk08;
};

struct Status {
    uint8_t* status;
    Context* context;
    void* extra;
};

void* BGSKeyword_GetTypedKeywordByIndex(int kind, uint16_t value);
uint8_t UIUtils_ShouldShowModSlot(void* object, Context* context, void* unk08, void* extra);

void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_a7279062(Source* source, Status* status)
{
    for (uint32_t i = 0; i < source->count; ++i)
    {
        void* object = BGSKeyword_GetTypedKeywordByIndex(2, source->items[i]);
        Context* context = status->context;
        void* extra = status->extra;
        void* unk08 = context->unk08;
        uint8_t value = UIUtils_ShouldShowModSlot(object, context, unk08, extra);
        *status->status = value;
        if (*status->status != 0)
            break;
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_a7279062

// @f4 0x1412c3bd0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedStringCS_char_UIUtils {
struct HashNode {
    uint64_t key;
    uint8_t  value;
    uint8_t  pad[7];
    HashNode* next;
};

struct HashTable {
    uint32_t reserved0;
    uint32_t bucketCount;
    uint64_t reserved8;
    HashNode* endSentinel;
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedStringCS_char_UIUtils(HashTable* table, HashNode* buckets, uint32_t key, const uint64_t* searchKey, uint8_t* out)
{
    HashNode* found = 0;
    if (buckets) {
        uint32_t index = key & (table->bucketCount - 1);
        HashNode* node = buckets + index;
        if (node && node->next) {
            uint64_t wanted = *searchKey;
            do {
                if (node->key == wanted) { found = node; break; }
                node = node->next;
            } while (node && node != table->endSentinel);
        }
    }
    bool ok = found != 0;
    if (ok) *out = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedStringCS_char_UIUtils

// @f4 0x1412c3c60
namespace ns_BSTScatterTableBase_KillTable_BSFixedStringCS_char {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedStringCS_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedStringCS_char(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedStringCS_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedStringCS_char

// @f4 0x1412c3d20
namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor {
struct KeyObj { void* pData; };
extern "C" void BSFixedStringCS_ctor_2(KeyObj* dst, const KeyObj* src);

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_char(ScatterEntry* dst, ScatterEntry* next, const KeyObj* key, const uint8_t* value);

struct ScatterEntry {
    KeyObj key;
    uint8_t value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const KeyObj& newKey, const uint8_t& newValue) {
        BSFixedStringCS_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_char(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const KeyObj* key, const uint8_t* value);
};

// src: PC_PDB_2019 0x1412c3d20
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const KeyObj* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_char(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_char(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_char(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor

// @f4 0x1412c3e90
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_char_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSFixedStringCS_char(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedStringCS_char_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSFixedStringCS_char(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_char_BSTScatterTableKernel

// @f4 0x1412c3f20
namespace ns_BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_ctor

// @f4 0x1412c3fe0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedStringCS_char_ctor {
void BSFixedStringCS_ctor_2(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableDefaultKVStorage_BSFixedStringCS_char_ctor(char* p0, void* p1, char* p2)
{
    BSFixedStringCS_ctor_2(p0);
    uint8_t v2 = *reinterpret_cast<uint8_t*>(p2);
    *reinterpret_cast<uint8_t*>((p0 + 0x8)) = v2;
    return p0;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedStringCS_char_ctor

// @f4 0x1412c4010
namespace ns_BSTScatterTableEntry_ctor_BSFixedStringCS_char {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
};

void BSFixedStringCS_ctor_2(Object*, unsigned __int64);

Object* BSTScatterTableEntry_ctor_BSFixedStringCS_char(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3)
{
	BSFixedStringCS_ctor_2(apThis, auiArg2);
	apThis->u8 = (unsigned char)apArg3->u0;
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSFixedStringCS_char

// @f4 0x1412c4080
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_basic_string_uint64 {
struct Object
{
	volatile unsigned char u0;
	char pad01[0xf];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
};
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(Object* apThis);

Object* std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_basic_string_uint64(Object* apThis)
{
	apThis->u18 = 0xf;
	apThis->u10 = 0;
	apThis->u0 = 0;
	std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(apThis);
	return apThis;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_basic_string_uint64

// @f4 0x1412c40b0
namespace ns_MainStatusHandler_ctor_UIUtils {
extern void* MainStatusHandler_vftable_3[];
void MainStatus_RegisterForStageEvents(void* apThis);

void** MainStatusHandler_ctor_UIUtils(void** apThis)
{
	*apThis = MainStatusHandler_vftable_3;
	MainStatus_RegisterForStageEvents(apThis);
	return apThis;
}
}   // namespace ns_MainStatusHandler_ctor_UIUtils

// @f4 0x1412c40e0
namespace ns_RobotSelectionCallback_ctor {
extern const void* const RobotSelectionCallback_vftable[];

void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* arrayBase);

namespace
{
struct ZeroMember
{
    ZeroMember() : value(0) {}
    uint32_t value;
    uint32_t reserved;
};

class PrimaryBase
{
public:
    PrimaryBase()
    {
        vtable = RobotSelectionCallback_vftable;
    }

    const void* const* vtable;
    ZeroMember unk08;
};

struct ArrayMember
{
    ArrayMember()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class RobotSelectionCallback : public PrimaryBase
{
public:
    RobotSelectionCallback();

private:
    ArrayMember array;
    uint32_t unk28;
};

// src: PC_PDB_2019 0x1412c40e0
RobotSelectionCallback::RobotSelectionCallback()
{
    unk28 = 0;
}
}
}   // namespace ns_RobotSelectionCallback_ctor

// @f4 0x1412c4160
namespace ns_BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_dtor {
// A reference-counted base whose low 10 count bits are the strong references.  src: modding community (BSHandleRefObject)
struct BSHandleRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// The data in front of the counted base of the pointed-to objects.
struct HandleOwnerHead
{
    virtual ~HandleOwnerHead();

    void* owner;
    void* data;
    void* extra;
};

// An object that is counted through a BSHandleRefObject base placed after its first 0x20 bytes.
struct HandleCountedObject : HandleOwnerHead, BSHandleRefObject
{
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray of strong pointers to handle-counted objects.
struct HandleCountedObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_dtor();
};

// Destroys the array: releases every element, frees the block and runs the base destructors.
void HandleCountedObjectArray::BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_dtor()
{
    HandleCountedObject** items = (HandleCountedObject**)data;
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
        {
            if (items[i])
                items[i]->DecRefHandle();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_dtor

// @f4 0x1412c4220
namespace ns_BSTScatterTableBase_dtor_BSFixedStringCS_char {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_char(TableEntry* entry, void** value);
void BSFixedStringCS_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSFixedStringCS_char(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_char(entry, &entry->value);
                entry->next = NULL;
                BSFixedStringCS_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedStringCS_char

// @f4 0x1412c4330
namespace ns_MainStatusHandler_dtor_UIUtils {
extern void* MainStatusHandler_vftable_3[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void MainStatusHandler_dtor_UIUtils(void** apThis)
{
	*apThis = MainStatusHandler_vftable_3;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_MainStatusHandler_dtor_UIUtils

// @f4 0x1412c4360
namespace ns_RobotSelectionCallback_dtor {
extern void* IMessageBoxCallback_vftable[];
void BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_dtor(void* apThis);

void RobotSelectionCallback_dtor(void** apThis)
{
	BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_dtor(apThis + 2);
	*apThis = IMessageBoxCallback_vftable;
}
}   // namespace ns_RobotSelectionCallback_dtor

// @f4 0x1412c47d0
namespace ns_UpdateHPGainFunctor_operator_call {
// src: PC_PDB_2019 0x1412c47d0 (declaration types; members are read and written at byte offsets)

extern uint64_t pPlayer_2;
bool EffectSetting_CheckConditions(uint8_t*, uint8_t*, uint8_t*);
bool TESCondition_IsTrue_TESObjectREFR(uint8_t*, uint8_t*, uint8_t*);
float UIUtils_GetEffectHPGain(uint8_t*, uint8_t*, float);

struct Acc50_uint64_t {
    uint8_t pad[0x50];
    uint64_t f;
    uint64_t Get() const { return f; }
};

int32_t UpdateHPGainFunctor_operator_call(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    bool r1;
    uint64_t t2;
    uint64_t t3;
    bool r4;
    uint64_t t5;
    uint64_t t6;
    float t7;
    float r8;
        v0 = (*(uint64_t*)(a1) != (uint64_t)0) ? ((const Acc50_uint64_t*)(*(uint64_t*)(a1)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) + 0x70) >> (uint8_t)0xf) & (uint8_t)0x1) == (uint8_t)0x0)) {
            t0 = pPlayer_2;
            r1 = TESCondition_IsTrue_TESObjectREFR((uint8_t*)(v0 + (uint64_t)0x20), (uint8_t*)t0, (uint8_t*)t0);
            if (((uint8_t)r1 != (uint8_t)0x0)) {
                t2 = pPlayer_2;
                t3 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10);
                r4 = EffectSetting_CheckConditions((uint8_t*)t3, (uint8_t*)t2, (uint8_t*)t2);
                if (((uint8_t)r4 != (uint8_t)0x0)) {
                    t5 = *(uint64_t*)(a1);
                    t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x48);
                    t7 = *(float*)((uint8_t*)(uint8_t*)t5 + 0x78);
                    r8 = UIUtils_GetEffectHPGain((uint8_t*)t6, (uint8_t*)v0, t7);
                    *(float*)(self) = (r8 + *(float*)(self));
                }
            }
        }
        v1 = v0;
    } else {
        v1 = (uint64_t)0;
    }
    return (int32_t)1;
}
}   // namespace ns_UpdateHPGainFunctor_operator_call

// @f4 0x1412c4870
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedStringCS_char {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedStringCS_char(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedStringCS_char

// @f4 0x1412c48d0
namespace ns_MainStatusHandler_scalar_deleting_dtor_UIUtils {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char MainStatusHandler_vftable_3[];
    extern char BSTEventSink_MainStatus_StageEvent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct MainStatusHandler_scalar_deleting_dtor_UIUtils {
    void* vptr;

    MainStatusHandler_scalar_deleting_dtor_UIUtils(int flag);
};

MainStatusHandler_scalar_deleting_dtor_UIUtils::MainStatusHandler_scalar_deleting_dtor_UIUtils(int flag)
{
    vptr = MainStatusHandler_vftable_3;
    MainStatus_UnregisterForStageEvents(this);
    vptr = BSTEventSink_MainStatus_StageEvent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_MainStatusHandler_scalar_deleting_dtor_UIUtils

// @f4 0x1412c4940
namespace ns_RobotSelectionCallback_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
void BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_dtor(void* apThis);
extern void* IMessageBoxCallback_vftable[];

Object* RobotSelectionCallback_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_dtor(&apThis->k10);
	apThis->pVtable = IMessageBoxCallback_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_RobotSelectionCallback_scalar_deleting_dtor

// @f4 0x1412c49b0
namespace ns_BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_Add {
// A reference-counted engine object stored by pointer.  Only the reference
// count is touched here; it sits at 0x28 in the engine's layout.
struct RefObject {
    void* vtable;              // 0x00
    uint8_t unk08[0x20];       // 0x08
    long refCount;             // 0x28
};

// An engine array of RefObject pointers: the heap allocator first, then the
// element count.  src: reasoned from the shared BSTArray base types.
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Appends a reference and takes its own reference on it, returning the new
// element's index (or -1).  src: reasoned name
uint32_t BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_Add(RefArray* array, RefObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefObject*));
    if (index != static_cast<uint32_t>(-1)) {
        RefObject** slot = reinterpret_cast<RefObject**>(array->data) + index;
        if (slot) {
            *slot = item;
            RefObject* object = item;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_Add

// @f4 0x1412c4a20
namespace ns_BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerActor;  // NiPointer<Actor>

// BSTArray<NiPointer<Actor>, BSTArrayHeapAllocator>
struct NiPointerActorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerActorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Actor>) */);
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1412c4a60
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_char {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_char(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_char

// @f4 0x1412c4d50
namespace ns_BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_Clear {
typedef volatile long AtomicLong;

// A node held by the array: its reference-count sub-object sits at +0x20.
struct RefCountedNode {
    virtual void unkVirtual();
    virtual void Release();
    uint32_t lockCount;  // 0x08
};

struct ArrayNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedNode ref;  // 0x20
};

// The heap allocator is the leading sub-object, so Deallocate() acts on the
// array itself and the element count follows it.
struct ArrayLike : BSTArrayHeapAllocator {
    uint32_t size;  // 0x10
};

void BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_Clear(ArrayLike* self, bool deallocateBuffer) {
    ArrayNode** elements = static_cast<ArrayNode**>(self->data);
    if (elements == nullptr) return;

    uint32_t count = self->size;
    if (count != 0) {
        for (size_t i = count; i != 0; --i) {
            ArrayNode* node = *elements;
            if (node != nullptr) {
                RefCountedNode* ref = &node->ref;
                if ((_InterlockedDecrement((AtomicLong*)&ref->lockCount) & 0x3ff) == 0) {
                    ref->Release();
                }
            }
            ++elements;
        }
    }

    if (deallocateBuffer) self->Deallocate();
    self->size = 0;
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_Clear

// @f4 0x1412c4de0
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_char {
struct TargetObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
    uint8_t unknown009[7];
    void* unknown010;
};

void BSFixedStringCS_ctor_2(TargetObject* object, void* data);

void BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_char(TargetObject* object, void* value, void* data, uint8_t* source)
{
    if (object == NULL)
        return;
    BSFixedStringCS_ctor_2(object, data);
    uint8_t byte = *source;
    object->unknown010 = value;
    object->unknown008 = byte;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_char

// @f4 0x1412c4e20
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedStringCS_char {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedStringCS_char(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedStringCS_char

// @f4 0x1412c4e60
namespace ns_Scaleform_UTF8Util_DecodeNextChar {
uint32_t Scaleform_UTF8Util_DecodeNextChar_Advance0();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Scaleform_UTF8Util_DecodeNextChar(char* arg0)
{
    uint32_t result1 = Scaleform_UTF8Util_DecodeNextChar_Advance0();
    if (result1 == 0) {
        *reinterpret_cast<uint64_t*>(arg0) -= 1;
    }
}
}   // namespace ns_Scaleform_UTF8Util_DecodeNextChar

// @f4 0x1412c4e90
namespace ns_BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_DestructItems {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct RefPointerArray
{
    TESObjectREFR** data;
};

void BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_DestructItems(RefPointerArray* array, uint32_t start, uint32_t count)
{
    TESObjectREFR** entry = array->data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        TESObjectREFR* ref = entry[i];
        if (ref)
        {
            BSHandleRefObject* obj = &ref->handleRefObject;
            if ((_InterlockedDecrement((long*)&obj->refCount) & 0x3FF) == 0)
                obj->DeleteThis();
        }
    }
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSTArrayHeapAllocator_DestructItems

// @f4 0x1412c4f10
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedStringCS_char_UIUtils_2 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedStringCS_char_UIUtils_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedStringCS_char_UIUtils_2

// @f4 0x1412c4f70
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedStringCS_char {
// BSTScatterTableBase_GetAtImpl_BSFixedStringCS_char: looks a 64-bit key up in a scatter table of one-byte values; when it is there, copies its value out.
// Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned char uint8_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint8_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_BSFixedStringCS_char(const uint64_t& key, uint8_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_BSFixedStringCS_char(const uint64_t& key, uint8_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedStringCS_char

// @f4 0x1412c5020
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_char {
// BSTScatterTableEntry<BSFixedStringCS, char>: one slot of the hash table.
struct BSFixedStringCSCharEntry {
    void* key;
    uint8_t value;
    BSFixedStringCSCharEntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values char: the counts of a hash table.
struct BSFixedStringCSCharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSCharEntry* GetNewEntry(BSFixedStringCSCharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCSCharEntry* BSFixedStringCSCharEntryKernel::GetNewEntry(BSFixedStringCSCharEntry* entries)
{
    BSFixedStringCSCharEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_char

// @f4 0x1412c5100
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_char {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_char()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_char

// @f4 0x1412c5110
namespace ns_MainStatusHandler_ProcessEvent_UIUtils {
void InitSpecialActorValuePointers_UIUtils(void* a1);

int MainStatusHandler_ProcessEvent_UIUtils(void* self, const int* status)
{
    if (*status == 2)
        InitSpecialActorValuePointers_UIUtils(self);
    return 0;
}
}   // namespace ns_MainStatusHandler_ProcessEvent_UIUtils

// @f4 0x1412c51b0
namespace ns_BSTScatterTableBase_Rehash_BSFixedStringCS_char {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSFixedStringCS_char_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSFixedStringCS_char(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSFixedStringCS_char_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedStringCS_char

// @f4 0x1412c52d0
namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringCS_char_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_char(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSFixedStringCS_char_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_char(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedStringCS_char_BSTScatterTableHeapAllocator

// @f4 0x1412c5420
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_char_BSTScatterTableHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedStringCS_char(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedStringCS_char_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedStringCS_char_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSFixedStringCS_char(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_char_BSTScatterTableHeapAllocator

// @f4 0x1412c5650
namespace ns_std_basic_string_find_first_of {
struct StringSearchView
{
    union {
        char inlineText[16];
        const char* heapText;
    };
    size_t length;
    size_t capacity;

    const char* Data() const
    {
        return sizeof(inlineText) <= capacity ? std::addressof(*heapText) : inlineText;
    }
};

size_t std_basic_string_find_first_of(const StringSearchView* text, char character, size_t offset)
{
    size_t remaining;
    if (offset < text->length && 1 <= (remaining = text->length - offset)) {
        const char* match;
        for (const char* cursor = text->Data() + offset;
             (match = std::char_traits<char>::find(cursor, remaining, character)) != 0;
             remaining -= match - cursor + 1, cursor = match + 1) {
            if (*match == character)
                return match - text->Data();
        }
    }
    return std::string::npos;
}
}   // namespace ns_std_basic_string_find_first_of

// @f4 0x1412c5700
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_substr {
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* std_basic_string_char_std_char_traits_char_std_allocator_char_substr(void* p0, char* p1)
{
    *reinterpret_cast<char**>((p1 + 0x18)) = reinterpret_cast<char*>(0xF);
    *reinterpret_cast<char**>((p1 + 0x10)) = 0;
    *reinterpret_cast<uint8_t*>(p1) = 0x0;
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(p1, p0);
    return p1;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_substr

// @f4 0x142ad1690
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UIUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UIUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UIUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UIUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UIUtils

// @f4 0x142ad16c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_UIUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_UIUtils()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_UIUtils

// @f4 0x142ad16d0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_UIUtils {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_UIUtils

// @f4 0x142ad1720
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UIUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UIUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UIUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UIUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UIUtils

// @f4 0x142ad1730
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_UIUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_UIUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_UIUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_UIUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_UIUtils

// @f4 0x142ad1740
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UIUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UIUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UIUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UIUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UIUtils

// @f4 0x142ad1750
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UIUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UIUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UIUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UIUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UIUtils

// @f4 0x142ad1760
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_UIUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_UIUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_UIUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_UIUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_UIUtils

// @f4 0x142ad1770
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_UIUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_UIUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_UIUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_UIUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_UIUtils

// @f4 0x142ad1780
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UIUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UIUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UIUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UIUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UIUtils

// @f4 0x142ad1790
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UIUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UIUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UIUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UIUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UIUtils

// @f4 0x142ad17a0
namespace ns_init_UIUtils_ButtonCodeToCharMap {
void atexit_atonexit(void (*)());
void atexit_UIUtils_ButtonCodeToCharMap();

void init_UIUtils_ButtonCodeToCharMap()
{
    atexit_atonexit(atexit_UIUtils_ButtonCodeToCharMap);
}
}   // namespace ns_init_UIUtils_ButtonCodeToCharMap

// @f4 0x142ad17b0
namespace ns_init_DEG_15_UIUtils {
extern float DEG_1_UIUtils;
extern float DEG_15_UIUtils;

// Derives one global setting from another at startup.
void init_DEG_15_UIUtils()
{
    DEG_15_UIUtils = DEG_1_UIUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_UIUtils

// @f4 0x142ad17d0
namespace ns_init_DEG_1_UIUtils {
extern float DEG_TO_RAD_UIUtils;
extern float DEG_1_UIUtils;

void init_DEG_1_UIUtils()
{
    DEG_1_UIUtils = DEG_TO_RAD_UIUtils;
}
}   // namespace ns_init_DEG_1_UIUtils

// @f4 0x142ad17f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_UIUtils {
extern unsigned char EmptyIdentifierSC_UIUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_UIUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_UIUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_UIUtils

// @f4 0x142ad1800
namespace ns_init_StatusHandler_UIUtils {
struct GlobalObject;
extern GlobalObject StatusHandler_3;
void MainStatus_RegisterForStageEvents(GlobalObject* object);
void atexit_StatusHandler_UIUtils();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_StatusHandler_UIUtils()
{
    MainStatus_RegisterForStageEvents(&StatusHandler_3);
    return atexit_atonexit(atexit_StatusHandler_UIUtils);
}
}   // namespace ns_init_StatusHandler_UIUtils

// @f4 0x142ad1820
namespace ns_init_UIUtils_boundMax {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float UIUtils_boundMax;
extern float UIUtils_boundMax_y;
extern float UIUtils_boundMax_z;

void init_UIUtils_boundMax()
{
    UIUtils_boundMax = NiPoint3_ZERO;
    UIUtils_boundMax_y = NiPoint3_ZERO_y;
    UIUtils_boundMax_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_UIUtils_boundMax

// @f4 0x142ad1860
namespace ns_init_UIUtils_boundMin {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float UIUtils_boundMin;
extern float UIUtils_boundMin_y;
extern float UIUtils_boundMin_z;

void init_UIUtils_boundMin()
{
    UIUtils_boundMin = NiPoint3_ZERO;
    UIUtils_boundMin_y = NiPoint3_ZERO_y;
    UIUtils_boundMin_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_UIUtils_boundMin

// @f4 0x142ad18a0
namespace ns_init_bhkConvert_fBS2HkScaleSC_UIUtils {
extern float fHk2BSScaleSC_UIUtils;
extern float fBS2HkScaleSC_UIUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_UIUtils()
{
    fBS2HkScaleSC_UIUtils = 1.0f / fHk2BSScaleSC_UIUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_UIUtils

// @f4 0x142ad18c0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_UIUtils {
extern float DEG_15_UIUtils;
extern float fMaxAngleToConsiderForwardC_UIUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_UIUtils()
{
    fMaxAngleToConsiderForwardC_UIUtils = DEG_15_UIUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_UIUtils

// @f4 0x142ad18e0
namespace ns_init_Movement_Constants_fSmallAngleS_UIUtils {
extern float DEG_1_UIUtils;
extern float fSmallAngleS_UIUtils;

void init_Movement_Constants_fSmallAngleS_UIUtils()
{
    fSmallAngleS_UIUtils = DEG_1_UIUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_UIUtils

// @f4 0x142ad1900
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_UIUtils {
extern float DEG_1_UIUtils;
extern float fSmallAngleSpeedS_UIUtils;

void init_Movement_Constants_fSmallAngleSpeedS_UIUtils()
{
    fSmallAngleSpeedS_UIUtils = DEG_1_UIUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_UIUtils

// @f4 0x142ad1920
namespace ns_init_UIUtils_hitPos {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float UIUtils_hitPos;
extern float UIUtils_hitPos_y;
extern float UIUtils_hitPos_z;

void init_UIUtils_hitPos()
{
    UIUtils_hitPos = NiPoint3_ZERO;
    UIUtils_hitPos_y = NiPoint3_ZERO_y;
    UIUtils_hitPos_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_UIUtils_hitPos

// @f4 0x142ad1960
namespace ns_init_pSPECIAL_ActorValues {
struct DefaultObjectSource
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	void* unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	void* unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	void* unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	void* unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	void* unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	void* unk170;  // 170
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
	void* unk248;  // 248
};

DefaultObjectSource* BSTSingletonImplicit_ActorValue_QInstance();  // the source singleton

extern void* pSPECIAL_ActorValues[7];  // cached default objects

// src: reasoned - static initializer caching seven entries of the singleton.
void init_pSPECIAL_ActorValues()
{
	pSPECIAL_ActorValues[0] = BSTSingletonImplicit_ActorValue_QInstance()->unk248;
	pSPECIAL_ActorValues[1] = BSTSingletonImplicit_ActorValue_QInstance()->unk170;
	pSPECIAL_ActorValues[2] = BSTSingletonImplicit_ActorValue_QInstance()->unk0C0;
	pSPECIAL_ActorValues[3] = BSTSingletonImplicit_ActorValue_QInstance()->unk088;
	pSPECIAL_ActorValues[4] = BSTSingletonImplicit_ActorValue_QInstance()->unk100;
	pSPECIAL_ActorValues[5] = BSTSingletonImplicit_ActorValue_QInstance()->unk018;
	pSPECIAL_ActorValues[6] = BSTSingletonImplicit_ActorValue_QInstance()->unk140;
}
}   // namespace ns_init_pSPECIAL_ActorValues

// @f4 0x142ad19f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_UIUtils {
extern float fBS2HkScaleSC_UIUtils;
extern float vBS2HkScaleSC_UIUtils;
extern float vBS2HkScaleSC_m128_f32_1_UIUtils;
extern float vBS2HkScaleSC_m128_f32_2_UIUtils;

void init_bhkConvert_vBS2HkScaleSC_UIUtils()
{
	vBS2HkScaleSC_UIUtils = fBS2HkScaleSC_UIUtils;
	vBS2HkScaleSC_m128_f32_1_UIUtils = fBS2HkScaleSC_UIUtils;
	vBS2HkScaleSC_m128_f32_2_UIUtils = fBS2HkScaleSC_UIUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_UIUtils

// @f4 0x142ad1a20
namespace ns_init_bhkConvert_vHk2BSScaleSC_UIUtils {
extern float fHk2BSScaleSC_UIUtils;
extern float vHk2BSScaleSC_UIUtils;
extern float vHk2BSScaleSC_m128_f32_1_UIUtils;
extern float vHk2BSScaleSC_m128_f32_2_UIUtils;

void init_bhkConvert_vHk2BSScaleSC_UIUtils()
{
	vHk2BSScaleSC_UIUtils = fHk2BSScaleSC_UIUtils;
	vHk2BSScaleSC_m128_f32_1_UIUtils = fHk2BSScaleSC_UIUtils;
	vHk2BSScaleSC_m128_f32_2_UIUtils = fHk2BSScaleSC_UIUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_UIUtils

// @f4 0x142bf69e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UIUtils {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UIUtils

// @f4 0x142bf6a40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UIUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UIUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UIUtils

// @f4 0x142bf6a50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_UIUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_UIUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_UIUtils

// @f4 0x142bf6a60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UIUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UIUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UIUtils

// @f4 0x142bf6a70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UIUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UIUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UIUtils

// @f4 0x142bf6a80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_UIUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_UIUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_UIUtils

// @f4 0x142bf6a90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_UIUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_UIUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_UIUtils

// @f4 0x142bf6aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UIUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UIUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UIUtils

// @f4 0x142bf6ab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UIUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UIUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UIUtils

// @f4 0x142bf6ac0
namespace ns_atexit_UIUtils_ButtonCodeToCharMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UIUtils_ButtonCodeToCharMap_at_8;
void BSTScatterTableBase_dtor_BSFixedStringCS_char(void *object);

void atexit_UIUtils_ButtonCodeToCharMap() { BSTScatterTableBase_dtor_BSFixedStringCS_char(&UIUtils_ButtonCodeToCharMap_at_8); }
}   // namespace ns_atexit_UIUtils_ButtonCodeToCharMap

// @f4 0x142bf6ad0
namespace ns_atexit_StatusHandler_UIUtils {
extern void* StatusHandler_3;
extern void* MainStatusHandler_vftable_3[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void atexit_StatusHandler_UIUtils()
{
	StatusHandler_3 = MainStatusHandler_vftable_3;
	MainStatus_UnregisterForStageEvents(&StatusHandler_3);
	StatusHandler_3 = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_atexit_StatusHandler_UIUtils
