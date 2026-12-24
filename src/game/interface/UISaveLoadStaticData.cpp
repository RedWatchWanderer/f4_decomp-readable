// Functions of game/interface/UISaveLoadStaticData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "NiAVObject.h"
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <intrin.h>

// @f4 0x1412bdac0
namespace ns_UISaveLoadStaticData_lambda_3917b636_operator_call {
extern "C" {
void BSResource_Streamer_RescheduleEntry_NiNode(void* a, void* b, uint32_t c);
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;
}

// UISaveLoadStaticData_lambda_3917b636_operator_call: forward a non-null pointer to the global dispatcher.
bool UISaveLoadStaticData_lambda_3917b636_operator_call(void* self, void** arg)
{
    void* value = *arg;
    if (value) {
        void* global = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        BSResource_Streamer_RescheduleEntry_NiNode((char*)global + 0x200, value, *(uint32_t*)self);
    }
    return false;
}
}   // namespace ns_UISaveLoadStaticData_lambda_3917b636_operator_call

// @f4 0x1412bdb10
namespace ns_UISaveLoadStaticData_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UISaveLoadStaticData_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_UISaveLoadStaticData_lambda_4b841932_operator_call

// @f4 0x1412bdb60
namespace ns_UISaveLoadStaticData_SaveGame {
// src: PC_PDB_2019 0x1412bdb60 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for bool 0x140006c00, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (SaveGame)
class HelpMessageManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (SaveGame)
class FavoritesManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (SaveGame)
class HolotapeDataManager
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// The three managers' singleton instances: the pinstanceS of BSTSingletonSDMBase<BSTSDMTraits<T,
// BSTSingletonSDMOpStaticBuffer<T> > >::QInstancePtr for each (src: PDB 1.10.155), one instance each, not named in the
// shared map
extern HelpMessageManager* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern HolotapeDataManager* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;

namespace UISaveLoadStaticData
{
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
}

// Marks the interface's data as present, then lets the help message, favorites and holotape managers save theirs.
// The metadata argument is unused by this write and the game's code shows no value for it: written 0.
void UISaveLoadStaticData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    if (apSaveGameBuffer)
    {
        bool bmisc = true;
        apSaveGameBuffer->SaveData(&bmisc, sizeof(bmisc), 0);
        BSTSingletonSDMBase_pinstanceS_HelpMessageManager->SaveGame(apSaveGameBuffer);
        BSTSingletonSDMBase_pinstanceS_FavoritesManager->SaveGame(apSaveGameBuffer);
        BSTSingletonSDMBase_pinstanceS_HolotapeDataManager->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace ns_UISaveLoadStaticData_SaveGame

// @f4 0x1412bdbe0
namespace ns_UISaveLoadStaticData_LoadGame {
void BGSLoadGameBuffer_LoadDataEndian(char*, uint8_t*, uint32_t, uint32_t);
void QuestMenuUtils_SetDisplayingMiscObjectives(uint8_t);
void HelpMessageManager_LoadGame(char*, char*);
void FavoritesManager_LoadGame(char*, char*);
void HolotapeDataManager_LoadGame(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
extern char* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern char* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void UISaveLoadStaticData_LoadGame(char* arg0)
{
    uint8_t out1;
    if (arg0 != 0) {
        out1 = 0x0;
        BGSLoadGameBuffer_LoadDataEndian(arg0, &out1, 1, 1);
        uint8_t value2 = out1;
        QuestMenuUtils_SetDisplayingMiscObjectives(value2);
        char* value4 = BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
        HelpMessageManager_LoadGame(value4, arg0);
        char* value6 = BSTSingletonSDMBase_pinstanceS_FavoritesManager;
        FavoritesManager_LoadGame(value6, arg0);
        char* value8 = BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;
        HolotapeDataManager_LoadGame(value8, arg0);
    }
}
}   // namespace ns_UISaveLoadStaticData_LoadGame

// @f4 0x1412bdc50
namespace ns_UISaveLoadStaticData_Revert {
extern void* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern void* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern void* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;
void HolotapeDataManager_Revert(void*);
void PipboyManager_Revert(void*, void*);
void FavoritesManager_Revert(void*, void*);
void HelpMessageManager_Revert(void*, void*);

void UISaveLoadStaticData_Revert(void* apArg1)
{
    HelpMessageManager_Revert(BSTSingletonSDMBase_pinstanceS_HelpMessageManager, apArg1);
    FavoritesManager_Revert(BSTSingletonSDMBase_pinstanceS_FavoritesManager, apArg1);
    PipboyManager_Revert(BSTSingletonSDMBase_pinstanceS_PipboyManager, apArg1);
    HolotapeDataManager_Revert(BSTSingletonSDMBase_pinstanceS_HolotapeDataManager);
}
}   // namespace ns_UISaveLoadStaticData_Revert

// @f4 0x1412bdca0
namespace ns_UISaveLoadStaticData_FinishLoadGame {
extern void* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
void FavoritesManager_FinishLoadGame(void*, void*);
void HelpMessageManager_FinishLoadGame(void*, void*);

void UISaveLoadStaticData_FinishLoadGame(void* apArg1)
{
    HelpMessageManager_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_HelpMessageManager, apArg1);
    FavoritesManager_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_FavoritesManager, apArg1);
}
}   // namespace ns_UISaveLoadStaticData_FinishLoadGame

// @f4 0x1412bdce0
namespace ns_UISaveLoadStaticData_lambda_f5313769_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int UISaveLoadStaticData_lambda_f5313769_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_UISaveLoadStaticData_lambda_f5313769_operator_call

// @f4 0x1412bdd10
namespace ns_UISaveLoadStaticData_lambda_f5313769_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int UISaveLoadStaticData_lambda_f5313769_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_UISaveLoadStaticData_lambda_f5313769_helper_func_cdecl

// @f4 0x1412bdd50
namespace ns_UISaveLoadStaticData_lambda_b064fc8d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool UISaveLoadStaticData_lambda_b064fc8d_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UISaveLoadStaticData_lambda_b064fc8d_operator_call

// @f4 0x1412bddd0
namespace ns_UISaveLoadStaticData_lambda_b8284df8_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(__int64, __int64, int);

// Handle whose first member is the database entry pointer.  // src: PDB 1.10.155
struct ResHandle
{
	const void* pEntry;
};

// Reschedules a texture-streaming entry for the loaded handle.  // src: PDB 1.10.155
bool UISaveLoadStaticData_lambda_b8284df8_operator_call(const ResHandle* aHandle, void** aEntries)
{
	void* entry = *aEntries;
	if (entry != nullptr)
		BSResource_Streamer_RescheduleEntry_NiTexture((__int64)(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200), (__int64)entry,
			(int)(unsigned __int64)aHandle->pEntry);
	return false;
}
}   // namespace ns_UISaveLoadStaticData_lambda_b8284df8_operator_call

