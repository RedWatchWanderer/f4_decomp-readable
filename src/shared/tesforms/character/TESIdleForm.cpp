// Functions of shared/tesforms/character/TESIdleForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x1405a83a0
namespace ns_TESIdleForm_ctor {
struct Member20
{
	char data[0x10];
};

struct Member48
{
	char data[0x8];
};

struct Member50
{
	char data[0x8];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x5];
	Member20 k20;
	volatile unsigned __int64 u30;
	char pad38[0x10];
	Member48 k48;
	Member50 k50;
	Member58 k58;
	volatile unsigned __int64 u60;
	volatile unsigned int u68;
};
void TESForm_ctor(Object* apThis);
extern void* TESIdleForm_vftable[];
void TESCondition_ctor(void* apThis);
void BSFixedString_ctor_void(void* apThis);
void TESIdleForm_InitializeData(Object* apThis);

Object* TESIdleForm_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = TESIdleForm_vftable;
	TESCondition_ctor(&apThis->k20);
	BSFixedString_ctor_void(&apThis->k48);
	BSFixedString_ctor_void(&apThis->k50);
	BSFixedString_ctor_void(&apThis->k58);
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u1a = 0x51;
	apThis->u30 = 0;
	TESIdleForm_InitializeData(apThis);
	return apThis;
}
}   // namespace ns_TESIdleForm_ctor

// @f4 0x1405a8410
namespace ns_TESIdleForm_dtor {
// src: PC_PDB_2019 0x1405a8410 (declaration types; members are read and written at byte offsets)

extern uint64_t BSTSingletonSDMBase_pinstanceS_17;
extern uint64_t BSTSingletonSDMBase_pinstanceS_30;
extern uint8_t TESIdleForm_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
int32_t NiFormArray_GetIndexForForm(uint8_t*, uint8_t*);
uint8_t* NiFormArray_GetFormAt(uint8_t*, uint32_t);
uint8_t* NiTLargeArray_TESForm_NiTMallocInterface_TESForm_RemoveAt(uint8_t*, uint32_t);
uint8_t* TESIdleManager_GetLooseIdleArray(uint8_t*, uint8_t*);
void TESForm_dtor(uint8_t*);
void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(uint8_t*);
void TESIdleForm_ClearData(uint8_t*);
void TESIdleForm_RemoveChildAtIndex(uint8_t*, uint32_t);
void TESIdleManager_RemoveAsActionRoot(uint8_t*, uint8_t*);
void TESCondition_dtor(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSFixedString_dtor(uint8_t*);

void TESIdleForm_dtor(uint8_t* a0)
{
    uint8_t* v0;
    uint8_t* v1;
    uint32_t v2;
    uint32_t v3;
    uint64_t v4;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint8_t* r4;
    int32_t r5;
    uint64_t t6;
    uint32_t t7;
    uint64_t t8;
    uint8_t* r9;
    uint64_t t10;
    *(uint64_t*)(a0) = (uint64_t)TESIdleForm_vftable;
    TESIdleForm_ClearData(a0);
    if ((BSTSingletonSDMBase_pinstanceS_17 != (uint64_t)0)) {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)BSTSingletonSDMBase_pinstanceS_17 + 0x100d) == (uint8_t)0x0)) {
            t0 = *(uint64_t*)(a0 + 0x38);
            if ((t0 != (uint64_t)0)) {
                t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x30);
                if ((t1 != (uint64_t)0)) {
                    r2 = NiFormArray_GetIndexForForm((uint8_t*)t1, a0);
                    TESIdleForm_RemoveChildAtIndex((uint8_t*)t0, (uint32_t)r2);
                }
                v1 = (uint8_t*)t0;
            } else {
                TESIdleManager_RemoveAsActionRoot((uint8_t*)BSTSingletonSDMBase_pinstanceS_30, a0);
                t3 = BSTSingletonSDMBase_pinstanceS_30;
                r4 = TESIdleManager_GetLooseIdleArray((uint8_t*)t3, a0);
                if (((uint64_t)r4 != (uint64_t)0)) {
                    r5 = NiFormArray_GetIndexForForm(r4, a0);
                    if (((uint32_t)r5 != 0xffffffffu)) {
                        NiTLargeArray_TESForm_NiTMallocInterface_TESForm_RemoveAt(r4, (uint32_t)r5);
                        NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(r4);
                    }
                    v0 = r4;
                } else {
                    v0 = 0;
                }
                v1 = v0;
            }
        }
    }
    t6 = *(uint64_t*)(a0 + 0x30);
    if ((t6 != (uint64_t)0)) {
        t7 = *(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x14);
        if ((t7 != 0)) {
            v2 = 0;
            do {
                t8 = *(uint64_t*)(a0 + 0x30);
                if ((t8 != (uint64_t)0)) {
                    r9 = NiFormArray_GetFormAt((uint8_t*)t8, v2);
                    if (((uint64_t)r9 != (uint64_t)0)) {
                        *(uint64_t*)(r9 + 0x38) = (uint64_t)0;
                        ((void (*)(uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)((uint64_t*)(r9))[0]))(r9, 1);
                    }
                }
                v2 = (v2 + 1);
            } while ((v2 < t7));
            v3 = t7;
        } else {
            v3 = 0;
        }
        if ((*(uint64_t*)(a0 + 0x30) != (uint64_t)0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x30))))(*(uint64_t*)(a0 + 0x30), 1);
        }
    }
    t10 = *(uint64_t*)(a0 + 0x60);
    if ((t10 != (uint64_t)0)) {
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t10, false);
        *(uint64_t*)(a0 + 0x60) = (uint64_t)0;
        v4 = t10;
    } else {
        v4 = (uint64_t)0;
    }
    BSFixedString_dtor((a0 + 0x58));
    BSFixedString_dtor((a0 + 0x50));
    BSFixedString_dtor((a0 + 0x48));
    TESCondition_dtor((a0 + 0x20));
    TESForm_dtor(a0);
}
}   // namespace ns_TESIdleForm_dtor

// @f4 0x1405a85a0
namespace ns_TESIdleForm_InitializeData {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    uint8_t m28;
    uint8_t m28_hi; // +0x28
    unsigned char m2a; // +0x2a
    uint8_t pad2b[0x1];
    unsigned short m2c; // +0x2c
    uint8_t pad2e[0xa];
    void* m38; // +0x38
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_dtor(void*);
void* BSFixedString_operator_assign_BSFixedString(void*, void*);
void* BSFixedString_operator_assign_BSFixedString_2(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void TESIdleForm_InitializeData(Object* apArg1)
{
    __int64 tmp;
    apArg1->m28 = 0x0; apArg1->m28_hi = 0x0;
    apArg1->m2c = 0;
    apArg1->m2a = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    void* result = BSFixedString_ctor_char(&tmp, 0);
    BSFixedString_operator_assign_BSFixedString_2(&apArg1->m48, result);
    BSFixedString_dtor(&tmp);
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign_BSFixedString(&apArg1->m50, BSFixedString_QEmptyString_empty);
    void* result7 = BSFixedString_ctor_char(&tmp, 0);
    BSFixedString_operator_assign_BSFixedString_2(&apArg1->m58, result7);
    BSFixedString_dtor(&tmp);
}
}   // namespace ns_TESIdleForm_InitializeData

// @f4 0x1405a8660
namespace ns_TESIdleForm_ClearData {
// TESIdleForm virtual slot 8 (owner from the vtable). When the thread-local flag is set and form flag bit 3 is set,
// registers this idle with its parent's container; always finishes with the member at +0x20. Real names unknown.

extern __declspec(thread) bool TESDataHandler_bSaveLoad;

class TESIdleForm1405a8660;

struct IdleList;
int NiFormArray_GetIndexForForm(IdleList* list, TESIdleForm1405a8660* idle);

struct IdleParent
{
    void TESIdleForm_RemoveChildAtIndex(int index);

