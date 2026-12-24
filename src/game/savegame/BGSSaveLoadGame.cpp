// Functions of game/savegame/BGSSaveLoadGame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <utility>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include "BSScrapArray.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x140cdb8f0
namespace ns_lambda_3917b636_operator_call_BGSSaveLoadGame {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_BGSSaveLoadGame(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSSaveLoadGame

// @f4 0x140cdb940
namespace ns_lambda_4b841932_operator_call_BGSSaveLoadGame {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSSaveLoadGame(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BGSSaveLoadGame

// @f4 0x140cdbb20
namespace ns_BGSSaveLoadGame_dtor {
class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct OwnedObject {
    void BGSSaveLoadChangesMap_dtor();
};

struct CachedString {
    const char* data;
    void BSFixedString_dtor();
};

struct PlainArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct MemberA {
    uint64_t storage[13];
    void BGSSaveLoadFormIDMap_dtor();
};

struct MemberB {
    uint64_t storage[5];
    void BSTScatterTableBase_dtor_BGSSaveLoadGame();
};

struct MemberC {
    uint64_t storage[20];
    void BGSSaveLoadReferencesMap_dtor();
};

struct MemberD {
    uint64_t storage[5];
    void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton();
};

struct MemberE {
    uint64_t storage[16];
    void BGSReconstructFormsInAllFilesMap_dtor();
};

struct MemberF {
    uint64_t storage[18];
    void BGSSaveLoadQueuedSubBufferMap_dtor();
};

struct MemberG {
    uint64_t storage[3];
    void BGSSaveLoadHistory_dtor();
};

struct Owner {
    uint64_t base[6];       // 000
    MemberA unk030;         // 030
    uint64_t unk098;        // 098
    MemberB unk0a0;         // 0A0
    PlainArray unk0c8;      // 0C8
    MemberC unk0e0;         // 0E0
    MemberD unk180;         // 180
    MemberE unk1a8;         // 1A8
    MemberF unk228;         // 228
    MemberA unk2b8;         // 2B8
    MemberG unk320;         // 320
    PlainArray unk338;      // 338
    OwnedObject* unk350;    // 350
    uint64_t unk358;        // 358
    uint64_t unk360;        // 360
    CachedString unk368;    // 368

    void TESFileCollection_dtor();
    void BGSSaveLoadGame_dtor();
};

// Releases the members in reverse order, then runs the base part's teardown.
void Owner::BGSSaveLoadGame_dtor()
{
    OwnedObject* owned = unk350;
    if (owned) {
        owned->BGSSaveLoadChangesMap_dtor();
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owned, false);
    }
    unk368.BSFixedString_dtor();
    unk338.Destroy();
    unk320.BGSSaveLoadHistory_dtor();
    unk2b8.BGSSaveLoadFormIDMap_dtor();
    unk228.BGSSaveLoadQueuedSubBufferMap_dtor();
    unk1a8.BGSReconstructFormsInAllFilesMap_dtor();
    unk180.BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton();
    unk0e0.BGSSaveLoadReferencesMap_dtor();
    unk0c8.Destroy();
    unk0a0.BSTScatterTableBase_dtor_BGSSaveLoadGame();
    unk030.BGSSaveLoadFormIDMap_dtor();
    TESFileCollection_dtor();
}
}   // namespace ns_BGSSaveLoadGame_dtor

// @f4 0x140cdbc60
namespace ns_BGSSaveLoadGame_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* pSaveLoadGame_2;

void* BGSSaveLoadGame_ctor(void*);
void BGSSaveLoadFormInfo_InitSaveGameFormTypes();
void* MemoryManager_Allocate(void*, uint32_t, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSSaveLoadGame_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 880, 0, 0);
    if (result != 0) {
        pSaveLoadGame_2 = BGSSaveLoadGame_ctor(result);
        BGSSaveLoadFormInfo_InitSaveGameFormTypes();
        return;
    }
    pSaveLoadGame_2 = 0;
    BGSSaveLoadFormInfo_InitSaveGameFormTypes();
}
}   // namespace ns_BGSSaveLoadGame_Create

// @f4 0x140cdbcd0
namespace ns_BGSSaveLoadGame_Destroy {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* pSaveLoadGame_2;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BGSSaveLoadGame_dtor(void*);

void BGSSaveLoadGame_Destroy()
{
    void* value = pSaveLoadGame_2;
    if (value != 0) {
        BGSSaveLoadGame_dtor(value);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
    pSaveLoadGame_2 = 0;
}
}   // namespace ns_BGSSaveLoadGame_Destroy

// @f4 0x140cdc660
namespace ns_BGSSaveLoadGame_LoadForm_TESForm {
extern "C" {
void BGSLoadGameBuffer_ctor(void* obj);
void BGSLoadFormData_ctor(void* obj);
bool BGSSaveLoadGame_LoadForm_TESForm_BGSLoadFormBuffer(void* self, void* arg, void* buffer);
void ScrapHeap_Deallocate(void* holder, void* entries);
void BGSLoadGameBuffer_dtor(void* obj);
}

class BGSLoadFormBuffer {
public:
    BGSLoadFormBuffer() {}
    virtual void unusedVirtual();

    void* entries;     // +0x08
    void* holder;      // +0x10
    uint32_t field18;  // +0x18
    void* field20;     // +0x20
};

bool BGSSaveLoadGame_LoadForm_TESForm(void* self, void* arg)
{
    char storage[0x28];
    BGSLoadGameBuffer_ctor(storage);
    char other[0x28];
    BGSLoadFormData_ctor(other);
    BGSLoadFormBuffer* buffer = new (storage) BGSLoadFormBuffer;
    bool result = BGSSaveLoadGame_LoadForm_TESForm_BGSLoadFormBuffer(self, arg, buffer);
    ScrapHeap_Deallocate(buffer->holder, buffer->entries);
    buffer->entries = nullptr;
    buffer->holder = nullptr;
    buffer->field18 = 0;
    buffer->field20 = nullptr;
    BGSLoadGameBuffer_dtor(buffer);
    return result;
}
}   // namespace ns_BGSSaveLoadGame_LoadForm_TESForm

// @f4 0x140cdc6f0
namespace ns_BGSSaveLoadGame_LoadForm_TESForm_BGSLoadFormBuffer {
class TESForm;
class BGSSaveLoadGame;
class BGSSaveLoadFormInfo;
class BGSSaveLoadChangesMap;
class BGSLoadFormData { unsigned char data[16]; };
class BGSChangeFlags { public: unsigned flags; };
class BGSLoadFormBuffer {
public:
    unsigned char buffer[40];
    BGSLoadFormData formData;
    TESForm* form;
    BGSChangeFlags flags;
};
struct FormMethods {
    void* baseMethods[18];
    void (*LoadGame)(TESForm*, BGSLoadFormBuffer*);
    void* otherMethods[39];
    const char* (*GetEditorID)(TESForm*);
};
class TESForm {
public:
    FormMethods* methods;
    void* sourceFiles;
    unsigned flags, formID;
    unsigned short changeFlags;
    unsigned char formType;
    bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class TESWorldSpace : public TESForm {};
class TESObjectCELL : public TESForm { public: unsigned char cellData[32]; unsigned char cellFlags; };
class TESObjectREFR : public TESForm {
public:
    unsigned char referenceData[152];
    TESObjectCELL* parentCell;
    unsigned char rotation[16];
    NiPoint3 location;
};
class BGSUnloadedFormBuffer { public: BGSSaveLoadFormInfo* buffer; };
class BGSFormChanges {
public:
    BGSChangeFlags flags;
    BGSUnloadedFormBuffer unloaded;
    BGSFormChanges() { flags.flags = 0; unloaded.buffer = 0; }
};
class BGSSaveLoadReferencesMap { unsigned char mapData[152]; };
struct FormDataArrayType : BSTArrayHeapAllocator, BSTArrayBase {
    void Add(BGSLoadFormData* const& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(item));
        BGSLoadFormData** slot = static_cast<BGSLoadFormData**>(data) + index;
        new (slot) BGSLoadFormData*(item);
    }

};
class BGSSaveLoadGame {
public:
    unsigned char savedFilesAndQueues[224];
    BGSSaveLoadReferencesMap ReferencesMap;
    unsigned char mapsAndHistory[448];
    FormDataArrayType FormDataArray;
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    unsigned iGlobalFlags;
    bool GetFlag(unsigned bit) const { return ((iGlobalFlags >> bit) & 1) != 0; }
    bool LoadForm(TESForm* apForm, BGSLoadFormBuffer& arBuffer);
};
struct FormTypeInfo { const char* code; const char* name; unsigned id; };
extern FormTypeInfo formEnumString_2[];
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern bool BGSSaveLoadChangesMap_GetChanges(BGSSaveLoadChangesMap *self, unsigned int aiFormID, class BGSFormChanges & arChanges);
extern int BGSSaveLoadFormInfo_GetFormType(BGSSaveLoadFormInfo *self);
extern void SaveGameWarning_char(char const * arg0, ...);
extern bool BGSSaveLoadChangesMap_RemoveChanges(BGSSaveLoadChangesMap *self, unsigned int aiFormID);
extern void BGSUnloadedFormBuffer_FillLoadFormBuffer(BGSUnloadedFormBuffer *self, class BGSLoadFormBuffer & arBuffer);
extern void BGSSaveLoadChangesMap_SetChanges(BGSSaveLoadChangesMap *self, unsigned int aiFormID, class BGSFormChanges const & arChanges);
extern int BGSSaveLoadInitialData_LoadInitialData(class BGSLoadFormBuffer * apLoadGameBuffer, class TESForm * apForm, class BGSChangeFlags aiChangeFlags);
extern class BGSLoadFormData * BGSLoadFormData_CreateDataCopy(BGSLoadFormData const *self);
extern class TESWorldSpace * TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern void BGSSaveLoadReferencesMap_RemoveReference_u_int_u_int(BGSSaveLoadReferencesMap *self, unsigned int aiCellID, unsigned int aiReferenceID);
extern void BGSSaveLoadReferencesMap_RemoveReference_u_int_u_int_NiPoint3(BGSSaveLoadReferencesMap *self, unsigned int aiWorldSpaceID, unsigned int aiReferenceID, class NiPoint3 const & arReferenceLocation);
extern bool BGSSaveLoadReferencesMap_RemoveMovedReference(BGSSaveLoadReferencesMap *self, unsigned int aiFormID);
extern bool BGSSaveLoadGame_SetLoadingSaveData(BGSSaveLoadGame *self, bool abValue);
extern bool BGSSaveLoadGame_SetThreadAllowChanges(BGSSaveLoadGame *self, bool abValue);

// src: PC_PDB_2019 0x140cdc6f0
bool BGSSaveLoadGame::LoadForm(TESForm* apForm, BGSLoadFormBuffer& arBuffer) {
    if (GetFlag(1)) return false;
    unsigned formID = apForm->formID;
    bool loaded = false;
    BGSFormChanges changes;
    if (BGSSaveLoadChangesMap_GetChanges(pChangesMap, formID, changes) && changes.unloaded.buffer) {
        int savedType = BGSSaveLoadFormInfo_GetFormType(changes.unloaded.buffer);
        if (apForm->formType != savedType) {
            const char* currentName = formEnumString_2[apForm->formType].name;
            const char* savedName = savedType < 159 ? formEnumString_2[savedType].name : "";
            SaveGameWarning_char("(Load Error) Form '%s' (%08X) was saved with form type %s, but currently has form type %s.  Its loading will be skipped.",
                apForm->methods->GetEditorID(apForm), formID,
                savedName, currentName);
            BGSSaveLoadChangesMap_RemoveChanges(pChangesMap, formID);
            return false;
        }
        bool allowChanges = !(BGSSaveLoadGame_iThreadSpecificFlags & 1);
        BGSSaveLoadGame_iThreadSpecificFlags |= 1;
        bool loading = ((BGSSaveLoadGame_iThreadSpecificFlags >> 3) & 1) != 0;
        BGSSaveLoadGame_iThreadSpecificFlags |= 8;
        BGSUnloadedFormBuffer_FillLoadFormBuffer(&changes.unloaded, arBuffer);
        BGSSaveLoadChangesMap_SetChanges(pChangesMap, formID, changes);
        arBuffer.form = apForm;
        arBuffer.flags = changes.flags;
        apForm->flags |= 0x200000;
        int initialType = BGSSaveLoadInitialData_LoadInitialData(&arBuffer, apForm, changes.flags);
        apForm->methods->LoadGame(apForm, &arBuffer);
        FormDataArray.Add(BGSLoadFormData_CreateDataCopy(&arBuffer.formData));
        if (initialType == 5 || initialType == 6) {
            TESObjectREFR* ref = static_cast<TESObjectREFR*>(apForm);
            TESObjectCELL* cell = ref->parentCell;
            TESWorldSpace* world = TESObjectREFR_GetWorldSpace(ref);
            if (cell && ((cell->cellFlags & 1) || cell->HasFlag(13)))
                BGSSaveLoadReferencesMap_RemoveReference_u_int_u_int(&ReferencesMap, cell->formID, formID);
            else if (world)
                BGSSaveLoadReferencesMap_RemoveReference_u_int_u_int_NiPoint3(&ReferencesMap, world->formID, formID, ref->location);
            else
                SaveGameWarning_char("FORMS: No Worldspace or Cell could not be found while loading reference '%s' (%08X)", apForm->methods->GetEditorID(apForm), formID);
            if (initialType == 6)
                BGSSaveLoadReferencesMap_RemoveMovedReference(&ReferencesMap, formID);
        }
        BGSSaveLoadGame_SetLoadingSaveData(this, loading);
        BGSSaveLoadGame_SetThreadAllowChanges(this, allowChanges);
        loaded = true;
    }
    return loaded;
}
}   // namespace ns_BGSSaveLoadGame_LoadForm_TESForm_BGSLoadFormBuffer

// @f4 0x140cdc9b0
namespace ns_BGSSaveLoadGame_LoadCreatedReference {
void BGSSaveLoadReferencesMap_LoadChangedReference(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadGame_LoadCreatedReference(char* arg0, void* arg1)
{
    BGSSaveLoadReferencesMap_LoadChangedReference((arg0 + 0xE0), arg1, 0);
}
}   // namespace ns_BGSSaveLoadGame_LoadCreatedReference

// @f4 0x140cdccb0
namespace ns_BGSSaveLoadGame_ShouldUnloadForm {
class TESObjectREFR;
class Projectile;
class Explosion;

// src: PC_PDB_2019 (TESForm, reduced). Slot 51 returns this for references and null for every other form.
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual TESObjectREFR* AsReference();  // slot 51

    bool IsTemporary() const { return (iFormFlags >> 14) & 1; }