// @f4 0x1412bde50
namespace ns_UISaveLoadStaticData_lambda_0d2b5add_operator_call {
struct QueuedObject;
struct ReleaseQueue;

struct PendingQueues
{
    uint8_t queueState[0x200];
    uint64_t releaseQueueState;

    ReleaseQueue* GetReleaseQueue()
    {
        return reinterpret_cast<ReleaseQueue*>(&releaseQueueState);
    }
};

extern PendingQueues* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_Streamer_RescheduleEntry_BSShaderData(ReleaseQueue* queue, QueuedObject* object, uint32_t reason);

struct ReleaseVisitor
{
    uint32_t reason;

    bool UISaveLoadStaticData_lambda_0d2b5add_operator_call(QueuedObject* const& object) const;
};

bool ReleaseVisitor::UISaveLoadStaticData_lambda_0d2b5add_operator_call(QueuedObject* const& object) const
{
    QueuedObject* current = object;
    if (current)
        BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB->GetReleaseQueue(), current, reason);
    return false;
}
}   // namespace ns_UISaveLoadStaticData_lambda_0d2b5add_operator_call

// @f4 0x1412bded0
namespace ns_UISaveLoadStaticData_lambda_3b2bfefd_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool UISaveLoadStaticData_lambda_3b2bfefd_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UISaveLoadStaticData_lambda_3b2bfefd_operator_call

// @f4 0x1412bdf50
namespace ns_UISaveLoadStaticData_lambda_12964331_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool UISaveLoadStaticData_lambda_12964331_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_UISaveLoadStaticData_lambda_12964331_operator_call

// @f4 0x1412bdfc0
namespace ns_UISaveLoadStaticData_lambda_a2aa8df5_operator_call {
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
bool UISaveLoadStaticData_lambda_a2aa8df5_operator_call(void* context, Entry** item)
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
}   // namespace ns_UISaveLoadStaticData_lambda_a2aa8df5_operator_call

// @f4 0x1412be010
namespace ns_UISaveLoadStaticData_lambda_a2aa8df5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UISaveLoadStaticData_lambda_a2aa8df5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_UISaveLoadStaticData_lambda_a2aa8df5_helper_func_cdecl

// @f4 0x1412be070
namespace ns_UISaveLoadStaticData_lambda_e6f52dd9_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool UISaveLoadStaticData_lambda_e6f52dd9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_UISaveLoadStaticData_lambda_e6f52dd9_operator_call

// @f4 0x1412be090
namespace ns_UISaveLoadStaticData_lambda_e6f52dd9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* owner, void* entry);

bool UISaveLoadStaticData_lambda_e6f52dd9_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, entry);
    return true;
}
}   // namespace ns_UISaveLoadStaticData_lambda_e6f52dd9_helper_func_cdecl

// @f4 0x1412be0c0
namespace ns_UISaveLoadStaticData_lambda_6b06fcbc_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool UISaveLoadStaticData_lambda_6b06fcbc_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_UISaveLoadStaticData_lambda_6b06fcbc_operator_call

// @f4 0x1412be0e0
namespace ns_UISaveLoadStaticData_lambda_6b06fcbc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* owner, void* entry);

bool UISaveLoadStaticData_lambda_6b06fcbc_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, entry);
    return true;
}
}   // namespace ns_UISaveLoadStaticData_lambda_6b06fcbc_helper_func_cdecl

// @f4 0x1412be130
namespace ns_UISaveLoadStaticData_lambda_806926fc_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UISaveLoadStaticData_lambda_806926fc_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_UISaveLoadStaticData_lambda_806926fc_operator_call

// @f4 0x1412be180
namespace ns_UISaveLoadStaticData_lambda_806926fc_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UISaveLoadStaticData_lambda_806926fc_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_UISaveLoadStaticData_lambda_806926fc_helper_func_cdecl

// @f4 0x1412be200
namespace ns_UISaveLoadStaticData_lambda_5c80f889_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool UISaveLoadStaticData_lambda_5c80f889_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_UISaveLoadStaticData_lambda_5c80f889_operator_call

// @f4 0x1412be220
namespace ns_UISaveLoadStaticData_lambda_5c80f889_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool UISaveLoadStaticData_lambda_5c80f889_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_UISaveLoadStaticData_lambda_5c80f889_helper_func_cdecl

// @f4 0x142ad1560
namespace ns_init_DEG_15_UISaveLoadStaticData {
extern float DEG_1_UISaveLoadStaticData;
extern float DEG_15_UISaveLoadStaticData;

// Derives one global setting from another at startup.
void init_DEG_15_UISaveLoadStaticData()
{
    DEG_15_UISaveLoadStaticData = DEG_1_UISaveLoadStaticData * 15.0f;
}
}   // namespace ns_init_DEG_15_UISaveLoadStaticData

// @f4 0x142ad1580
namespace ns_init_DEG_1_UISaveLoadStaticData {
extern float DEG_TO_RAD_UISaveLoadStaticData;
extern float DEG_1_UISaveLoadStaticData;

void init_DEG_1_UISaveLoadStaticData()
{
    DEG_1_UISaveLoadStaticData = DEG_TO_RAD_UISaveLoadStaticData;
}
}   // namespace ns_init_DEG_1_UISaveLoadStaticData

// @f4 0x142ad15a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_UISaveLoadStaticData {
extern unsigned char EmptyIdentifierSC_UISaveLoadStaticData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_UISaveLoadStaticData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_UISaveLoadStaticData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_UISaveLoadStaticData

// @f4 0x142ad15b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_UISaveLoadStaticData {
extern float fHk2BSScaleSC_UISaveLoadStaticData;
extern float fBS2HkScaleSC_UISaveLoadStaticData;

// src: reasoned name; caches the reciprocal of a floating-point configuration value.
void InitializeReciprocalConfigurationValue()
{
    fBS2HkScaleSC_UISaveLoadStaticData = 1.0f / fHk2BSScaleSC_UISaveLoadStaticData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_UISaveLoadStaticData

// @f4 0x142ad15d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_UISaveLoadStaticData {
extern float DEG_15_UISaveLoadStaticData;
extern float fMaxAngleToConsiderForwardC_UISaveLoadStaticData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_UISaveLoadStaticData()
{
    fMaxAngleToConsiderForwardC_UISaveLoadStaticData = DEG_15_UISaveLoadStaticData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_UISaveLoadStaticData

// @f4 0x142ad15f0
namespace ns_init_Movement_Constants_fSmallAngleS_UISaveLoadStaticData {
extern float DEG_1_UISaveLoadStaticData;
extern float fSmallAngleS_UISaveLoadStaticData;

void init_Movement_Constants_fSmallAngleS_UISaveLoadStaticData()
{
    fSmallAngleS_UISaveLoadStaticData = DEG_1_UISaveLoadStaticData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_UISaveLoadStaticData

// @f4 0x142ad1610
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_UISaveLoadStaticData {
extern float DEG_1_UISaveLoadStaticData;
extern float fSmallAngleSpeedS_UISaveLoadStaticData;

void init_Movement_Constants_fSmallAngleSpeedS_UISaveLoadStaticData()
{
    fSmallAngleSpeedS_UISaveLoadStaticData = DEG_1_UISaveLoadStaticData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_UISaveLoadStaticData

// @f4 0x142ad1630
namespace ns_init_bhkConvert_vBS2HkScaleSC_UISaveLoadStaticData {
extern float fBS2HkScaleSC_UISaveLoadStaticData;
extern float vBS2HkScaleSC_UISaveLoadStaticData;
extern float vBS2HkScaleSC_m128_f32_1_UISaveLoadStaticData;
extern float vBS2HkScaleSC_m128_f32_2_UISaveLoadStaticData;

void init_bhkConvert_vBS2HkScaleSC_UISaveLoadStaticData()
{
	vBS2HkScaleSC_UISaveLoadStaticData = fBS2HkScaleSC_UISaveLoadStaticData;
	vBS2HkScaleSC_m128_f32_1_UISaveLoadStaticData = fBS2HkScaleSC_UISaveLoadStaticData;
	vBS2HkScaleSC_m128_f32_2_UISaveLoadStaticData = fBS2HkScaleSC_UISaveLoadStaticData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_UISaveLoadStaticData

// @f4 0x142ad1660
namespace ns_init_bhkConvert_vHk2BSScaleSC_UISaveLoadStaticData {
extern float fHk2BSScaleSC_UISaveLoadStaticData;
extern float vHk2BSScaleSC_UISaveLoadStaticData;
extern float vHk2BSScaleSC_m128_f32_1_UISaveLoadStaticData;
extern float vHk2BSScaleSC_m128_f32_2_UISaveLoadStaticData;

void init_bhkConvert_vHk2BSScaleSC_UISaveLoadStaticData()
{
	vHk2BSScaleSC_UISaveLoadStaticData = fHk2BSScaleSC_UISaveLoadStaticData;
	vHk2BSScaleSC_m128_f32_1_UISaveLoadStaticData = fHk2BSScaleSC_UISaveLoadStaticData;
	vHk2BSScaleSC_m128_f32_2_UISaveLoadStaticData = fHk2BSScaleSC_UISaveLoadStaticData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_UISaveLoadStaticData

// @f4 0x142bf6930
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadStaticData {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadStaticData()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadStaticData
