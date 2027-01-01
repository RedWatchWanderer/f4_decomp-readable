// Functions of shared/tesforms/objects/BGSDebris in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "shared/ScrapBuffer.h"
#include "shared/ValueChainNode.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "types/BGSDebrisData.h"
#include "shared/QueuedFile.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSDebris.h"
#include "enums/OBJECT_TYPE.h"

// @f4 0x1402eaba0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDebris_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDebris_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSDebris_lambda_3917b636_operator_call

// @f4 0x1402eabf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDebris_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDebris_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSDebris_lambda_4b841932_operator_call

// @f4 0x1402eac40  shared/tesforms/objects/BGSDebris.cpp:214
namespace ns_BGSDebrisData_SetFileName {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState( void* mem, int32_t* initFlag );
void MemoryManager_Deallocate( void* mem, void* ptr, uint32_t align );
void* MemoryManager_Allocate( void* mem, size_t size, uint32_t align, bool zeroed );

struct BGSDebrisData  // src: reasoned
{
	uint64_t unk00[9];
	char* pFileName;

	void BGSDebrisData_SetFileName( const char* str );  // src: reasoned
};

void BGSDebrisData::BGSDebrisData_SetFileName( const char* apFileName )
{
	char* prev = pFileName;
	if ( prev )
	{
		if ( MemoryManager_Instance_uiinitFence != 2 )
		{
			MemoryManager_UpdateInitState( MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence );
		}
		MemoryManager_Deallocate( MemoryManager_Instance_cbuffer, prev, 0 );
	}
	pFileName = nullptr;
	if ( apFileName )
	{
		size_t iFilenameLen = strlen( apFileName ) + 1;
		if ( MemoryManager_Instance_uiinitFence != 2 )
		{
			MemoryManager_UpdateInitState( MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence );
		}
		char* copy = static_cast<char*>( MemoryManager_Allocate( MemoryManager_Instance_cbuffer, iFilenameLen, 0, false ) );
		pFileName = copy;
		strcpy_s( copy, iFilenameLen, apFileName );
	}
}
}   // namespace ns_BGSDebrisData_SetFileName

// @f4 0x1402ead10  shared/tesforms/objects/BGSDebris.cpp:228
namespace ns_BGSDebrisData_Copy {
extern "C" void BGSDebrisData_SetFileName(void* self, void* ptr);

extern "C" void BGSDebrisData_Copy(BGSDebrisData* self, BGSDebrisData* apCopy)
{
    if (apCopy == nullptr) {
        return;
    }
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(apCopy);
    dst[0x51] = src[0x51];
    BGSDebrisData_SetFileName(self, apCopy->pFileName);
    dst[0x52] = src[0x52];
}
}   // namespace ns_BGSDebrisData_Copy

// @f4 0x1402ead50  shared/tesforms/objects/BGSDebris.cpp:41
namespace ns_BGSDebris_ctor {
struct BGSDebris
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char cFormType;
	char pad1b[0x5];
	void** pVtable20;
	volatile unsigned __int64 DataList_m_item;
	volatile unsigned __int64 DataList_m_pkNext;
};
extern void* BGSDebris_vftable_TESForm[];
void TESForm_ctor(BGSDebris* apThis);
extern void* BGSDebris_vftable_BGSPreloadable[];

BGSDebris* BGSDebris_ctor(BGSDebris* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = BGSDebris_vftable_TESForm;
	apThis->pVtable20 = BGSDebris_vftable_BGSPreloadable;
	apThis->DataList_m_item = 0;
	apThis->DataList_m_pkNext = 0;
	apThis->cFormType = 0x5b;
	return apThis;
}
}   // namespace ns_BGSDebris_ctor

// @f4 0x1402ead90  shared/tesforms/objects/BGSDebris.cpp:48
extern "C" void* BGSDebris_vftable_TESForm;
extern "C" void* BGSDebris_vftable_BGSPreloadable;
extern "C" void* BaseFormComponent_vftable;
extern "C" void BGSDebris_ClearData(void* self);
extern "C" void BSSimpleList_BGSDebrisData_dtor(void* self);
extern "C" void TESForm_dtor(void* self);

extern "C" void BGSDebris_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &BGSDebris_vftable_TESForm;
    *reinterpret_cast<void**>(p + 0x20) = &BGSDebris_vftable_BGSPreloadable;
    BGSDebris_ClearData(p);
    BSSimpleList_BGSDebrisData_dtor(p + 0x28);
    *reinterpret_cast<void**>(p + 0x20) = &BaseFormComponent_vftable;
    TESForm_dtor(p);
}

// @f4 0x1402eade0  shared/tesforms/objects/BGSDebris.cpp:55
// Does nothing (an empty override or callback).
void BGSDebris_InitializeData()
{
}

// @f4 0x1402eb200  shared/tesforms/objects/BGSDebris.cpp:328
namespace ns_BGSDebris_TestHavokLayer_char {
// The selection bits passed to the lookup.  src: reasoned name
struct ArgsType {
    uint64_t reserved;      // +0x00
    uint8_t selected : 1;   // +0x08
    uint8_t blocked : 1;
    uint8_t usable : 1;
    uint8_t quest : 1;
    uint8_t disabled : 1;
    uint8_t visible : 1;
    uint8_t reserved6 : 1;
    uint8_t reserved7 : 1;
};

// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct NiRefObject {
    virtual void slot0();
    virtual void DeleteThis();   // +0x08
    int32_t m_uiRefCount;         // +0x08
};

extern "C" void BSModelDB_Demand(void* owner, void** object, ArgsType* filter);
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_1ce18dab(NiRefObject* object, void** out);

// Drops one reference and releases the object on the last one.  src: reasoned name
static __forceinline void ReleaseObject(NiRefObject* object)
{
    if (object != NULL && _InterlockedDecrement((long*)&object->m_uiRefCount) == 0)
        object->DeleteThis();
}

// Looks the object up and, when found, hands it to the follow-up step.
// src: reasoned name
void BGSDebris_TestHavokLayer_char(void* apFilename)
{
    NiRefObject* spnode = NULL;

    ArgsType filter;
    filter.reserved = 0;
    filter.selected = 1;
    filter.blocked = 0;
    filter.usable = 1;
    filter.quest = 1;
    filter.disabled = 0;
    filter.visible = 1;

    BSModelDB_Demand(apFilename, (void**)&spnode, &filter);

    uint8_t result = 0;
    if (spnode != NULL) {
        void* slot = &result;
        BSVisit_TraverseScenegraphNPCollision_lambda_1ce18dab(spnode, &slot);
    }

    ReleaseObject(spnode);
}
}   // namespace ns_BGSDebris_TestHavokLayer_char

// @f4 0x1402eb270  shared/tesforms/objects/BGSDebris.cpp:338

class NiAVObject;
void BSVisit_TraverseScenegraphNPCollision_lambda_1ce18dab(void* object, bool** found); // visits the object, setting *found on a hit

// Whether the visit finds anything in the object (false without an object).
bool BGSDebris::TestHavokLayer(NiAVObject* apObj)
{
    bool* pointer;
    bool found = false;
    if (!apObj)
        return false;
    pointer = &found;
    BSVisit_TraverseScenegraphNPCollision_lambda_1ce18dab(apObj, &pointer);
    return found;
}


// @f4 0x1402eb2b0  shared/tesforms/objects/BGSDebris.cpp:61
namespace ns_BGSDebris_ClearData {
struct ListEntry;
struct BGSDebris;

void BGSDebrisData_dtor(ListEntry*);
void BSSimpleList_BGSDebrisData_RemoveAll(ListEntry*, int, int);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ListEntry {
    ListEntry* next;
    ListEntry* m_pkNext;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

struct BGSDebris {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ListEntry* DataList_m_item;
    ListEntry* DataList_m_pkNext;
};

void BGSDebris_ClearData(BGSDebris* owner)
{
    for (;;)
    {
        if (owner->DataList_m_pkNext == nullptr && owner->DataList_m_item == nullptr)
            break;

        ListEntry* entry = owner->DataList_m_item;
        if (entry != nullptr)
        {
            void* block = entry->unk48;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            BGSDebrisData_dtor(entry);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, 0);
        }

        ListEntry* tail = owner->DataList_m_pkNext;
        if (tail != nullptr)
        {
            owner->DataList_m_pkNext = tail->m_pkNext;
            owner->DataList_m_item = tail->next;
            tail->m_pkNext = nullptr;
            BSSimpleList_BGSDebrisData_RemoveAll(tail, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, tail, 0);
        }
        else
        {
            owner->DataList_m_item = nullptr;
        }
    }
}
}   // namespace ns_BGSDebris_ClearData

// @f4 0x1402eb3e0  shared/tesforms/objects/BGSDebris.cpp:81
namespace ns_BGSDebris_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
};

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_currentform_sFormVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_actualChunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadBoundData(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf032();
    virtual void vf033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT
    // LoadModelChildDataChunkIntoArrays(BSTArray<BSResource::ID>&, uint8_t&, BSTArray<uint32_t>&,
    //                                   BSTArray<uint32_t>&, TESFile*)
    static void LoadModelChildDataChunkIntoArrays(void* textures, uint8_t& numTextures, void* addons, void* textureFileIDs, TESFile* file);

    uint8_t pad08[0x30 - 0x08];
};


class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void fn05();
    virtual void fn06();
    virtual void GetFullNameLength();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

// src: symbol map (BGSDebrisData)
struct BGSDebrisData
{
    uint8_t pad00[0x18];
    uint8_t MaterialIDA[0x18];     // 18 BSTArray<uint32_t>
    uint8_t m_addonIDs[0x20];           // 30 BSTArray<uint32_t>
    uint8_t uiNumTexturesSRGB;              // 50
};

// src: RTTI (BGSDebris)
class BGSDebris : public TESForm
{
public:
    virtual bool Load(TESFile* file);

private:
    BGSDebrisData* AddDebrisData(char percentage, const char* modelName, char flags);
};

