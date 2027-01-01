// Functions of shared/tesforms/world/TESLandTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <float.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/IFormFactory.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/ScrapBuffer.h"
#include "TESForm.h"
#include "shared/TESModel.h"
#include "BSFixedString.h"
#include "enums/OBJECT_CATEGORY_TYPE.h"
#include "types/BSTextureSet.h"

// @f4 0x1403aac00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLandTexture_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLandTexture_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLandTexture_lambda_3917b636_operator_call

// @f4 0x1403aac50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLandTexture_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESLandTexture_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESLandTexture_lambda_4b841932_operator_call

// @f4 0x1403aaca0  shared/tesforms/world/TESLandTexture.cpp:44
namespace ns_TESLandTexture_ctor {
// addr: 0x1403aaca0
// src: RTTI (TESLandTexture constructor)

extern void TESForm_ctor(void* self);
extern void TESForm_SetInitialized(void* self, bool initialized);
extern void* TESLandTexture_vftable[];

struct TESLandTexture
{
    void* vtable;
    uint8_t pad08[0x12];
    uint8_t cFormType;
    uint8_t pad1b[0x05];
    void* pTextureSet;
    uint8_t HavokData_cFriction;
    uint8_t HavokData_cRestitution;
    uint8_t pad2a[0x06];
    void* pMaterialType;
    uint8_t cSpecularExponent;
    uint8_t pad39[0x03];
    int32_t iShaderTextureIndex;
    BSSimpleList<void*> TextureGrassList;
};

TESLandTexture* TESLandTexture_ctor(TESLandTexture* self)
{
    TESForm_ctor(self);
    self->vtable = TESLandTexture_vftable;
    BSSimpleList<void*>* grassList = &self->TextureGrassList;
    grassList->m_item = 0;
    grassList->m_pkNext = 0;
    self->cFormType = 0x17;
    TESForm_SetInitialized(self, true);
    self->pTextureSet = 0;
    self->HavokData_cFriction = 0x1e;
    self->HavokData_cRestitution = 0x1e;
    self->pMaterialType = 0;
    self->cSpecularExponent = 0x1e;
    self->iShaderTextureIndex = -1;
    return self;
}
}   // namespace ns_TESLandTexture_ctor

// @f4 0x1403aad10  shared/tesforms/world/TESLandTexture.cpp:55
namespace ns_TESLandTexture_dtor {
struct Member40
{
	char data[0x8];
};

struct TESLandTexture
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
extern void* TESLandTexture_vftable[];
void TESLandTexture_ClearData(TESLandTexture* apThis);
void BSSimpleList_TESGrass_dtor(void* apThis);
void TESForm_dtor(TESLandTexture* apThis);

void TESLandTexture_dtor(TESLandTexture* apThis)
{
	apThis->pVtable = TESLandTexture_vftable;
	TESLandTexture_ClearData(apThis);
	BSSimpleList_TESGrass_dtor(&apThis->k40);
	TESForm_dtor(apThis);
}
}   // namespace ns_TESLandTexture_dtor

// @f4 0x1403aad50  shared/tesforms/world/TESLandTexture.cpp:62
// Sets a land texture form's data to its defaults: no texture set or material, friction, restitution and specular
// exponent 30, no shader texture index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class BGSTextureSet;
class BGSMaterialType;

struct TEXTURE_HAVOK_DATA
{
    int8_t cFriction;
    int8_t cRestitution;
};

// src: RTTI (TESLandTexture)
class TESLandTexture
{
public:
    void InitializeData();

    unsigned char unknown000[0x20];
    BGSTextureSet* pTextureSet;
    TEXTURE_HAVOK_DATA HavokData;
    unsigned char unknown02A[0x6];
    BGSMaterialType* pMaterialType;
    int8_t cSpecularExponent;
    unsigned char unknown039[0x3];
    int32_t iShaderTextureIndex;
};

void TESLandTexture::InitializeData()
{
    pTextureSet = 0;
    HavokData.cFriction = 30;
    HavokData.cRestitution = 30;
    pMaterialType = 0;
    cSpecularExponent = 30;
    iShaderTextureIndex = -1;
}

// @f4 0x1403aad80  shared/tesforms/world/TESLandTexture.cpp:80
namespace ns_TESLandTexture_ClearData {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned) throw();
};

