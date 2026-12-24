// Functions of game/interface/hud/HUDNotificationEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a64330
namespace ns_ExperienceMeterDisplayData_ctor {
// src: reasoned name. The fields this function touches.
struct Record {
    uint32_t id;  // 0
    float weight;  // 4
    uint8_t first;  // 8
    uint8_t second;  // 9
};

// src: reasoned name. Stores the four values and returns the record (a constructor, written out).
Record* ExperienceMeterDisplayData_ctor(Record* record, uint32_t id, float weight, uint8_t first, uint8_t second)
{
    record->weight = weight;
    record->id = id;
    record->second = second;
    record->first = first;
    return record;
}
}   // namespace ns_ExperienceMeterDisplayData_ctor

// @f4 0x140a64380
namespace ns_ExperienceModelData_ctor {
struct Object;
struct ExperienceModelData;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};

struct ExperienceModelData
{
    uint32_t m0; // +0x0
    uint32_t m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    float FinalExperiencePoints; // +0x10
    float CurrentLevelThreshhold; // +0x14
    float NextLevelThresshold; // +0x18
    float PointsInThisLevel; // +0x1c
    float InitialLevelProgress; // +0x20
    float FinalLevelProgress; // +0x24
};

float GamePlayFormulas_GetRequiredExperiencePoints(int) throw();
void* ExperienceModelData_ctor(ExperienceModelData* apThis, Object* arData)
{
    apThis->m0 = arData->m0;
    apThis->m4 = arData->m4;
    apThis->m8 = arData->m8;
    (&apThis->mc)[0] = arData->mc;
    apThis->FinalExperiencePoints = (*(float*)&apThis->m8) + (*(float*)&apThis->m4);
    float result;
    result = GamePlayFormulas_GetRequiredExperiencePoints(apThis->m0);
    apThis->CurrentLevelThreshhold = result;
    float result2 = GamePlayFormulas_GetRequiredExperiencePoints((apThis->m0 + 1));
    float value5 = apThis->CurrentLevelThreshhold;
    apThis->NextLevelThresshold = result2;
    apThis->PointsInThisLevel = result2 - value5;
    apThis->InitialLevelProgress = (((*(float*)&apThis->m4) - value5) * (1.0f / (result2 - value5)));
    apThis->FinalLevelProgress = (1.0f / (result2 - value5)) * ((apThis->FinalExperiencePoints) - value5);
    return apThis;
}
}   // namespace ns_ExperienceModelData_ctor

// @f4 0x140a644a0
namespace ns_ExperienceModelData_ConvertProgressToExperience {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x4];
    float offset;  // 4
    char unk8[0xc];
    float base;  // 14
    char unk18[0x4];
    float scale;  // 1c
};

// src: reasoned name. Maps the value through the record's scale and offsets.
float ExperienceModelData_ConvertProgressToExperience(const Record* record, float value)
{
    return value * record->scale + record->base - record->offset;
}
}   // namespace ns_ExperienceModelData_ConvertProgressToExperience

// @f4 0x140a644c0
namespace ns_HUDNotificationEvent_ctor_BSFixedString_TESQuest {
struct HUDNotificationEvent;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct HUDNotificationEvent
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    Object5* pQuest;
    void* pObjective;
    void* pMarkerData;
    uint8_t pad28[0x10];
    bool m38;
    uint8_t pad39[0x3];
    bool m3c;
};

struct Object2
{
    uint8_t pad0[0x28];
    unsigned char m28;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8();
};

struct Object4
{
    unsigned char m0;
};

struct Object5
{
    uint8_t pad0[0x50];
    int m50;
};

struct StackObj20
{
    Object4* m0;
    int m8;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char str_empty[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, int);
void BGSQuestInstanceText_ParseString(void*, void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_ctor_2(void*, void*);
void BSFixedStringCS_ctor(void*);
void** BSFixedStringCS_operator_shl(void*, void*);

void* HUDNotificationEvent_ctor_BSFixedString_TESQuest(HUDNotificationEvent* apThis, void* arMessageType, Object2* arQuest)
{
    StackObj20 tmp;
    BSFixedString_ctor_2(apThis, arMessageType);
    BSFixedStringCS_ctor(&apThis->m8);
    int bSuppress = 0;
    apThis->pQuest = (Object5*)arQuest;
    apThis->pObjective = 0;
    apThis->pMarkerData = 0;
    (&apThis->m38)[0] = 0;
    apThis->m3c = 0;
    Object3* sub = (Object3*)&arQuest->m28;
    void* result3 = sub->vf8();
    tmp.m0 = 0;
    tmp.m8 = 0;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&tmp, result3, 0);
    if (tmp.m0 == 0 || tmp.m0->m0 == 0)
    {
        bSuppress = 1;
    }
    *(char*)&apThis->m3c = (char)bSuppress;
    if ((char)bSuppress == 0)
    {
        BGSQuestInstanceText_ParseString(&tmp, apThis->pQuest, apThis->pQuest->m50);
        BSFixedStringCS_operator_shl(&apThis->m8, (tmp.m0 != 0 ? (void*)(tmp.m0) : (void*)(str_empty)));
    }
    Object4* pTemp = tmp.m0;
    if (pTemp != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pTemp, 0);
    }
    return apThis;
}
}   // namespace ns_HUDNotificationEvent_ctor_BSFixedString_TESQuest

// @f4 0x140a64710
namespace ns_HUDNotificationEvent_ctor_BGSQuestObjective {

// HUD notification event and the quest objective it names. The layouts are copied from the type information of the
// game's development build: HUDNotificationEvent is 64 bytes, BGSQuestObjective 40, BSFixedString 8.
struct BSStringPoolEntry;

struct BSFixedString;
struct BSFixedStringCS;
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* source);
void BSFixedStringCS_ctor(BSFixedStringCS* string);
struct BSFixedString {
    BSStringPoolEntry* pData;  // 0x00
    BSFixedString() {}
    BSFixedString(const BSFixedString& r) { BSFixedString_ctor_2(this, &r); }
};

struct BSFixedStringCS {
    BSStringPoolEntry* pData;  // 0x00
    BSFixedStringCS() { BSFixedStringCS_ctor(this); }
};

// A heap string: buffer, length and capacity.
struct BSStringT {
    char* pString;             // 0x00
    unsigned short sLen;       // 0x08
    unsigned short sMaxLen;    // 0x0a
};

class BGSLocalizedString {
public:
    BSStringPoolEntry* pData;  // 0x00
};

class TESQuestTarget;

class TESQuest {
public:
    unsigned char unknown_00[0x50];  // fields this constructor does not touch
    unsigned int uiCurrentInstanceID;  // 0x50
};

class BGSQuestObjective {
public:
    BGSLocalizedString strDisplayText;  // 0x00
    TESQuest* pOwnerQuest;              // 0x08
    TESQuestTarget** pTargetsA;         // 0x10
    unsigned int uiNumTargets;          // 0x18
    unsigned short usIndex;             // 0x1c
    bool bInitialized;                  // 0x1e
    char cState;                        // 0x1f
    unsigned int uiFlags;               // 0x20
};

struct XPChangeData {
    unsigned char bytes[16];
};

template <class T>
struct BSTOptional {
    T value;                 // 0x00
    bool hasValue;           // 0x10
    unsigned char pad[3];
    BSTOptional() : hasValue(false) {}
};

struct MapMarkerData;

class HUDNotificationEvent {
public:
    HUDNotificationEvent(const BSFixedString& arMessageType, BGSQuestObjective& arObjective);

    BSFixedString MessageType;           // 0x00
    BSFixedStringCS MessageTitle;        // 0x08
    TESQuest* pQuest;                    // 0x10
    BGSQuestObjective* pObjective;        // 0x18
    const MapMarkerData* pMarkerData;     // 0x20
    BSTOptional<XPChangeData> XPChange;   // 0x28
    bool SuppressNotification;            // 0x3c
};

char* BGSLocalizedString_QString(const BGSLocalizedString* localized);
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* string, const char* source, int length);
void BGSQuestInstanceText_ParseString(BSStringT* string, TESQuest* quest, unsigned int instanceID);
void BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSStringT* string, const char* format, ...);
void BSFixedStringCS_operator_shl(BSFixedStringCS* string, const char* text);
void MemoryManager_UpdateInitState(void* manager, unsigned int* initFence);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

extern const char str_empty[];    // an empty string
extern const char str_s_s_4[];    // "%s: %s"
extern const char str_s_s_5[];    // "%s %s"
extern const char* sHUDCompleted_uValue_str;     // the localized word of a completed objective
extern const char* sHUDFailed_uValue_str;     // the localized word of a failed objective
extern const char* sOr_uValue_str;     // the localized word "or"
extern BSStringPoolEntry* HUDCRC32_HDT_OBJECTIVE_ADDED;  // the message type of an added objective
extern BSStringPoolEntry* HUDCRC32_HDT_OBJECTIVE_COMPLETED;  // the message type of a completed objective
extern unsigned char MemoryManager_Instance_cbuffer[];     // the memory manager
extern unsigned int MemoryManager_Instance_uiinitFence;        // its init state

// src: PC_PDB_2019 0x140a64710
HUDNotificationEvent::HUDNotificationEvent(const BSFixedString& arMessageType, BGSQuestObjective& arObjective)
    : MessageType(arMessageType), pQuest(arObjective.pOwnerQuest), pObjective(&arObjective), pMarkerData(nullptr), XPChange(), SuppressNotification(false)
{

    char* titleText = BGSLocalizedString_QString(&arObjective.strDisplayText);

    BSStringT tempTitleString;
    tempTitleString.pString = nullptr;
    tempTitleString.sLen = 0;
    tempTitleString.sMaxLen = 0;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&tempTitleString, titleText, 0);

    char* title = tempTitleString.pString;
    this->SuppressNotification = title == nullptr || *title == '\0';

    if (!this->SuppressNotification)
    {
        BGSQuestInstanceText_ParseString(&tempTitleString, this->pQuest, this->pQuest->uiCurrentInstanceID);

        BSStringT finalString;
        finalString.pString = nullptr;
        finalString.sLen = 0;
        finalString.sMaxLen = 0;

        if (this->MessageType.pData == HUDCRC32_HDT_OBJECTIVE_ADDED)
        {
            if ((this->pObjective->uiFlags & 1) > 0)
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&finalString, str_s_s_5, sOr_uValue_str,
                              tempTitleString.pString ? tempTitleString.pString : (const char*)str_empty);
            else
                BSStringT_char_1_DynamicMemoryManagementPol_Set(&finalString, tempTitleString.pString ? tempTitleString.pString : (const char*)str_empty, 0);
        }
        else if (this->MessageType.pData == HUDCRC32_HDT_OBJECTIVE_COMPLETED)
        {
            BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&finalString, str_s_s_4, sHUDCompleted_uValue_str,
                          tempTitleString.pString ? tempTitleString.pString : (const char*)str_empty);
        }
        else
        {
            BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&finalString, str_s_s_4, sHUDFailed_uValue_str,
                          tempTitleString.pString ? tempTitleString.pString : (const char*)str_empty);
        }

        char* messageText = finalString.pString;
        BSFixedStringCS_operator_shl(&this->MessageTitle,
                      finalString.pString ? messageText : (char*)str_empty);
        if (messageText != nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, messageText, false);
        }
    }

    char* leftovers = tempTitleString.pString;
    if (leftovers != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, leftovers, false);
    }
}
}   // namespace ns_HUDNotificationEvent_ctor_BGSQuestObjective

// @f4 0x140a648d0
namespace ns_HUDNotificationEvent_ctor_MapMarkerData {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();

    const char* data;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* text) throw();
    uint32_t QLength() const throw();

    const char* data;
};

extern BSFixedString HUDCRC32_HDT_LOCATION_DISCOVERED;

class MapMarkerData
{
public:
    const char* GetLocationName() const throw();

    char LocationName[0x10];
    unsigned char cFlags;
    unsigned char cOriginalFlags;
    unsigned short sType;
};

struct XPChangeData
{
    unsigned int PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    bool SyncedXP;
};

template <class T>
struct BSTOptional
{
    BSTOptional(const T& value) throw() : hasValue(false)
    {
        new (&storage) T(value);
        hasValue = true;
    }

    T storage;
    bool hasValue;
};

class TESQuest;
class BGSQuestObjective;

struct HUDNotificationEvent
{
    HUDNotificationEvent(const MapMarkerData& arMarkerData, const XPChangeData& arXPChange);

    BSFixedString MessageType;          // 0x00
    BSFixedStringCS MessageTitle;       // 0x08
    TESQuest* pQuest;                   // 0x10
    BGSQuestObjective* pObjective;      // 0x18
    const MapMarkerData* pMarkerData;   // 0x20
    BSTOptional<XPChangeData> XPChange; // 0x28
    bool SuppressNotification;          // 0x3c
};

// src: PC_PDB_2019 0x140a648d0
HUDNotificationEvent::HUDNotificationEvent(const MapMarkerData& arMarkerData, const XPChangeData& arXPChange)
    : MessageType(HUDCRC32_HDT_LOCATION_DISCOVERED)
    , MessageTitle(arMarkerData.GetLocationName())
    , pQuest(0)
    , pObjective(0)
    , pMarkerData(&arMarkerData)
    , XPChange(arXPChange)
{
    SuppressNotification = MessageTitle.QLength() == 0;
}
}   // namespace ns_HUDNotificationEvent_ctor_MapMarkerData

// @f4 0x140a64970
namespace ns_HUDNotificationEvents_lambda_9382cc72_operator_call {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t HUDNotificationEvents_lambda_9382cc72_operator_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::HUDNotificationEvents_lambda_9382cc72_operator_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace ns_HUDNotificationEvents_lambda_9382cc72_operator_call

// @f4 0x140a649a0
namespace ns_HUDNotificationEvents_lambda_9382cc72_helper_func_cdecl {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t HUDNotificationEvents_lambda_9382cc72_helper_func_cdecl(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace ns_HUDNotificationEvents_lambda_9382cc72_helper_func_cdecl

// @f4 0x140a649e0
namespace ns_HUDNotificationEvents_lambda_9bccf1dd_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDNotificationEvents_lambda_9bccf1dd_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_HUDNotificationEvents_lambda_9bccf1dd_operator_call

// @f4 0x140a64a60
namespace ns_HUDNotificationEvents_lambda_d3b5c3f1_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDNotificationEvents_lambda_d3b5c3f1_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_HUDNotificationEvents_lambda_d3b5c3f1_operator_call

// @f4 0x140a64af0
namespace ns_HUDNotificationEvents_lambda_6fb94c48_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDNotificationEvents_lambda_6fb94c48_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_HUDNotificationEvents_lambda_6fb94c48_operator_call

// @f4 0x140a64b10
namespace ns_HUDNotificationEvents_lambda_6fb94c48_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDNotificationEvents_lambda_6fb94c48_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_HUDNotificationEvents_lambda_6fb94c48_helper_func_cdecl

// @f4 0x140a64b80
namespace ns_HUDNotificationEvents_lambda_0d555866_operator_call {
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
bool HUDNotificationEvents_lambda_0d555866_operator_call(void* context, Entry** item)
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
}   // namespace ns_HUDNotificationEvents_lambda_0d555866_operator_call

// @f4 0x140a64bd0
namespace ns_HUDNotificationEvents_lambda_0d555866_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDNotificationEvents_lambda_0d555866_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_HUDNotificationEvents_lambda_0d555866_helper_func_cdecl

// @f4 0x142a7fca0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDNotificationEvents {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDNotificationEvents();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDNotificationEvents() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDNotificationEvents);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDNotificationEvents

// @f4 0x142a7fcd0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDNotificationEvents {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDNotificationEvents()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDNotificationEvents

// @f4 0x142a7fce0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDNotificationEvents {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDNotificationEvents;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDNotificationEvents()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDNotificationEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDNotificationEvents

// @f4 0x142a7fcf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDNotificationEvents {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDNotificationEvents;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDNotificationEvents()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDNotificationEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDNotificationEvents

// @f4 0x142a7fd00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDNotificationEvents {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDNotificationEvents;

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDNotificationEvents()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDNotificationEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDNotificationEvents

// @f4 0x142a7fd10
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HUDNotificationEvents {
extern unsigned char EmptyIdentifierSC_HUDNotificationEvents[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDNotificationEvents()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDNotificationEvents, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HUDNotificationEvents

// @f4 0x142bca270
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDNotificationEvents {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDNotificationEvents

// @f4 0x142bca2d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDNotificationEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDNotificationEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDNotificationEvents

// @f4 0x142bca2e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDNotificationEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDNotificationEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDNotificationEvents

// @f4 0x142bca2f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDNotificationEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDNotificationEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDNotificationEvents
