// Functions of game/ai/custompackages/CustomPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "Actor.h"

// @f4 0x140f52080
namespace ns_CustomActorPackageData_LoadGame {
// The engine's interned string handle.  src: modding community
class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

void BSFixedString_ctor(BSFixedString* string);                       // BSFixedString default constructor
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);  // CRC32 of a pointer-sized key

struct SaveBuffer;
struct Reference;

class Factory;
class Handler;

// One entry of the creator table: name key, factory, chain link.
struct Entry
{
    const char* key;                 // 0x00
    Factory* value;        // 0x08
    Entry* next;           // 0x10
};

// The registry of creators, a scatter table keyed by name.
struct Registry
{
    char pad00[0x0c];
    uint32_t capacity;               // 0x0c
    char pad10[8];
    Entry* sentinel;       // 0x18
    char pad20[0x1820 - 0x20];
    Entry* entries;        // 0x1820

    Entry* Find(const char* key, uint32_t hash)
    {
        if (!entries)
            return 0;
        Entry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        Entry* found = 0;
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }
};

class Factory
{
public:
    virtual void Unk00();
    virtual Handler* Create();     // 0x08
};

struct LoadTarget;

class Handler
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06();
    virtual void Load(SaveBuffer* buffer, LoadTarget* target);   // 0x38
};

struct Reference
{
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
    virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34();
    virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44();
    virtual void Unk45(); virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49();
    virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54();
    virtual void Unk55(); virtual void Unk56(); virtual void Unk57();
    virtual const char* GetName();           // 0x1d0

    char pad08[0x0c];
    uint32_t formID;                         // 0x14
};

struct LoadArgs
{
    SaveBuffer* buffer;            // 0x00
    Reference* reference;          // 0x08
};

extern char str_Resetting_out_of_date_exec_state_data_fr;                   // log format

Actor* TESPackage_GetCustomPackageData(Reference* reference);
void BGSLoadGameBuffer_LoadDataEndian(SaveBuffer* buffer, void* data, uint32_t size, uint32_t alignment);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(SaveBuffer* buffer, BSFixedString* string);
void BGSPackageDataList_LoadGame(void* data, SaveBuffer* buffer);
Registry* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
bool TESForm_IsCreated(Reference* reference);
bool TESCustomPackageData_IsVersionCurrent(Actor* actor, uint32_t id);
void SaveGameWarning_char(void* format, const char* name, uint32_t formID);
void BGSProcedureTreeExecStateFactory_DestroySafe(Handler* handler);

struct LoadTarget
{
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Detach(Reference* reference);   // 0x40

    char data[0x18];                         // 0x08
    Handler* handler;              // 0x20

    void CustomActorPackageData_LoadGame(LoadArgs* args);
};

// Loads the handler from the save: reads the owner id and the handler's type name, creates it through the registry
// and lets it load; when the reference is an actor that no longer owns it, the handler is discarded.
void LoadTarget::CustomActorPackageData_LoadGame(LoadArgs* args)
{
    Reference* reference = args->reference;
    SaveBuffer* buffer = args->buffer;
    Actor* actor = 0;
    if (reference)
        actor = TESPackage_GetCustomPackageData(reference);
    uint32_t ownerID = 0;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &ownerID, 4, 4);
    BGSPackageDataList_LoadGame(data, buffer);
    BSFixedString name;
    BSFixedString_ctor(&name);
    BGSLoadGameBuffer_LoadStringA_BSFixedString(buffer, &name);
    Handler* created = 0;
    Registry* registry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, name.data, 0);
    Entry* entry = registry->Find(name.data, hash);
    if (entry && entry->value)
        created = entry->value->Create();
    handler = created;
    if (created)
        created->Load(buffer, this);
    if (actor && !TESForm_IsCreated(reference) && !TESCustomPackageData_IsVersionCurrent(actor, ownerID))
    {
        uint32_t formID = reference->formID;
        SaveGameWarning_char(&str_Resetting_out_of_date_exec_state_data_fr, reference->GetName(), formID);
        BGSProcedureTreeExecStateFactory_DestroySafe(handler);
        handler = 0;
        Detach(reference);
    }
}
}   // namespace ns_CustomActorPackageData_LoadGame