class TESGrass;
typedef BSSimpleList<TESGrass*> GrassList;

void BSSimpleList_TESGrass_RemoveAll(GrassList* list, void* a, void* b) throw();   // BSSimpleList<TESGrass*>::RemoveAll


class TESLandTexture : public TESForm
{
public:
    virtual void ClearData();

    char pad20[0x40 - 0x20];
    GrassList TextureGrassList;     // 0x40
};

// src: PC_PDB_2019 0x1403aad80
void TESLandTexture::ClearData()
{
    ScopedMemoryContext scope(0x62);
    while (TextureGrassList.m_pkNext)
    {
        GrassList* node = TextureGrassList.m_pkNext;
        GrassList* next = node->m_pkNext;
        node->m_pkNext = 0;
        node = TextureGrassList.m_pkNext;
        if (node)
        {
            BSSimpleList_TESGrass_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(node, false);
        }
        TextureGrassList.m_pkNext = next;
    }
    TextureGrassList.m_item = 0;
}
}   // namespace ns_TESLandTexture_ClearData

// @f4 0x1403aae50  shared/tesforms/world/TESLandTexture.cpp:203
namespace ns_TESLandTexture_Load {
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
    CHUNK_TNAM = 0x4D414E54,
    CHUNK_HNAM = 0x4D414E48,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_GNAM = 0x4D414E47,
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

namespace BGSMod {
namespace Template {
class Items
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};
}
}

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
    virtual BGSMod::Template::Items* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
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

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: modding community (BSSimpleList)
template <class T>
class BSSimpleList
{
public:
    struct Node
    {
        Node(T item) : m_item(item), m_pkNext(0) {}
        void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }

        T m_item;       // 00
        Node* m_pkNext;   // 08
    };

    __forceinline void PushBack(T item)
    {
        Node* last = &m_head;
        while (last->m_pkNext)
            last = last->m_pkNext;
        if (last->m_item)
            last->m_pkNext = new Node(item);
        else
            last->m_item = item;
    }

    Node m_head;        // 00
};

class BGSTextureSet;
class BGSMaterialType;
class TESGrass;

// src: modding community (TESLandTexture layout)
class TESLandTexture : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    BGSTextureSet* pTextureSet;            // 20 TNAM
    uint8_t HavokData[2];                 // 28 HNAM
    uint8_t pad2a[0x30 - 0x2a];
    BGSMaterialType* pMaterialType;        // 30 MNAM
    uint8_t cSpecularExponent;             // 38 SNAM
    uint8_t pad39[0x40 - 0x39];
    BSSimpleList<TESGrass*> TextureGrassList;      // 40 GNAM
};

// src: symbol map (TESLandTexture::Load)
bool TESLandTexture::Load(TESFile* apFile)
{
    FormTypeScope scope(0x62);
    if (apFile->GetTESForm() != LTEX_ID) {
        scope.Restore();
        return false;
    }
    LoadForm(apFile);
    do {
        switch (apFile->GetTESChunk()) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope editorScope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_actualChunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->GetChunkData(editorID, apFile->m_actualChunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            editorScope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSMod::Template::Items* ptemplate = GetObjectTemplate();
            if (ptemplate)
                ptemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_TNAM: {
            uint32_t uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            pTextureSet = (BGSTextureSet*)(uintptr_t)uitempint;
            break;
        }
        case CHUNK_HNAM:
            apFile->GetChunkData(HavokData, sizeof(HavokData));
            break;
        case CHUNK_MNAM: {
            uint32_t uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            pMaterialType = (BGSMaterialType*)(uintptr_t)uitempint;
            break;
        }
        case CHUNK_SNAM:
            apFile->GetChunkData(&cSpecularExponent, sizeof(cSpecularExponent));
            break;
        case CHUNK_GNAM: {
            uint32_t uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            if (uitempint)
                TextureGrassList.PushBack((TESGrass*)(uintptr_t)uitempint);
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
    } while (apFile->NextChunk());
    TESForm_SetInitialized(false);
    scope.Restore();
    return true;
}
}   // namespace ns_TESLandTexture_Load

// @f4 0x1403ab460  shared/tesforms/world/TESLandTexture.cpp:265
struct TESLandTexture_QueueTexture_Object;
void BGSTextureSet_QueueTextureSet(TESLandTexture_QueueTexture_Object* object, void* a, void* b, bool flag);

// Reasoned: forwards to the object at 0x20 (with the flag set) when there is one.
struct TESLandTexture_QueueTexture_Owner
{
    void TESLandTexture_QueueTexture(void* a, void* b);

    uint8_t               unk00[0x20];
    TESLandTexture_QueueTexture_Object* pTextureSet; // 0x20
};

void TESLandTexture_QueueTexture_Owner::TESLandTexture_QueueTexture(void* a, void* b)
{
    if (pTextureSet)
        BGSTextureSet_QueueTextureSet(pTextureSet, a, b, true);
}

// @f4 0x1403ab480  shared/tesforms/world/TESLandTexture.cpp:273
namespace ns_TESLandTexture_GetGrassList {
struct TESLandTexture {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pTextureSet;
    uint64_t unk28;
    uint64_t pMaterialType;
    uint64_t unk38;
    unsigned char TextureGrassList[0x10];
    void* GetGrassList();
};

void* TESLandTexture::GetGrassList() {
    return TextureGrassList;
}
}   // namespace ns_TESLandTexture_GetGrassList

// @f4 0x1403ab490  shared/tesforms/world/TESLandTexture.cpp:280
namespace ns_TESLandTexture_AddGrass {
class TESGrass;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Node : public BSSimpleList<void*>
{
    explicit Node(const BSSimpleList<void*>* o) throw() { m_item = o->m_item; m_pkNext = 0; }
};

struct TESLandTexture
{
    char pad00[0x40];
    BSSimpleList<void*> TextureGrassList;       // 0x40

    void TESLandTexture_AddGrass(TESGrass* item);
};

void TESLandTexture::TESLandTexture_AddGrass(TESGrass* apGrass)
{
    ScopedMemoryContext scope(0x62);
    if (apGrass)
    {
        BSSimpleList<void*>* head = &TextureGrassList;
        for (BSSimpleList<void*>* it = head; it; it = it->m_pkNext)
        {
            if (it->m_item == apGrass)
                return;
        }
        if (head->m_item)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x10, 0, false);
            BSSimpleList<void*>* node = memory ? new (memory) Node(head) : 0;
            node->m_pkNext = head->m_pkNext;
            head->m_pkNext = node;
        }
        head->m_item = apGrass;
    }
}
}   // namespace ns_TESLandTexture_AddGrass

// @f4 0x1403ab590  shared/tesforms/world/TESLandTexture.cpp:290
namespace ns_TESLandTexture_RemoveGrass {
// Inside the thread's memory context 0x62: when a key is given, the part at +0x40 handles it (BSSimpleList_TESGrass_Remove,
// key by reference). Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

struct Key;

struct Part
{
    void BSSimpleList_TESGrass_Remove(Key* const& key, void* second, void* third) throw();
};

struct Owner
{
    void Run(Key* key);

    char unk00[0x40];
    Part part;   // 40
};

void Owner::Run(Key* apGrass)
{
    MemoryContextScope scope(0x62);
    if (apGrass)
        part.BSSimpleList_TESGrass_Remove(apGrass, 0, 0);
}
}   // namespace ns_TESLandTexture_RemoveGrass

// @f4 0x1403ab5f0  shared/tesforms/world/TESLandTexture.cpp:299
namespace ns_TESLandTexture_GetBaseImage {
typedef uint32_t code_t(...);

struct TESLandTexture
{
    uint8_t pad0[0x20];
    int64_t* pTextureSet;
    void GetBaseImage(int64_t** aspTexture);
};

void TESLandTexture::GetBaseImage(int64_t** aspTexture)
{
    int64_t* sptex = 0;
    int64_t* tex = pTextureSet;
    if (tex)
    {
        reinterpret_cast<BSTextureSet*>((uint8_t*)tex + 0x68)->GetTexture(0, &sptex, 0);
    }
    int64_t* old = *aspTexture;
    if (old != sptex)
    {
        int64_t* pNew = sptex;
        if (sptex)
        {
            _InterlockedIncrement((long*)(sptex + 1));
        }
        *aspTexture = pNew;
        if (old)
        {
            long n = _InterlockedDecrement((long*)(old + 1));
            if (n == 0)
            {
                (**(code_t**)(*old + 8))();
            }
        }
    }
    if (sptex)
    {
        int64_t* q = sptex;
        long n = _InterlockedDecrement((long*)(q + 1));
        if (n == 0)
        {
            (**(code_t**)(*q + 8))(q);
        }
    }
}
}   // namespace ns_TESLandTexture_GetBaseImage