    void* pSourceFiles;               // 08 (BaseFormComponent vtable at 00)
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

// src: reasoned names. Slots 180/182 return this only in Explosion / Projectile and its subclasses;
// slot 216 in Projectile reports that its form id was not created at run time.
class TESObjectREFR : public TESForm
{
public:
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual Explosion* IsExplosion();   // slot 180
    virtual void VirtualSlot181();
    virtual Projectile* IsProjectile(); // slot 182
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual void VirtualSlot192();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();
    virtual void VirtualSlot201();
    virtual void VirtualSlot202();
    virtual void VirtualSlot203();
    virtual void VirtualSlot204();
    virtual void VirtualSlot205();
    virtual void VirtualSlot206();
    virtual void VirtualSlot207();
    virtual void VirtualSlot208();
    virtual void VirtualSlot209();
    virtual void VirtualSlot210();
    virtual void VirtualSlot211();
    virtual void VirtualSlot212();
    virtual void VirtualSlot213();
    virtual void VirtualSlot214();
    virtual void VirtualSlot215();
    virtual bool IsLoadedFromFile();    // slot 216
};

class BGSSaveLoadGame
{
public:
    bool ShouldUnloadForm(TESForm* apForm);
};

// src: PC_PDB_2019 0x140cdccb0
// Temporary forms are never unloaded; references stay loaded when they are run-time projectiles,
// explosions or flagged in game.
bool BGSSaveLoadGame::ShouldUnloadForm(TESForm* apForm)
{
    if (apForm->IsTemporary())
        return false;
    TESObjectREFR* pRef = apForm->AsReference();
    if (pRef)
    {
        if (pRef->IsProjectile() && !pRef->IsLoadedFromFile())
            return false;
        if (pRef->IsExplosion() || (pRef->sInGameFormFlags & 1))
            return false;
    }
    return true;
}
}   // namespace ns_BGSSaveLoadGame_ShouldUnloadForm

// @f4 0x140cdcd40
namespace ns_BGSSaveLoadGame_LoadCell {
struct SaveForm;
struct LoadContext;

struct DeferredForms
{
    std::aligned_storage<0x48, 8>::type formLists;
};

struct FormLoadQueue
{
    std::aligned_storage<0x30, 8>::type queueState;
    DeferredForms deferred;
    uint32_t count;
};

struct LoadContinuation
{
    SaveForm* form;
    LoadContext* context;
};

struct SaveGame
{
    std::aligned_storage<0xe0, 8>::type saveState;
    std::aligned_storage<0x280, 8>::type formIndex;
    uint32_t flags;
};

extern __declspec(thread) int32_t etMemContextS_2;
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;

bool BGSSaveLoadGame_LoadForm_TESForm_BGSLoadFormBuffer(SaveGame* save, SaveForm* form, LoadContext* context);
void BGSReconstructFormsInAllFilesMap_ctor(FormLoadQueue* queue);
void BGSSaveLoadReferencesMap_LoadReferencesForCell(void* formIndex, SaveForm* form, FormLoadQueue* queue);
void BGSReconstructFormsInAllFilesMap_ReconstructForms(FormLoadQueue* queue, bool load);
void BGSConstructedForms_ForEach_LoadReconstructedFormFunctor(DeferredForms* forms, const LoadContinuation& continuation);
void BGSReconstructFormsInAllFilesMap_dtor(FormLoadQueue* queue);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave() { etMemContextS_2 = previous; }
};

void BGSSaveLoadGame_LoadCell(SaveGame* save, SaveForm* form, LoadContext* context)
{
    AllocationContext allocation;
    allocation.Enter(0x67);
    if (!(static_cast<uint8_t>(save->flags >> 1) & 1))
    {
        BGSSaveLoadGame_LoadForm_TESForm_BGSLoadFormBuffer(save, form, context);
        FormLoadQueue queue;
        BGSReconstructFormsInAllFilesMap_ctor(&queue);
        BGSSaveLoadReferencesMap_LoadReferencesForCell(&save->formIndex, form, &queue);
        BGSSaveLoadGame_iThreadSpecificFlags |= 2;
        BGSReconstructFormsInAllFilesMap_ReconstructForms(&queue, true);
        BGSSaveLoadGame_iThreadSpecificFlags &= ~2u;
        const LoadContinuation continuation = {form, context};
        BGSConstructedForms_ForEach_LoadReconstructedFormFunctor(&queue.deferred, continuation);
        BGSReconstructFormsInAllFilesMap_dtor(&queue);
    }
    allocation.Leave();
}
}   // namespace ns_BGSSaveLoadGame_LoadCell

// @f4 0x140cdce20
namespace ns_BGSSaveLoadGame_HasReferenceChangedCells {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

void BGSSaveLoadReferencesMap_GetMovedReference(void*);

void BGSSaveLoadGame_HasReferenceChangedCells(Object* apArg1)
{
    BGSSaveLoadReferencesMap_GetMovedReference(&apArg1->me0);
}
}   // namespace ns_BGSSaveLoadGame_HasReferenceChangedCells

// @f4 0x140cdce40
namespace ns_BGSSaveLoadGame_ShouldAddChanges {
extern __declspec(thread) uint8_t BGSSaveLoadGame_iThreadSpecificFlags;   // thread flags
extern void* BSTSingletonSDMBase_pinstanceS_17;

bool TESDataHandler_IsFormIDCreated(void* dataHandler, uint32_t formId);
bool TESObjectREFR_GetRefPersists(void* p);

struct Target
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void S7();
    virtual void S8();
    virtual void S9();
    virtual void S10();
    virtual void S11();
    virtual void S12();
    virtual void S13();
    virtual void S14();
    virtual void S15();
    virtual void S16();
    virtual void S17();
    virtual void S18();
    virtual void S19();
    virtual void S20();
    virtual void S21();
    virtual void S22();
    virtual void S23();
    virtual void S24();
    virtual void S25();
    virtual void S26();
    virtual void S27();
    virtual void S28();
    virtual void S29();
    virtual void S30();
    virtual void S31();
    virtual void S32();
    virtual void S33();
    virtual void S34();
    virtual void S35();
    virtual void S36();
    virtual void S37();
    virtual void S38();
    virtual void S39();
    virtual void S40();
    virtual void S41();
    virtual void S42();
    virtual void S43();
    virtual void S44();
    virtual void S45();
    virtual void S46();
    virtual void S47();
    virtual void S48();
    virtual void S49();
    virtual void S50();
    virtual void* GetP();
    char pad[0x10 - 8];
    uint32_t flags;
    uint32_t formId;
};

struct Owner
{
    char pad[0x360];
    uint8_t flags360;

    bool BGSSaveLoadGame_ShouldAddChanges(Target* obj, bool force);
};

static inline bool NotBit0(uint8_t v) { return (~v) & 1; }
static inline bool IsBit(uint32_t v, int n) { return (v >> n) & 1; }

bool Owner::BGSSaveLoadGame_ShouldAddChanges(Target* obj, bool force)
{
    if ((NotBit0(BGSSaveLoadGame_iThreadSpecificFlags) && NotBit0(flags360)) || force)
    {
        uint32_t f = obj->flags;
        if (IsBit(f, 14))
            return false;
        uint32_t id = obj->formId;
        if (id == 0)
            return false;
        if (IsBit(f, 5))
        {
            if (TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_17, id))
            {
                void* p = obj->GetP();
                if (!p)
                    return false;
                if (!TESObjectREFR_GetRefPersists(p))
                    return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGame_ShouldAddChanges

// @f4 0x140cdcee0
namespace ns_BGSSaveLoadGame_AddChange {
class TESForm { public: char pad[0x14]; uint32_t iFormID; };
class BGSChangeFlags { public: int iFlags; };
class BGSSaveLoadChangesMap { public: void AddChangeFlags(uint32_t aiFormID, BGSChangeFlags aChanges); };
class BGSSaveLoadGame {
public:
    char pad[0x350];
    BGSSaveLoadChangesMap* pChangesMap;
    bool ShouldAddChanges(TESForm* apForm, bool abForceAdd);
    bool AddChange(TESForm* apForm, BGSChangeFlags aiChanges, bool abForceAdd);
};

// src: PC_PDB_2019 0x140cdcee0
bool BGSSaveLoadGame::AddChange(TESForm* apForm, BGSChangeFlags aiChanges, bool abForceAdd) {
    if (!ShouldAddChanges(apForm, abForceAdd)) return false;
    pChangesMap->AddChangeFlags(apForm->iFormID, aiChanges);
    return true;
}
}   // namespace ns_BGSSaveLoadGame_AddChange

// @f4 0x140cdcf40
namespace ns_BGSSaveLoadGame_GetChange {
// Which parts of a form changed.  src: modding community (Buffout 4 PDB)
struct BGSChangeFlags {
    uint32_t flags;
};

// The game's form records.  src: modding community (Buffout 4 PDB)
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;  // src: modding community
};

// The change records of a save.  src: modding community (Buffout 4 PDB)
class BGSSaveLoadChangesMap {
public:
    // BGSSaveLoadChangesMap::CheckChangeFlags  // src: modding community (Buffout 4 PDB)
    bool BGSSaveLoadChangesMap_CheckChangeFlags(uint32_t formID, BGSChangeFlags flags);
};

// The save/load manager.  src: modding community (Buffout 4 PDB)
class BGSSaveLoadGame {
public:
    bool GetChange(TESForm* form, BGSChangeFlags flags);

    uint8_t pad000[0x350];
    BGSSaveLoadChangesMap* changesMap;  // src: reasoned
};

// Whether the form has any of these changes recorded.  src: modding community (Buffout 4 PDB)
bool BGSSaveLoadGame::GetChange(TESForm* form, BGSChangeFlags flags)
{
    return changesMap->BGSSaveLoadChangesMap_CheckChangeFlags(form->formID, flags);
}
}   // namespace ns_BGSSaveLoadGame_GetChange

// @f4 0x140cdcf60
namespace ns_BGSSaveLoadGame_GetOldChange {
struct BGSSaveLoadGame_GetOldChange_Part;
struct BGSSaveLoadGame_GetOldChange_ID
{
    uint32_t value;
};
bool BGSSaveLoadChangesMap_CheckChangeFlags(BGSSaveLoadGame_GetOldChange_Part* part, BGSSaveLoadGame_GetOldChange_ID id);

// A record passed by value (the caller makes the copy).
struct BGSSaveLoadGame_GetOldChange_Form
{
    uint8_t  unk00[0x14];
    BGSSaveLoadGame_GetOldChange_ID formID; // 0x14
};

// A form pointer wrapped in a struct, passed by value.
struct BGSSaveLoadGame_GetOldChange_FormPtr
{
    const BGSSaveLoadGame_GetOldChange_Form* form;
};

// Reasoned: asks the part (0x358) about the form's id; false without one.
struct BGSSaveLoadGame_GetOldChange_Object
{
    bool BGSSaveLoadGame_GetOldChange(BGSSaveLoadGame_GetOldChange_FormPtr form) const;

    uint8_t             unk00[0x358];
    BGSSaveLoadGame_GetOldChange_Part* part; // 0x358
};

bool BGSSaveLoadGame_GetOldChange_Object::BGSSaveLoadGame_GetOldChange(BGSSaveLoadGame_GetOldChange_FormPtr form) const
{
    if (part)
        return BGSSaveLoadChangesMap_CheckChangeFlags(part, form.form->formID);
    return false;
}
}   // namespace ns_BGSSaveLoadGame_GetOldChange

// @f4 0x140cdcf90
namespace ns_BGSSaveLoadGame_GetChangeFlags {
void BGSSaveLoadChangesMap_GetChangeFlags(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BGSSaveLoadGame_GetChangeFlags(char* arg0, char* arg1, char* arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg2 + 0x14));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x350));
    BGSSaveLoadChangesMap_GetChangeFlags(value2, arg1, value1);
    return arg1;
}
}   // namespace ns_BGSSaveLoadGame_GetChangeFlags

// @f4 0x140cdcfc0
namespace ns_BGSSaveLoadGame_ShouldRemoveChanges {
extern __declspec(thread) uint8_t BGSSaveLoadGame_iThreadSpecificFlags;

struct Owner {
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint8_t state;
};

struct Item {
    bool IsExcluded() const throw() { return (flags >> 14) & 1; }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
};

// Whether the item may be handled now: not while the thread or the owner is busy, and not an excluded item.
bool BGSSaveLoadGame_ShouldRemoveChanges(Owner* owner, Item* item)
{
    if ((static_cast<uint8_t>(~BGSSaveLoadGame_iThreadSpecificFlags) & 1) && (static_cast<uint8_t>(~owner->state) & 1) && !item->IsExcluded()) {
        return true;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGame_ShouldRemoveChanges

// @f4 0x140cdd010
namespace ns_BGSSaveLoadGame_RemoveChange {
struct SaveLoadControlFlags
{
    unsigned char suppressChanges : 1;

    bool CanRecordChanges() const { return !suppressChanges; }
};

extern __declspec(thread) SaveLoadControlFlags BGSSaveLoadGame_iThreadSpecificFlags;

class BGSChangeFlags
{
    unsigned int flags;
};

class TESForm
{
public:
    virtual ~TESForm();

    struct RecordFlags
    {
        unsigned int reserved : 14;
        unsigned int temporary : 1;
    };

    bool IsTemporary() const { return formFlags.temporary; }

    unsigned char formBaseState[8];
    RecordFlags formFlags;
    unsigned int formID;
};

class BGSSaveLoadChangesMap
{
public:
    bool RemoveChangeFlags(unsigned int formID, BGSChangeFlags changeFlags);
};

class BGSSaveLoadGame
{
public:
    void RemoveChange(TESForm* form, BGSChangeFlags changeFlags);

private:
    unsigned char saveLoadState[0x350];
    BGSSaveLoadChangesMap* changes;
    unsigned char formMapState[8];
    SaveLoadControlFlags flags;
};

// src: PC_PDB_2019 0x140cdd010
void BGSSaveLoadGame::RemoveChange(TESForm* form, BGSChangeFlags changeFlags)
{
    if (BGSSaveLoadGame_iThreadSpecificFlags.CanRecordChanges() && flags.CanRecordChanges() && !form->IsTemporary()) {
        changes->RemoveChangeFlags(form->formID, changeFlags);
    }
}
}   // namespace ns_BGSSaveLoadGame_RemoveChange

// @f4 0x140cdd160
namespace ns_BGSSaveLoadGame_ClearChanges {
void BGSSaveLoadChangesMap_RemoveChanges(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadGame_ClearChanges(char* arg0, uint32_t arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x350));
    BGSSaveLoadChangesMap_RemoveChanges(value1, arg1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x358));
    if (value3 != 0) {
        BGSSaveLoadChangesMap_RemoveChanges(value3, arg1);
    }
}
}   // namespace ns_BGSSaveLoadGame_ClearChanges

// @f4 0x140cdd1c0
namespace ns_BGSSaveLoadGame_RevertAllChanges {
uint64_t BGSSaveLoadReferencesMap_Clear(uint64_t);
uint64_t BGSSaveLoadGlobalData_RevertGlobalData_bool(uint8_t);
uint64_t BGSSaveLoadGame_RevertCurrentChanges(uint64_t, uint32_t, uint32_t);
uint64_t BGSSaveLoadGame_PerformQueuedInitPackageLocations(uint64_t);
uint64_t Calendar_SetRawDaysPassed(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_34;

uint64_t BGSSaveLoadGame_RevertAllChanges(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x360) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x360) | 2);
    BGSSaveLoadReferencesMap_Clear((arg1 + 0xe0));
    BGSSaveLoadGlobalData_RevertGlobalData_bool(1);
    BGSSaveLoadGame_RevertCurrentChanges(arg1, 0, 0);
    BGSSaveLoadGame_PerformQueuedInitPackageLocations(arg1);
    const uint64_t value6 = BSTSingletonSDMBase_pinstanceS_34;
    const uint64_t callResult5 = Calendar_SetRawDaysPassed(value6);
    *reinterpret_cast<uint32_t*>(arg1 + 0x360) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x360) & 0xfffffffdu);
    return callResult5;
}
}   // namespace ns_BGSSaveLoadGame_RevertAllChanges

// @f4 0x140cddf50
namespace ns_BGSSaveLoadGame_QueueSubBuffer {
struct Object;

struct Object
{
    uint8_t pad0[0x228];
    unsigned char m228; // +0x228
};

void BGSSaveLoadQueuedSubBufferMap_QueueSubBuffer(void*);

void BGSSaveLoadGame_QueueSubBuffer(Object* apArg1)
{
    BGSSaveLoadQueuedSubBufferMap_QueueSubBuffer(&apArg1->m228);
}
}   // namespace ns_BGSSaveLoadGame_QueueSubBuffer

// @f4 0x140cddf70
namespace ns_BGSSaveLoadGame_ClearForm {
void SaveGameWarning(const char* apFormat, ...);
extern const char string_762[];   // "FORMS: Form %08X with form type %i %s was re-numbered by BGSSaveLoadGame::ClearForm()"
extern const char string_2[];   // ""

struct FORM_ENUM_STRING {
    const char* pFormString;
    uint64_t unk08;
    uint64_t unk10;
};
extern FORM_ENUM_STRING formEnumString_0_pFormString[];   // TESForm::FormEnumString

class TESForm {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void VUnk053();
    virtual void VUnk054();
    virtual void VUnk055();
    virtual void VUnk056();
    virtual void VUnk057();
    virtual void VUnk058();
    virtual void VUnk059();
    virtual void VUnk060();
    virtual void VUnk061();
    virtual void VUnk062();
    virtual void VUnk063();
    virtual void VUnk064();
    virtual void SetFormID(uint32_t auiID, bool abUpdateFile);

    uint8_t GetFormType() const { return cFormType; }
    uint32_t GetFormID() const { return iFormID; }
    static const char* GetFormTypeString(int aeType) { return aeType < 0x9f ? formEnumString_0_pFormString[aeType].pFormString : string_2; }
    uint64_t unk08;
    uint32_t unk10;
    uint32_t iFormID;    // 14
    uint16_t unk18;
    uint8_t cFormType;   // 1a
};

class TESDataHandler {
public:
    uint32_t GetNextID();
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;   // TESDataHandler::pinstanceS

class BGSSaveLoadGame {
public:
    void ClearForm(TESForm* apForm);
    void DeleteForm(TESForm* apForm);
};

// src: PC_PDB_2019 0x140cddf70
void BGSSaveLoadGame::ClearForm(TESForm* apForm) {
    if (!apForm)
        return;
    const int eType = apForm->GetFormType();
    switch (eType) {
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 125:
        DeleteForm(apForm);
        break;
    case 9:
    case 22:
    case 23:
    case 45:
    case 63:
    case 75:
    case 76:
    case 82:
        apForm->SetFormID(BSTSingletonSDMBase_pinstanceS_17->GetNextID(), true);
        break;
    default:
        SaveGameWarning(string_762, apForm->GetFormID(), eType, TESForm::GetFormTypeString(eType));
        apForm->SetFormID(BSTSingletonSDMBase_pinstanceS_17->GetNextID(), true);
        break;
    }
}
}   // namespace ns_BGSSaveLoadGame_ClearForm

// @f4 0x140cde0b0
namespace ns_BGSSaveLoadGame_ClearFormID {
extern "C" {
    void* TESForm_GetFormByNumericID(int32_t param_ecx, int32_t param_edx);
    void BGSSaveLoadGame_ClearForm(void* param_rcx, void* param_rdx);
}

void BGSSaveLoadGame_ClearFormID(void* param_rcx, int32_t param_edx) {
    void* result = TESForm_GetFormByNumericID(param_edx, param_edx);
    BGSSaveLoadGame_ClearForm(param_rcx, result);
}
}   // namespace ns_BGSSaveLoadGame_ClearFormID

// @f4 0x140cde0e0
namespace ns_BGSSaveLoadGame_DeleteForm {
extern void* BSTSingletonSDMBase_pinstanceS_17;

void TESDataHandler_ReleaseForm(void* context);
bool TESObjectREFR_GetPersistFlagValue(void* object);
bool TESObjectREFR_GetTemporarilyPersistent(void* object);
bool TESForm_IsCreated(void* object);
void TESObjectREFR_SetRefPersists(void* object, int flags);
void TESObjectCELL_RemoveReference_TESObjectREFR(void* field, void* object);
void* TESObjectREFR_GetHandle(void* object, uint32_t* result);
void* DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(void* value);

struct ArgObject {
    virtual void* unk00(int flags);
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
    virtual void* unk70();
    virtual void* unk78();
    virtual void* unk80();
    virtual void* unk88();
    virtual void* unk90();
    virtual void* unk98();
    virtual void* unka0();
    virtual void* unka8();
    virtual void* unkb0();
    virtual void* unkb8();
    virtual void* unkc0();
    virtual void* unkc8();
    virtual void* unkd0();
    virtual void* unkd8();
    virtual void* unke0();
    virtual void* unke8();
    virtual void* unkf0();
    virtual void* unkf8();
    virtual void* unk100();
    virtual void* unk108();
    virtual void* unk110();
    virtual void* unk118();
    virtual void* unk120();
    virtual void* unk128();
    virtual void* unk130();
    virtual void* unk138();
    virtual void* unk140();
    virtual void* unk148();
    virtual void* unk150();
    virtual void* unk158();
    virtual void* unk160();
    virtual void* unk168();
    virtual void* unk170();
    virtual void* unk178();
    virtual void* unk180();
    virtual void* unk188();
    virtual void* unk190();
    virtual void* unk198();
};

struct SubObject {
    uint8_t unk00[0xb8];
    void* unkB8;
};

void* BGSSaveLoadGame_DeleteForm(void* unused, ArgObject* arg)
{
    TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_17);

    SubObject* sub = (SubObject*)arg->unk198();

    if (sub != 0) {
        if (TESObjectREFR_GetPersistFlagValue(sub) && (TESObjectREFR_GetTemporarilyPersistent(sub) || TESForm_IsCreated(sub)))
            TESObjectREFR_SetRefPersists(sub, 0);

        if (sub->unkB8)
            TESObjectCELL_RemoveReference_TESObjectREFR(sub->unkB8, sub);

        uint32_t result;
        return DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(TESObjectREFR_GetHandle(sub, &result));
    }

    return arg->unk00(1);
}
}   // namespace ns_BGSSaveLoadGame_DeleteForm

// @f4 0x140cde190
namespace ns_BGSSaveLoadGame_AddChangedFormID {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1400345a0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

void SaveGameWarning(const char* apFormat, ...);

extern const char string_763[];

class BGSSaveLoadGame {
public:
    void AddChangedFormID(unsigned int aiOldFormID, unsigned int aiNewFormID);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> ChangedFormIDMap;
};

// src: PC_PDB_2019 0x140cde190
void BGSSaveLoadGame::AddChangedFormID(unsigned int aiOldFormID, unsigned int aiNewFormID)
{
    unsigned int ipreviousID;
    if (ChangedFormIDMap.GetAt(aiOldFormID, ipreviousID))
        SaveGameWarning(string_763, aiNewFormID, aiOldFormID, ipreviousID);
    ChangedFormIDMap.SetAt(aiOldFormID, aiNewFormID);
}
}   // namespace ns_BGSSaveLoadGame_AddChangedFormID

// @f4 0x140cde2a0
namespace ns_BGSSaveLoadGame_GetChangedFormID {
struct Object;

void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x178];
	HashTable0 k178;
};
#pragma pack(pop)

unsigned int BGSSaveLoadGame_GetChangedFormID(Object* apThis, unsigned int auiArg1)
{
	unsigned int hv0;
	bool r0 = Get(apThis->k178, (unsigned int)auiArg1, hv0);
	if (r0)
	{
	return hv0;
	}
	return 0;
}
}   // namespace ns_BGSSaveLoadGame_GetChangedFormID

// @f4 0x140cde330
namespace ns_BGSSaveLoadGame_HasLoadFormBuffer {
// src: PC_PDB_2019 0x140cde330
// BGSSaveLoadGame::HasLoadFormBuffer: whether a load-form buffer is queued for the form ID.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return !size ? 0 : (T*)this->data; }
    T* end() const { return !size ? 0 : (T*)this->data + size; }
};
struct BGSLoadFormData
{
    unsigned int iFormID;
};

class BGSSaveLoadGame
{
public:
    bool HasLoadFormBuffer(unsigned int aiFormID) const;

    char pad000[0x338];
    BSTArray<BGSLoadFormData*, BSTArrayHeapAllocator> FormDataArray;
};

bool BGSSaveLoadGame::HasLoadFormBuffer(unsigned int aiFormID) const
{
    for (BGSLoadFormData* pData : FormDataArray)
    {
        if (pData && pData->iFormID == aiFormID)
            return true;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGame_HasLoadFormBuffer

// @f4 0x140cde380
namespace ns_BGSSaveLoadGame_IsFormIDInUse {
// BGSSaveLoadGame_IsFormIDInUse: passes the call on to the object held at +0x350.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BGSSaveLoadChangesMap_HasChanges();
};

struct Object {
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
    Inner* inner;  // 350

    void BGSSaveLoadGame_IsFormIDInUse();
};

void Object::BGSSaveLoadGame_IsFormIDInUse()
{
    inner->BGSSaveLoadChangesMap_HasChanges();
}
}   // namespace ns_BGSSaveLoadGame_IsFormIDInUse

// @f4 0x140cde3a0
namespace ns_BGSSaveLoadGame_IsFormUnloaded {
char* BGSSaveLoadChangesMap_GetChangeBuffer(char*, uint64_t*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool BGSSaveLoadGame_IsFormUnloaded(char* arg0, uint32_t arg1)
{
    uint64_t out1;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x350));
    char* result2 = BGSSaveLoadChangesMap_GetChangeBuffer(value1, &out1, arg1);
    char* value3 = *reinterpret_cast<char**>(result2);
    bool value4 = value3 != 0;
    return value4;
}
}   // namespace ns_BGSSaveLoadGame_IsFormUnloaded

// @f4 0x140cde3d0
namespace ns_BGSSaveLoadGame_SaveGameWarningFunction {
struct Object;

struct Object
{
    uint8_t pad0[0x320];
    unsigned char m8; // +0x8
};

void BGSSaveLoadHistory_AddNoteVarArgs(void*);

void BGSSaveLoadGame_SaveGameWarningFunction(Object* apArg1)
{
    BGSSaveLoadHistory_AddNoteVarArgs(&apArg1->m8);
}
}   // namespace ns_BGSSaveLoadGame_SaveGameWarningFunction

// @f4 0x140cde3f0
namespace ns_BGSSaveLoadGame_DisplayReferenceDebugText {
void BGSSaveLoadGame_DisplayReferenceDebugText(void* self)
{
}
}   // namespace ns_BGSSaveLoadGame_DisplayReferenceDebugText

// @f4 0x140cde400
namespace ns_BGSSaveLoadGame_DisplayCellDebugText {
// Does nothing (an empty override or callback).
void BGSSaveLoadGame_DisplayCellDebugText()
{
}
}   // namespace ns_BGSSaveLoadGame_DisplayCellDebugText

// @f4 0x140cde410
namespace ns_BGSSaveLoadGame_GetConvertedFormID {
// Resolves a form id through the two-level table.  src: reasoned name
void TESFile_AdjustFormIDFileIndex(void* entry, uint32_t* value);

// Two-level lookup table keyed by form id.  src: reasoned name
struct FormTable {
    void** direct;          // +0: indexed by the top byte
    char pad008[8];
    uint32_t directCount;   // +0x10
    char pad014[4];
    void** indirect;        // +0x18: indexed by bits 12..23
    char pad020[8];
    uint32_t indirectCount; // +0x28
};

// Looks a form id up and resolves the stored entry.  src: reasoned name
uint32_t BGSSaveLoadGame_GetConvertedFormID(FormTable* self, uint32_t key)
{
    uint32_t result = 0;
    uint32_t high = key >> 24;
    void* entry;

    if (high == 0xfe) {
        uint32_t index = (key >> 12) & 0xfff;
        if (index >= self->indirectCount)
            goto fail;
        entry = self->indirect[index];
    } else {
        if (high >= self->directCount)
            goto fail;
        entry = self->direct[high];
    }

    if (!entry)
        goto fail;

    result = key;
    TESFile_AdjustFormIDFileIndex(entry, &result);
    return result;

fail:
    return 0;
}
}   // namespace ns_BGSSaveLoadGame_GetConvertedFormID

// @f4 0x140cde480
namespace ns_BGSSaveLoadGame_GetCurrentMinorVersion {
// movzx eax, byte ptr [rcx + 0x364]. // src: reasoned name

unsigned char BGSSaveLoadGame_GetCurrentMinorVersion(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x364);
}
}   // namespace ns_BGSSaveLoadGame_GetCurrentMinorVersion

// @f4 0x140cde490
namespace ns_BGSSaveLoadGame_ClearSubBuffersForForm {
struct Object;

struct Object
{
    uint8_t pad0[0x228];
    unsigned char m228; // +0x228
};

void BGSSaveLoadQueuedSubBufferMap_ClearQueuedSubBuffer(void*);

void BGSSaveLoadGame_ClearSubBuffersForForm(Object* apArg1)
{
    BGSSaveLoadQueuedSubBufferMap_ClearQueuedSubBuffer(&apArg1->m228);
}
}   // namespace ns_BGSSaveLoadGame_ClearSubBuffersForForm

// @f4 0x140cde4b0
namespace ns_BGSSaveLoadGame_QueueMoveToEditorLocation {
char* TESObjectREFR_GetHandle(char*, uint64_t*);
void AddUnique_Workshop_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadGame_QueueMoveToEditorLocation(char* arg0, char* arg1)
{
    uint64_t out1;
    char* result1 = TESObjectREFR_GetHandle(arg1, &out1);
    AddUnique_Workshop_2((arg0 + 0xC8), result1);
}
}   // namespace ns_BGSSaveLoadGame_QueueMoveToEditorLocation

// @f4 0x140cdfab0
namespace ns_BGSSaveLoadGame_CheckInitialData {
enum ENUM_FORM_ID { FORM_ID_WRLD = 0x4a };
enum INITIAL_DATA_TYPE { INITIAL_DATA_CREATED = 5, INITIAL_DATA_MOVED = 6 };

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;
    float y;
    float z;
};

extern "C" float NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z;

class BGSChangeFlags {
public:
    BGSChangeFlags(unsigned int auiFlags) : iFlags(auiFlags) {}
    static BGSChangeFlags GetUnrevertibleChanges(BGSChangeFlags aOldFlags, BGSChangeFlags aNewFlags, unsigned int auiFormType, bool abReference);
    bool IsSet(unsigned int auiBit) const { return (iFlags >> auiBit) & 1; }

    unsigned int iFlags;
};

class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR;

class TESForm {
public:
    virtual void VirtualSlots00();
    virtual void VirtualSlots01();
    virtual void VirtualSlots02();
    virtual void VirtualSlots03();
    virtual void VirtualSlots04();
    virtual void VirtualSlots05();
    virtual void VirtualSlots06();
    virtual void VirtualSlots07();
    virtual void VirtualSlots08();
    virtual void VirtualSlots09();
    virtual void VirtualSlots10();
    virtual void VirtualSlots11();
    virtual void VirtualSlots12();
    virtual void VirtualSlots13();
    virtual void VirtualSlots14();
    virtual void VirtualSlots15();
    virtual void VirtualSlots16();
    virtual void VirtualSlots17();
    virtual void VirtualSlots18();
    virtual void VirtualSlots19();
    virtual void VirtualSlots20();
    virtual void VirtualSlots21();
    virtual void VirtualSlots22();
    virtual void VirtualSlots23();
    virtual void VirtualSlots24();
    virtual void VirtualSlots25();
    virtual void VirtualSlots26();
    virtual void VirtualSlots27();
    virtual void VirtualSlots28();
    virtual void VirtualSlots29();
    virtual void VirtualSlots30();
    virtual void VirtualSlots31();
    virtual void VirtualSlots32();
    virtual void VirtualSlots33();
    virtual void VirtualSlots34();
    virtual void VirtualSlots35();
    virtual void VirtualSlots36();
    virtual void VirtualSlots37();
    virtual void VirtualSlots38();
    virtual void VirtualSlots39();
    virtual void VirtualSlots40();
    virtual void VirtualSlots41();
    virtual void VirtualSlots42();
    virtual void VirtualSlots43();
    virtual void VirtualSlots44();
    virtual void VirtualSlots45();
    virtual void VirtualSlots46();
    virtual void VirtualSlots47();
    virtual void VirtualSlots48();
    virtual void VirtualSlots49();
    virtual void VirtualSlots50();
    virtual TESObjectREFR* AsReference();
    virtual void VirtualSlots52();
    virtual void VirtualSlots53();
    virtual void VirtualSlots54();
    virtual void VirtualSlots55();
    virtual void VirtualSlots56();
    virtual void VirtualSlots57();
    virtual void VirtualSlots58();
    virtual void VirtualSlots59();
    virtual void VirtualSlots60();
    virtual void VirtualSlots61();
    virtual void VirtualSlots62();
    virtual void VirtualSlots63();
    virtual void VirtualSlots64();
    virtual void SetFormID(unsigned int auiFormID, bool abUpdateFile);

    char pad08[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    bool IsFlagSet(unsigned int auiBit) const { return (iFormFlags >> auiBit) & 1; }

    char pad18[0x2];
    unsigned char cFormType;
    char pad1b[0x5];
};

class TESObjectCELL : public TESForm {
public:
    void RemoveReference(TESObjectREFR* apRef);

    char pad20[0x20];
    unsigned char cCellFlags;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& arPoint) const;
};

class TESObjectREFR : public TESForm {
public:
    virtual void VirtualSlots66();
    virtual void VirtualSlots67();
    virtual void VirtualSlots68();
    virtual void VirtualSlots69();
    virtual void VirtualSlots70();
    virtual void VirtualSlots71();
    virtual void VirtualSlots72();
    virtual void VirtualSlots73();
    virtual void VirtualSlots74();
    virtual void VirtualSlots75();
    virtual void VirtualSlots76();
    virtual bool GetEditorLocation(NiPoint3& arLocation, NiPoint3& arAngle, TESForm*& arpSpace, TESForm* apUnused);

    static bool IsReferenceFormType(ENUM_FORM_ID aeType);
    bool GetPermanentlyPersistent() const;

    char pad20[0x98];
    TESObjectCELL* pParentCell;
};

void* ResolveExtraOrBaseReferenceData(const void* apRef);

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIncludeBuffer);
};

class TESDataHandler {
public:
    bool IsFormIDCreated(unsigned int auiFormID);
    static TESForm* CreateFormOfType(ENUM_FORM_ID aeType);
};

extern "C" TES* tes_2;
extern "C" TESObjectREFR* pPlayer_2;
extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern "C" const char string_760[];

void SaveGameWarning(const char* apFormat, ...);

struct ReferenceInitialData {
    bool GetLocationCellAndWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld);
    bool GetOriginalLocationCellAndWorld(TESObjectCELL*& arpCell, TESWorldSpace*& arpWorld);

    unsigned int iLocationFormID;
    unsigned int iBaseFormID;
    unsigned int uiUnk08;
    int iCellX;
    int iCellY;
    NiPoint3 Location;
    NiPoint3 Angle;
    unsigned char cFlags;
};

class BGSUnloadedFormBuffer {
public:
    BGSUnloadedFormBuffer(const BGSUnloadedFormBuffer& arRhs) : pBuffer(arRhs.pBuffer) {}
    void* pBuffer;
};

class BGSSaveLoadFile;

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE GetInitialDataType(unsigned int auiFormID, ENUM_FORM_ID aeType, BGSChangeFlags aChangeFlags);
    static unsigned int LoadInitialDataStruct(const BGSUnloadedFormBuffer& arBuffer, INITIAL_DATA_TYPE aeType, void* apData);
    static unsigned int LoadInitialDataStruct(BGSSaveLoadFile* apFile, unsigned int auiSize, INITIAL_DATA_TYPE aeType, void* apData);
    static TESForm* CreateReference(unsigned int auiFormID, ReferenceInitialData* apData, TESForm* apForm);
};

class BGSSaveLoadFormInfo {
public:
    ENUM_FORM_ID GetFormType();

    unsigned char cInfo;
};

class BGSLoadFormData {
public:
    TESForm* GetForm();

    unsigned int iFormID;
    unsigned int uiDataSize;
    unsigned int uiUncompressedSize;
    TESForm* pForm;
    BGSChangeFlags iChangeFlags;
    BGSChangeFlags iOldChangeFlags;
    unsigned short usFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned char cVersion;
};

class BGSSaveLoadFormIDMap {
public:
    void Swap(BGSSaveLoadFormIDMap& arMap);

    char pad00[0x68];
};

class BGSSaveLoadChangesMap {
public:
    BGSUnloadedFormBuffer GetChangeBuffer(unsigned int auiFormID) const;
};

class BGSConstructFormsInAllFilesMap {
public:
    void AddReference(TESObjectCELL* apCell, unsigned int auiFormID, unsigned int auiFlags);
    void AddReference(TESWorldSpace* apWorld, int aiX, int aiY, unsigned int auiFormID, unsigned int auiFlags);

    char pad00[0x80];
};

class BGSSaveLoadReferencesMap {
public:
    void AddReference(unsigned int auiCellFormID, unsigned int auiFormID);
    void AddReference(unsigned int auiWorldFormID, unsigned int auiFormID, const NiPoint3& arLocation);
    void AddMovedReference(unsigned int auiFormID);

    char pad00[0x98];
};

class BGSSaveLoadGame {
public:
    void ClearForm(TESForm* apForm);
    void DeleteForm(TESForm* apForm);

protected:
    unsigned int CheckInitialData(BGSSaveLoadFile* apFile, BGSLoadFormData* apLoadFormData, BGSSaveLoadFormIDMap* apOldFormIDMap);

    char pad00[0xe0];
    BGSSaveLoadReferencesMap ReferencesMap;
    char pad178[0x30];
    BGSConstructFormsInAllFilesMap ReconstructForms;
    char pad228[0x90];
    BGSSaveLoadFormIDMap FormIDMap;
    char pad320[0x30];
    BGSSaveLoadChangesMap* pChangesMap;
};

// src: PC_PDB_2019 0x140cdfab0
unsigned int BGSSaveLoadGame::CheckInitialData(BGSSaveLoadFile* apFile, BGSLoadFormData* apLoadFormData, BGSSaveLoadFormIDMap* apOldFormIDMap)
{
    unsigned int uiResult = 0;
    ENUM_FORM_ID eFormType = apLoadFormData->FormInfo.GetFormType();
    BGSChangeFlags iChangeFlags = apLoadFormData->iChangeFlags;
    BGSChangeFlags iOldChangeFlags = apLoadFormData->iOldChangeFlags;
    unsigned int iFormID = apLoadFormData->iFormID;
    TESForm* pForm = apLoadFormData->GetForm();
    if (TESObjectREFR::IsReferenceFormType(eFormType)) {
        INITIAL_DATA_TYPE eDataType = BGSSaveLoadInitialData::GetInitialDataType(iFormID, eFormType, iChangeFlags);
        if (eDataType == INITIAL_DATA_CREATED || eDataType == INITIAL_DATA_MOVED) {
            ReferenceInitialData refData;
            uiResult = BGSSaveLoadInitialData::LoadInitialDataStruct(apFile, apLoadFormData->uiUncompressedSize ? apLoadFormData->uiDataSize : 0, eDataType, &refData);
            TESObjectREFR* pRef = 0;
            if (pForm) {
                pRef = pForm->AsReference();
                if (eDataType == INITIAL_DATA_CREATED
                    && (!pRef || pRef->IsFlagSet(5) || static_cast<TESForm*>(ResolveExtraOrBaseReferenceData(pRef))->iFormID != refData.iBaseFormID)) {
                    ClearForm(pForm);
                    apLoadFormData->pForm = 0;
                    apLoadFormData->iOldChangeFlags = 0;
                    pForm = 0;
                    pRef = 0;
                }
            }
            TESObjectCELL* pcell = 0;
            TESWorldSpace* pworld = 0;
            refData.GetLocationCellAndWorld(pcell, pworld);
            bool bHasLocation = pcell || pworld;
            bool bPersistent = (refData.cFlags & 2) || apLoadFormData->iChangeFlags.IsSet(25) || (pRef && pRef->GetPermanentlyPersistent());
            if (bHasLocation && ((pcell && tes_2->IsCellLoaded(pcell, false)) || bPersistent)) {
                if (eDataType == INITIAL_DATA_CREATED) {
                    if (pForm) {
                        BGSChangeFlags iunrevertibleChanges = BGSChangeFlags::GetUnrevertibleChanges(iOldChangeFlags, iChangeFlags, eFormType, true);
                        if (iunrevertibleChanges.iFlags) {
                            DeleteForm(pForm);
                            pForm = 0;
                            apLoadFormData->iOldChangeFlags = 0;
                        }
                    }
                    TESForm* pNewForm = BGSSaveLoadInitialData::CreateReference(iFormID, &refData, pForm);
                    if (pNewForm)
                        apLoadFormData->pForm = pNewForm;
                    else
                        apLoadFormData->usFlags |= 1;
                } else if (eDataType == INITIAL_DATA_MOVED && !pForm) {
                    refData.GetOriginalLocationCellAndWorld(pcell, pworld);
                    if (pcell) {
                        ReconstructForms.AddReference(pcell, iFormID, 0);
                        apLoadFormData->usFlags |= 0xa;
                    } else {
                        ReconstructForms.AddReference(pworld, refData.iCellX, refData.iCellY, iFormID, 0);
                        apLoadFormData->usFlags |= 0xa;
                    }
                }
            } else if (!pRef || (!bPersistent && pRef != pPlayer_2)) {
                if (pcell && ((pcell->cCellFlags & 1) || pcell->IsFlagSet(13))) {
                    ReferencesMap.AddReference(refData.iLocationFormID, iFormID);
                    if (eDataType == INITIAL_DATA_MOVED)
                        ReferencesMap.AddMovedReference(iFormID);
                } else if (pworld) {
                    ReferencesMap.AddReference(refData.iLocationFormID, iFormID, refData.Location);
                    if (eDataType == INITIAL_DATA_MOVED)
                        ReferencesMap.AddMovedReference(iFormID);
                } else {
                    SaveGameWarning(string_760, refData.iLocationFormID, eDataType == INITIAL_DATA_CREATED ? "created" : "moved");
                    apLoadFormData->usFlags |= 1;
                }
                if (pRef) {
                    if (pRef->pParentCell)
                        pRef->pParentCell->RemoveReference(pRef);
                    DeleteForm(pForm);
                    apLoadFormData->pForm = 0;
                }
            }
        } else if (BGSSaveLoadInitialData::GetInitialDataType(iFormID, eFormType, iOldChangeFlags) == INITIAL_DATA_MOVED) {
            if (!pForm) {
                BGSUnloadedFormBuffer unloadedFormBuffer = pChangesMap->GetChangeBuffer(iFormID);
                if (unloadedFormBuffer.pBuffer) {
                    apOldFormIDMap->Swap(FormIDMap);
                    ReferenceInitialData refData;
                    BGSSaveLoadInitialData::LoadInitialDataStruct(unloadedFormBuffer, INITIAL_DATA_MOVED, &refData);
                    TESObjectCELL* pcell = 0;
                    TESWorldSpace* pworld = 0;
                    refData.GetOriginalLocationCellAndWorld(pcell, pworld);
                    if (pcell && tes_2->IsCellLoaded(pcell, false)) {
                        ReconstructForms.AddReference(pcell, iFormID, 0);
                        apLoadFormData->usFlags |= 0xa;
                    }
                    apOldFormIDMap->Swap(FormIDMap);
                }
            } else {
                TESObjectREFR* pRef = pForm->AsReference();
                if (pRef && !apLoadFormData->iChangeFlags.IsSet(25) && !pRef->GetPermanentlyPersistent()) {
                    NiPoint3 loc(NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
                    NiPoint3 angle(NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
                    TESForm* pspace = 0;
                    TESObjectCELL* pcell = 0;
                    if (pRef->GetEditorLocation(loc, angle, pspace, 0)) {
                        pcell = static_cast<TESObjectCELL*>(pspace);
                        if (pspace->cFormType == FORM_ID_WRLD)
                            pcell = static_cast<TESWorldSpace*>(pspace)->GetCellFromWorldCoord(loc);
                    }
                    if (!pcell || !tes_2->IsCellLoaded(pcell, false)) {
                        DeleteForm(pForm);
                        apLoadFormData->pForm = 0;
                        apLoadFormData->iOldChangeFlags = 0;
                    }
                }
            }
        }
    } else if (BSTSingletonSDMBase_pinstanceS_17->IsFormIDCreated(iFormID)) {
        if (!pForm || pForm->cFormType != eFormType) {
            if (pForm) {
                ClearForm(pForm);
                apLoadFormData->pForm = 0;
                apLoadFormData->iOldChangeFlags = 0;
            }
            if (eFormType != 0x3f) {
                TESForm* pNewForm = TESDataHandler::CreateFormOfType(eFormType);
                pNewForm->SetFormID(iFormID, true);
                apLoadFormData->pForm = pNewForm;
            }
        }
    }
    return uiResult;
}
}   // namespace ns_BGSSaveLoadGame_CheckInitialData

// @f4 0x140ce0020
namespace ns_BGSSaveLoadGame_HandleUnrevertibleChanges {
class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSSaveLoadChangesMap;
class BGSPreviewTransform;
class BGSSoundTagComponent;
class BSFixedString;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESBoundObject;
class TESDataHandler;
class TESFile;
class TESObjectCELL;
class TESObjectREFR;

namespace BGSMod {
    namespace Template {
        class Items;
    }
}

template <class T0, class T1>
struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;

// Temporary local TESForm declaration with non-const IsReference() before IsReference() const
// (VC2012 reverses overloaded virtual slots in the vftable; TESForm.h L85-86 currently emits +0x190).
class TESForm : public BaseFormComponent {
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual bool CheckSaveGameFolded(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData* apInstanceData) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* apFile);
    virtual void SavePreviewTransform(CHUNK_ID aChunkID);
    virtual void LoadPreviewTransform(TESFile* apFile);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM* apForm, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(const char* apEditorID);
    virtual bool IsParentFormTree();
    virtual bool IsParentFormTreeFolded();
    virtual bool IsFormTypeChild(unsigned char acFormType);
    virtual bool LoopingActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjectToGet, int aiCount);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual float GetDesirability(TBO_InstanceData* apInstanceData, const TESForm* apForm) const;
    virtual float GetDesirabilityFolded(TBO_InstanceData* apInstanceData, const TESForm* apForm) const;

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject : public TESForm {
};

class BGSChangeFlags {
public:
    int iFlags;
};

struct FORM_ENUM_STRING {
    const char* pFormString;
    unsigned int eFormID;
    unsigned int uiUNK;
    unsigned __int64 uiNameHash;
};

extern TESForm* pPlayer_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern const FORM_ENUM_STRING formEnumString_0_pFormString[];

void SaveGameWarning(const char* apFmt, ...);
// TESObjectREFR::GetPersistFlagValue (unbound in f4decomp_symbols.json)
bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);

class TESDataHandler {
public:
    bool IsFormIDCreated(unsigned int auiFormID);
};

class BSHandleRefObject : public NiRefObject {
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;

namespace BGSInventoryListEvent {
    class Event;
}

namespace ActorValueEvents {
    class ActorValueChangedEvent;
}

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder() {}
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> kSinks;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> kPendingRegisters;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> kPendingUnregisters;
    BSSpinLock kLock;
    bool bNotifying;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    bool MoveToEditorLocation(TESForm* apForm, bool abFlag);
    const char* GetBaseFullName() const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {
};

class BGSSaveLoadGame {
public:
    void DeleteForm(TESForm* apForm);

protected:
    void QueueInitPackageLocations(Actor* apActor);
    bool HandleUnrevertibleChanges(TESForm*& arpForm, BGSChangeFlags aiUnrevertibleChanges, bool abRevertOnly);
};

// src: PC_PDB_2019 0x140ce0020
bool BGSSaveLoadGame::HandleUnrevertibleChanges(TESForm*& arpForm, BGSChangeFlags aiUnrevertibleChanges, bool abRevertOnly) {
    if (arpForm == pPlayer_2) {
        return true;
    }

    TESObjectREFR* pRef = arpForm->IsReference();
    if (pRef && (aiUnrevertibleChanges.iFlags & 0xE) != 0) {
        if (BSTSingletonSDMBase_pinstanceS_17->IsFormIDCreated(arpForm->iFormID) || pRef->MoveToEditorLocation(NULL, false)) {
            aiUnrevertibleChanges.iFlags &= 0xFFFFFFF1;
            Actor* pActor = (pRef->cFormType == 0x41) ? static_cast<Actor*>(pRef) : NULL;
            if (aiUnrevertibleChanges.iFlags == 0 && pActor) {
                QueueInitPackageLocations(pActor);
            }
        } else if (abRevertOnly && !TESObjectREFR_GetRefPersists(pRef)) {
            DeleteForm(pRef);
            arpForm = NULL;
        } else {
            const char* pName = pRef->GetFormEditorIDLength() ? pRef->GetFormEditorID() : pRef->GetBaseFullName();
            SaveGameWarning(
                "Reference %s %08X with type %s and with changes %08X could not revert its changed location",
                pName,
                pRef->iFormID,
                formEnumString_0_pFormString[pRef->data.pObjectReference->cFormType].pFormString,
                aiUnrevertibleChanges.iFlags
            );
        }
    }

    if (aiUnrevertibleChanges.iFlags == 0) {
        return true;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGame_HandleUnrevertibleChanges

// @f4 0x140ce0180
namespace ns_BGSSaveLoadGame_QueueInitPackageLocations {
// addr: 0x140ce0180
// src: PC_PDB_2019 0x140ce0180
// src: public symbol name, PC_PDB_2019 0x140ce0180
// BGSSaveLoadGame::QueueInitPackageLocations

class Actor_140ce0180;
class ActorValueInfo;

// BSPointerHandle<Actor>: a single 32-bit slot; the manager fills it in place.
struct BSPointerHandle_140ce0180
{
    unsigned int uiData;
};

// BSTScatterTableEntry<uint, BSPointerHandle<Actor>>
struct BSScatterTableEntry
{
    unsigned int uiKey;
    unsigned int uiValue;
    BSScatterTableEntry* pNext;
};

// ActorValueOwner
class ActorValueOwner_140ce0180
{
public:
    virtual float GetActorValueByIndex(unsigned int auiIndex) const;
    virtual float GetActorValue(ActorValueInfo* apInfo) const;
};

// TESActorBase, up to its actor value owner sub-object.
class TESActorBase_140ce0180
{
public:
    unsigned char auc00[0x130];
    ActorValueOwner_140ce0180 avOwner;       // 0x130
};

// Actor
class Actor_140ce0180
{
public:
    unsigned char auc00[0x14];
    unsigned int uiFormID;         // 0x14
    unsigned char auc18[0x10];
    unsigned int uiRefFlags;       // 0x28
};

// ActorValue
class ActorValue_140ce0180
{
public:
    unsigned char auc00[0xd8];
    ActorValueInfo* pValueInfo;    // 0xd8
};

// BSTHashMap<uint, BSPointerHandle<Actor>>
class BGSSaveLoadActorHandleMap
{
public:
    unsigned char auc00[0x20];
    BSScatterTableEntry* pEntries; // 0x20
};

// BGSSaveLoadGame
class BGSSaveLoadGame_140ce0180
{
public:
    unsigned char auc00[0xa0];
    BGSSaveLoadActorHandleMap QueuedInitPackageLocationsActorMap;  // 0xa0

    // QueueInitPackageLocations
    void BGSSaveLoadGame_QueueInitPackageLocations(Actor_140ce0180* apActor);
};

// BSTScatterTableKernel::NoOpPreviousValueFunctor
struct NoOpPreviousValueFunctor_140ce0180
{
};

extern BSPointerHandle_140ce0180 BSUntypedPointerHandle_21_5_hNull;

// Actor::GetActorBase
TESActorBase_140ce0180* Actor_GetActorBase(Actor_140ce0180* apActor);
// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140ce0180* BSTSingletonImplicit_ActorValue_QInstance();
// BSPointerHandleManagerInterface<Actor>::CreateHandle
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(BSPointerHandle_140ce0180* apResult, Actor_140ce0180* apActor);
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
// BSTScatterTableKernel::SetAt
bool BSTScatterTableKernel_SetAt_BGSSaveLoadGame(BGSSaveLoadActorHandleMap* apMap, BSScatterTableEntry* apEntries,
                   unsigned int auiHash, const unsigned int& auiKey,
                   const BSPointerHandle_140ce0180& arValue, NoOpPreviousValueFunctor_140ce0180& arFunctor);
// BSTScatterTableBase::Rehash
void BSTScatterTableBase_Rehash_BGSSaveLoadGame(BGSSaveLoadActorHandleMap* apMap);

// BSTScatterTableDefaultHashPolicy<uint>
inline unsigned int HashKey(unsigned int auiKey)
{
    unsigned int uiCRC;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(uiCRC, auiKey, 0);
    return uiCRC;
}

// ActorValueOwner::GetActorValue, forwarded
inline float GetOwnerValue(ActorValueInfo* apInfo, const ActorValueOwner_140ce0180& arOwner)
{
    return arOwner.GetActorValue(apInfo);
}

// BSTScatterTable::Insert
inline void Insert_140ce0180(BGSSaveLoadActorHandleMap* apMap, unsigned int auiValue, const unsigned int& arKey, const BSPointerHandle_140ce0180& arValue)
{
    unsigned int uiHash = HashKey(auiValue);
    NoOpPreviousValueFunctor_140ce0180 functor;
    while (!BSTScatterTableKernel_SetAt_BGSSaveLoadGame(apMap, apMap->pEntries, uiHash, arKey, arValue, functor))
    {
        BSTScatterTableBase_Rehash_BGSSaveLoadGame(apMap);
    }
}

void BGSSaveLoadGame_140ce0180::BGSSaveLoadGame_QueueInitPackageLocations(Actor_140ce0180* apActor)
{
    if (GetOwnerValue(BSTSingletonImplicit_ActorValue_QInstance()->pValueInfo, Actor_GetActorBase(apActor)->avOwner) > 0.0f)
    {
        unsigned int uiFormID = apActor->uiFormID;
        unsigned int uiKey = uiFormID;
        BSPointerHandle_140ce0180 h;
        if ((apActor->uiRefFlags & 0x3ff) == 0)
            h = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&h, apActor);
        Insert_140ce0180(&QueuedInitPackageLocationsActorMap, uiFormID, uiKey, h);
    }
}
}   // namespace ns_BGSSaveLoadGame_QueueInitPackageLocations

// @f4 0x140ce0290
namespace ns_BGSSaveLoadGame_CancelInitPackageLocations {
typedef void (*Callback)(__int64, int, __int64, int);
extern __int64 imp_memcpy_s;
void BSCRC32_GenerateCRC_u_int_u_int_u_int(__int64, int, int);

void BGSSaveLoadGame_CancelInitPackageLocations(__int64 obj, __int64 obj2)
{
    unsigned int value;
    __int64 value2;
    __int64 value3;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 value5;
    value = *(int*)((char*)obj2 + 0x14);
    BSCRC32_GenerateCRC_u_int_u_int_u_int((__int64)&value2, value, 0);
    value3 = *(__int64*)((char*)obj + 0xc0);
    if (value3 != 0) {
        ptr = ((((unsigned int)*(int*)((char*)obj + 0xa4) - 1) & (__int64)(unsigned int)(int)value2) << 4) + value3;
        if (*(__int64*)((char*)ptr + 8) != 0) {
            ptr2 = 0;
            again:
            if (*(int*)ptr != (int)value) {
                ptr2 = ptr;
                ptr = *(__int64*)((char*)ptr + 8);
                if (ptr != *(__int64*)((char*)obj + 0xb0)) goto again;
                return;
            }
            ptr3 = *(__int64*)((char*)ptr + 8);
            value4 = *(__int64*)((char*)obj + 0xb0);
            if (ptr3 == value4) {
                if (ptr2 != 0) {
                    *(__int64*)((char*)ptr2 + 8) = value4;
                }
                *(__int64*)((char*)ptr + 8) = 0;
                *(int*)((char*)obj + 0xa8) += 1;
                return;
            }
            value5 = ptr3;
            *(__int64*)((char*)ptr + 8) = 0;
            ((Callback)imp_memcpy_s)(ptr, 16, value5, 16);
            *(__int64*)((char*)ptr3 + 8) = 0;
            *(int*)((char*)obj + 0xa8) += 1;
        }
    }
}
}   // namespace ns_BGSSaveLoadGame_CancelInitPackageLocations

// @f4 0x140ce0370
namespace ns_BGSSaveLoadGame_PerformQueuedInitPackageLocations {
// src: PC_PDB_2019 0x140ce0370
//
// Hands every actor still queued for init-package-location work to the functor and empties the
// queue map: each occupied bucket resolves its handle, refreshes the actor's package locations
// when the save has no initial data for it yet, drops the counted reference and frees the bucket.

class Actor;
class BGSSaveLoadGame;

class TESForm
{
public:
    virtual void Unused00();
    virtual void Unused08();

    uint8_t aucUnk08[0x0c];     // 0x08
    uint32_t uiFormID;          // 0x14
    uint8_t aucUnk18[0x08];     // 0x18
};

// The engine's reference-counted base object: the count follows the vtable pointer.
class BSHandleRefObject
{
public:
    virtual void Unused00();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    uint32_t uiRefCount;        // 0x08
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    void InitPackageLocations(bool abNow);

    uint8_t aucUnk30[0x2d0];    // 0x30
    void* pUnk300;              // 0x300
};

// The handle type: a bare index into the handle manager's table.
template <int Size, int Bits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}

    T* pObject;
};

class HandleManager
{
public:
    typedef BSUntypedPointerHandle<21, 5> HandleType;
};

template <class T, class H>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, typename H::HandleType>& arHandle,
                                NiPointer<T>& arSmartPointer);
};

typedef BSPointerHandle<Actor, HandleManager::HandleType> ActorHandle;

// The change flags a form carries in the current save's change map.
class BGSChangeFlags
{
public:
    ~BGSChangeFlags() {}

    uint32_t uiFlags;
};

class BGSSaveLoadChangesMap
{
public:
    BGSChangeFlags GetChangeFlags(uint32_t uiFormID) const;
};

class BGSSaveLoadInitialData
{
public:
    static uint32_t GetInitialDataType(TESForm* pForm, BGSChangeFlags kFlags);
};

// The engine's chained scatter table: a bucket array whose null link marks a free bucket.
template <class Key, class Value>
class BSTScatterTable
{
public:
    struct Entry
    {
        Key uiKey;      // 0x00
        Value hValue;   // 0x04
        Entry* pNext;   // 0x08
    };

    template <class Functor>
    void KillTable(Functor& arFunctor)
    {
        Entry* pEntry = pEntries;
        if (pEntry)
        {
            uint32_t uiCount = uiCapacity;
            if (uiCount)
            {
                do
                {
                    --uiCount;
                    if (pEntry->pNext)
                    {
                        arFunctor(pEntry->uiKey, pEntry->hValue);
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                } while (uiCount);
            }
        }
        else
        {
            uiCapacity = 0;
        }

        uiFreeCount = uiCapacity;
        uiUnk0C = uiCapacity;
    }

    uint32_t uiUnk00;           // 0x00
    uint32_t uiCapacity;        // 0x04
    uint32_t uiFreeCount;       // 0x08
    uint32_t uiUnk0C;           // 0x0c
    Entry* pChainEnd;           // 0x10
    void* pUnk18;               // 0x18
    Entry* pEntries;            // 0x20
};

typedef BSTScatterTable<uint32_t, ActorHandle> InitPackageLocationsActorMap;

class BGSSaveLoadGame
{
public:
    uint8_t aucUnk00[0xa0];
    InitPackageLocationsActorMap QueuedInitPackageLocationsActorMap;    // 0xa0
    uint8_t aucUnkC8[0x350 - 0xc8];
    BGSSaveLoadChangesMap* pChangesMap;                                 // 0x350

protected:
    void PerformQueuedInitPackageLocations();
};

extern BGSSaveLoadGame* pSaveLoadGame_2;

uint32_t BGSSaveLoadInitialData_GetInitialDataType_TESForm_BGSChangeFlags(TESForm* pForm, BGSChangeFlags kFlags);

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BGSSaveLoadGameUtil
{
    struct InitPackageLocationsFunctor
    {
        BSContainer::ForEachResult operator()(uint32_t uiFormID, ActorHandle hActor) const
        {
            NiPointer<Actor> spActor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);

            struct ActorRef { Actor* p; } a = { spActor.pObject };
            if (a.p)
            {
                if (a.p->pUnk300)
                {
                    const BGSChangeFlags kFlags = pSaveLoadGame_2->pChangesMap->GetChangeFlags(a.p->uiFormID);
                    if (BGSSaveLoadInitialData_GetInitialDataType_TESForm_BGSChangeFlags(a.p, kFlags) == 0)
                        a.p->InitPackageLocations(true);
                }

                a.p->DecRefCount();
            }

            return BSContainer::kContinue;
        }
    };
}

void BGSSaveLoadGame::PerformQueuedInitPackageLocations()
{
    BGSSaveLoadGameUtil::InitPackageLocationsFunctor kFunctor;
    InitPackageLocationsActorMap& rMap = QueuedInitPackageLocationsActorMap;

    InitPackageLocationsActorMap::Entry* pEntry = rMap.pEntries;
    if (pEntry)
    {
        uint32_t uiCount = rMap.uiCapacity;
        if (uiCount)
        {
            do
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    kFunctor(pEntry->uiKey, pEntry->hValue);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            } while (uiCount);
        }
    }
    else
    {
        rMap.uiCapacity = 0;
    }

    rMap.uiFreeCount = rMap.uiCapacity;
    rMap.uiUnk0C = rMap.uiCapacity;
}
}   // namespace ns_BGSSaveLoadGame_PerformQueuedInitPackageLocations

// @f4 0x140ce0570
namespace ns_SortSaveForms {
struct SaveForm
{
    unsigned int primaryKey;    // 0x00
    unsigned int secondaryKey;  // 0x04
};

// Sort comparison used by BGSSaveLoadGame::SaveGame: orders by the first key, then by the second.
int SortSaveForms(const SaveForm& left, const SaveForm& right)
{
    return left.primaryKey > right.primaryKey ? 1 : (left.primaryKey < right.primaryKey ? -1 : (left.secondaryKey > right.secondaryKey ? 1 : (left.secondaryKey < right.secondaryKey ? -1 : 0)));
}
}   // namespace ns_SortSaveForms

// @f4 0x140ce05b0
namespace ns_lambda_650f9711_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_650f9711_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_650f9711_operator_call

// @f4 0x140ce0630
namespace ns_lambda_5e861b37_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5e861b37_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_5e861b37_operator_call

// @f4 0x140ce06c0
namespace ns_lambda_efbdab3c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_efbdab3c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_efbdab3c_operator_call

// @f4 0x140ce06e0
namespace ns_lambda_efbdab3c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_efbdab3c_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_efbdab3c_helper_func_cdecl

// @f4 0x140ce0770
namespace ns_lambda_cc728662_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cc728662_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_cc728662_operator_call

// @f4 0x140ce07c0
namespace ns_lambda_cc728662_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cc728662_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_cc728662_helper_func_cdecl

// @f4 0x140ce0820
namespace ns_BSTArray_SaveForm_BSScrapArrayAllocator_Add_unsigned_int_BGSFormChanges {
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;   // +0x00
    void* data;         // +0x08
    uint32_t capacity;  // +0x10
};

struct BGSUnloadedFormBuffer {
    void* pBuffer;   // name guessed
};

struct BGSFormChanges {
    uint32_t iChangeFlags;
    BGSUnloadedFormBuffer UnloadedFormBuffer;
};

class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
template <class Key, class Value, class Table> class BSTHashMap;
struct BSTDefaultScatterTable;

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    // unidentified TESForm virtuals; only the slot index matters here
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void UnknownVirtual07();
    virtual void ClearData();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual0A();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual0E();
    virtual void UnknownVirtual0F();
    virtual void UnknownVirtual10();
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void UnknownVirtual13();
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual1A();
    virtual void UnknownVirtual1B();
    virtual void UnknownVirtual1C();
    virtual void UnknownVirtual1D();
    virtual void UnknownVirtual1E();
    virtual void UnknownVirtual1F();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual2A();
    virtual void UnknownVirtual2B();
    virtual void UnknownVirtual2C();
    virtual void UnknownVirtual2D();
    virtual void UnknownVirtual2E();
    virtual void UnknownVirtual2F();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void* UnknownVirtual33();   // slot 0x33 (0x198)

    uint64_t uiUnknown8;         // meaning unknown
    uint64_t uiUnknown10;        // meaning unknown
    uint16_t uiUnknown18;        // meaning unknown
    uint8_t cFormType;           // name guessed
};

namespace {
struct SaveForm {
    uint32_t uiFlags;    // name guessed
    uint32_t uiFormID;   // name guessed
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class V>
    uint32_t Add(U aP0, V aP1);
};

// src: PC_PDB_2019 0x140ce0820
template <>
template <>
uint32_t BSTArray<SaveForm, BSScrapArrayAllocator>::Add<unsigned int, BGSFormChanges>(unsigned int aP0, BGSFormChanges aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kAllocator(this);
    uint32_t uiIndex = AddUninitialized(kAllocator, capacity, sizeof(SaveForm));
    uint32_t uiFlags = 0xFFFFFFFF;
    if (uiIndex != 0xFFFFFFFF) {
        void* pBuffer = aP1.UnloadedFormBuffer.pBuffer;
        SaveForm* pSlot = static_cast<SaveForm*>(data) + uiIndex;
        if (pSlot) {
            pSlot->uiFormID = aP0;
            if (!pBuffer) {
                TESForm* pForm = TESForm::GetFormByNumericID(aP0);
                if (pForm) {
                    uint32_t uiType = pForm->cFormType;
                    uiFlags = uiType + (pForm->UnknownVirtual33() ? 0x9F : 0);
                }
            }
            pSlot->uiFlags = uiFlags;
        }
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_SaveForm_BSScrapArrayAllocator_Add_unsigned_int_BGSFormChanges

// @f4 0x140ce08e0
namespace ns_ArrayPartitionRecursive_BGSSaveLoadGame {
struct SortItem;

typedef int (*ItemCompare)(SortItem* const* a, SortItem* const* b);

struct SortArray
{
    void* allocator;            // 0x00
    SortItem** data;  // 0x08
};

static inline void SwapItems(SortItem** a, SortItem** b)
{
    SortItem* temp = *b;
    *b = *a;
    *a = temp;
}

uint32_t ArrayPartitionRecursive_BGSSaveLoadGame(SortArray* self, ItemCompare compare, uint32_t low, uint32_t high)
{
    SortItem** pivot = &self->data[low];
    uint32_t i = low;
    uint32_t j = high;
    while (i < j)
    {
        while (i < j)
        {
            SortItem** items = self->data;
            if (compare(&items[j], pivot) <= 0)
                break;
            --j;
        }
        while (i < j)
        {
            SortItem** items = self->data;
            if (compare(&items[i], pivot) > 0)
                break;
            ++i;
        }
        if (i < j)
            SwapItems(&self->data[j], &self->data[i]);
    }
    SwapItems(&self->data[j], &self->data[low]);
    return j;
}
}   // namespace ns_ArrayPartitionRecursive_BGSSaveLoadGame

// @f4 0x140ce09b0
namespace ns_ArrayQuickSortRecursive_BGSSaveLoadGame {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_BGSSaveLoadGame(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_BGSSaveLoadGame(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_BGSSaveLoadGame(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_BGSSaveLoadGame(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BGSSaveLoadGame

// @f4 0x140ce0a60
namespace ns_BSTBTreePolicy_ClearEachImpl_BGSSaveLoadGame {
extern void BSTBTreePolicy_ClearNode_BGSSaveLoadGame(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BGSSaveLoadGame(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BGSSaveLoadGame(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x40);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BGSSaveLoadGame

// @f4 0x140ce0ac0
namespace ns_BSTBTreePolicy_ClearNode_BGSSaveLoadGame {
struct Node {
    uint8_t unk00[0x40];
    union {
        Node* children[5];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_ClearNode_BGSSaveLoadGame(Node*& nodeRef, void* scratch, bool releaseMem);
};

void Tree::BSTBTreePolicy_ClearNode_BGSSaveLoadGame(Node*& nodeRef, void* scratch, bool releaseMem) {
    Node* node = nodeRef;
    if (node != nullptr) {
        uint32_t n = node->count;
        if (n != 0) {
            Node** p = node->children;
            do {
                BSTBTreePolicy_ClearNode_BGSSaveLoadGame(*p, scratch, releaseMem);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_BGSSaveLoadGame(*p, scratch, releaseMem);
        }
        if (releaseMem) {
            BSTObjectArenaScrapAlloc_Deallocate(this, node);
            cap -= 4;
            nodeRef = nullptr;
            return;
        }
        node->next = freeList;
        node->count = 0;
        freeList = node;
        nodeRef = nullptr;
        return;
    }
    nodeRef = nullptr;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BGSSaveLoadGame

// @f4 0x140ce0ba0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame

// @f4 0x140ce0c60
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_2 {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value[2];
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_2

// @f4 0x140ce0d20
namespace ns_BSTHashMapBase_ConditionalRemoveAt_u_int_ShouldRemoveFormFunctor {
// BSTHashMapBase_ConditionalRemoveAt_u_int_ShouldRemoveFormFunctor: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_3(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_ConditionalRemoveAt_u_int_ShouldRemoveFormFunctor(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_ConditionalRemoveAt_u_int_ShouldRemoveFormFunctor(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_3(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTHashMapBase_ConditionalRemoveAt_u_int_ShouldRemoveFormFunctor

// @f4 0x140ce0d80
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_3 {
// The change record of one form in a save game.
class BGSFormChanges {
public:
    uint32_t uiChangeFlags;
    void* pChangeData;
};

template <class Key, class Value>
class BSTScatterTableDefaultKVStorage {
public:
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
class BSTScatterTableEntry : public Storage<Key, Value> {
public:
    BSTScatterTableEntry* pNext;
};

template <class Key>
class BSTScatterTableDefaultHashPolicy {};

template <class Entry>
class BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          uint32_t MIN_SIZE>
class BSTScatterTableTraits {
public:
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::EntryType EntryType;

    template <class Functor>
    bool ConditionalRemoveAt(EntryType* apTable, uint32_t auiHashValue, const KeyType& arKey, Functor& arFunctor);

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    EntryType* pTerminator;
};

typedef BSTScatterTableEntry<uint32_t, BGSFormChanges, BSTScatterTableDefaultKVStorage> FormChangesEntry;
typedef BSTScatterTableKernel<
    BSTScatterTableTraits<uint32_t, BGSFormChanges, BSTScatterTableDefaultKVStorage,
                          BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<FormChangesEntry>, 8> >
    FormChangesKernel;

namespace {
// Selects the change records that no longer hold any data.
class ShouldRemoveFormFunctor {
public:
    bool operator()(const FormChangesEntry& arEntry) const { return arEntry.value.pChangeData == nullptr; }
};
}

// src: PC_PDB_2019 0x140ce0d80
// Removes the entry with the given key from its chain when the functor accepts it.
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(EntryType* apTable, uint32_t auiHashValue, const KeyType& arKey,
                                                        Functor& arFunctor) {
    bool bRemoved = false;
    if (apTable) {
        EntryType* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->pNext) {
            EntryType* pPrev = nullptr;
            do {
                if (pEntry->key == arKey) {
                    bRemoved = arFunctor(*pEntry);
                    if (bRemoved) {
                        EntryType* pNext = pEntry->pNext;
                        if (pNext == pTerminator) {
                            if (pPrev) {
                                pPrev->pNext = pTerminator;
                            }
                            pEntry->pNext = nullptr;
                        } else {
                            pEntry->pNext = nullptr;
                            memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
                            pNext->pNext = nullptr;
                        }
                        ++uiFree;
                        break;
                    }
                    pEntry = pTerminator;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (pEntry != pTerminator);
        }
    }
    return bRemoved;
}

template bool FormChangesKernel::ConditionalRemoveAt<ShouldRemoveFormFunctor>(FormChangesEntry* apTable,
                                                                             uint32_t auiHashValue,
                                                                             const uint32_t& arKey,
                                                                             ShouldRemoveFormFunctor& arFunctor);
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_3

// @f4 0x140ce0e50
namespace ns_BSTScatterTableBase_ConditionalRemoveAtImpl_u_int_ShouldRemoveFormFunctor {
// BSTScatterTableBase_ConditionalRemoveAtImpl_u_int_ShouldRemoveFormFunctor: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_3(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_ConditionalRemoveAtImpl_u_int_ShouldRemoveFormFunctor(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_ConditionalRemoveAtImpl_u_int_ShouldRemoveFormFunctor(const uint32_t& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_3(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveAtImpl_u_int_ShouldRemoveFormFunctor

// @f4 0x140ce0f90
namespace ns_BSTArray_ForEach_LoadReconstructedFormFunctor {
class Target {
public:
    virtual void slot0();
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10();
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30();
    virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40();
    virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s50();
    virtual void* slot198();
};

struct Member {
    Target* target;
    uint64_t extra;
};

struct MemberList {
    Member* data;
    uint64_t capacity;
    uint32_t size;
};

struct Context {
    void* owner;
    uint64_t value;
};

struct Registry;
extern Registry* pSaveLoadGame_2;
void TESObjectCELL_AddReference_TESObjectREFR_bool(void* owner, Target* target, uint32_t flags);
void BGSSaveLoadGame_LoadForm_TESForm_BGSLoadFormBuffer(Registry* registry, Target* target, uint64_t value);

struct Range {
    Range(MemberList* list)
    {
        end = 0;
        begin = 0;
        if (list->size) {
            begin = list->data;
            end = begin + list->size;
        }
    }
    Member* end;
    Member* begin;
};

uint32_t BSTArray_ForEach_LoadReconstructedFormFunctor(MemberList* list, Context* context)
{
    Range range(list);
    for (Member* it = range.begin; it != range.end; ++it) {
        if (context->owner) {
            if (it->target->slot198())
                TESObjectCELL_AddReference_TESObjectREFR_bool(context->owner, it->target, 0);
        }
        BGSSaveLoadGame_LoadForm_TESForm_BGSLoadFormBuffer(pSaveLoadGame_2, it->target, context->value);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_LoadReconstructedFormFunctor

// @f4 0x140ce1020
namespace ns_BGSConstructedForms_ForEach_LoadReconstructedFormFunctor {
class Actor {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void* GetCombatGroup();
};

struct ActorEntry {
    Actor* actor;
    uint64_t unk08;
};

// A BSTArray of actor entries.  src: modding community (BSTArray)
struct ActorEntryArray {
    ActorEntry* begin() const { return size == 0 ? 0 : data; }
    ActorEntry* end() const { return size == 0 ? 0 : data + size; }

    ActorEntry* data;
    uint64_t capacity;
    uint32_t size;
    uint32_t unk14;
};

struct CombatTarget;
struct CombatManager;
extern CombatManager* pSaveLoadGame_2;
void TESObjectCELL_AddReference_TESObjectREFR_bool(CombatTarget* target, Actor* actor, void* unused);
void BGSSaveLoadGame_LoadForm_TESForm_BGSLoadFormBuffer(CombatManager* manager, Actor* actor, void* data);

struct NotifyContext {
    CombatTarget* target;
    void* data;
};

struct CombatGroupLists {
    void BGSConstructedForms_ForEach_LoadReconstructedFormFunctor(NotifyContext* context);

    ActorEntryArray lists[4];
};

// Notifies the target and the combat manager about every member of the three lists.
void CombatGroupLists::BGSConstructedForms_ForEach_LoadReconstructedFormFunctor(NotifyContext* context) {
    for (uint32_t i = 0; i < 3; ++i) {
        ActorEntryArray& list = lists[i];
        for (ActorEntry* it = list.begin(), *last = list.end(); it != last; ++it) {
            if (context->target && it->actor->GetCombatGroup()) {
                TESObjectCELL_AddReference_TESObjectREFR_bool(context->target, it->actor, 0);
            }
            BGSSaveLoadGame_LoadForm_TESForm_BGSLoadFormBuffer(pSaveLoadGame_2, it->actor, context->data);
        }
    }
}
}   // namespace ns_BGSConstructedForms_ForEach_LoadReconstructedFormFunctor

// @f4 0x140ce1200
namespace ns_BSTScatterTableBase_ForEachImpl_GatherSaveFormsFunctor {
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
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// What changed on a form since the game began.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BGSFormChanges {
    BGSFormChanges(const BGSFormChanges& other) : changeFlags(other.changeFlags), data(other.data) {}

    uint32_t changeFlags;
    void* data;
};

// A hash table: form ids to their changes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormChangesTable {
public:
    struct Entry {
        uint32_t key;
        BGSFormChanges value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GatherSaveFormsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_GatherSaveFormsFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// An array of forms to save.  src: modding community (Buffout 4 PDB, name: BSTArray<SaveForm,BSScrapArrayAllocator>)
class SaveFormArray {
public:
    // BSTArray<`anonymous_namespace'::SaveForm,BSScrapArrayAllocator>::Add<uint,BGSFormChanges>  // src: modding community (Buffout 4 PDB)
    void BSTArray_SaveForm_BSScrapArrayAllocator_Add_unsigned_int_BGSFormChanges(uint32_t formID, BGSFormChanges changes);

    uint8_t data[0x18];
};

// Puts each changed form in the array of forms to save.  src: modding community (Buffout 4 PDB, name)
struct GatherSaveFormsFunctor {
    BSContainer::ForEachResult operator()(uint32_t& formID, BGSFormChanges& changes)
    {
        forms.BSTArray_SaveForm_BSScrapArrayAllocator_Add_unsigned_int_BGSFormChanges(formID, changes);
        return BSContainer::kContinue;
    }

    SaveFormArray forms;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FormChangesTable::BSTScatterTableBase_ForEachImpl_GatherSaveFormsFunctor<GatherSaveFormsFunctor>(GatherSaveFormsFunctor& functor)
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
}   // namespace ns_BSTScatterTableBase_ForEachImpl_GatherSaveFormsFunctor

// @f4 0x140ce12b0
namespace ns_BSTBTreePolicy_InsertEntry_BGSSaveLoadGame {
typedef __int64 Key;
typedef unsigned Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry &operator=(const TreeEntry &rhs) {
    key = rhs.key;
    value = rhs.value;
    return *this;
  }
  TreeEntry() : key(0), value(0) {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
  TreeEntry records[4];
  TreePage *children[5];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSSaveLoadGame(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode_BGSSaveLoadGame(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode_BGSSaveLoadGame(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight_BGSSaveLoadGame(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_BGSSaveLoadGame(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = BSTBTreePolicy_InsertEntry_BGSSaveLoadGame(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 4) {
    BSTBTreePolicy_ShiftRight_BGSSaveLoadGame(page, last, count);
    putEntry(page, last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode_BGSSaveLoadGame(tree);
    if (last < 2) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSSaveLoadGame(&promoted, page, 1);
      unsigned move = 1 - last;
      if (move) {
        size_t bytes = move * sizeof(TreeEntry);
        memmove_s(page->records + last + 1, bytes, page->records + last, bytes);
        bytes = move * sizeof(TreePage *);
        memmove_s(page->children + 2 + last, bytes, page->children + 1 + last,
                  bytes);
      }
      putEntry(page, last, next);
      memcpy_s(right->records, 2 * sizeof(TreeEntry), page->records + 2,
               2 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 2 * sizeof(TreePage *), page->children + 3,
               2 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 2;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSSaveLoadGame(&promoted, page, 2);
        BSTBTreePolicy_MoveToNode_BGSSaveLoadGame(right, 0, page, 3, distance - 1);
        putEntry(right, distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 2)
        BSTBTreePolicy_MoveToNode_BGSSaveLoadGame(right, index, page, 2 + index, 2 - index);
    }
    page->count = 2;
    right->count = 2;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSSaveLoadGame

// @f4 0x140ce15e0
namespace ns_BSTBTreePolicy_InsertEntry_BGSSaveLoadGame_2 {
struct BSTObjectArenaScrapAlloc {
    void* arena;
};
namespace {
struct ExpiredCellMapEntry {
    __int64 key;
    int value;
    ExpiredCellMapEntry() : key(0), value(0) {}
    ExpiredCellMapEntry& operator=(const ExpiredCellMapEntry& rhs) {
        key = rhs.key;
        value = rhs.value;
        return *this;
    }
};
}

extern bool BSTBTreePolicy_InsertEntry_BGSSaveLoadGame(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, __int64 const &arKey, int const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<__int64, int, ExpiredCellMapEntry,
                       BSTObjectArenaScrapAlloc, 128, false> ExpiredCellTree;
template <>
class BSTBTreePolicy<__int64, int, ExpiredCellMapEntry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef ExpiredCellMapEntry Entry;
    struct Node {
        Entry keys[4];
        Node *children[5];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const __int64 &arKey, const int &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x140ce15e0
bool ExpiredCellTree::InsertEntry(Node *&arpNode, const __int64 &arKey, const int &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = BSTBTreePolicy_InsertEntry_BGSSaveLoadGame(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaScrapAlloc_Allocate(this, 128));
            uiAllocatedSize += 4;
        }
        root->size = 1;
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSSaveLoadGame_2

// @f4 0x140ce16d0
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSSaveLoadGame {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_BGSSaveLoadGame_2(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode {
    char pad_a[0x40];
    PoolNode *next;
    char pad_b[0x20];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode *slot;
    PoolNode *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch(SlotPool *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->node_count += 0x4;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_BGSSaveLoadGame_2(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSSaveLoadGame

// @f4 0x140ce1770
namespace ns_BSTScatterTableBase_KillTable_BGSSaveLoadGame {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_BGSSaveLoadGame(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_BGSSaveLoadGame(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSaveLoadGame

// @f4 0x140ce1830
namespace ns_BSTScatterTableBase_KillTable_BGSSaveLoadGameUtil_InitPackageLocationsFunctor_bool {
// src: PC_PDB_2019 0x140ce1830
// BSTScatterTableBase<...>::KillTable<BGSSaveLoadGameUtil::InitPackageLocationsFunctor>

extern "C" {
    void BGSSaveLoadGameUtil_InitPackageLocationsFunctor_operator_call(void* functor, unsigned int key, unsigned int* handle);
    void MemoryManager_Deallocate(void* manager, void* block, bool release);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

typedef struct
{
    unsigned int key;      // +0
    unsigned int value;    // +4
    void* next;            // +8
} Entry;

typedef struct
{
    unsigned char pad0[4]; // +0
    unsigned int count;    // +4
    unsigned int field8;   // +8
    unsigned int fieldC;   // +c
    unsigned char pad1[0x10]; // +0x10 .. +0x1f
    Entry* pTable;         // +0x20
    unsigned char pad2[8]; // +0x28 .. +0x2f
} Table;

void BSTScatterTableBase_KillTable_BGSSaveLoadGameUtil_InitPackageLocationsFunctor_bool(Table* self, void* functor, bool freeMemory)
{
    Entry* entries = self->pTable;
    unsigned int z = 0;
    void* f = functor;
    Table* s = self;
    if (entries)
    {
        unsigned int remaining = s->count;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entries->next != (void*)z)
                {
                    unsigned int h = entries->value;
                    BGSSaveLoadGameUtil_InitPackageLocationsFunctor_operator_call(f, entries->key, &h);
                    entries->next = (void*)z;
                }
                ++entries;
            } while (remaining);
        }
        if (freeMemory)
        {
            Entry* tbl = s->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, tbl, false);
            s->count = z;
            s->pTable = (Entry*)z;
        }
    }
    else
    {
        s->count = z;
    }
    unsigned int c = s->count;
    s->field8 = c;
    s->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSaveLoadGameUtil_InitPackageLocationsFunctor_bool

// @f4 0x140ce1900
namespace ns_QuickSort_BGSSaveLoadGame {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_BGSSaveLoadGame(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BGSSaveLoadGame(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_BGSSaveLoadGame(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_BGSSaveLoadGame(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_BGSSaveLoadGame(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_BGSSaveLoadGame(list, context, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_BGSSaveLoadGame

// @f4 0x140ce1a00
namespace ns_BSTBTreePolicy_Search_BGSSaveLoadGame {
// addr: 0x140ce1a00
// src: reasoned; PC_PDB_2019 0x140ce1a00 (BSTBTreePolicy Search with ExtractValueFunctor, params apNode arKey arFunctor)

// One stored entry of the expired cell map: the key and its value.
struct ExpiredCellEntry
{
    __int64 key;
    int value;
};

// Node of the b-tree: up to 4 entries and 5 child pointers, the entry count at the end.
struct ExpiredCellNode
{
    ExpiredCellEntry entries[4];
    ExpiredCellNode * children[5];
    unsigned int count;
};

// Functor that copies the value of the found entry out to the caller.
struct ExtractValueFunctor_140ce1a00
{
    int * pValue;
};

// Descends the tree from apNode binary searching each level for arKey; on an
// equal key the entry value is written through the functor and true returned.
bool BSTBTreePolicy_Search_BGSSaveLoadGame(ExpiredCellNode * apNode, const __int64 & arKey, ExtractValueFunctor_140ce1a00 & arFunctor)
{
    ExpiredCellNode * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->count;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            __int64 key = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (key <= pNode->entries[uiMid].key)
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->entries[uiHigh].key == key)
            {
                *arFunctor.pValue = pNode->entries[uiHigh].value;
                bResult = true;
                break;
            }
        }
        pNode = pNode->children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace ns_BSTBTreePolicy_Search_BGSSaveLoadGame

// @f4 0x140ce1c10
namespace ns_BSTBTreePolicy_SetAtImpl_BGSSaveLoadGame {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BGSSaveLoadGame(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_BGSSaveLoadGame(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_BGSSaveLoadGame(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BGSSaveLoadGame

// @f4 0x140ce1c30
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSaveLoadGame {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSSaveLoadGame(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSSaveLoadGame(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSSaveLoadGame(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSSaveLoadGame(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSSaveLoadGame(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSaveLoadGame

// @f4 0x140ce1cd0
namespace ns_BSScrapArray_BSTTuple_unsigned_int_unsigned_int_ctor_u_int {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<uint,uint>>: a BSTArray<BSTTuple<uint,uint>, BSScrapArrayAllocator>.
class BSTTupleUintUintScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleUintUintScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleUintUintScrapArray* BSTTupleUintUintScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSTTuple<uint,uint>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_unsigned_int_unsigned_int_ctor_u_int

// @f4 0x140ce1d40
namespace ns_BSScrapArray_SaveForm_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::SaveForm>: a BSTArray<`anonymous_namespace'::SaveForm, BSScrapArrayAllocator>.
class Anonymous_namespace_SaveFormScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_SaveFormScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_SaveFormScrapArray* Anonymous_namespace_SaveFormScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(`anonymous_namespace'::SaveForm) */);
    return this;
}
}   // namespace ns_BSScrapArray_SaveForm_ctor

// @f4 0x140ce1db0
namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_ctor

// @f4 0x140ce1dd0
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_ctor_u_int {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_ctor_u_int(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_ctor_u_int

// @f4 0x140ce1e40
namespace ns_BSTArray_SaveForm_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::SaveForm, BSScrapArrayAllocator>
class Anonymous_namespace_SaveFormScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_SaveFormScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_SaveFormScrapBSTArray* Anonymous_namespace_SaveFormScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(`anonymous_namespace'::SaveForm) */);
    return this;
}
}   // namespace ns_BSTArray_SaveForm_BSScrapArrayAllocator_ctor

// @f4 0x140ce1ec0
namespace ns_BSTBTree_ctor_BGSSaveLoadGame {
struct Result
{
    uint8_t unknown000[0x40];
    void* unknown040;
    uint8_t unknown048[0x20];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor_BGSSaveLoadGame(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 4;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown040 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTree_ctor_BGSSaveLoadGame

// @f4 0x140ce1f10
namespace ns_BSTBTreePolicy_ctor_BGSSaveLoadGame {
struct Result
{
    uint8_t unknown000[0x40];
    void* unknown040;
    uint8_t unknown048[0x20];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor_BGSSaveLoadGame(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 4;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown040 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTreePolicy_ctor_BGSSaveLoadGame

// @f4 0x140ce1fc0
namespace ns_BSTHashMapBase_ctor_BGSSaveLoadGame {
struct Result
{
    uint8_t unknown000[0x40];
    void* unknown040;
    uint8_t unknown048[0x20];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTHashMapBase_ctor_BGSSaveLoadGame(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 4;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown040 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSSaveLoadGame

// @f4 0x140ce3000
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_Clear

// @f4 0x140ce3030
namespace ns_BSTArray_SaveForm_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_SaveForm_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_SaveForm_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_SaveForm_BSScrapArrayAllocator_Clear

// @f4 0x140ce3060
namespace ns_BSTBTreePolicy_ClearImpl_BGSSaveLoadGame {
extern void BSTBTreePolicy_ClearNode_BGSSaveLoadGame(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BGSSaveLoadGame(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BGSSaveLoadGame(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x40);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BGSSaveLoadGame

// @f4 0x140ce30e0
namespace ns_BGSLoadFormData_CreateDataCopy {
struct Object;
struct BGSLoadFormData;

struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
};

struct BGSLoadFormData
{
    Object* CreateDataCopy();

    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
};

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
Object* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);  // MemoryManager::Allocate (src: f4decomp symbol map)
void MemoryManager_UpdateInitState(uint8_t*, uint32_t*);

// src: PDB 1.10.155 (function name, class names)
Object* BGSLoadFormData::CreateDataCopy()
{
    Object* object;

    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    object = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
    if (object != NULL)
    {
        object->unknown000 = this->unknown000;
        object->unknown008 = this->unknown008;
        object->unknown010 = this->unknown010;
        object->unknown018 = this->unknown018;
        object->unknown020 = this->unknown020;
        return object;
    }
    return NULL;
}
}   // namespace ns_BGSLoadFormData_CreateDataCopy

// @f4 0x140ce3160
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadGame {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadGame(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadGame

// @f4 0x140ce31a0
namespace ns_BSTBTreePolicy_DeleteNode_BGSSaveLoadGame {
struct Item {
    char pad00[0x40];
    Item* next;  // 40
    char pad48[0x20];
    uint32_t state;        // 68
};
struct Pool {
    char pad00[0xc];
    int32_t used;              // 0C
    char pad10[8];
    Item* free;      // 18
};
void BSTObjectArenaScrapAlloc_Deallocate(Pool* pool, Item* item);

// Returns the item: released through BSTObjectArenaScrapAlloc_Deallocate when discarding, else pushed on the free list.
void BSTBTreePolicy_DeleteNode_BGSSaveLoadGame(Pool* pool, Item* item, bool discard)
{
    if (discard) {
        BSTObjectArenaScrapAlloc_Deallocate(pool, item);
        pool->used -= 4;
        return;
    }
    Item* head = pool->free;
    item->state = 0;
    item->next = head;
    pool->free = item;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BGSSaveLoadGame

// @f4 0x140ce3380
namespace ns_BSTBTreePolicy_GetAtImpl_int64_int {
struct Entry
{
	__int64 key;
	int value;
};

struct Node
{
	Entry entries[4];
	Node* children[5];
	unsigned int count;
};

struct ExtractValueFunctor
{
	int* pValue;

	void operator()(const Entry& e) { *pValue = e.value; }
};

// src: PC_PDB_2019 0x140ce3380
class ExpiredCellTree
{
public:
	static bool Search(const Node* apNode, const __int64& arKey, ExtractValueFunctor& arFunctor)
	{
		bool bFound = false;
		do
		{
			unsigned int count = apNode->count;
			unsigned int lo = 0;
			unsigned int hi = count;
			if (count != 0)
			{
				__int64 key = arKey;
				do
				{
					unsigned int mid = (lo + hi) >> 1;
					if (key <= apNode->entries[mid].key)
						hi = mid;
					else
						lo = mid + 1;
				} while (lo < hi);
				if (hi < count && apNode->entries[hi].key == key)
				{
					bFound = true;
					arFunctor(apNode->entries[hi]);
					break;
				}
			}
			apNode = apNode->children[hi];
		} while (apNode);
		return bFound;
	}

	bool BSTBTreePolicy_GetAtImpl_int64_int(const __int64& arKey, int& arValue) const;

	void* unk00;
	unsigned int unk08;
	unsigned int unk0C;
	Node* root;
};

bool ExpiredCellTree::BSTBTreePolicy_GetAtImpl_int64_int(const __int64& arKey, int& arValue) const
{
	ExtractValueFunctor functor = { &arValue };
	bool bFound = false;
	if (root)
		bFound = Search(root, arKey, functor);
	return bFound;
}
}   // namespace ns_BSTBTreePolicy_GetAtImpl_int64_int

// @f4 0x140ce35d0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadGame {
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
HashEntry* BSTScatterTableKernel_GetNewEntry_BGSSaveLoadGame(HashTable* table, HashEntry* entries)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadGame

// @f4 0x140ce3620
namespace ns_BSTScatterTableKernel_GetOccupied_BGSSaveLoadGame {
// A 32-byte element; +0x18 is an optional pointer.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x18];
    void* m_field18;  // +0x18
};

// Returns the first element in [begin, end) whose +0x18 pointer is null, or
// end when none is.  src: reasoned name
Element* FindEmptyElement(Element* begin, Element* end)
{
    for (;;) {
        bool stop = begin >= end || begin->m_field18 != NULL;
        if (stop)
            break;
        ++begin;
    }
    return begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSSaveLoadGame

// @f4 0x140ce3640
namespace ns_BGSSaveLoadFile_GetSaveFileName {
// Identity accessor: hands the object pointer back unchanged.
void* BGSSaveLoadFile_GetSaveFileName(void* object)
{
    return object;
}
}   // namespace ns_BGSSaveLoadFile_GetSaveFileName

// @f4 0x140ce3650
namespace ns_BGSLoadFormData_GetSkipForm {
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    bool flag : 1;
};
bool BGSLoadFormData_GetSkipForm(const Record* record)
{
    return record->flag;
}
}   // namespace ns_BGSLoadFormData_GetSkipForm

// @f4 0x140ce3660
namespace ns_TESFileCollection_GetSmallFile {
// TESFileCollection_GetSmallFile: entry a_index of the pointer array at +0x18, or null when a_index is not below the count at +0x28.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void**   data;  // 18
    uint32_t capacity;  // 20
    uint32_t unk24;  // 24
    uint32_t count;  // 28

    void* TESFileCollection_GetSmallFile(uint32_t a_index);
};

void* Object::TESFileCollection_GetSmallFile(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace ns_TESFileCollection_GetSmallFile

// @f4 0x140ce3680
namespace ns_BGSUnloadedFormBuffer_GetVersion {
// The record an entry points to: its second byte is read.
struct EntryData
{
	unsigned char m_kind;   // 00
	unsigned char m_value;  // 01
};

// An entry holding a pointer to its data at +0.
struct DataEntry
{
	EntryData* m_data;  // 00

	unsigned char BGSUnloadedFormBuffer_GetVersion() const;
};

// Returns the second byte of the entry's data.
unsigned char DataEntry::BGSUnloadedFormBuffer_GetVersion() const
{
	return m_data->m_value;
}
}   // namespace ns_BGSUnloadedFormBuffer_GetVersion

// @f4 0x140ce3690
namespace ns_BSTScatterTableKernel_HashToEntry_BGSSaveLoadGame {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSSaveLoadGame(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSSaveLoadGame

// @f4 0x140ce36b0
namespace ns_BSTScatterTableKernel_HashToIndex_BGSSaveLoadGame {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSSaveLoadGame(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSSaveLoadGame

// @f4 0x140ce36c0
namespace ns_BGSSaveLoadGlobalData_InitInitialGlobalData {
void BGSSaveLoadGlobalData_InitGlobalDataRange(int, int);

void BGSSaveLoadGlobalData_InitInitialGlobalData()
{
    BGSSaveLoadGlobalData_InitGlobalDataRange(0, 0xc);
}
}   // namespace ns_BGSSaveLoadGlobalData_InitInitialGlobalData

// @f4 0x140ce36d0
namespace ns_BGSSaveLoadGlobalData_InitStandardGlobalData {
void BGSSaveLoadGlobalData_InitGlobalDataRange(uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadGlobalData_InitStandardGlobalData()
{
    uint32_t value1 = 0x76 - 0x12;
    BGSSaveLoadGlobalData_InitGlobalDataRange(value1, 0x76);
}
}   // namespace ns_BGSSaveLoadGlobalData_InitStandardGlobalData

// @f4 0x140ce36e0
namespace ns_BSTArray_InitialReserve_BGSSaveLoadGame {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BGSSaveLoadGame(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BGSSaveLoadGame(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BGSSaveLoadGame

// @f4 0x140ce3720
namespace ns_BSTArray_SaveForm_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_SaveForm_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_SaveForm_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_SaveForm_BSScrapArrayAllocator_InitialReserve

// @f4 0x140ce3780
namespace ns_BSTBTreePolicy_MoveToNode_BGSSaveLoadGame {
// BSTBTreePolicy_MoveToNode_BGSSaveLoadGame: copies a run of entries from another set into this one: the 16-byte parts (from +0) and the 8-byte
// parts (from +0x48) of the given count, starting at the given positions on each side. The set and its parts are
// private stand-ins in own words (four entries per part array, as the offsets give).

struct WidePart
{
    uint8_t unknown000[0x10];
};

struct NarrowPart
{
    uint8_t unknown000[0x8];
};

struct EntrySet
{
    void BSTBTreePolicy_MoveToNode_BGSSaveLoadGame(uint32_t index, const EntrySet& source, uint32_t sourceIndex, uint32_t count);

    WidePart wide[4];
    uint8_t unknown040[0x8];
    NarrowPart narrow[4];
};

void EntrySet::BSTBTreePolicy_MoveToNode_BGSSaveLoadGame(uint32_t index, const EntrySet& source, uint32_t sourceIndex, uint32_t count)
{
    if (count)
    {
        memcpy_s(&wide[index], count * sizeof(WidePart), &source.wide[sourceIndex], count * sizeof(WidePart));
        memcpy_s(&narrow[index], count * sizeof(NarrowPart), &source.narrow[sourceIndex], count * sizeof(NarrowPart));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BGSSaveLoadGame

// @f4 0x140ce3820
namespace ns_BSTBTreePolicy_NewNode_BGSSaveLoadGame {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BGSSaveLoadGame(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x40);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 4;
    }
    *reinterpret_cast<void**>(node + 0x40) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BGSSaveLoadGame

// @f4 0x140ce3870
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5

// @f4 0x140ce3880
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSSaveLoadGame {
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BGSSaveLoadGame(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSSaveLoadGame

// @f4 0x140ce3890
namespace ns_BSTScatterTableEntry_QKey_BGSSaveLoadGame {
struct UnkObject;

// Returns the object it was given (identity accessor).
UnkObject* BSTScatterTableEntry_QKey_BGSSaveLoadGame(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSSaveLoadGame

// @f4 0x140ce38a0
namespace ns_ExpiredCellMapEntry_QKey {
struct UnkObject
{
    void* unk00;
};

// Returns the first stored pointer.
void* ExpiredCellMapEntry_QKey(UnkObject* self)
{
    return self->unk00;
}
}   // namespace ns_ExpiredCellMapEntry_QKey

// @f4 0x140ce38b0
namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_BGSSaveLoadGame {
struct Object
{
    void* BSTBTreePolicy_Node_QLeftEntryNode_BGSSaveLoadGame(uint32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QLeftEntryNode_BGSSaveLoadGame(uint32_t index) const
{
    return items[index];
}
}   // namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_BGSSaveLoadGame

// @f4 0x140ce38c0
namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BGSSaveLoadGame {
struct Object
{
    void* BSTBTreePolicy_Node_QRightEntryNode_BGSSaveLoadGame(uint32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QRightEntryNode_BGSSaveLoadGame(uint32_t index) const
{
    return items[index + 1];
}
}   // namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BGSSaveLoadGame

// @f4 0x140ce38d0
namespace ns_BSTHashMapBase_QSize_BGSSaveLoadGame {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSSaveLoadGame(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSSaveLoadGame

// @f4 0x140ce38e0
namespace ns_BSTScatterTableBase_QSizeImpl_BGSSaveLoadGame {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSSaveLoadGame(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSSaveLoadGame

// @f4 0x140ce38f0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadGame {
extern char BSTScatterTableKernel_deadbeef_219;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadGame() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadGame() const
{
    return &BSTScatterTableKernel_deadbeef_219;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadGame

// @f4 0x140ce3900
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSSaveLoadGame {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSSaveLoadGame(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSSaveLoadGame

// @f4 0x140ce3910
namespace ns_BSTScatterTableEntry_QValue_BGSSaveLoadGame {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_BGSSaveLoadGame(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSSaveLoadGame

// @f4 0x140ce3920
namespace ns_ExpiredCellMapEntry_QValue {
struct UnkObject
{
    __int64 unk00;
    int unk08;
};

// Returns the 32-bit value stored at offset 8.
int ExpiredCellMapEntry_QValue(UnkObject* self)
{
    return self->unk08;
}
}   // namespace ns_ExpiredCellMapEntry_QValue

// @f4 0x140ce3930
namespace ns_BSTScatterTableBase_Rehash_BGSSaveLoadGame {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSSaveLoadGame
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_BGSSaveLoadGame* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSSaveLoadGame
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSSaveLoadGame* entries;
};

void BSTScatterTableKernel_SetAt_BGSSaveLoadGame_2(Table_BSTScatterTableBase_Rehash_BGSSaveLoadGame* table, Entry_BSTScatterTableBase_Rehash_BGSSaveLoadGame* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSSaveLoadGame* source);

void BSTScatterTableBase_Rehash_BGSSaveLoadGame(Table_BSTScatterTableBase_Rehash_BGSSaveLoadGame* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSSaveLoadGame* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSSaveLoadGame* entries = (Entry_BSTScatterTableBase_Rehash_BGSSaveLoadGame*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSSaveLoadGame), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_BGSSaveLoadGame* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BGSSaveLoadGame_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSaveLoadGame

// @f4 0x140ce3a40
namespace ns_BSTHashMapBase_Remove_BGSSaveLoadGame {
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
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BGSSaveLoadGame(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSSaveLoadGame

// @f4 0x140ce3a90
namespace ns_BSTHashMapBase_Remove_BGSSaveLoadGame_2 {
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
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_2(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BGSSaveLoadGame_2(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_2(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSSaveLoadGame_2

// @f4 0x140ce3ae0
namespace ns_BSTScatterTableKernel_Remove_BGSSaveLoadGame {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BGSSaveLoadGame(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSSaveLoadGame

// @f4 0x140ce3b00
namespace ns_BSTScatterTableKernel_Remove_BGSSaveLoadGame_2 {
// src: PDB 1.10.155 - BSTScatterTableKernel<...>::AlwaysMatchFunctor: stateless
// predicate that matches any key.
struct AlwaysMatchFunctor  // src: PDB 1.10.155
{
};

// src: PDB 1.10.155 - BSTScatterTableKernel<...>::ConditionalRemoveAt, invoked with the
// always-matching predicate.
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_2(void *apThis, void *apTable, unsigned int auiHashValue,
    const unsigned int *aKey, const AlwaysMatchFunctor *apFunctor);

// src: PDB 1.10.155 - BSTScatterTableKernel<...>::Remove: erases the entry for aKey.
bool BSTScatterTableKernel_Remove_BGSSaveLoadGame_2(void *apThis, void *apTable, unsigned int auiHashValue,
    const unsigned int *aKey)
{
    AlwaysMatchFunctor matcher;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_2(apThis, apTable, auiHashValue, aKey, &matcher);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSSaveLoadGame_2

// @f4 0x140ce3b20
namespace ns_BSTScatterTableBase_RemoveImpl_BGSSaveLoadGame {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BGSSaveLoadGame(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSSaveLoadGame

// @f4 0x140ce3b70
namespace ns_BSTScatterTableBase_RemoveImpl_BGSSaveLoadGame_2 {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_2(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BGSSaveLoadGame_2(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_2(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSSaveLoadGame_2

// @f4 0x140ce3cb0
namespace ns_BGSSaveLoadReferencesMap_RemoveReference_u_int_u_int {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj {
    uint8_t unk00[0x30];
    uint8_t sub30[0x60];
    BSSpinLock lock;
};

extern "C" void BGSCellNumericIDArrayMap_RemoveReference(void* sub, uint32_t a, uint32_t b);

void BGSSaveLoadReferencesMap_RemoveReference_u_int_u_int(Obj* self, uint32_t a, uint32_t b) {
    LockGuard guard(&self->lock);
    BGSCellNumericIDArrayMap_RemoveReference(self->sub30, a, b);
}
}   // namespace ns_BGSSaveLoadReferencesMap_RemoveReference_u_int_u_int

// @f4 0x140ce3d60
namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_BGSLoadFormData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140ce3dd0
namespace ns_BSTScatterTableKernel_SetAt_BGSSaveLoadGame_2 {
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
bool BSTScatterTableKernel_SetAt_BGSSaveLoadGame_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSaveLoadGame_2

// @f4 0x140ce3f60
namespace ns_BSTBTreePolicy_SetAtImpl_int64_int {
// BSTBTreePolicy<__int64,int,ExpiredCellMapEntry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl  // src: PDB 1.10.155
struct ExpiredCellMapEntry
{
    __int64 iKey;
    int iValue;
    int pad;
};

struct TreeNode
{
    ExpiredCellMapEntry Entries[4];
    TreeNode* pNodes[5];
    unsigned int uiUsedEntries;
};

struct TreePolicy
{
    char allocatorBase[8];
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    TreeNode* pRoot;
    TreeNode* pAvailNodes;
};

struct NoOpFunctor
{
};

struct EntryAccum
{
    ExpiredCellMapEntry Entry;
    TreeNode* pNode;
};

struct PreviousValueDetect
{
    NoOpFunctor* rHandler;
    unsigned int uiUniqueKey;
};

TreeNode* BSTObjectArenaScrapAlloc_Allocate(TreePolicy* allocator, unsigned int size);
bool BSTBTreePolicy_InsertEntry_BGSSaveLoadGame(TreePolicy* p, TreeNode* pRoot, unsigned int* uiHeightModified,
                   EntryAccum* pAccum, const __int64* arKey, const int* arValue,
                   PreviousValueDetect* pPreviousValue, bool bAllowReplace);

bool BSTBTreePolicy_SetAtImpl_int64_int(TreePolicy* p, const __int64* arKey, const int* arValue)
{
    TreeNode* pAvailNodes;
    TreeNode* pRoot;
    NoOpFunctor functor;
    PreviousValueDetect previousValue;
    EntryAccum accum;
    unsigned int uiHeightModified;
    bool bResult;

    if (p->pRoot == nullptr)
    {
        pAvailNodes = p->pAvailNodes;
        if (pAvailNodes != nullptr)
        {
            p->pAvailNodes = pAvailNodes->pNodes[0];
        }
        else
        {
            pAvailNodes = BSTObjectArenaScrapAlloc_Allocate(p, 0x80);
            p->uiAllocatedSize += 4;
        }
        pAvailNodes->uiUsedEntries = 0;
        p->pRoot = pAvailNodes;
        pAvailNodes->pNodes[0] = nullptr;
    }

    pRoot = p->pRoot;
    previousValue.rHandler = &functor;
    accum.Entry.iKey = 0;
    accum.Entry.iValue = 0;
    accum.pNode = nullptr;
    uiHeightModified = 0;
    previousValue.uiUniqueKey = 1;

    bResult = BSTBTreePolicy_InsertEntry_BGSSaveLoadGame(p, pRoot, &uiHeightModified, &accum, arKey, arValue,
                            &previousValue, false);

    if (uiHeightModified != 0)
    {
        TreeNode* pNewRoot = p->pAvailNodes;
        if (pNewRoot != nullptr)
        {
            p->pAvailNodes = pNewRoot->pNodes[0];
        }
        else
        {
            pNewRoot = BSTObjectArenaScrapAlloc_Allocate(p, 0x80);
            p->uiAllocatedSize += 4;
        }
        pNewRoot->uiUsedEntries = 1;
        pNewRoot->pNodes[0] = pRoot;
        pNewRoot->Entries[0].iKey = accum.Entry.iKey;
        pNewRoot->Entries[0].iValue = accum.Entry.iValue;
        pNewRoot->pNodes[1] = accum.pNode;
        p->pRoot = pNewRoot;
    }

    p->uiActiveEntry += previousValue.uiUniqueKey;
    return bResult;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_int64_int

// @f4 0x140ce4090
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSaveLoadGame(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSSaveLoadGame(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSSaveLoadGame(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSSaveLoadGame(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5

// @f4 0x140ce4310
namespace ns_BSTBTreePolicy_ShiftRight_BGSSaveLoadGame {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSTBTreePolicy_ShiftRight_BGSSaveLoadGame(uint8_t* self, uint32_t edx, uint32_t r8d)
{
    uint32_t count = r8d - edx;
    if (count == 0) {
        return;
    }
    uint32_t eax = edx;
    uint32_t r8d2 = eax;
    uint64_t rdx = static_cast<uint64_t>(count) << 4;
    uint64_t r8 = (static_cast<uint64_t>(r8d2) << 4) + reinterpret_cast<uint64_t>(self);
    memmove_s(reinterpret_cast<void*>(r8 + 0x10), static_cast<size_t>(rdx), reinterpret_cast<const void*>(r8), static_cast<size_t>(rdx));
    uint64_t rdx2 = static_cast<uint64_t>(count) * 8;
    uint64_t r8b = reinterpret_cast<uint64_t>(self) + 0x48 + static_cast<uint64_t>(eax) * 8;
    uint64_t rbx = static_cast<uint64_t>(eax) + 0xa;
    memmove_s(reinterpret_cast<void*>(reinterpret_cast<uint64_t>(self) + rbx * 8), static_cast<size_t>(rdx2), reinterpret_cast<const void*>(r8b), static_cast<size_t>(rdx2));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BGSSaveLoadGame

// @f4 0x142a9c360
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGame {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGame();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGame() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGame);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGame

// @f4 0x142a9c390
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadGame {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadGame()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadGame

// @f4 0x142a9c3a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame

// @f4 0x142a9c3b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_2

// @f4 0x142a9c3c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_3

// @f4 0x142a9c3d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_4

// @f4 0x142a9c3e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_5

// @f4 0x142a9c3f0
namespace ns_init_DEG_15_BGSSaveLoadGame {
extern float DEG_1_BGSSaveLoadGame;
extern float real_41700000;
extern float DEG_15_BGSSaveLoadGame;

void init_DEG_15_BGSSaveLoadGame()
{
	DEG_15_BGSSaveLoadGame = real_41700000 * DEG_1_BGSSaveLoadGame;
}
}   // namespace ns_init_DEG_15_BGSSaveLoadGame

// @f4 0x142a9c410
namespace ns_init_DEG_1_BGSSaveLoadGame {
extern float DEG_TO_RAD_BGSSaveLoadGame;
extern float DEG_1_BGSSaveLoadGame;

void init_DEG_1_BGSSaveLoadGame()
{
    DEG_1_BGSSaveLoadGame = DEG_TO_RAD_BGSSaveLoadGame;
}
}   // namespace ns_init_DEG_1_BGSSaveLoadGame

// @f4 0x142a9c430
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadGame {
extern unsigned char EmptyIdentifierSC_BGSSaveLoadGame[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadGame()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSSaveLoadGame, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadGame

// @f4 0x142a9c440
namespace ns_init_SaveLoadInitFormsLock {
void atexit_SaveLoadInitFormsLock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_SaveLoadInitFormsLock()
{
    atexit_atonexit(atexit_SaveLoadInitFormsLock);
}
}   // namespace ns_init_SaveLoadInitFormsLock

// @f4 0x142a9c450
namespace ns_init_UnknownGameVersionC {
class BSFixedString;

extern BSFixedString UnknownGameVersionC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_UnknownGameVersionC();
extern int atexit_atonexit(void (*cleanup)());

void init_UnknownGameVersionC()
{
    BSFixedString_ctor_char(&UnknownGameVersionC, "<Unknown>");
    atexit_atonexit(atexit_UnknownGameVersionC);
}
}   // namespace ns_init_UnknownGameVersionC

// @f4 0x142a9c480
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadGame {
extern float fHk2BSScaleSC_BGSSaveLoadGame;
extern float fBS2HkScaleSC_BGSSaveLoadGame;

float init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadGame()
{
    fBS2HkScaleSC_BGSSaveLoadGame = 1.0f / fHk2BSScaleSC_BGSSaveLoadGame;
    return 1.0f / fHk2BSScaleSC_BGSSaveLoadGame;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadGame

// @f4 0x142a9c4a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadGame {
extern float DEG_15_BGSSaveLoadGame;
extern float fMaxAngleToConsiderForwardC_BGSSaveLoadGame;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadGame()
{
    fMaxAngleToConsiderForwardC_BGSSaveLoadGame = DEG_15_BGSSaveLoadGame;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadGame

// @f4 0x142a9c4c0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadGame {
extern float DEG_1_BGSSaveLoadGame;
extern float fSmallAngleS_BGSSaveLoadGame;

void init_Movement_Constants_fSmallAngleS_BGSSaveLoadGame()
{
    fSmallAngleS_BGSSaveLoadGame = DEG_1_BGSSaveLoadGame;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadGame

// @f4 0x142a9c4e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadGame {
extern float DEG_1_BGSSaveLoadGame;
extern float fSmallAngleSpeedS_BGSSaveLoadGame;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadGame()
{
    fSmallAngleSpeedS_BGSSaveLoadGame = DEG_1_BGSSaveLoadGame;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadGame

// @f4 0x142a9c500
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadGame {
extern float fBS2HkScaleSC_BGSSaveLoadGame;
extern float vBS2HkScaleSC_BGSSaveLoadGame;
extern float vBS2HkScaleSC_m128_f32_1_BGSSaveLoadGame;
extern float vBS2HkScaleSC_m128_f32_2_BGSSaveLoadGame;

void init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadGame()
{
	vBS2HkScaleSC_BGSSaveLoadGame = fBS2HkScaleSC_BGSSaveLoadGame;
	vBS2HkScaleSC_m128_f32_1_BGSSaveLoadGame = fBS2HkScaleSC_BGSSaveLoadGame;
	vBS2HkScaleSC_m128_f32_2_BGSSaveLoadGame = fBS2HkScaleSC_BGSSaveLoadGame;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadGame

// @f4 0x142a9c530
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadGame {
extern float fHk2BSScaleSC_BGSSaveLoadGame;
extern float vHk2BSScaleSC_BGSSaveLoadGame;
extern float vHk2BSScaleSC_m128_f32_1_BGSSaveLoadGame;
extern float vHk2BSScaleSC_m128_f32_2_BGSSaveLoadGame;

void init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadGame()
{
	vHk2BSScaleSC_BGSSaveLoadGame = fHk2BSScaleSC_BGSSaveLoadGame;
	vHk2BSScaleSC_m128_f32_1_BGSSaveLoadGame = fHk2BSScaleSC_BGSSaveLoadGame;
	vHk2BSScaleSC_m128_f32_2_BGSSaveLoadGame = fHk2BSScaleSC_BGSSaveLoadGame;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadGame

// @f4 0x142bd7f10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGame {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGame

// @f4 0x142bd7f70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame

// @f4 0x142bd7f80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_2

// @f4 0x142bd7f90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_3

// @f4 0x142bd7fa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_4

// @f4 0x142bd7fb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadGame_5

// @f4 0x142bd7fc0
namespace ns_atexit_SaveLoadInitFormsLock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_SaveLoadInitFormsLock()
{
}
}   // namespace ns_atexit_SaveLoadInitFormsLock

// @f4 0x142bd7fd0
namespace ns_atexit_UnknownGameVersionC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UnknownGameVersionC;
void BSFixedString_dtor(void *object);

void atexit_UnknownGameVersionC() { BSFixedString_dtor(&UnknownGameVersionC); }
}   // namespace ns_atexit_UnknownGameVersionC