// src: symbol map (BGSDebris::Load)
bool BGSDebris::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != DEBR_ID)
        return false;
    ClearData();
    LoadForm(apFile);
    SetInitialized(false);
    BGSDebrisData* plastDebrisData = 0;
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_actualChunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->GetChunkData(editorID, apFile->m_actualChunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_DATA: {
            const uint32_t isize = apFile->m_actualChunkSize;
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(isize, 8);
            char* pdata = buffer.m_data;
            apFile->GetChunkData(pdata, isize);
            const char* pdataEnd = pdata + isize;
            if (pdata < pdataEnd) {
                const char cpercentage = *pdata++;
                const char* pfilename = pdata;
                pdata += strlen(pdata) + 1;
                char flags = 0;
                if (pdata < pdataEnd)
                    flags = *pdata;
                plastDebrisData = AddDebrisData(cpercentage, pfilename, flags);
            }
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            break;
        }
        case CHUNK_MODT:
            if (plastDebrisData)
                TESModel::LoadModelChildDataChunkIntoArrays(plastDebrisData, plastDebrisData->uiNumTexturesSRGB, plastDebrisData->m_addonIDs,
                                        plastDebrisData->MaterialIDA, apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* ptemplate = GetObjectTemplate();
            if (ptemplate)
                ptemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    SetInitialized(true);
    return true;
}
}   // namespace ns_BGSDebris_Load

// @f4 0x1402eb690  shared/tesforms/objects/BGSDebris.cpp:299
namespace ns_BGSDebris_QueueModelsImpl {
namespace BSResource {
struct ID {
    uint32_t file;
    uint32_t ext;
};

enum ErrorCode {
    kNone = 0
};
}

struct BSTSmartPointerGamebryoRefCount;

namespace BSModelDB {
namespace DBTraits {
// src: PDB 1.10.155
enum ENUM_LOD_MULT : int {
    LOD_MULT_NONE = 0,
    LOD_MULT_OBJECTS = 1
};

// src: PDB 1.10.155
struct ArgsType {
    ENUM_LOD_MULT eLODFadeMult;
    unsigned int uiLoadLevel;
    __int8 bPrepareAfterLoad : 1;
    __int8 bFaceGenModel : 1;
    __int8 bUseErrorMarker : 1;
    __int8 bPerformProcess : 1;
    __int8 bCreateFadeNode : 1;
    __int8 bLoadTextures : 1;
};
}

class QueuedHandles {
public:
    // 0x141c8e510
    BSResource::ErrorCode AddRequest(const char* apPath, const DBTraits::ArgsType& arArgs);
};
}

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public BSModelDB::QueuedHandles {
public:
    void* pArg;
    void (*pCallback)(void*);
};
}

template <class T, class Manager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
class BSAutoQueuedResourceCollection {
public:
    // 0x14007a5e0
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();
};


enum IO_TASK_PRIORITY : int;

class BGSDebris {
public:
    BSSimpleList<BGSDebrisData*> DataList;    // 08

private:
    virtual void QueueModelsImpl(
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
        IO_TASK_PRIORITY aePriority, QueuedFile* apParent, const TBO_InstanceData* apData);
};

// src: PC_PDB_2019 0x1402eb690
void BGSDebris::QueueModelsImpl(
    BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
    IO_TASK_PRIORITY, QueuedFile*, const TBO_InstanceData*)
{
    const BSSimpleList<BGSDebrisData*>* plist = &DataList;

    while (plist) {
        const BGSDebrisData* pdebrisData = plist->m_item;

        if (pdebrisData) {
            BSModelDB::DBTraits::ArgsType arArgs;
            arArgs.eLODFadeMult = BSModelDB::DBTraits::LOD_MULT_OBJECTS;
            arArgs.uiLoadLevel = 0;
            arArgs.bPrepareAfterLoad = true;
            arArgs.bFaceGenModel = false;
            arArgs.bUseErrorMarker = true;
            arArgs.bPerformProcess = true;
            arArgs.bCreateFadeNode = true;
            arArgs.bLoadTextures = true;
            arQueued->AddRequest(pdebrisData->pFileName, arArgs);
        }

        plist = plist->m_pkNext;
    }
}
}   // namespace ns_BGSDebris_QueueModelsImpl

// @f4 0x1402eb710  shared/tesforms/objects/BGSDebris.cpp:176
namespace ns_BGSDebris_AddDebrisData_char {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BGSDebrisData
{
public:
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    void BGSDebrisData_SetFileName(const char* name) throw();

    uint8_t pad[0x51];
    uint8_t cPercentage;              // 0x51
    uint8_t cFlags;              // 0x52
    uint8_t pad2[5];
};

BGSDebrisData* BGSDebrisData_ctor(void* memory) throw();

class BGSDebris
{
public:
    BGSDebrisData* BGSDebris_AddDebrisData_char(char flagA, const char* name, char flagB);
    void BGSDebris_AddDebrisData_BGSDebrisData(BGSDebrisData* node) throw();
};

BGSDebrisData* BGSDebris::BGSDebris_AddDebrisData_char(char acPercentage, const char* apFileName, char acFlags)
{
    if (apFileName && acPercentage) {
        size_t length = strlen(apFileName);
        if (length) {
            void* memory = BGSDebrisData::operator new(sizeof(BGSDebrisData));
            BGSDebrisData* pdata = memory ? BGSDebrisData_ctor(memory) : 0;
            pdata->cPercentage = acPercentage;
            pdata->BGSDebrisData_SetFileName(apFileName);
            pdata->cFlags = acFlags;
            BGSDebris_AddDebrisData_BGSDebrisData(pdata);
            return pdata;
        }
    }
    return 0;
}
}   // namespace ns_BGSDebris_AddDebrisData_char

// @f4 0x1402eb7f0  shared/tesforms/objects/BGSDebris.cpp:198
namespace ns_BGSDebris_AddDebrisData_BGSDebrisData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct EntryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;
};

struct BGSDebrisData
{
    EntryArray TextureIDA;
    EntryArray MaterialIDA;
    EntryArray AddOnsA;
    const char* pFileName;
    uint8_t uiNumTexturesSRGB;
    int8_t cPercentage;
    uint8_t cFlags;
};

struct BSSimpleList_BGSDebrisData_ptr
{
    BGSDebrisData* m_item;
    BSSimpleList_BGSDebrisData_ptr* m_pkNext;

    explicit BSSimpleList_BGSDebrisData_ptr(BGSDebrisData* data) : m_item(data), m_pkNext(0) {}
};

struct BGSDebris
{
    void* dispatch;
    BSSimpleList_BGSDebrisData_ptr SourceFiles;
    BSSimpleList_BGSDebrisData_ptr secondaryEntries;
    BSSimpleList_BGSDebrisData_ptr DataList;
    bool AddDebrisData(BGSDebrisData* entry);
};

bool BGSDebris::AddDebrisData(BGSDebrisData* apDebrisData)
{
    if (!apDebrisData || !apDebrisData->cPercentage)
        return false;
    const char* name = apDebrisData->pFileName;
    if (!name || !strlen(name))
        return false;

    BSSimpleList_BGSDebrisData_ptr* root = &DataList;
    bool inserted = false;
    BSSimpleList_BGSDebrisData_ptr* node = root;
    BSSimpleList_BGSDebrisData_ptr* previous = 0;
    for (; node && !inserted; node = node->m_pkNext)
    {
        if (!node->m_item)
        {
            node->m_item = apDebrisData;
            inserted = true;
        }
        else
        {
            const BGSDebrisData* existing = node->m_item;
            const int8_t priority = apDebrisData->cPercentage;
            const int order = priority > existing->cPercentage ? -1
                : priority < existing->cPercentage ? 1
                : strcmp(apDebrisData->pFileName, existing->pFileName);
            if (order <= 0)
            {
                if (!previous)
                {
                    if (root->m_item)
                    {
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSSimpleList_BGSDebrisData_ptr), 0, false);
                        BSSimpleList_BGSDebrisData_ptr* oldHead = memory ? new (memory) BSSimpleList_BGSDebrisData_ptr(root->m_item) : 0;
                        oldHead->m_pkNext = root->m_pkNext;
                        root->m_pkNext = oldHead;
                    }
                    root->m_item = apDebrisData;
                }
                else
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSSimpleList_BGSDebrisData_ptr), 0, false);
                    BSSimpleList_BGSDebrisData_ptr* replacement = memory ? new (memory) BSSimpleList_BGSDebrisData_ptr(apDebrisData) : 0;
                    previous->m_pkNext = replacement;
                    replacement->m_pkNext = node;
                }
                inserted = true;
            }
            else if (!node->m_pkNext)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSSimpleList_BGSDebrisData_ptr), 0, false);
                node->m_pkNext = memory ? new (memory) BSSimpleList_BGSDebrisData_ptr(apDebrisData) : 0;
                inserted = true;
            }
        }
        previous = node;
    }
    return true;
}
}   // namespace ns_BGSDebris_AddDebrisData_BGSDebrisData

// @f4 0x1402eba10  shared/tesforms/objects/BGSDebris.cpp:208
namespace ns_BGSDebris_RemoveDebrisData {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
void BGSDebrisData_dtor(__int64);
__declspec(noalias) void BSSimpleList_BGSDebrisData_Remove(__int64, void* __restrict, int, int);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

void BGSDebris_RemoveDebrisData(__int64 self, __int64 apDebrisData)
{
    __int64 v1002;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    __int64 v1020;
    __int64 v1034;
    __int64 v1035;
    __int64 v1049;
    unsigned int v1050;
    __int64 v1051;
    v1002 = (__int64)((__int64)(apDebrisData));
    v1004 = (__int64)((__int64)(self) + (__int64)40);
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (unsigned int)((unsigned int)0);
    BSSimpleList_BGSDebrisData_Remove((__int64)(v1004), &apDebrisData, (int)((int)(v1006)), (int)((int)(v1005)));
    if (v1002 != (__int64)0) {
        v1020 = (__int64)(v1002);
        BGSDebrisData_dtor((__int64)(v1020));
        if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
            v1034 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
            v1035 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            MemoryManager_UpdateInitState((__int64)(v1035), (__int64)(v1034));
        }
        v1049 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        v1050 = (unsigned int)((unsigned int)0);
        v1051 = (__int64)(v1002);
        MemoryManager_Deallocate((__int64)(v1049), (__int64)(v1051), (int)((int)(v1050)));
        return;
    }
    return;
}
}   // namespace ns_BGSDebris_RemoveDebrisData

// @f4 0x1402ebae0  shared/tesforms/objects/BGSDebris.cpp:346
namespace ns_BGSDebris_lambda_1ce18dab_operator_call {
// addr: 0x1402ebae0
// src: reasoned; PC_PDB_2019 0x1402ebae0 (lambda operator() in BGSDebris, param apColObj, local filter)

// Collision filter word; the low seven bits hold the collision layer.
struct CFilter
{
    unsigned int uiFilter;
};

// bhkNPCollisionObject::GetCollisionFilterInfo, result written through the second argument.
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(const void* apColObj, CFilter* apResult);

// Closure object: captures the caller's flag by reference.
struct Lambda
{
    char* bretVal;
    bool BGSDebris_lambda_1ce18dab_operator_call(const void* apColObj) const;
};

bool Lambda::BGSDebris_lambda_1ce18dab_operator_call(const void* apColObj) const
{
    CFilter filter;
    bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &filter);
    switch ((int)(filter.uiFilter & 0x7f))
    {
    case 5:
    case 8:
    case 19:
    case 20:
    case 25:
    case 30:
    case 32:
    case 33:
    case 35:
        break;
    default:
        *bretVal = 1;
        break;
    }
    return *bretVal != 0;
}
}   // namespace ns_BGSDebris_lambda_1ce18dab_operator_call

// @f4 0x1402ebb80  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDebris_lambda_8bb4d5e9_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1402ebc50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDebris_lambda_4f659b86_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDebris_lambda_4f659b86_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSDebris_lambda_4f659b86_operator_call

// @f4 0x1402ebca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDebris_lambda_4f659b86_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDebris_lambda_4f659b86_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSDebris_lambda_4f659b86_helper_func_cdecl

// @f4 0x1402ebd00  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_1ce18dab {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BGSDebris_lambda_1ce18dab_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_1ce18dab(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int econtrol = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->queryChild(pcolObj)) {
            econtrol = BGSDebris_lambda_1ce18dab_operator_call(visitor, pcolObj);
        }
        if (econtrol == 2) {
            econtrol = 0;
        } else {
            Node* pnode = apAVObject->vtable->getOwner(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && econtrol != 1; ++i) {
                    Node* item = pnode->items[i];
                    econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_1ce18dab(item, visitor);
                }
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_1ce18dab

// @f4 0x1402ebe10  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSResource_ID_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_ctor

// @f4 0x1402ebe30  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSDebris_91_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_BGSDebris_91_vftable[];

uint64_t ConcreteFormFactory_BGSDebris_91_ctor(uint64_t self, uint64_t apName)
{
    *reinterpret_cast<uint64_t*>(self + 0x8) = apName;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_BGSDebris_91_vftable);
    IFormFactory_RegisterFormFactory(0x5b, self);
    return self;
}
}   // namespace ns_ConcreteFormFactory_BGSDebris_91_ctor

// @f4 0x1402ebea0  shared/tesforms/objects/BGSDebris.h:40
namespace ns_BGSDebrisData_ctor {
struct EventSinkStorage
{
    void* entries;
    uint32_t count;
    uint32_t capacity;
};

struct EventLock
{
    uint32_t iSize;
};

EventSinkStorage* BSTArrayHeapAllocator_ctor(EventSinkStorage* storage);
EventLock* BSTArrayBase_ctor(EventLock* lock);

struct EventSinkQueue
{
    EventSinkStorage storage;
    EventLock lock;

    EventSinkQueue()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&lock);
    }
};

struct EventDispatcher
{
    EventSinkQueue TextureIDA;
    EventSinkQueue MaterialIDA;
    EventSinkQueue AddOnsA;
    void* pFileName;
    bool uiNumTexturesSRGB;
    uint8_t cPercentage;
    bool cFlags;

    EventDispatcher() : pFileName(0), uiNumTexturesSRGB(false), cPercentage(10), cFlags(false) {}
    EventDispatcher* BGSDebrisData_ctor();
};

EventDispatcher* EventDispatcher::BGSDebrisData_ctor()
{
    this->EventDispatcher::EventDispatcher();
    return this;
}
}   // namespace ns_BGSDebrisData_ctor

// @f4 0x1402ebf10  bscore/BSSimpleList.inl:40
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_BGSDebrisData_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_BGSDebrisData_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}

// @f4 0x1402ebfb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_dtor {
struct BSResource_ID;  // BSResource::ID
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>
struct BSResource_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSResource_ID_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSResource_IDArray::BSTArray_BSResource_ID_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_dtor

// @f4 0x1402ebff0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSDebris_91_dtor {
// ConcreteFormFactory<BGSDebris,91>'s vftable. // src: PDB 1.10.155
extern const void* ConcreteFormFactory_BGSDebris_91_vftable[];

// IFormFactory::UnregisterFormFactory  // src: PDB 1.10.155
extern void IFormFactory_UnregisterFormFactory(signed char aFormType);
// IFormFactory::~IFormFactory  // src: PDB 1.10.155
extern void IFormFactory_dtor(void* pthis);

// src: PDB 1.10.155
struct ConcreteFormFactory {
    const void** vftable;
};

void ConcreteFormFactory_BGSDebris_91_dtor(ConcreteFormFactory* pthis) {
    pthis->vftable = ConcreteFormFactory_BGSDebris_91_vftable;
    IFormFactory_UnregisterFormFactory(0x5b);
    IFormFactory_dtor(pthis);
}
}   // namespace ns_ConcreteFormFactory_BGSDebris_91_dtor

// @f4 0x1402ec050
namespace ns_BGSDebrisData_dtor {
// A growable array header: element storage, its allocator state and the element count.
struct ElementArray
{
    void* storage;
    void* allocator;
    uint32_t count;
    uint32_t pad14;
};

struct BGSDebrisData
{
    ElementArray TextureIDA;
    ElementArray MaterialIDA;
    ElementArray AddOnsA;

    void BGSDebrisData_dtor();
};

void BSTArrayHeapAllocator_Deallocate(ElementArray* array);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ElementArray* array);

inline void DestroyArray(ElementArray* array)
{
    if (array->storage)
    {
        BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
    BSTArrayBase_dtor(&array->count);
    BSTArrayHeapAllocator_dtor(array);
}

// Releases the three arrays, last member first.
void BGSDebrisData::BGSDebrisData_dtor()
{
    DestroyArray(&AddOnsA);
    DestroyArray(&MaterialIDA);
    DestroyArray(&TextureIDA);
}
}   // namespace ns_BGSDebrisData_dtor

// @f4 0x1402ec100
namespace ns_BSSimpleList_BGSDebrisData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_BGSDebrisData_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* m_item;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_BGSDebrisData_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_BGSDebrisData_scalar_deleting_dtor(int flags)
{
    BSSimpleList_BGSDebrisData_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_BGSDebrisData_scalar_deleting_dtor

// @f4 0x1402ec160
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSDebris_91_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSDebris;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSDebris, 91>* ConcreteFormFactory_BGSDebris_91_scalar_deleting_dtor(ConcreteFormFactory<BGSDebris, 91>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDebris, 91>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSDebris_91_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ec1d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSDebris_91_36_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSDebris;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSDebris, 91>* ConcreteObjectFormFactory_BGSDebris_91_36_6_scalar_deleting_dtor(ConcreteFormFactory<BGSDebris, 91>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDebris, 91>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSDebris_91_36_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ec240
namespace ns_BGSDebris_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BGSDebris (src: RTTI)
struct BGSDebris {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableBGSPreloadable;
    char member28[8];
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const BaseFormComponent_vftable[];
// src: RTTI vtable ??_7BGSDebris@@6B@
extern const void* const BGSDebris_vftable_TESForm[];
// src: RTTI vtable ??_7BGSDebris@@6BBGSPreloadable@@@
extern const void* const BGSDebris_vftable_BGSPreloadable[];
void BGSDebris_ClearData(void* object);
void BSSimpleList_BGSDebrisData_dtor(void* object);
void TESForm_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BGSDebris vtable)
BGSDebris* BGSDebris_ScalarDeletingDestructor(BGSDebris* object, uint32_t flags)
{
    object->vtable = BGSDebris_vftable_TESForm;
    object->vtableBGSPreloadable = BGSDebris_vftable_BGSPreloadable;
    BGSDebris_ClearData(object);
    BSSimpleList_BGSDebrisData_dtor(object->member28);
    object->vtableBGSPreloadable = BaseFormComponent_vftable;
    TESForm_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSDebris_scalar_deleting_dtor

// @f4 0x1402ec2d0
namespace ns_BGSDebrisData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSDebrisData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSDebrisData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSDebrisData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSDebrisData_scalar_deleting_dtor

// @f4 0x1402ec330
namespace ns_BGSPreloadable_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BaseFormComponent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPreloadable_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BaseFormComponent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSPreloadable_scalar_deleting_dtor

// @f4 0x1402ec380  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_BGSDebrisData_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_BGSDebrisData_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_BGSDebrisData_AddHead

// @f4 0x1402ec420  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_Clear {
struct BSResource_ID;  // BSResource::ID

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>
struct BSResource_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSResource_IDArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_Clear

// @f4 0x1402ec450  shared/formcomponents/BGSPreloadable.h:60
// Does nothing (an empty override or callback).
void BGSPreloadable_ClearDataComponent()
{
}

// @f4 0x1402ec460  shared/formcomponents/BGSPreloadable.h:62
// Does nothing (an empty override or callback).
void BGSPreloadable_CopyComponent()
{
}

// @f4 0x1402ec510  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSDebris_91_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSDebris factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSDebrisFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(DEBR_ID);
}
}   // namespace ns_ConcreteFormFactory_BGSDebris_91_GetFormID

// @f4 0x1402ec520  shared/formcomponents/TESForm.h:215
struct Object
{
    uint8_t unk00[0x8];
    uint64_t pName; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_BGSDebris_91_GetFormName(const Object* object)
{
    return object->pName;
}

// @f4 0x1402ec530  shared/tesforms/objects/BGSDebris.h:46
struct Record
{
    unsigned __int64 TextureIDA_pBuffer;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 MaterialIDA_pBuffer;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 AddOnsA_pBuffer;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 pFileName;
    unsigned short unk50;
    signed char flags;
};

int BGSDebrisData_GetHasCollisionData(const Record* record)
{
    return record->flags & 1;
}

// @f4 0x1402ec540  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_BGSDebrisData_GetItem(void* self) { return self; }

// @f4 0x1402ec550  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_BGSDebrisData_GetNext {
struct BSSimpleList_BGSDebrisData_ptr {
    uint64_t m_item;
    void* m_pkNext;
};

void* BSSimpleList_BGSDebrisData_GetNext(BSSimpleList_BGSDebrisData_ptr* self) {
    return self->m_pkNext;
}
}   // namespace ns_BSSimpleList_BGSDebrisData_GetNext

// @f4 0x1402ec560  shared/formcomponents/TESForm.h:235
// src: PDB 1.10.155 name ConcreteObjectFormFactory::GetObjectCategory.
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSDebris factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory_BGSDebris_GetObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}

// @f4 0x1402ec570  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSDebris_91_36_6_GetObjectName {
struct ConcreteObjectFormFactory_BGSDebris_91_36_6 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_BGSDebris_91_36_6_GetObjectName(ConcreteObjectFormFactory_BGSDebris_91_36_6* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSDebris_91_36_6_GetObjectName

// @f4 0x1402ec580  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSDebris_91_36_6_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSDebris factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSDebrisFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(OBJECT_DEBRIS);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSDebris_91_36_6_GetObjectType

// @f4 0x1402ec590  shared/formcomponents/BGSPreloadable.h:59
// Does nothing (an empty override or callback).
void BGSPreloadable_InitializeDataComponent()
{
}

// @f4 0x1402ec5a0  bscore/BSSimpleList.inl:478
namespace ns_BSSimpleList_BGSDebrisData_Insert {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn)(void* item, void* userData);

extern "C" void BSSimpleList_BGSDebrisData_AddHead(BSSimpleList<void*>* self, void* const* item, AllocFn alloc, void* userData);

namespace LocalSl {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
};

} // namespace LocalSl

extern "C" void BSSimpleList_BGSDebrisData_Insert(BSSimpleList<void*>* self, void* const apNewItem, CmpFn apCompareFn, AllocFn apAllocateFn, void* apArg) {
    if (!apNewItem) {
        return;
    }
    void* val = apNewItem;
    bool bdone = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* pkCur = self;
    while (pkCur && !bdone) {
        if (!pkCur->m_item) {
            pkCur->m_item = val;
            bdone = true;
        } else if (apCompareFn(val, pkCur->m_item) <= 0) {
            if (!prev) {
                BSSimpleList_BGSDebrisData_AddHead(self, &apNewItem, apAllocateFn, apArg);
            } else {
                BSSimpleList<void*>* n = apAllocateFn ? apAllocateFn(val, apArg) : static_cast<BSSimpleList<void*>*>(new LocalSl::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = pkCur;
            }
            bdone = true;
        } else if (!pkCur->m_pkNext) {
            BSSimpleList<void*>* n = apAllocateFn ? apAllocateFn(val, apArg) : static_cast<BSSimpleList<void*>*>(new LocalSl::ListNode(val));
            pkCur->m_pkNext = n;
            bdone = true;
        }
        prev = pkCur;
        pkCur = pkCur->m_pkNext;
    }
}
}   // namespace ns_BSSimpleList_BGSDebrisData_Insert

// @f4 0x1402ec760  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_BGSDebrisData_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct BSSimpleList_BGSDebrisData_ptr
{
    void* m_item;
    BSSimpleList_BGSDebrisData_ptr* m_pkNext;
};

typedef void (*NodeDeleter)(BSSimpleList_BGSDebrisData_ptr* node, void* context);

void BSSimpleList_BGSDebrisData_RemoveAll(BSSimpleList_BGSDebrisData_ptr* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_BGSDebrisData_Remove(BSSimpleList_BGSDebrisData_ptr* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    BSSimpleList_BGSDebrisData_ptr* second = list->m_pkNext;
    if (!second && !list->m_item)
        return;
    BSSimpleList_BGSDebrisData_ptr* prev = list;
    BSSimpleList_BGSDebrisData_ptr* pkFirst = list;
    do {
        if (pkFirst->m_item == value)
            break;
        prev = pkFirst;
        pkFirst = pkFirst->m_pkNext;
    } while (pkFirst);
    if (!pkFirst)
        return;
    if (pkFirst == list) {
        if (second) {
            list->m_pkNext = second->m_pkNext;
            list->m_item = second->m_item;
            second->m_pkNext = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_BGSDebrisData_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->m_item = 0;
        }
    } else {
        prev->m_pkNext = pkFirst->m_pkNext;
        pkFirst->m_pkNext = 0;
        if (apDeallocateFn)
            apDeallocateFn(pkFirst, apArg);
        else
        {
            BSSimpleList_BGSDebrisData_RemoveAll(pkFirst, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkFirst, false);
        }
    }
}
}   // namespace ns_BSSimpleList_BGSDebrisData_Remove

// @f4 0x1402ec890  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_BGSDebrisData_RemoveAll {
struct BSSimpleList_BGSDebrisData_ptr { BGSDebrisData* m_item; BSSimpleList_BGSDebrisData_ptr* m_pkNext; };   // the members used here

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

void BSSimpleList_BGSDebrisData_RemoveAll(BSSimpleList_BGSDebrisData_ptr* self, void (*apDeallocateFn)(void*, void*), void* apArg) {
    if (self->m_pkNext != nullptr) {
        void* pkSave;
        do {
            BSSimpleList_BGSDebrisData_ptr* node = self->m_pkNext;
            pkSave = node->m_pkNext;
            node->m_pkNext = nullptr;
            if (apDeallocateFn != nullptr) {
                apDeallocateFn(self->m_pkNext, apArg);
            } else {
                void* p = self->m_pkNext;
                if (p != nullptr) {
                    BSSimpleList_BGSDebrisData_RemoveAll(reinterpret_cast<BSSimpleList_BGSDebrisData_ptr*>(static_cast<void**>(p)), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self->m_pkNext = reinterpret_cast<BSSimpleList_BGSDebrisData_ptr*>(pkSave);
        } while (pkSave != nullptr);
    }
    self->m_item = nullptr;
}
}   // namespace ns_BSSimpleList_BGSDebrisData_RemoveAll

// @f4 0x1402ec960  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_BGSDebrisData_RemoveHead {
struct BSSimpleList_BGSDebrisData_ptr
{
    void* m_item;
    BSSimpleList_BGSDebrisData_ptr* m_pkNext;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* m_item;
    BSSimpleList_BGSDebrisData_ptr* m_pkNext;
};

struct NodePool;

typedef void (*NodeCallback)(BSSimpleList_BGSDebrisData_ptr* node, void* context);

void BSSimpleList_BGSDebrisData_RemoveAll(BSSimpleList_BGSDebrisData_ptr* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_BGSDebrisData_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    BSSimpleList_BGSDebrisData_ptr* pkNext = list->m_pkNext;
    if (pkNext != NULL)
    {
        list->m_pkNext = pkNext->m_pkNext;
        list->m_item = pkNext->m_item;
        pkNext->m_pkNext = NULL;

        if (apDeallocateFn != NULL)
        {
            apDeallocateFn(pkNext, apArg);
        }
        else
        {
            BSSimpleList_BGSDebrisData_RemoveAll(pkNext, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkNext, 0);
        }
    }
    else
    {
        list->m_item = NULL;
    }
}
}   // namespace ns_BSSimpleList_BGSDebrisData_RemoveHead

// @f4 0x1429c1570  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDebris;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDebris(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDebris);
}

// @f4 0x1429c1580  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDebris {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDebris;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDebris(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDebris);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDebris

// @f4 0x1429c1590  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDebris {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDebris;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDebris(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDebris);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDebris

// @f4 0x1429c15a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDebris {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDebris;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDebris(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDebris);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDebris

// @f4 0x1429c15b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSDebris[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSDebris()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSDebris, 0);
}

// @f4 0x1429c15c0  shared/tesforms/objects/BGSDebris.cpp:36
namespace ns_init_sDebrisFactory {
extern void* sDebrisFactory;
extern void* ConcreteObjectFormFactory_BGSDebris_91_36_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sDebrisFactory();
int atexit_atonexit(void (*apFunc)());

void init_sDebrisFactory()
{
	IFormFactory_RegisterFormFactory(0x5b, &sDebrisFactory);
	sDebrisFactory = ConcreteObjectFormFactory_BGSDebris_91_36_6_vftable;
	atexit_atonexit(atexit_sDebrisFactory);
}
}   // namespace ns_init_sDebrisFactory

// @f4 0x142b62b60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDebris {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDebris()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDebris

// @f4 0x142b62b70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDebris {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDebris()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDebris

// @f4 0x142b62b80
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDebris()
{
}

// @f4 0x142b62b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDebris {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDebris()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDebris
