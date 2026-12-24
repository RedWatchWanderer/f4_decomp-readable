// Functions of game/interface/UISaveLoadStaticData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1412bdac0
namespace ns_lambda_3917b636_operator_call_UISaveLoadStaticData {
extern "C" {
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* a, void* b, uint32_t c);
extern void* BSTSingletonSDMBase_pinstanceS_4;
}

// lambda_3917b636_operator_call_UISaveLoadStaticData: forward a non-null pointer to the global dispatcher.
bool lambda_3917b636_operator_call_UISaveLoadStaticData(void* self, void** arg)
{
    void* value = *arg;
    if (value) {
        void* global = BSTSingletonSDMBase_pinstanceS_4;
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper((char*)global + 0x200, value, *(uint32_t*)self);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_UISaveLoadStaticData

// @f4 0x1412bdb10
namespace ns_lambda_4b841932_operator_call_UISaveLoadStaticData {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_UISaveLoadStaticData(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_UISaveLoadStaticData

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
extern HelpMessageManager* BSTSingletonSDMBase_pinstanceS_78;
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_121;
extern HolotapeDataManager* BSTSingletonSDMBase_pinstanceS_257;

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
        BSTSingletonSDMBase_pinstanceS_78->SaveGame(apSaveGameBuffer);
        BSTSingletonSDMBase_pinstanceS_121->SaveGame(apSaveGameBuffer);
        BSTSingletonSDMBase_pinstanceS_257->SaveGame(apSaveGameBuffer);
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
extern char* BSTSingletonSDMBase_pinstanceS_78;
extern char* BSTSingletonSDMBase_pinstanceS_121;
extern char* BSTSingletonSDMBase_pinstanceS_257;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void UISaveLoadStaticData_LoadGame(char* arg0)
{
    uint8_t out1;
    if (arg0 != 0) {
        out1 = 0x0;
        BGSLoadGameBuffer_LoadDataEndian(arg0, &out1, 1, 1);
        uint8_t value2 = out1;
        QuestMenuUtils_SetDisplayingMiscObjectives(value2);
        char* value4 = BSTSingletonSDMBase_pinstanceS_78;
        HelpMessageManager_LoadGame(value4, arg0);
        char* value6 = BSTSingletonSDMBase_pinstanceS_121;
        FavoritesManager_LoadGame(value6, arg0);
        char* value8 = BSTSingletonSDMBase_pinstanceS_257;
        HolotapeDataManager_LoadGame(value8, arg0);
    }
}
}   // namespace ns_UISaveLoadStaticData_LoadGame

// @f4 0x1412bdc50
namespace ns_UISaveLoadStaticData_Revert {
extern void* BSTSingletonSDMBase_pinstanceS_76;
extern void* BSTSingletonSDMBase_pinstanceS_78;
extern void* BSTSingletonSDMBase_pinstanceS_121;
extern void* BSTSingletonSDMBase_pinstanceS_257;
void HolotapeDataManager_Revert(void*);
void PipboyManager_Revert(void*, void*);
void FavoritesManager_Revert(void*, void*);
void HelpMessageManager_Revert(void*, void*);

void UISaveLoadStaticData_Revert(void* apArg1)
{
    HelpMessageManager_Revert(BSTSingletonSDMBase_pinstanceS_78, apArg1);
    FavoritesManager_Revert(BSTSingletonSDMBase_pinstanceS_121, apArg1);
    PipboyManager_Revert(BSTSingletonSDMBase_pinstanceS_76, apArg1);
    HolotapeDataManager_Revert(BSTSingletonSDMBase_pinstanceS_257);
}
}   // namespace ns_UISaveLoadStaticData_Revert

// @f4 0x1412bdca0
namespace ns_UISaveLoadStaticData_FinishLoadGame {
extern void* BSTSingletonSDMBase_pinstanceS_78;
extern void* BSTSingletonSDMBase_pinstanceS_121;
void FavoritesManager_FinishLoadGame(void*, void*);
void HelpMessageManager_FinishLoadGame(void*, void*);

void UISaveLoadStaticData_FinishLoadGame(void* apArg1)
{
    HelpMessageManager_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_78, apArg1);
    FavoritesManager_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_121, apArg1);
}
}   // namespace ns_UISaveLoadStaticData_FinishLoadGame

// @f4 0x1412bdce0
namespace ns_lambda_f5313769_operator_call {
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
int lambda_f5313769_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_lambda_f5313769_operator_call

// @f4 0x1412bdd10
namespace ns_lambda_f5313769_helper_func_cdecl {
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
int lambda_f5313769_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_lambda_f5313769_helper_func_cdecl

// @f4 0x1412bdd50
namespace ns_lambda_b064fc8d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b064fc8d_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_b064fc8d_operator_call

// @f4 0x1412bddd0
namespace ns_lambda_b8284df8_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_23;

void BSResource_Streamer_RescheduleEntry_TES_2(__int64, __int64, int);

// Handle whose first member is the database entry pointer.  // src: PDB 1.10.155
struct ResHandle
{
	const void* pEntry;
};

// Reschedules a texture-streaming entry for the loaded handle.  // src: PDB 1.10.155
bool lambda_b8284df8_operator_call(const ResHandle* aHandle, void** aEntries)
{
	void* entry = *aEntries;
	if (entry != nullptr)
		BSResource_Streamer_RescheduleEntry_TES_2((__int64)(BSTSingletonSDMBase_pinstanceS_23 + 0x200), (__int64)entry,
			(int)(unsigned __int64)aHandle->pEntry);
	return false;
}
}   // namespace ns_lambda_b8284df8_operator_call

// @f4 0x1412bde50
namespace ns_lambda_0d2b5add_operator_call {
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

extern PendingQueues* BSTSingletonSDMBase_pinstanceS_16;

void BSResource_Streamer_RescheduleEntry_TES(ReleaseQueue* queue, QueuedObject* object, uint32_t reason);

struct ReleaseVisitor
{
    uint32_t reason;

    bool lambda_0d2b5add_operator_call(QueuedObject* const& object) const;
};

bool ReleaseVisitor::lambda_0d2b5add_operator_call(QueuedObject* const& object) const
{
    QueuedObject* current = object;
    if (current)
        BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16->GetReleaseQueue(), current, reason);
    return false;
}
}   // namespace ns_lambda_0d2b5add_operator_call

// @f4 0x1412bded0
namespace ns_lambda_3b2bfefd_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3b2bfefd_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3b2bfefd_operator_call

// @f4 0x1412bdf50
namespace ns_lambda_12964331_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_12964331_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_12964331_operator_call

// @f4 0x1412bdfc0
namespace ns_lambda_a2aa8df5_operator_call {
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
bool lambda_a2aa8df5_operator_call(void* context, Entry** item)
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
}   // namespace ns_lambda_a2aa8df5_operator_call