// @f4 0x1403ab690  shared/tesforms/world/TESLandTexture.cpp:311
namespace ns_TESLandTexture_GetHavokMaterialType {
struct BGSMaterialType
{
    unsigned __int64 field00, SourceFiles, field10, field18, field20, BreakableFXModel_cModel, BreakableFXModel_pTexturesA, BreakableFXModel_pMaterialsA, BreakableFXModel_pAddonsA, field48, pParentType, pHavokImpactDataSet, MaterialName;
    unsigned int uiMaterialID;
};
struct TESLandTexture
{
    unsigned __int64 field00, SourceFiles, field10, field18, pTextureSet, field28;
    BGSMaterialType* pMaterialType;
};

// src: reasoned - reads an optional data object's integer value, returning zero when absent.
unsigned int GetOptionalDataValue(const TESLandTexture* record)
{
    if (record->pMaterialType)
        return record->pMaterialType->uiMaterialID;
    return 0;
}
}   // namespace ns_TESLandTexture_GetHavokMaterialType

// @f4 0x1403ab6b0  shared/tesforms/world/TESLandTexture.cpp:322
namespace ns_TESLandTexture_GetHavokFrictionValue {

// Reasoned: the byte level (0x28) scaled, capped at the limit.
struct TESLandTexture
{
    float TESLandTexture_GetHavokFrictionValue() const;

    uint8_t unk00[0x28];
    uint8_t HavokData_cFriction; // 0x28
};

float TESLandTexture::TESLandTexture_GetHavokFrictionValue() const
{
    float fretval = HavokData_cFriction * 0.01f;
    if (fretval > 1.0f)
        fretval = 1.0f;
    return fretval;
}
}   // namespace ns_TESLandTexture_GetHavokFrictionValue

// @f4 0x1403ab6e0  shared/tesforms/world/TESLandTexture.cpp:336
namespace ns_TESLandTexture_GetHavokRestitutionValue {
struct TESLandTexture {
    uint8_t unk00[0x29];
    uint8_t HavokData_cRestitution;
    float GetHavokRestitutionValue();
};


// The level scaled by a constant, capped at the maximum.
float TESLandTexture::GetHavokRestitutionValue()
{
    float maximum = 1.99f;
    float fretval = HavokData_cRestitution * 0.01f;
    if (fretval > maximum)
        return maximum;
    return fretval;
}
}   // namespace ns_TESLandTexture_GetHavokRestitutionValue

// @f4 0x1403ab710  shared/tesforms/world/TESLandTexture.cpp:350
namespace ns_TESLandTexture_GetSpecularExponent {
struct TESLandTexture {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pTextureSet;
    uint64_t unk28;
    uint64_t pMaterialType;
    uint8_t cSpecularExponent;
    unsigned int GetSpecularExponent();
};

unsigned int TESLandTexture::GetSpecularExponent() {
    return cSpecularExponent;
}
}   // namespace ns_TESLandTexture_GetSpecularExponent

// @f4 0x1403ab720  shared/tesforms/world/TESLandTexture.cpp:357
namespace ns_TESLandTexture_SetSpecularExponent {
// Stand-in for the owner class until include/ defines it.
struct TESLandTexture {
    uint8_t unknown0[56];
    bool cSpecularExponent;
    void SetSpecularExponent(bool value);
};

// Stores the incoming value into the object's field.
void TESLandTexture::SetSpecularExponent(bool acVal) { cSpecularExponent = acVal; }
}   // namespace ns_TESLandTexture_SetSpecularExponent

// @f4 0x1403ab730  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESLandTexture_lambda_34f346f2_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1403ab740  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLandTexture_lambda_34f346f2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLandTexture_lambda_34f346f2_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLandTexture_lambda_34f346f2_operator_call

// @f4 0x1403ab7d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLandTexture_lambda_f9728c43_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESLandTexture_lambda_f9728c43_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESLandTexture_lambda_f9728c43_operator_call

// @f4 0x1403ab820  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLandTexture_lambda_f9728c43_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1403ab8b0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESLandTexture_23_ctor {
class TESLandTexture;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESLandTexture, 23>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(23, this);
}
}   // namespace ns_ConcreteFormFactory_TESLandTexture_23_ctor

// @f4 0x1403ab920  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_TESGrass_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESGrass_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESGrass_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->m_item = 0;
}
}   // namespace ns_BSSimpleList_TESGrass_dtor

// @f4 0x1403ab9c0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESLandTexture_23_dtor {
class TESLandTexture;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(23);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESLandTexture_23_dtor

// @f4 0x1403aba20
namespace ns_BSSimpleList_TESGrass_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESGrass_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* m_item;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESGrass_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESGrass_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESGrass_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESGrass_scalar_deleting_dtor

// @f4 0x1403aba80
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESLandTexture_23_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLandTexture;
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

ConcreteFormFactory<TESLandTexture, 23>* ConcreteFormFactory_TESLandTexture_23_scalar_deleting_dtor(ConcreteFormFactory<TESLandTexture, 23>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESLandTexture_23_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403abaf0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLandTexture;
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

ConcreteFormFactory<TESLandTexture, 23>* ConcreteObjectFormFactory_TESLandTexture_23_24_4_scalar_deleting_dtor(ConcreteFormFactory<TESLandTexture, 23>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403abb60
namespace ns_TESLandTexture_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member40
{
	char data[0x8];
};

struct TESLandTexture
{
	void** pVtable;
	char pad08[0x38];
	Member40 TextureGrassList;
};
extern void* TESLandTexture_vftable[];
void TESLandTexture_ClearData(TESLandTexture* apThis);
void BSSimpleList_TESGrass_dtor(void* apThis);
void TESForm_dtor(TESLandTexture* apThis);

TESLandTexture* TESLandTexture_scalar_deleting_dtor(TESLandTexture* apThis, unsigned int auiFlags)
{
	apThis->pVtable = TESLandTexture_vftable;
	TESLandTexture_ClearData(apThis);
	BSSimpleList_TESGrass_dtor(&apThis->TextureGrassList);
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_TESLandTexture_scalar_deleting_dtor

// @f4 0x1403abbd0  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_TESGrass_AddHead {
struct BSSimpleList_TESGrass_ptr
{
    void* m_item;
    BSSimpleList_TESGrass_ptr* m_pkNext;

    explicit BSSimpleList_TESGrass_ptr(void* value) : m_item(value), m_pkNext(0) {}
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* AllocateListEntry()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSSimpleList_TESGrass_ptr), 0, false);
}

typedef BSSimpleList_TESGrass_ptr* (*CreateEntry)(void* item, void* context);

void BSSimpleList_TESGrass_AddHead(BSSimpleList_TESGrass_ptr* head, void* const& item, CreateEntry apAllocateFn, void* apArg)
{
    void* value = item;
    if (value)
    {
        if (head->m_item)
        {
            BSSimpleList_TESGrass_ptr* pkTmp;
            if (apAllocateFn)
                pkTmp = apAllocateFn(head->m_item, apArg);
            else
                pkTmp = new (AllocateListEntry()) BSSimpleList_TESGrass_ptr(head->m_item);
            pkTmp->m_pkNext = head->m_pkNext;
            head->m_pkNext = pkTmp;
            value = item;
        }
        head->m_item = value;
    }
}
}   // namespace ns_BSSimpleList_TESGrass_AddHead

// @f4 0x1403abc70  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_TESGrass_AddTail {
struct ListItem;

struct BSSimpleList_TESGrass_ptr
{
    ListItem* m_item;
    BSSimpleList_TESGrass_ptr* m_pkNext;