    char unk00[0x30];
    IdleList* list;   // 30
};

struct IdleMember
{
    void TESCondition_ClearAllConditionItems();
};

class TESIdleForm1405a8660
{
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

    bool IsFlagSet3() const { return (formFlags >> 3) & 1; }

    char unk08[0x10 - 0x08];
    uint32_t formFlags;                // 10
    char unk14[0x20 - 0x14];
    IdleMember member;        // 20
    char unk21[0x38 - 0x21];
    IdleParent* parent;       // 38
};

void TESIdleForm1405a8660::Unk08()
{
    if (TESDataHandler_bSaveLoad && IsFlagSet3()) {
        IdleParent* p = parent;
        if (p && p->list)
            p->TESIdleForm_RemoveChildAtIndex(NiFormArray_GetIndexForForm(p->list, this));
    }
    member.TESCondition_ClearAllConditionItems();
}
}   // namespace ns_TESIdleForm_ClearData

// @f4 0x1405a86e0
namespace ns_TESIdleForm_CreateDuplicateForm {
// src: RTTI (TESIdleForm). Builds a copy of this idle, remapping the two
// linked forms and every child through the given form map.

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, void* key, uint32_t seed);

struct RemapEntry
{
    void*       key;
    void*       value;
    RemapEntry* next;
};

struct RemapMap
{
    uint64_t    unk00;
    uint32_t    unk08;
    uint32_t    capacity;        // +0x0c
    uint32_t    freeCount;
    uint32_t    freeCursor;
    RemapEntry* chainEnd;        // +0x18
    uint64_t    unk20;
    RemapEntry* entries;         // +0x28

    bool Lookup(void* key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        RemapEntry* result = 0;
        if (entries) {
            RemapEntry* e = &entries[size_t(hash) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != chainEnd);
            }
        }
        bool ok = result != 0;
        if (ok)
            value = result->value;
        return ok;
    }

};

class IdleChild
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual IdleChild* Duplicate(bool deep, RemapMap* map);   // +0x60
};

struct IdleChildArray
{
    uint64_t    unk00;
    IdleChild** data;            // +0x08
    uint32_t    unk10;
    uint32_t    count;           // +0x14
    uint32_t    used;            // +0x18

    void SetAt(uint32_t i, IdleChild* child)
    {
        if (i >= count) {
            count = i + 1;
            if (child)
                ++used;
        } else if (child) {
            if (!data[i])
                ++used;
        } else if (data[i]) {
            --used;
        }
        data[i] = child;
    }
};

class TESForm
{
public:
    virtual ~TESForm();
};

class TESIdleForm : public TESForm
{
public:
    TESIdleForm* CreateDuplicateForm(bool deep, RemapMap* map);

    uint64_t        unk08[5];
    IdleChildArray* children;    // +0x30
    void*           parent;      // +0x38
    void*           previous;    // +0x40
};

TESForm*        TESForm_CreateDuplicateForm(TESIdleForm* form);
void            NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(IdleChildArray* list);
IdleChildArray* TESIdleForm_CreateChildArray(TESIdleForm* form);
void            NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetSize(IdleChildArray* list, uint32_t count);

TESIdleForm* TESIdleForm::CreateDuplicateForm(bool deep, RemapMap* map)
{
    TESIdleForm* copy = dynamic_cast<TESIdleForm*>(TESForm_CreateDuplicateForm(this));

    void* mapped;
    if (!map->Lookup(parent, mapped) || !mapped)
        mapped = parent;
    copy->parent = mapped;

    if (!map->Lookup(previous, mapped) || !mapped)
        mapped = previous;
    copy->previous = mapped;

    if (children) {
        NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(children);
        uint32_t count = children->count;
        IdleChildArray* list = TESIdleForm_CreateChildArray(copy);
        NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetSize(list, count);
        for (uint32_t i = 0; i < count; ++i)
            list->SetAt(i, children->data[i]->Duplicate(deep, map));
    }
    return copy;
}
}   // namespace ns_TESIdleForm_CreateDuplicateForm

// @f4 0x1405a8900
namespace ns_TESIdleForm_Load {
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
    CHUNK_CTDA = 0x41445443,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_ENAM = 0x4D414E45,
    CHUNK_GNAM = 0x4D414E47,
};

class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(size_t size, size_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS_2;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS_2) { etMemContextS_2 = type; }
    void Restore() { etMemContextS_2 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void LoadData(TESFile* file, void* data, uint16_t size); // copies the chunk into data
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

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)
    BSFixedString* BSFixedString_ctor_char(const char* string);             // constructor
    BSFixedString& BSFixedString_operator_assign_BSFixedString_2(BSFixedString& other);           // move assignment
    void BSFixedString_dtor();                                         // destructor

    const char* m_data;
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
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

// src: symbol map (TESCondition::Load)
class TESCondition
{
public:
    void Load(TESFile* file);

    void* m_head;       // 00
};

class TESIdleForm;

// src: symbol map (TESIdleManager::AddLoadedIdle)
class TESIdleManager
{
public:
    void AddLoadedIdle(TESIdleForm* idle);
};

extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_30;                            // the idle manager

// src: reasoned name (ANAM: parent and previous idle form IDs)
union IdleIDs { uint64_t all; struct { uint32_t parent; uint32_t previous; } id; };

// src: RTTI (TESIdleForm)
class TESIdleForm : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    TESCondition m_conditions;          // 20 CTDA
    uint8_t m_data[6];                  // 28 DATA
    uint8_t pad2e[0x38 - 0x2e];
    TESIdleForm* m_parent;              // 38 ANAM
    TESIdleForm* m_previous;            // 40 ANAM
    BSFixedString m_behaviorGraph;      // 48 DNAM
    BSFixedString m_animEventName;      // 50 ENAM
    BSFixedString m_animFileName;       // 58 GNAM
};

// src: symbol map (TESIdleForm::Load)
bool TESIdleForm::Load(TESFile* file)
{
    if (file->GetTESForm() != 0x51)
        return false;
    LoadForm(file);
    ChunkID chunk = file->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(file);
            break;
        case CHUNK_DATA:
            LoadData(file, m_data, sizeof(m_data));
            break;
        case CHUNK_CTDA:
            m_conditions.Load(file);
            break;
        case CHUNK_ANAM: {
            IdleIDs ids;
            memset(&ids, 0, sizeof(ids));
            file->GetChunkData(&ids, sizeof(ids));
            m_parent = (TESIdleForm*)(uintptr_t)ids.id.parent;
            m_previous = (TESIdleForm*)(uintptr_t)ids.id.previous;
            BSTSingletonSDMBase_pinstanceS_30->AddLoadedIdle(this);
            break;
        }
        case CHUNK_DNAM: {
            char buffer[0x104];
            buffer[0] = 0;
            file->GetChunkData(buffer, sizeof(buffer));
            if (buffer[0]) {
                BSFixedString name;
                m_behaviorGraph.BSFixedString_operator_assign_BSFixedString_2(*name.BSFixedString_ctor_char(buffer));
                name.BSFixedString_dtor();
            }
            break;
        }
        case CHUNK_ENAM: {
            char buffer[0x104];
            buffer[0] = 0;
            file->GetChunkData(buffer, sizeof(buffer));
            if (buffer[0]) {
                BSFixedString name;
                m_animEventName.BSFixedString_operator_assign_BSFixedString_2(*name.BSFixedString_ctor_char(buffer));
                name.BSFixedString_dtor();
            }
            break;
        }
        case CHUNK_GNAM: {
            char buffer[0x104];
            buffer[0] = 0;
            file->GetChunkData(buffer, sizeof(buffer));
            if (buffer[0]) {
                BSFixedString name;
                m_animFileName.BSFixedString_operator_assign_BSFixedString_2(*name.BSFixedString_ctor_char(buffer));
                name.BSFixedString_dtor();
            }
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(file);
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->GetTESChunk();
    }
    return true;
}
}   // namespace ns_TESIdleForm_Load

// @f4 0x1405a8c90
namespace ns_TESIdleForm_InitItemImpl {
// src: RTTI .?AVTESForm@@ (stand-in): flags at +0x10; slot 26 (vtable offset 0xD0) describes the form.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual const char* Describe(char* buffer, uint32_t size);  // 26

    char unk08[0x08];        // 08
    uint32_t flags;          // 10 (bit 3: deleted)
    char unk14[0x0C];        // 14
};

void TESCondition_InitItem(void* conditions, TESForm* form);   // initialises the conditions
void* TESForm_GetFile(TESForm* form, int32_t unk);       // the form's id map
void TESForm_AddCompileIndex(uint32_t* formID, void* map);       // remaps a form id
TESForm* TESForm_GetFormByNumericID(uint32_t formID);               // looks a form up
void BSFixedString_QLength(void* part);                        // refreshes the part at +0x48
void TESForm_SetInitialized(TESForm* form, bool unk);           // finishes initialising the form

// src: RTTI .?AVTESIdleForm@@ (a TESForm)
class TESIdleForm : public TESForm {
public:
    char conditions[0x18];     // 20
    TESIdleForm* parent;       // 38 (a form id until initialised)
    TESIdleForm* previous;     // 40 (a form id until initialised)
    char unk48[0x08];          // 48

    void InitItemImpl();
};

inline bool TESIdleBit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: RTTI .?AVTESIdleForm@@; the real name is not known yet (it initialises the idle after loading).
// Unless deleted: initialises the conditions, resolves the parent and previous idle ids (describing the idle when an
// id does not name an idle), refreshes the part at +0x48 and finishes initialising.
void TESIdleForm::InitItemImpl()
{
    if (TESIdleBit(flags, 3)) {
        return;
    }
    TESCondition_InitItem(conditions, this);
    uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(parent));
    if (formID) {
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(this, -1));
        TESIdleForm* idle = dynamic_cast<TESIdleForm*>(TESForm_GetFormByNumericID(formID));
        if (!idle) {
            char description[0x200];
            Describe(description, sizeof(description));
        }
        parent = idle;
    }
    formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(previous));
    if (formID) {
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(this, -1));
        TESIdleForm* idle = dynamic_cast<TESIdleForm*>(TESForm_GetFormByNumericID(formID));
        if (!idle) {
            char description[0x200];
            Describe(description, sizeof(description));
        }
        previous = idle;
        BSFixedString_QLength(unk48);
    }
    TESForm_SetInitialized(this, true);
}
}   // namespace ns_TESIdleForm_InitItemImpl

// @f4 0x1405a8f40
namespace ns_TESIdleForm_FixNextIdles {
// src: PC_PDB_2019 0x1405a8f40
// v2: NiTLargeArray Compact mangling; loop-restart instead of recurse; self local for seating.

class TESForm;

template <class T>
class NiTMallocInterface {};

template <class T, class TAlloc>
class NiTLargeArray {
public:
	void** __vftable;
	T* m_pBase;
	unsigned int m_uiMaxSize;
	unsigned int m_uiSize;
	unsigned int m_uiESize;
	unsigned int m_uiGrowBy;

	void Compact();
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> > {};

class NiFormArray : public NiTLargePrimitiveArray<TESForm*> {
public:
	void InsertFormAt(unsigned int aiIndex, TESForm* apForm);
};

class TESForm {
public:
	virtual ~TESForm();
	virtual void V001();
	virtual void V002();
	virtual void V003();
	virtual void V004();
	virtual void V005();
	virtual void V006();
	virtual void V007();
	virtual void V008();
	virtual void V009();
	virtual void V010();
	virtual void V011();
	virtual void V012();
	virtual void V013();
	virtual void V014();
	virtual void V015();
	virtual void V016();
	virtual void V017();
	virtual void V018();
	virtual void V019();
	virtual void V020();
	virtual void V021();
	virtual void V022();
	virtual void V023();
	virtual void V024();
	virtual void V025();
	virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;

	char _pad08[0x18];
};

class TESIdleForm : public TESForm {
public:
	char _pad20[0x20];
	TESIdleForm* pPrevIdle;

	void FixNextIdles(NiFormArray* apArray);
};

extern void* __RTDynamicCast(
	void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);
extern char TESForm_RTTI_Type_Descriptor;
extern char TESIdleForm_RTTI_Type_Descriptor;

void TESIdleForm::FixNextIdles(NiFormArray* apArray)
{
	if (!apArray) {
		return;
	}

	TESIdleForm* self = this;
	NiFormArray* array = apArray;
	char tempstring[0x200];

	for (;;) {
		unsigned int missing = 0;
		unsigned int index = 0xffffffff;
		unsigned int nextIndex = 0xffffffff;
		TESIdleForm* next = 0;
		unsigned int size = array->m_uiSize;

		for (unsigned int i = 0; i < size; ++i) {
			TESForm* form = array->m_pBase[i];
			TESIdleForm* idle = reinterpret_cast<TESIdleForm*>(
				__RTDynamicCast(form, 0, &TESForm_RTTI_Type_Descriptor, &TESIdleForm_RTTI_Type_Descriptor, 0));
			if (idle) {
				if (idle == self) {
					index = i;
				} else if (idle->pPrevIdle == self) {
					if (!next) {
						next = idle;
						nextIndex = i;
					} else {
						self->GetFormDetailedString(tempstring, 0x200);
					}
				}
			} else {
				++missing;
			}
		}

		if (index == 0xffffffff || nextIndex == 0xffffffff || nextIndex == index + 1) {
			return;
		}

		if (nextIndex >= array->m_uiSize) {
			array->m_uiSize = nextIndex + 1;
		} else if (array->m_pBase[nextIndex]) {
			--array->m_uiESize;
		}
		array->m_pBase[nextIndex] = 0;
		array->Compact();
		if (nextIndex < index) {
			++missing;
		}
		index -= missing;
		array->InsertFormAt(index + 1, next);
		array->Compact();
		self = next;
	}
}
}   // namespace ns_TESIdleForm_FixNextIdles

// @f4 0x1405a90d0
namespace ns_TESIdleForm_CheckParents {
// src: PC_PDB_2019 0x1405a90d0
// Verifies the parent-chain bookkeeping and every child idle of an idle form.

class TESForm {
public:
    virtual ~TESForm() {}
};

class NiFormArray;

class TESIdleForm : public TESForm {
public:
    bool CheckParents(NiFormArray* apParentArray);

private:
    unsigned char pad_[0x28];
    NiFormArray* pChildIdles;      // +0x30
    TESIdleForm* pParentIdle;      // +0x38
    TESIdleForm* pPrevIdle;        // +0x40
};

class NiFormArray {
public:
    int GetIndexForForm(TESForm* apForm);   // NiFormArray_GetIndexForForm

    void** vptr_;
    void* data_;
    unsigned char pad_[4];
    int count_;           // +0x14
};

extern "C" void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(void* array);

inline void DebugName(void* object, char* buffer, unsigned int size)
{{
    void** table = *(void***)object;
    ((void (*)(void*, char*, unsigned int))table[0x1a])(object, buffer, size);
}}

bool TESIdleForm::CheckParents(NiFormArray* apParentArray)
{
    if (!apParentArray)
        return false;

    char tempstring[0x200];
    bool succeeded = true;

    if (pParentIdle && pParentIdle->pChildIdles != apParentArray) {
        DebugName(this, tempstring, 0x200);
        succeeded = false;
    }

    unsigned int index = apParentArray->GetIndexForForm(this);
    if (index == -1) {
        DebugName(this, tempstring, 0x200);
        succeeded = false;
    }

    if (pPrevIdle) {
        if (index != 0) {
            TESForm** forms = (TESForm**)apParentArray->data_;
            if (forms[index - 1] == pPrevIdle)
                goto afterPrev;
        }
        DebugName(this, tempstring, 0x200);
        TESForm** forms = (TESForm**)apParentArray->data_;
        pPrevIdle = (TESIdleForm*)forms[index - 1];
        succeeded = false;
    }
afterPrev:
    if (pChildIdles) {
        NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(pChildIdles);
        unsigned int uiCount = pChildIdles->count_; size_t n = 0; if (uiCount) n = uiCount;
        if (uiCount) {
            int off = 0;
            do {
                TESForm* form = *(TESForm**)((unsigned char*)pChildIdles->data_ + off);
                TESIdleForm* child = dynamic_cast<TESIdleForm*>(form);
                if (child) {
                    if (!child->CheckParents(pChildIdles)) succeeded = false;
                }
                off += 8;
            } while (--n);
        }
    }
    return succeeded;
}
}   // namespace ns_TESIdleForm_CheckParents

// @f4 0x1405a9290
namespace ns_TESIdleForm_CheckIdleEvent {
extern "C" {
    int32_t BSFixedString_QLength(void* param_rcx);
}

extern "C" bool TESIdleForm_CheckIdleEvent(void* param_rcx)
{
    void* target = (void*)((uintptr_t)param_rcx + 0x50);
    int32_t result = BSFixedString_QLength(target);

    return (result != 0);
}
}   // namespace ns_TESIdleForm_CheckIdleEvent

// @f4 0x1405a92b0
namespace ns_TESIdleForm_GetIdleToPlay {
struct ConditionalNode;
struct EvaluationContext;
struct ConditionList
{
    void* first;
    uint16_t conditionFlags;
    uint8_t selectionFlags;

    bool TESCondition_IsTrue_ConditionCheckParams(const EvaluationContext& context) const;

    bool UsesSelection() const { return (selectionFlags & 8) ? true : false; }
    bool IsContainerOnly() const { return (selectionFlags & 2) ? true : false; }
};

struct NameReference
{
    uint32_t BSFixedString_QLength() const;
};

struct SelectedNode
{
    const ConditionalNode* node;
    const void* selection;

    bool Matches(const ConditionalNode* candidate) const
    {
        return node == candidate;
    }
};

struct SelectionIterator
{
    const SelectedNode* entry;
    explicit SelectionIterator(const SelectedNode* pointer) : entry(pointer) {}

    SelectedNode operator*() const { return *entry; }
    void operator++() { ++entry; }
    bool operator!=(const SelectionIterator& other) const { return entry != other.entry; }
};

struct SelectedNodes
{
    uint32_t capacityAndFlags;
    union
    {
        SelectedNode* allocated;
        SelectedNode inlineEntry;
    };
    uint32_t count;

    const SelectedNode* Data() const
    {
        return capacityAndFlags & 0x80000000u ? &inlineEntry : allocated;
    }

    SelectionIterator Begin() const
    {
        const SelectedNode* address;
        if (count == 0)
            address = 0;
        else
            address = Data();
        return SelectionIterator(address);
    }

    SelectionIterator End() const
    {
        const SelectedNode* address;
        if (count == 0)
            address = 0;
        else
            address = Data() + count;
        return SelectionIterator(address);
    }

};

struct ConditionalNode
{
    uint8_t header[0x10];
    uint32_t flags;
    uint32_t nodeState;
    void* parent;
    ConditionList conditions;
    void* children;
    void* childState[3];
    NameReference name;

    bool IsDisabled() const { return (flags & (1u << 5)) ? true : false; }

    ConditionalNode* TESIdleForm_GetChildIdleToPlay(const EvaluationContext& context, const SelectedNodes* selected);
    ConditionalNode* TESIdleForm_GetIdleToPlay(const EvaluationContext& context, const SelectedNodes* selected);
};

ConditionalNode* ConditionalNode::TESIdleForm_GetIdleToPlay(const EvaluationContext& context, const SelectedNodes* selected)
{
    ConditionalNode* result = 0;
    if (!IsDisabled() && conditions.TESCondition_IsTrue_ConditionCheckParams(context))
    {
        if (name.BSFixedString_QLength() || conditions.UsesSelection() || conditions.IsContainerOnly())
        {
            bool contains = false;
            if (selected)
            {
                for (SelectionIterator current = selected->Begin(), end = selected->End();
                    current != end; ++current)
                {
                    SelectedNode entry = *current;
                    contains = entry.Matches(this);
                    if (contains)
                        break;
                }
            }
            if (!contains)
                result = this;
        }
        if (!conditions.IsContainerOnly())
        {
            ConditionalNode* child = TESIdleForm_GetChildIdleToPlay(context, selected);
            if (child)
                result = child;
        }
    }
    return result;
}
}   // namespace ns_TESIdleForm_GetIdleToPlay

// @f4 0x1405a93b0
namespace ns_TESIdleForm_GetChildIdleToPlay {
extern "C" void* NiFormArray_GetFormAt(void* self, uint32_t index);
extern "C" void* TESIdleForm_GetIdleToPlay(void* self, void* a, void* b);

struct Cls {
    uint8_t unk00[0x30];
    void* unk30;
};

struct Cls_30 {
    uint8_t unk00[0x14];
    uint32_t count;
};

extern "C" void* TESIdleForm_GetChildIdleToPlay(Cls* self, void* a, void* b)
{
    void* result = nullptr;
    void* p = self->unk30;
    if (p != nullptr) {
        uint32_t count = static_cast<Cls_30*>(p)->count;
        if (count != 0) {
            uint32_t i = 0;
            do {
                void* q = self->unk30;
                if (q != nullptr) {
                    void* r = NiFormArray_GetFormAt(q, i);
                    if (r != nullptr) {
                        result = TESIdleForm_GetIdleToPlay(r, a, b);
                        if (result != nullptr) {
                            break;
                        }
                    }
                }
                ++i;
            } while (i < count);
        }
    }
    return result;
}
}   // namespace ns_TESIdleForm_GetChildIdleToPlay

// @f4 0x1405a9450
namespace ns_TESIdleForm_CheckConditions {
// src: PC_PDB_2019 0x1405a9450

class TESObjectREFR;
class NiFormArray;

class TESCondition
{
public:
    bool IsTrue(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef) const;

private:
    uint32_t m_unk00;
    uint32_t m_unk04;
};

struct IDLE_DATA
{
    uint32_t m_unk00;
    uint32_t m_unk04;
};

class TESForm
{
public:
    virtual void Unk00();

private:
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
};

class TESIdleForm : public TESForm
{
public:
    bool CheckConditions(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, bool abRecurseUp) const;

private:
    TESCondition Conditions;
    IDLE_DATA data;
    NiFormArray* pChildIdles;
    TESIdleForm* pParentIdle;
};
bool TESIdleForm::CheckConditions(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, bool abRecurseUp) const
{
    if (Conditions.IsTrue(apActionRef, apTargetRef))
    {
        if (abRecurseUp && pParentIdle)
        {
            bool bResult = pParentIdle->CheckConditions(apActionRef, apTargetRef, abRecurseUp);
            return bResult;
        }

        return true;
    }

    return false;
}
}   // namespace ns_TESIdleForm_CheckConditions

// @f4 0x1405a94c0
namespace ns_TESIdleForm_GetChildCount {
struct Obj {
    char m_pad_0x0[0x30];
    char* m_value;
};

int TESIdleForm_GetChildCount(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x14) : 0; }
}   // namespace ns_TESIdleForm_GetChildCount

// @f4 0x1405a94e0
namespace ns_TESIdleForm_GetChildByIndex_TESIdleForm {
struct TESIdleForm_GetChildByIndex_TESIdleForm_Object;
uint32_t NiFormArray_GetFormAt(TESIdleForm_GetChildByIndex_TESIdleForm_Object* object);

// Reasoned: NiFormArray_GetFormAt of the object at 0x30, or 0.
struct TESIdleForm_GetChildByIndex_TESIdleForm_Owner
{
    uint32_t TESIdleForm_GetChildByIndex_TESIdleForm() const;

    uint8_t         unk00[0x30];
    TESIdleForm_GetChildByIndex_TESIdleForm_Object* object; // 0x30
};

uint32_t TESIdleForm_GetChildByIndex_TESIdleForm_Owner::TESIdleForm_GetChildByIndex_TESIdleForm() const
{
    return object ? NiFormArray_GetFormAt(object) : 0;
}
}   // namespace ns_TESIdleForm_GetChildByIndex_TESIdleForm

// @f4 0x1405a9500
namespace ns_TESIdleForm_GetChildByIndex_TESIdleForm_2 {
struct TESIdleForm_GetChildByIndex_TESIdleForm_2_Object;
uint32_t NiFormArray_GetFormAt(TESIdleForm_GetChildByIndex_TESIdleForm_2_Object* object);

// Reasoned: NiFormArray_GetFormAt of the object at 0x30, or 0.
struct TESIdleForm_GetChildByIndex_TESIdleForm_2_Owner
{
    uint32_t TESIdleForm_GetChildByIndex_TESIdleForm_2() const;

    uint8_t         unk00[0x30];
    TESIdleForm_GetChildByIndex_TESIdleForm_2_Object* object; // 0x30
};

uint32_t TESIdleForm_GetChildByIndex_TESIdleForm_2_Owner::TESIdleForm_GetChildByIndex_TESIdleForm_2() const
{
    return object ? NiFormArray_GetFormAt(object) : 0;
}
}   // namespace ns_TESIdleForm_GetChildByIndex_TESIdleForm_2

// @f4 0x1405a9520
namespace ns_TESIdleForm_GetIndexForChild {
struct TESIdleForm_GetIndexForChild_Object;
int32_t NiFormArray_GetIndexForForm(TESIdleForm_GetIndexForChild_Object* object);

// Reasoned: NiFormArray_GetIndexForForm of the object at 0x30, or -1.
struct TESIdleForm_GetIndexForChild_Owner
{
    int32_t TESIdleForm_GetIndexForChild() const;

    uint8_t               unk00[0x30];
    TESIdleForm_GetIndexForChild_Object* object; // 0x30
};

int32_t TESIdleForm_GetIndexForChild_Owner::TESIdleForm_GetIndexForChild() const
{
    return object ? NiFormArray_GetIndexForForm(object) : -1;
}
}   // namespace ns_TESIdleForm_GetIndexForChild

// @f4 0x1405a9540
namespace ns_TESIdleForm_InsertChildAtIndex {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class NiFormArray {
public:
    NiFormArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1) {
        m_uiMaxSize = uiMaxSize;
        m_uiGrowBy = uiGrowBy;
        m_uiSize = 0;
        m_uiESize = 0;
        m_pBase = nullptr;
    }
    virtual ~NiFormArray();

    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory);

    unsigned int GetSize() const { return m_uiSize; }
    TESForm* GetFormAt(unsigned int auiIndex) const;
    void InsertFormAt(unsigned int auiIndex, TESForm* apForm);

    TESForm** m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

class TESIdleForm : public TESForm {
public:
    void InsertChildAtIndex(unsigned int aiIndex, TESIdleForm* apNewChild);

    TESIdleForm* GetChildIdle(unsigned int auiIndex) const {
        return pChildIdles ? static_cast<TESIdleForm*>(pChildIdles->GetFormAt(auiIndex)) : nullptr;
    }

    void* Conditions;              // +0x20, TESCondition
    void* data;                    // +0x28, IDLE_DATA
    NiFormArray* pChildIdles;      // +0x30
    TESIdleForm* pParentIdle;      // +0x38
    TESIdleForm* pPrevIdle;        // +0x40
};

// src: PC_PDB_2019 0x1405a9540
void TESIdleForm::InsertChildAtIndex(unsigned int aiIndex, TESIdleForm* apNewChild)
{
    if (apNewChild) {
        if (!pChildIdles) {
            pChildIdles = new NiFormArray;
        }
        if (aiIndex == static_cast<unsigned int>(-1)) {
            aiIndex = pChildIdles->GetSize() + 1;
        }
        apNewChild->pParentIdle = this;
        apNewChild->pPrevIdle = aiIndex ? GetChildIdle(aiIndex - 1) : nullptr;
        TESIdleForm* pNextIdle = GetChildIdle(aiIndex);
        if (pNextIdle) {
            pNextIdle->pPrevIdle = apNewChild;
        }
        pChildIdles->InsertFormAt(aiIndex, apNewChild);
    }
}
}   // namespace ns_TESIdleForm_InsertChildAtIndex

// @f4 0x1405a9640
namespace ns_TESIdleForm_InsertChildAfterIdle {
class TESForm
{
public:
    virtual void v0();
    char pad08[0x20 - 8];
};

class NiFormArray
{
public:
    int GetIndexForForm(TESForm* apForm);
};

class TESIdleForm : public TESForm
{
public:
    void InsertChildAfterIdle(TESIdleForm* apPrevIdle, TESIdleForm* apNewChild);
    int GetChildIndex(TESIdleForm* apIdle) { int r = -1; if (pChildIdles) r = pChildIdles->GetIndexForForm(apIdle); return r; }
    void InsertChildAtIndex(uint32_t auiIndex, TESIdleForm* apChild);

    char pad20[0x30 - 0x20];
    NiFormArray* pChildIdles;       // 0x30
};

// src: PC_PDB_2019 0x1405a9640
void TESIdleForm::InsertChildAfterIdle(TESIdleForm* apPrevIdle, TESIdleForm* apNewChild)
{
    if (apNewChild)
    {
        uint32_t index = 0;
        if (apPrevIdle)
        {
            int found = -1;
            if (pChildIdles)
                found = pChildIdles->GetIndexForForm(apPrevIdle);
            index = found;
            if (found != -1)
                index = found + 1;
        }
        InsertChildAtIndex(index, apNewChild);
    }
}
}   // namespace ns_TESIdleForm_InsertChildAfterIdle

// @f4 0x1405a96a0
namespace ns_TESIdleForm_RemoveChildAtIndex {
uint64_t NiFormArray_GetFormAt(uint64_t, uint64_t);
void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(uint64_t);

void TESIdleForm_RemoveChildAtIndex(int64_t argument1,uint32_t argument2)

{
  int64_t value1;
  uint32_t value2;
  int64_t value3;
  uint64_t value4;

  if (*(int64_t *)(argument1 + 0x30) != 0) {
    value3 = NiFormArray_GetFormAt((uint64_t)(*(int64_t *)(argument1 + 0x30)),(uint64_t)(argument2 + 1));
    value4 = 0;
    if (*(int64_t *)(argument1 + 0x30) != 0) {
      value4 = NiFormArray_GetFormAt((uint64_t)(*(int64_t *)(argument1 + 0x30)),(uint64_t)(argument2 - 1));
    }
    if (value3 != 0) {
      *(uint64_t *)(value3 + 0x40) = value4;
    }
    value3 = *(int64_t *)(argument1 + 0x30);
    if (argument2 < *(uint32_t *)(value3 + 0x14)) {
      value1 = *(int64_t *)(*(int64_t *)(value3 + 8) + (uint64_t)argument2 * 8);
      *(uint64_t *)(*(int64_t *)(value3 + 8) + (uint64_t)argument2 * 8) = 0;
      if (value1 != 0) {
        *(int *)(value3 + 0x18) = *(int *)(value3 + 0x18) + -1;
      }
      value2 = *(int *)(value3 + 0x14) - 1;
      if (argument2 == value2) {
        *(uint32_t *)(value3 + 0x14) = value2;
      }
    }
    NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact((uint64_t)(*(uint64_t *)(argument1 + 0x30)));
  }
  return;
}
}   // namespace ns_TESIdleForm_RemoveChildAtIndex

// @f4 0x1405a9740
namespace ns_TESIdleForm_RemoveChild {
uint64_t NiFormArray_GetIndexForForm(uint64_t);
uint64_t TESIdleForm_RemoveChildAtIndex(uint64_t, uint32_t);

void TESIdleForm_RemoveChild(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value131 == 0)) {
            const uint64_t callResult221 = NiFormArray_GetIndexForForm(value131);
            TESIdleForm_RemoveChildAtIndex(arg1, static_cast<uint32_t>(callResult221));
        }
    }
}
}   // namespace ns_TESIdleForm_RemoveChild

// @f4 0x1405a9780
namespace ns_TESIdleForm_ContainsChild {
// Tells whether an idle is this idle or one of the idles below it in the idle tree.

class TESForm;

// An array of forms.  src: RTTI (NiFormArray)
class NiFormArray {
public:
    // src: PC_PDB_2019 (NiFormArray::GetFormAt)
    TESForm* GetFormAt(uint32_t index) const;
    uint32_t GetSize() const { return size; }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t size;
};

class TESForm {
};

// src: RTTI (TESIdleForm)
class TESIdleForm : public TESForm {
public:
    bool ContainsChild(TESIdleForm* idle);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiFormArray* childIdles;
};

// src: PC_PDB_2019 0x1405a9780
bool TESIdleForm::ContainsChild(TESIdleForm* idle)
{
    if (idle) {
        if (idle == this) {
            return true;
        }
        uint32_t count = 0;
        if (childIdles) {
            count = childIdles->GetSize();
        }
        for (uint32_t i = 0; i < count; ++i) {
            if (childIdles) {
                TESIdleForm* child = static_cast<TESIdleForm*>(childIdles->GetFormAt(i));
                if (child && child->ContainsChild(idle)) {
                    return true;
                }
            }
        }
        return false;
    }
    return false;
}
}   // namespace ns_TESIdleForm_ContainsChild

// @f4 0x1405a9820
namespace ns_TESIdleForm_DetachFromParent {
struct A9820Object;

// A table of object slots: the slots, the used length and the number of filled slots.
struct A9820Table {
    void* unk00;                  // 00
    A9820Object** slots;          // 08
    uint32_t unk10;               // 10
    uint32_t length;              // 14
    uint32_t filled;              // 18
};

// What an object is filed under: the table at +0x30.
struct A9820Holder {
    char unk00[0x30];             // 00
    A9820Table* table;            // 30
};

// An object kept in a slot table.
struct A9820Object {
    char unk00[0x2A];             // 00
    uint8_t flags;                // 2A (bit 0: filed in the manager's table)
    char unk2B[0x0D];             // 2B
    A9820Holder* holder;          // 38
    void* link;                   // 40
};

extern void* BSTSingletonSDMBase_pinstanceS_30;  // the object manager

A9820Table* TESIdleManager_GetLooseIdleArray(void* manager, A9820Object* object);   // the manager's table for an object
uint32_t NiFormArray_GetIndexForForm(A9820Table* table, A9820Object* object);  // the object's slot, or -1
void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(A9820Table* table);                           // compacts the table
void TESIdleManager_RemoveAsActionRoot(void* manager, A9820Object* object);          // drops an unfiled object

// Empties a slot (shortening the table when it is the last one) and compacts the table.
__forceinline void A9820Remove(A9820Table* table, uint32_t index)
{
    if (index < table->length) {
        A9820Object* old = table->slots[index];
        table->slots[index] = NULL;
        if (old) {
            --table->filled;
        }
        const uint32_t last = table->length - 1;
        if (index == last) {
            table->length = last;
        }
    }
    NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact(table);
}

// src: reasoned name (unfiles an object; the real name is not known yet).
// Takes the object out of the table it is filed in: the manager's table (clearing its flag) or its holder's table
// (handing its link to whatever then sits in the slot); an object with neither is dropped by the manager.
void TESIdleForm_DetachFromParent(A9820Object* object)
{
    if (object->flags & 1) {
        A9820Table* table = TESIdleManager_GetLooseIdleArray(BSTSingletonSDMBase_pinstanceS_30, object);
        const uint32_t index = NiFormArray_GetIndexForForm(table, object);
        if (index != 0xFFFFFFFF) {
            A9820Remove(table, index);
        }
        object->flags &= ~1;
        return;
    }
    A9820Holder* holder = object->holder;
    if (holder) {
        A9820Table* table = holder->table;
        const uint32_t index = NiFormArray_GetIndexForForm(table, object);
        if (index != 0xFFFFFFFF) {
            A9820Remove(table, index);
            object->holder = NULL;
            A9820Object* next = table->slots[index];
            if (next) {
                next->link = object->link;
                object->link = NULL;
            }
        }
    } else {
        TESIdleManager_RemoveAsActionRoot(BSTSingletonSDMBase_pinstanceS_30, object);
    }
}
}   // namespace ns_TESIdleForm_DetachFromParent

// @f4 0x1405a9940
namespace ns_TESIdleForm_SetFormEditorID {
extern char string_2[];

namespace MemoryManager {
struct AutoScrapBuffer {
	char* buffer;
	AutoScrapBuffer(size_t size, size_t align) throw();
	~AutoScrapBuffer() throw();
};
}

class DynamicMemoryManagementPol;

template <typename T, int N, typename Policy>
struct BSStringT {
	char* pString;
	unsigned short len;
	unsigned short cap;
	bool Set(const char* str, size_t n) throw();
};

struct TESIdleForm {
	char pad[0x58];
	BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
	virtual bool SetFormEditorID(const char* apEditorID);
};

// src: PC_PDB_2019 0x1405a9940
bool TESIdleForm::SetFormEditorID(const char* apEditorID)
{
	size_t size = strlen(apEditorID) + 1;
	MemoryManager::AutoScrapBuffer scrap(size, 8);
	char* pbuffer = scrap.buffer;
	strcpy_s(pbuffer, size, apEditorID);
	BSStringT<char, -1, DynamicMemoryManagementPol>* editorID = &cFormEditorID;
	const char* current = editorID->pString;
	if (!current)
		current = string_2;
	if ((pbuffer && _stricmp(current, pbuffer) != 0) || (!pbuffer && editorID->pString)) {
		editorID->Set(pbuffer, 0);
		return true;
	}
	return false;
}
}   // namespace ns_TESIdleForm_SetFormEditorID

// @f4 0x1405a9a10
namespace ns_lambda_55881a6c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_55881a6c_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_55881a6c_operator_call

// @f4 0x1405a9aa0
namespace ns_lambda_4a9cfc83_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_4a9cfc83_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_4a9cfc83_operator_call

// @f4 0x1405a9ac0
namespace ns_lambda_4a9cfc83_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_4a9cfc83_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_4a9cfc83_helper_func_cdecl

// @f4 0x1405a9b10
namespace ns_ConcreteFormFactory_TESIdleForm_81_ctor {
class TESForm;
class TESIdleForm;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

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
ConcreteFormFactory<TESIdleForm, 81>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(81, this);
}
}   // namespace ns_ConcreteFormFactory_TESIdleForm_81_ctor

// @f4 0x1405a9b60
namespace ns_ConcreteFormFactory_TESIdleForm_81_dtor {
class TESForm;
class TESIdleForm;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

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
ConcreteFormFactory<TESIdleForm, 81>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(81);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESIdleForm_81_dtor

// @f4 0x1405a9bc0
namespace ns_ConcreteFormFactory_TESIdleForm_81_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESIdleForm_81_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESIdleForm; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESIdleForm(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESIdleForm_81_vftable;
    IFormFactory_UnregisterFormFactory(81);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESIdleForm_81_scalar_deleting_dtor

// @f4 0x1405a9c30
namespace ns_TESIdleForm_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESIdleForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESIdleForm_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESIdleForm_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESIdleForm_scalar_deleting_dtor

// @f4 0x1405a9c90
namespace ns_ConcreteFormFactory_TESIdleForm_81_Create {
class MemoryManager;
class TESIdleForm;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESIdleForm* TESIdleForm_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESIdleForm, static_cast<ENUM_FORM_ID>(81)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESIdleForm* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESIdleForm* ConcreteFormFactory<TESIdleForm, static_cast<ENUM_FORM_ID>(81)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x70;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return TESIdleForm_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESIdleForm_81_Create

// @f4 0x1405a9ce0
namespace ns_TESIdleForm_CreateChildArray {
// src: PC_PDB_2019 0x1405a9ce0
// Returns the child-idle array, allocating a fresh NiFormArray when the cached pointer is null.

class MemoryManager {
public:
	void* Allocate(size_t aSize, unsigned int auiAlignment, bool abAligned);

protected:
	static void UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
	friend class NiFormArray;
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;
extern unsigned MemoryManager_Instance_uiinitFence_global;
extern void* NiFormArray_vftable;

class NiFormArray {
public:
	void** __vftable;
	void* m_pBase;
	unsigned int m_uiMaxSize;
	unsigned int m_uiSize;
	unsigned int m_uiESize;
	unsigned int m_uiGrowBy;

	static void* operator new(size_t aSize) throw()
	{
		if (MemoryManager_Instance_uiinitFence_global != 2) {
			MemoryManager::UpdateInitState(
				reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
		}
		return MemoryManager_Instance_cbuffer_global.Allocate(aSize, 0, false);
	}

	static void operator delete(void*) throw() {}

	NiFormArray()
	{
		m_uiMaxSize = 0;
		m_uiSize = 0;
		m_uiESize = 0;
		m_pBase = 0;
		m_uiGrowBy = 1;
		__vftable = reinterpret_cast<void**>(&NiFormArray_vftable);
	}
};

class TESForm {
public:
	char _pad[0x20];
};

class TESIdleForm : public TESForm {
public:
	char _pad20[0x10];
	NiFormArray* pChildIdles;

	NiFormArray* CreateChildArray();
};

NiFormArray* TESIdleForm::CreateChildArray()
{
	if (pChildIdles) {
		return pChildIdles;
	}
	return (pChildIdles = new NiFormArray);
}
}   // namespace ns_TESIdleForm_CreateChildArray

// @f4 0x1405a9db0
namespace ns_TESIdleForm_GetFormEditorID {
extern const char string_2[]; // ""

// Reasoned: the name at 0x60, or "" when there is none.
struct TESIdleForm_GetFormEditorID_Object
{
    const char* TESIdleForm_GetFormEditorID() const;

    uint8_t     unk00[0x60];
    const char* name; // 0x60
};

const char* TESIdleForm_GetFormEditorID_Object::TESIdleForm_GetFormEditorID() const
{
    return (uintptr_t)name >= 1 ? name : string_2;
}
}   // namespace ns_TESIdleForm_GetFormEditorID

// @f4 0x1405a9dd0
namespace ns_TESIdleForm_GetFormEditorIDLength {
// Reasoned: the name length (0x68), measured from the text (0x60) when not cached (0xffff).
struct TESIdleForm_GetFormEditorIDLength_Name
{
    size_t TESIdleForm_GetFormEditorIDLength() const;

    uint8_t     unk00[0x60];
    const char* text;   // 0x60
    uint16_t    length; // 0x68
};

size_t TESIdleForm_GetFormEditorIDLength_Name::TESIdleForm_GetFormEditorIDLength() const
{
    if (length == 0xffff)
        return strlen(text);
    return length;
}
}   // namespace ns_TESIdleForm_GetFormEditorIDLength

// @f4 0x1405a9e00
namespace ns_ConcreteFormFactory_TESIdleForm_81_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESIdleForm;

const ENUM_FORM_ID kIDLE = static_cast<ENUM_FORM_ID>(0x51);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESIdleForm, kIDLE>*)
{
    return kIDLE;
}
}   // namespace ns_ConcreteFormFactory_TESIdleForm_81_GetFormID

// @f4 0x1405a9e10
namespace ns_ConcreteFormFactory_TESIdleForm_81_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESIdleForm_81_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESIdleForm_81_GetFormName

// @f4 0x1405a9e20
namespace ns_TESIdleForm_GetLooseIdle {
struct Object
{
    bool TESIdleForm_GetLooseIdle() const;

    uint8_t unk00[0x2A];
    uint8_t flags; // 0x2A
};

// Whether flag bit 0 is set.
bool Object::TESIdleForm_GetLooseIdle() const
{
    return (flags & 1) != 0;
}
}   // namespace ns_TESIdleForm_GetLooseIdle

// @f4 0x1405a9e30
namespace ns_TESIdleForm_GetParentIdle {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* TESIdleForm_GetParentIdle(UnkObject* self) {
    return self->unk38;
}
}   // namespace ns_TESIdleForm_GetParentIdle

// @f4 0x1405a9e40
namespace ns_TESIdleForm_GetPrevIdle {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* TESIdleForm_GetPrevIdle(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_TESIdleForm_GetPrevIdle

// @f4 0x1405a9e50
namespace ns_TESIdleForm_GetSequence {
struct Object
{
    uint32_t TESIdleForm_GetSequence() const;

    uint8_t unk00[0x2A];
    uint8_t unkBits : 1; // 0x2A
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object::TESIdleForm_GetSequence() const
{
    return flag;
}
}   // namespace ns_TESIdleForm_GetSequence

// @f4 0x1405a9e60
namespace ns_TESIdleForm_SetFlag {
// Reasoned: sets or clears flag bits in the byte at 0x2a.
struct TESIdleForm_SetFlag_Object
{
    void TESIdleForm_SetFlag(uint8_t mask, bool on);

    uint8_t unk00[0x2a];
    uint8_t flags; // 0x2a
};

void TESIdleForm_SetFlag_Object::TESIdleForm_SetFlag(uint8_t mask, bool on)
{
    if (on)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_TESIdleForm_SetFlag

// @f4 0x1405a9e70
namespace ns_TESIdleForm_SetLooseIdle {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt2AMask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[42] |= 0x1;
    } else {
        fields[42] &= ~0x1;
    }
}
}   // namespace ns_TESIdleForm_SetLooseIdle

// @f4 0x1405a9e80
namespace ns_TESIdleForm_SetParentIdle {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void TESIdleForm_SetParentIdle(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace ns_TESIdleForm_SetParentIdle

// @f4 0x1405a9e90
namespace ns_TESIdleForm_SetPrevIdle {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void TESIdleForm_SetPrevIdle(UnkObject* self, void* value) {
    self->unk40 = value;
}
}   // namespace ns_TESIdleForm_SetPrevIdle

// @f4 0x1405a9ea0
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_begin {
struct BSTSmallString {
    uint32_t flags;
    uint32_t unk04;
    union {
        const char* heapData;
        char inlineData[0x10];
    };
    uint32_t length;
};

const char** BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_begin(BSTSmallString* self, const char** out)
{
    if (self->length == 0) {
        *out = nullptr;
        return out;
    }

    if ((self->flags & 0x80000000u) != 0) {
        *out = self->inlineData;
    } else {
        *out = self->heapData;
    }
    return out;
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_begin

// @f4 0x1405a9ed0
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_end {
struct Cls {
    uint32_t flags;
    uint8_t unk04[4];
    void* data;
    uint8_t unk10[0x8];
    uint32_t size;
};

extern "C" void** BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_end(Cls* self, void** result)
{
    uint32_t count = self->size;
    if (count == 0) {
        *result = nullptr;
        return result;
    }
    void* base;
    if (self->flags & 0x80000000U) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = self->data;
    }
    *result = static_cast<uint8_t*>(base) + (static_cast<uint64_t>(count) << 4);
    return result;
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_end

// @f4 0x1429d5bf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESIdleForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESIdleForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESIdleForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESIdleForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESIdleForm

// @f4 0x1429d5c00
namespace ns_init_sIdleFactory {
extern unsigned char sIdleFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sIdleFactory();

void init_sIdleFactory()
{
    IFormFactory_RegisterFormFactory(0x51, sIdleFactory);
    atexit_atonexit(atexit_sIdleFactory);
}
}   // namespace ns_init_sIdleFactory

// @f4 0x142b6e380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESIdleForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESIdleForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESIdleForm
