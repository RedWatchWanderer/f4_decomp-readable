// Functions of game/interface/UISaveLoadManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1412bd010
namespace ns_UISaveLoadManager_ParseDateString {
struct _FILETIME {
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

struct _SYSTEMTIME {
    unsigned short wYear;
    unsigned short wMonth;
    unsigned short wDayOfWeek;
    unsigned short wDay;
    unsigned short wHour;
    unsigned short wMinute;
    unsigned short wSecond;
    unsigned short wMilliseconds;
};

extern "C" __declspec(dllimport) int __stdcall FileTimeToLocalFileTime(const _FILETIME* lpFileTime, _FILETIME* lpLocalFileTime);
extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const _FILETIME* lpFileTime, _SYSTEMTIME* lpSystemTime);

class BSString {
public:
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

int FormatBSString(BSString* apString, const char* apFormat, ...);

class BGSSaveLoadFileEntry {
public:
    void GetSaveCreationFileTime(_FILETIME& arFileTime);
};

class UISaveLoadManager {
public:
    bool ParseDateString(BGSSaveLoadFileEntry* apSaveEntry, BSString& arOutString) const;
};

// src: PC_PDB_2019 0x1412bd010 (UISaveLoadManager::ParseDateString)
bool UISaveLoadManager::ParseDateString(BGSSaveLoadFileEntry* apSaveEntry, BSString& arOutString) const {
    _FILETIME fileTime;
    apSaveEntry->GetSaveCreationFileTime(fileTime);
    if (fileTime.dwHighDateTime == 0 && fileTime.dwLowDateTime == 0) {
        return false;
    }
    _FILETIME localTime;
    FileTimeToLocalFileTime(&fileTime, &localTime);
    _SYSTEMTIME systemTime;
    FileTimeToSystemTime(&localTime, &systemTime);
    FormatBSString(&arOutString, "%u/%u/%d", systemTime.wMonth, systemTime.wDay, systemTime.wYear % 100);
    return true;
}
}   // namespace ns_UISaveLoadManager_ParseDateString

// @f4 0x1412bd0b0
namespace ns_UISaveLoadManager_QueueLoadGame {
struct SoundEvent
{
    const char* resourceName;
    uint8_t initializationState[0x30];
    uint32_t instanceId;
    float volume;
    float pitch;
};

struct AudioManager
{
    uint8_t managerState[0x40];
    uint32_t flags;
    SoundEvent* activeEvent;
};

struct AudioEventVisitor;

extern AudioManager* pSaveLoadManager_2;
extern uint32_t LoadingMenu_uiLoadGameLevel;
extern float LoadingMenu_fLoadGameLevelProgress;
extern float LoadingMenu_fLoadGameLevelThreshold;

void BGSSaveLoadFileEntry_LoadData_void(SoundEvent* event);
uint32_t BGSSaveLoadFileEntry_GetPlayerLevel(SoundEvent* event);

void UISaveLoadManager_QueueLoadGame(AudioEventVisitor* visitor, SoundEvent* event)
{
    if (event)
    {
        BGSSaveLoadFileEntry_LoadData_void(event);
        const float pitch = event->pitch;
        const float volume = event->volume;
        LoadingMenu_uiLoadGameLevel = BGSSaveLoadFileEntry_GetPlayerLevel(event);
        LoadingMenu_fLoadGameLevelProgress = volume;
        LoadingMenu_fLoadGameLevelThreshold = pitch;
        AudioManager* manager = pSaveLoadManager_2;
        manager->flags |= 0x40;
        manager->activeEvent = event;
    }
}
}   // namespace ns_UISaveLoadManager_QueueLoadGame

// @f4 0x1412bd150
namespace ns_SetLocationName {
// src: PC_PDB_2019 0x1412bd150
// anonymous-namespace helper that writes a save entry's display name into a movie text field.

struct Movie;

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        void* vtable;
        Movie* pMovie;
        bool SetMember(void* object, const char* name, const Value& value, bool convert);
        void ObjectRelease(Value* value, void* object);
    };
    struct ValueUnion { void* pObject; };

    ObjectInterface* pObjectInterface;
    int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

} // namespace GFx
} // namespace Scaleform

struct BGSSaveLoadFileEntry;
extern void BGSSaveLoadFileEntry_LoadData_void(BGSSaveLoadFileEntry* entry);

struct BGSSaveLoadFileEntry {
    char* pFileName;
    char* pPlayerName;
    char* pPlayerTitle;
    char* pLocation;
    char* pPlayTime;
    char* pRaceName;
    int iVersion;
    unsigned int uiSaveGameNumber;
    unsigned int iPlayerLevel;
    float fLevelProgress;
    float fLevelThreshold;
    unsigned int iScreenshotWidth;
    unsigned int iScreenshotHeight;
    unsigned int iScreenshotOffset;

    bool IsAutosave();
    bool IsQuicksave();
    bool IsModded();
    // LoadData called by placeholder below
    const char* GetLocation() const {
        if (!pLocation)
            BGSSaveLoadFileEntry_LoadData_void((BGSSaveLoadFileEntry*)this);
        return pLocation;
    }
};

static __inline const char* EnsureLocation(BGSSaveLoadFileEntry* e) {
    if (!e->pLocation)
        BGSSaveLoadFileEntry_LoadData_void(e);
    return e->pLocation;
}

extern bool BGSSaveLoadFileEntry_IsModded(BGSSaveLoadFileEntry* entry);
extern void UIUtils_CreateManagedString(Movie& movie, Scaleform::GFx::Value* value, const char* text);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dst, size_t size, const char* src);

extern const char string_2[];
extern const char* sMenuDisplayExitsaveName_uValue_str;
extern const char* sMenuDisplayQuicksaveName_uValue_str;
extern const char* sMenuDisplayUnknownLocationString_uValue_str;

void SetLocationName_Scaleform_GFx_Value_BGSSaveLoadFileEntry(Scaleform::GFx::Value& arPanelObj, BGSSaveLoadFileEntry* apEntry)
{
    char ptemp[0x104];
    strcpy_s(ptemp, sizeof(ptemp), BGSSaveLoadFileEntry_IsModded(apEntry) ? "[M] " : string_2);

    const char* location;
    if (apEntry->IsQuicksave()) {
        location = sMenuDisplayQuicksaveName_uValue_str;
    } else if (apEntry->IsAutosave()) {
        location = sMenuDisplayExitsaveName_uValue_str;
    } else {
        const char* loc = EnsureLocation(apEntry);
        if (loc && loc[0]) {
            loc = EnsureLocation(apEntry);
            location = loc;
        } else {
            location = sMenuDisplayUnknownLocationString_uValue_str;
        }
    }
    strcat_s(ptemp, sizeof(ptemp), location);

    Scaleform::GFx::Value newValue;
    newValue.pObjectInterface = 0;
    newValue.Type = 0;
    UIUtils_CreateManagedString(*arPanelObj.pObjectInterface->pMovie, &newValue, ptemp);

    arPanelObj.pObjectInterface->SetMember(arPanelObj.mValue.pObject, "text", newValue,
                                            (arPanelObj.Type & 0x8f) == 0xa);

    bool release = (((unsigned int)newValue.Type >> 6) & 1) != 0;
    if (release)
        newValue.pObjectInterface->ObjectRelease(&newValue, newValue.mValue.pObject);
}
}   // namespace ns_SetLocationName

// @f4 0x1412bd700
namespace ns_lambda_0bc98640_operator_call {
struct lambda_0bc98640_operator_call_Target;

struct lambda_0bc98640_operator_call_Registry {
    uint8_t base[0x200];
    uint8_t table[1];
};

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, lambda_0bc98640_operator_call_Target* target, uint32_t id);

extern lambda_0bc98640_operator_call_Registry* BSTSingletonSDMBase_pinstanceS;

// Registers the target under the given id when one is supplied; always reports false.
bool lambda_0bc98640_operator_call(const uint32_t* id, lambda_0bc98640_operator_call_Target** target)
{
    if (*target) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, *target, *id);
    }
    return false;
}
}   // namespace ns_lambda_0bc98640_operator_call

// @f4 0x1412bd780
namespace ns_lambda_e421da7c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e421da7c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_e421da7c_operator_call

// @f4 0x1412bd810
namespace ns_lambda_2899106d_operator_call {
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
bool lambda_2899106d_operator_call(void* context, Entry** item)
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
}   // namespace ns_lambda_2899106d_operator_call

// @f4 0x1412bd860
namespace ns_lambda_2899106d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2899106d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_2899106d_helper_func_cdecl

// @f4 0x1412bd8e0
namespace ns_lambda_3c50c1a0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_3c50c1a0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_3c50c1a0_operator_call

// @f4 0x1412bd900
namespace ns_lambda_3c50c1a0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_3c50c1a0_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_3c50c1a0_helper_func_cdecl

// @f4 0x1412bd940
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1f2d4251 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StringTable {
public:
    struct Entry {
        uint64_t key;
        BSFixedString value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_1f2d4251e3d5752285bb7ed3bee06bcd_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_1f2d4251(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1f2d4251e3d5752285bb7ed3bee06bcd_: the work done on each entry (its type has no name in C++).
struct Work1f2d4251 {
    // _lambda_1f2d4251e3d5752285bb7ed3bee06bcd_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_1f2d4251_operator_call(uint64_t key, BSFixedString& value);

    BSContainer::ForEachResult operator()(uint64_t& key, BSFixedString& value) { return lambda_1f2d4251_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void StringTable::BSTScatterTableBase_ForEachImpl_lambda_1f2d4251<Work1f2d4251>(Work1f2d4251& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1f2d4251