    explicit BSSimpleList_TESGrass_ptr(ListItem* value) : m_item(value), m_pkNext(0) {}
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

typedef BSSimpleList_TESGrass_ptr* (*CreateListNode)(ListItem* item, void* context);

void BSSimpleList_TESGrass_AddTail(BSSimpleList_TESGrass_ptr* head, ListItem* const& item, CreateListNode apAllocateFn, void* apArg)
{
    if (item)
    {
        BSSimpleList_TESGrass_ptr* pkCur = head;
        while (pkCur->m_pkNext)
        {
            pkCur = pkCur->m_pkNext;
        }
        if (pkCur->m_item)
        {
            if (apAllocateFn)
            {
                pkCur->m_pkNext = apAllocateFn(item, apArg);
                return;
            }
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSSimpleList_TESGrass_ptr), 0, false);
            pkCur->m_pkNext = storage ? new (storage) BSSimpleList_TESGrass_ptr(item) : 0;
        }
        else
        {
            pkCur->m_item = item;
        }
    }
}
}   // namespace ns_BSSimpleList_TESGrass_AddTail

// @f4 0x1403abd40  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESLandTexture_23_Create {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class TESGrass;
class BGSTextureSet;
class BGSMaterialType;

class TESForm
{
public:
    TESForm() throw();
    virtual void FormSlot0();
    void SetInitialized(bool initialized) throw();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void TESForm_SetInitialized(uint32_t* object, bool value) throw();

struct TEXTURE_HAVOK_DATA
{
    uint8_t cFriction;
    uint8_t cRestitution;
};

// BSSimpleList<TESGrass*> with the engine's inline default ctor (empty list)
struct GrassList : BSSimpleList<TESGrass*>
{
    GrassList() throw() { m_item = 0; m_pkNext = 0; }
};

// src: RTTI (class name)
class TESLandTexture : public TESForm
{
public:
    TESLandTexture() throw()
    {
        formType = 0x17;
        SetInitialized(true);
        pTextureSet = 0;
        HavokData.cFriction = 0x1e;
        HavokData.cRestitution = 0x1e;
        pMaterialType = 0;
        cSpecularExponent = 0x1e;
        iShaderTextureIndex = -1;
    }
    virtual void FormSlot0();

    BGSTextureSet* pTextureSet;                  // 0x20
    TEXTURE_HAVOK_DATA HavokData;                // 0x28
    BGSMaterialType* pMaterialType;              // 0x30
    uint8_t cSpecularExponent;                   // 0x38
    int iShaderTextureIndex;                     // 0x3c
    GrassList TextureGrassList;        // 0x40
};

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    virtual TESForm* Create();
};

// src: PC_PDB_2019 0x1403abd40
template <>
TESForm* ConcreteFormFactory<TESLandTexture, 23>::Create()
{
    return new TESLandTexture;
}
}   // namespace ns_ConcreteFormFactory_TESLandTexture_23_Create

// @f4 0x1403abde0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESLandTexture_23_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLandTexture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLandTextureFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(LTEX_ID);
}
}   // namespace ns_ConcreteFormFactory_TESLandTexture_23_GetFormID

// @f4 0x1403abdf0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESLandTexture_23_GetFormName {
struct ConcreteFormFactory_TESLandTexture_23 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteFormFactory_TESLandTexture_23_GetFormName(ConcreteFormFactory_TESLandTexture_23* self) {
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_TESLandTexture_23_GetFormName

// @f4 0x1403abe00  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLandTexture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLandTextureFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(CATEGORY_MISC);
}
}   // namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_GetObjectCategory

// @f4 0x1403abe10  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_GetObjectName {
struct ConcreteObjectFormFactory_TESLandTexture_23_24_4 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_TESLandTexture_23_24_4_GetObjectName(ConcreteObjectFormFactory_TESLandTexture_23_24_4* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_GetObjectName

// @f4 0x1403abe20  shared/formcomponents/TESForm.h:234
// src: PDB 1.10.155 name ConcreteObjectFormFactory::GetObjectType.
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLandTexture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE ConcreteObjectFormFactory_TESLandTexture_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x18);
}

// @f4 0x1403abe30  bscore/BSSimpleList.inl:52
namespace ns_BSSimpleList_TESGrass_IsInList {
struct BSSimpleList_TESGrass_ptr
{
    uint64_t m_item;
    BSSimpleList_TESGrass_ptr* m_pkNext;
};

bool BSSimpleList_TESGrass_IsInList(BSSimpleList_TESGrass_ptr* node, const uint64_t& item)
{
    while (node != NULL && node->m_item != item)
        node = node->m_pkNext;
    return node != NULL;
}
}   // namespace ns_BSSimpleList_TESGrass_IsInList

// @f4 0x1403abe50  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESGrass_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct BSSimpleList_TESGrass_ptr
{
    void* m_item;
    BSSimpleList_TESGrass_ptr* m_pkNext;
};

typedef void (*NodeDeleter)(BSSimpleList_TESGrass_ptr* node, void* context);

void BSSimpleList_TESGrass_RemoveAll(BSSimpleList_TESGrass_ptr* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESGrass_Remove(BSSimpleList_TESGrass_ptr* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    BSSimpleList_TESGrass_ptr* second = list->m_pkNext;
    if (!second && !list->m_item)
        return;
    BSSimpleList_TESGrass_ptr* prev = list;
    BSSimpleList_TESGrass_ptr* pkFirst = list;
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
                BSSimpleList_TESGrass_RemoveAll(second, 0);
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
            BSSimpleList_TESGrass_RemoveAll(pkFirst, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkFirst, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESGrass_Remove

// @f4 0x1403abf80  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESGrass_RemoveAll {
class TESGrass;
struct BSSimpleList_TESGrass_ptr { TESGrass* m_item; BSSimpleList_TESGrass_ptr* m_pkNext; };   // the members used here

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

void BSSimpleList_TESGrass_RemoveAll(BSSimpleList_TESGrass_ptr* self, void (*apDeallocateFn)(void*, void*), void* apArg) {
    if (self->m_pkNext != nullptr) {
        void* pkSave;
        do {
            BSSimpleList_TESGrass_ptr* node = self->m_pkNext;
            pkSave = node->m_pkNext;
            node->m_pkNext = nullptr;
            if (apDeallocateFn != nullptr) {
                apDeallocateFn(self->m_pkNext, apArg);
            } else {
                void* p = self->m_pkNext;
                if (p != nullptr) {
                    BSSimpleList_TESGrass_RemoveAll(reinterpret_cast<BSSimpleList_TESGrass_ptr*>(static_cast<void**>(p)), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self->m_pkNext = reinterpret_cast<BSSimpleList_TESGrass_ptr*>(pkSave);
        } while (pkSave != nullptr);
    }
    self->m_item = nullptr;
}
}   // namespace ns_BSSimpleList_TESGrass_RemoveAll

// @f4 0x1403ac050  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESGrass_RemoveHead {
struct BSSimpleList_TESGrass_ptr
{
    void* m_item;
    BSSimpleList_TESGrass_ptr* m_pkNext;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* m_item;
    BSSimpleList_TESGrass_ptr* m_pkNext;
};

struct NodePool;

typedef void (*NodeCallback)(BSSimpleList_TESGrass_ptr* node, void* context);

void BSSimpleList_TESGrass_RemoveAll(BSSimpleList_TESGrass_ptr* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_TESGrass_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    BSSimpleList_TESGrass_ptr* pkNext = list->m_pkNext;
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
            BSSimpleList_TESGrass_RemoveAll(pkNext, 0, 0);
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
}   // namespace ns_BSSimpleList_TESGrass_RemoveHead

// @f4 0x1429cbeb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLandTexture {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLandTexture();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLandTexture()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLandTexture);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLandTexture

// @f4 0x1429cbec0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLandTexture {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLandTexture();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLandTexture()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLandTexture);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLandTexture

// @f4 0x1429cbed0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESLandTexture[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESLandTexture()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESLandTexture, 0);
}

// @f4 0x1429cbee0  shared/tesforms/world/TESLandTexture.cpp:38
namespace ns_init_sLandTextureFactory {
extern void* sLandTextureFactory;
extern void* ConcreteObjectFormFactory_TESLandTexture_23_24_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sLandTextureFactory();
int atexit_atonexit(void (*apFunc)());

void init_sLandTextureFactory()
{
	IFormFactory_RegisterFormFactory(0x17, &sLandTextureFactory);
	sLandTextureFactory = ConcreteObjectFormFactory_TESLandTexture_23_24_4_vftable;
	atexit_atonexit(atexit_sLandTextureFactory);
}
}   // namespace ns_init_sLandTextureFactory

// @f4 0x142b68f50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLandTexture {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLandTexture()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLandTexture

// @f4 0x142b68f60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLandTexture {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLandTexture()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLandTexture
