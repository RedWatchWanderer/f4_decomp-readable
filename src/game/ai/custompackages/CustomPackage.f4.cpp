// Functions of game/ai/custompackages/CustomPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "Actor.h"

// @f4 0x140f52080  game/ai/custompackages/CustomPackage.cpp:117
// The engine's interned string handle.  src: modding community
class BSFixedString
{
public:
    ~BSFixedString();
    const char* pData;
};

void BSFixedString_ctor(BSFixedString* string);                       // BSFixedString default constructor
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);  // CRC32 of a pointer-sized key

struct BGSLoadFormBuffer;
struct TESPackage;

class Factory;
class IProcedureTreeExecState;

// One entry of the creator table: name key, factory, chain link.
struct Entry
{
    const char* Key;                 // 0x00
    Factory* Value;        // 0x08
    Entry* pNext;           // 0x10
};

// The registry of creators, a scatter table keyed by name.
struct Registry
{
    char pad00[0x0c];
    uint32_t Factories_uiSize;               // 0x0c
    char pad10[8];
    Entry* Factories_pTerminator;       // 0x18
    char pad20[0x1820 - 0x20];
    Entry* Factories_pTable;        // 0x1820

    Entry* Find(const char* key, uint32_t hash)
    {
        if (!Factories_pTable)
            return 0;
        Entry* entry = &Factories_pTable[hash & (Factories_uiSize - 1)];
        if (!entry || !entry->pNext)
            return 0;
        Entry* found = 0;
        do
        {
            if (entry->Key == key)
            {
                found = entry;
                break;
            }
            entry = entry->pNext;
        } while (entry && entry != Factories_pTerminator);
        return found;
    }
};

class Factory
{
public:
    virtual void Unk00();
    virtual IProcedureTreeExecState* Create();     // 0x08
};

struct CustomActorPackageData;

class IProcedureTreeExecState
{
public:
    virtual void Unk00(); virtual void CleanUp(); virtual void RecycleChildren(); virtual void GetDialogueTopicSelection(); virtual void GetHoldPositionLocation();
    virtual void QType(); virtual void SaveGame();
    virtual void Load(BGSLoadFormBuffer* buffer, CustomActorPackageData* target);   // 0x38
};

struct TESPackage
{
    virtual void Unk00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void Unk05(); virtual void Unk06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void Unk50(); virtual void Unk51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();           // 0x1d0

    char pad08[0x0c];
    uint32_t iFormID;                         // 0x14
};

struct ActorPackageLoadFormBuffer
{
    BGSLoadFormBuffer* pBuffer;            // 0x00
    TESPackage* pPackage;          // 0x08
};


Actor* TESPackage_GetCustomPackageData(TESPackage* reference);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t alignment);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadFormBuffer* buffer, BSFixedString* string);
void BGSPackageDataList_LoadGame(void* data, BGSLoadFormBuffer* buffer);
Registry* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
bool TESForm_IsCreated(TESPackage* reference);
bool TESCustomPackageData_IsVersionCurrent(Actor* actor, uint32_t id);
void SaveGameWarning_char(void* format, const char* name, uint32_t formID);
void BGSProcedureTreeExecStateFactory_DestroySafe(IProcedureTreeExecState* handler);

struct CustomActorPackageData
{
    virtual void Unk00(); virtual void GetPackageType(); virtual void GetProcedureExecState(); virtual void SetProcedureExecState(); virtual void ClearProcedureExecState();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void ResetPackData(TESPackage* reference);   // 0x40

    char PackageData[0x18];                         // 0x08
    IProcedureTreeExecState* pProcedureExecState;              // 0x20

    void CustomActorPackageData_LoadGame(ActorPackageLoadFormBuffer* apCustomLoadGameBuffer);
};

// Loads the handler from the save: reads the owner id and the handler's type name, creates it through the registry
// and lets it load; when the reference is an actor that no longer owns it, the handler is discarded.
void CustomActorPackageData::CustomActorPackageData_LoadGame(ActorPackageLoadFormBuffer* apCustomLoadGameBuffer)
{
    TESPackage* ppack = apCustomLoadGameBuffer->pPackage;
    BGSLoadFormBuffer* apLoadGameBuffer = apCustomLoadGameBuffer->pBuffer;
    Actor* actor = 0;
    if (ppack)
        actor = TESPackage_GetCustomPackageData(ppack);
    uint32_t isavedVersion = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &isavedVersion, 4, 4);
    BGSPackageDataList_LoadGame(PackageData, apLoadGameBuffer);
    BSFixedString string;
    BSFixedString_ctor(&string);
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &string);
    IProcedureTreeExecState* created = 0;
    Registry* registry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, string.pData, 0);
    Entry* entry = registry->Find(string.pData, hash);
    if (entry && entry->Value)
        created = entry->Value->Create();
    pProcedureExecState = created;
    if (created)
        created->Load(apLoadGameBuffer, this);
    if (actor && !TESForm_IsCreated(ppack) && !TESCustomPackageData_IsVersionCurrent(actor, isavedVersion))
    {
        uint32_t formID = ppack->iFormID;
        SaveGameWarning_char("Resetting out-of-date exec state data from savegame for package '%s' (%08X).", ppack->GetFormEditorID(), formID);
        BGSProcedureTreeExecStateFactory_DestroySafe(pProcedureExecState);
        pProcedureExecState = 0;
        ResetPackData(ppack);
    }
}
