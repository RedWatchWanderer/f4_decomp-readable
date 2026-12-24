// Functions of game/savegame/BGSSaveLoadStructs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <atomic>
#include <windows.h>
#include <new>

// @f4 0x140cff3f0
namespace ns_lambda_3917b636_operator_call_BGSSaveLoadStructs {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_BGSSaveLoadStructs(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSSaveLoadStructs

// @f4 0x140cff440
namespace ns_lambda_4b841932_operator_call_BGSSaveLoadStructs {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSSaveLoadStructs(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BGSSaveLoadStructs

// @f4 0x140cff490
namespace ns_BGSNumericIDIndex_GetNumericID {
class ColorTable;
extern uint8_t* pSaveLoadGame_2;
uint32_t BGSSaveLoadFormIDMap_GetFormID(void* table);

// Decodes a packed colour: bits 22-23 mark a literal (bit 22 keeps the alpha clear); otherwise uses the default colour.
uint32_t BGSNumericIDIndex_GetNumericID(const uint8_t* color) {
    uint32_t value = (color[1] << 8) + (color[0] << 16) + color[2];
    if (value & 0xc00000) {
        return ((value & 0x400000) ? 0 : 0xff000000) | (value & 0xff3fffff);
    }
    return BGSSaveLoadFormIDMap_GetFormID(pSaveLoadGame_2 + 0x2b8);
}
}   // namespace ns_BGSNumericIDIndex_GetNumericID

// @f4 0x140cff4e0
namespace ns_BGSNumericIDIndex_SetNumericID {
struct GlobalObject
{
    uint8_t unknown000[0x2b8];
    uint32_t unknown2b8;
};

extern "C" GlobalObject* pSaveLoadGame_2;

extern "C" uint32_t BGSSaveLoadFormIDMap_AddFormID(uint32_t* state);

uint32_t BGSNumericIDIndex_SetNumericID(uint8_t* output, uint32_t value)
{
    uint32_t highByte = value >> 24;
    uint32_t result;
    if (value == 0 || (highByte != 0 && highByte != 0xff))
        result = BGSSaveLoadFormIDMap_AddFormID(&pSaveLoadGame_2->unknown2b8);
    else
        result = (highByte == 0 ? 0x400000 : 0x800000) | value;
    output[2] = (uint8_t)result;
    output[0] = (uint8_t)(result >> 16);
    output[1] = (uint8_t)(result >> 8);
    return result;
}
}   // namespace ns_BGSNumericIDIndex_SetNumericID

// @f4 0x140cff550
namespace ns_BGSSaveLoadFormInfo_GetFormType {
extern char cSaveGameFormTypes[];
extern uint32_t iSaveGameFormTypeCount;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSSaveLoadFormInfo_GetFormType(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>(arg0);
    uint8_t value2 = value1 & 0x3f;
    uint32_t value3 = iSaveGameFormTypeCount;
    if (value2 < value3) {
        uint32_t value4 = *reinterpret_cast<uint32_t*>((cSaveGameFormTypes + value2 * 4));
        return value4;
    }
    return 0;
}
}   // namespace ns_BGSSaveLoadFormInfo_GetFormType

// @f4 0x140cff580
namespace ns_BGSSaveLoadFormInfo_SetFormType {
extern "C" {
extern unsigned char lambda_1472f570_operator_call_helper[];
extern uint32_t iSaveGameFormTypeCount;
extern char string_2[];
extern unsigned char string_802[];
void SaveGameWarning_char(void* object, int32_t index, const char* text);
}

void BGSSaveLoadFormInfo_SetFormType(uint8_t* object, int32_t index)
{
    uint8_t value = lambda_1472f570_operator_call_helper[0x5a736e0 + (uint64_t)index];
    if (value >= iSaveGameFormTypeCount)
    {
        const char* text;
        if (index < 0x9f)
        {
            text = *(const char**)&lambda_1472f570_operator_call_helper[0x36d67d8 + (uint64_t)index * 24];
        }
        else
        {
            text = string_2;
        }
        SaveGameWarning_char(string_802, index, text);
    }
    *object &= 0xc0;
    *object |= value;
}
}   // namespace ns_BGSSaveLoadFormInfo_SetFormType

// @f4 0x140cff5f0
namespace ns_BGSSaveLoadFormInfo_InitSaveGameFormTypes {
class BGSSaveLoadFormInfo {
public:
    static void InitSaveGameFormTypes();
};

enum ENUM_FORM_ID : int;

enum { kFormTypeCount = 159, kSaveFormTypeCount = 50, kUnsupportedFormType = 0xFF };

extern const ENUM_FORM_ID cSaveGameFormTypes[kSaveFormTypeCount];  // Compact save index to form type.
extern uint8_t cSaveGameFormTypeArray[kFormTypeCount];                 // Form type to compact save index.
extern unsigned int iSaveGameFormTypeCount;                           // Number of supported save form types.

// src: PC_PDB_2019 0x140cff5f0
void BGSSaveLoadFormInfo::InitSaveGameFormTypes()
{
    memset(cSaveGameFormTypeArray, kUnsupportedFormType, sizeof(cSaveGameFormTypeArray));
    iSaveGameFormTypeCount = kSaveFormTypeCount;
    for (uint8_t index = 0; index < iSaveGameFormTypeCount; ++index)
        cSaveGameFormTypeArray[cSaveGameFormTypes[index]] = index;
}
}   // namespace ns_BGSSaveLoadFormInfo_InitSaveGameFormTypes

// @f4 0x140cff640
namespace ns_BGSSaveLoadUtilities_CompressBuffer {
// src: PC_PDB_2019 0x140cff640
class ScrapHeap {
public:
    void* Allocate(unsigned long long size, unsigned long long alignment);
    void Deallocate(void* block);
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct internal_state;
struct z_stream {
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned int total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned int total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned int adler;
    unsigned int reserved;
};

extern "C" int deflate(z_stream* strm, int flush);
extern "C" int deflateEnd(z_stream* strm);
int deflateInit_2(z_stream* strm, int level, const char* version, int size);
void* BGSSaveLoadUtilities_ZLibAllocator_Allocate(void*, unsigned int, unsigned int);
void BGSSaveLoadUtilities_ZLibAllocator_Free(void*, void*);

struct ZAllocator {
    void* memory;
    unsigned long long size;
};

class BGSSaveLoadUtilities {
public:
    static unsigned int CompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize);
};

unsigned int BGSSaveLoadUtilities::CompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize)
{
    unsigned int result = 0;
    if (auiInputBufferSize >= 0x20) {
        unsigned int cap = auiInputBufferSize - 1;
        if (auiOutputBufferSize < cap) {
            cap = auiOutputBufferSize;
        }
        ZAllocator allocator;
        allocator.memory = GetMemoryManager().GetThreadScrapHeap()->Allocate(0x41720, 8);
        allocator.size = 0x41720;
        z_stream zstream;
        zstream.zalloc = BGSSaveLoadUtilities_ZLibAllocator_Allocate;
        zstream.zfree = BGSSaveLoadUtilities_ZLibAllocator_Free;
        zstream.opaque = &allocator;
        zstream.state = 0;
        if (deflateInit_2(&zstream, -1, "1.2.7", 0x58) == 0) {
            zstream.avail_in = auiInputBufferSize;
            zstream.next_in = (unsigned char*)apInputBuffer;
            zstream.avail_out = cap;
            zstream.next_out = (unsigned char*)apOutputBuffer;
            if (deflate(&zstream, 4) == 1) {
                result = cap - zstream.avail_out;
            }
        }
        deflateEnd(&zstream);
        GetMemoryManager().GetThreadScrapHeap()->Deallocate(allocator.memory);
    }
    return result;
}
}   // namespace ns_BGSSaveLoadUtilities_CompressBuffer

// @f4 0x140cff7a0
namespace ns_BGSSaveLoadUtilities_DecompressBuffer {
struct internal_state;

struct z_stream_s {
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" {
    int inflateInit_(z_stream_s*, const char*, int);
    int inflate(z_stream_s*, int);
    int inflateEnd(z_stream_s*);
    void* ScrapHeap_Allocate_u_int64_u_int64(void*, uint64_t, uint64_t);
    void ScrapHeap_Deallocate(void*, void*);
}

void* BGSSaveLoadUtilities_ZLibAllocator_Allocate(void*, unsigned int, unsigned int);
void BGSSaveLoadUtilities_ZLibAllocator_Free(void*, void*);

struct ZLibAllocator {
    char* pBuffer;
    unsigned int uiSize;
    unsigned int uiPosition;

    ZLibAllocator(unsigned int size) {
        pBuffer = (char*)ScrapHeap_Allocate_u_int64_u_int64(MemoryManager::Instance().GetThreadScrapHeap(), size, 8);
        uiSize = size;
        uiPosition = 0;
    }

    ~ZLibAllocator() {
        ScrapHeap_Deallocate(MemoryManager::Instance().GetThreadScrapHeap(), pBuffer);
    }
};

bool BGSSaveLoadUtilities_DecompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize, bool abPartial)
{
    ZLibAllocator allocator(0x9be8);
    z_stream_s zstream;
    zstream.zalloc = BGSSaveLoadUtilities_ZLibAllocator_Allocate;
    zstream.zfree = BGSSaveLoadUtilities_ZLibAllocator_Free;
    zstream.opaque = &allocator;
    zstream.state = 0;

    int result = inflateInit_(&zstream, "1.2.7", sizeof(zstream));
    if (result == 0) {
        zstream.avail_in = auiInputBufferSize;
        zstream.next_in = (unsigned char*)apInputBuffer;
        zstream.avail_out = auiOutputBufferSize;
        zstream.next_out = (unsigned char*)apOutputBuffer;
        result = inflate(&zstream, abPartial ? 2 : 4);
    }
    inflateEnd(&zstream);
    return result >= 0;
}
}   // namespace ns_BGSSaveLoadUtilities_DecompressBuffer

// @f4 0x140cff900
namespace ns_SavedFormData_GetFormName {
// SavedFormData::GetFormName: copies a display name for the saved form into a buffer, falling back to the editor ID,
// and marks forms that are not loaded.

class TESObjectREFR;

// src: RTTI (class key)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: RTTI (class key)
class TESForm : public BaseFormComponent {
public:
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
    virtual TESObjectREFR* AsReference();  // src: reasoned name
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetFormEditorID() const;  // src: modding community

    uint64_t unk08;
    uint32_t formFlags;  // 10  src: modding community
    uint32_t formID;     // 14  src: modding community
    uint16_t unk18;
    uint8_t formType;    // 1A  src: modding community
};

// src: modding community (form type values)
enum ENUM_FORM_ID {
    kFormType_INFO = 0x4F  // src: modding community
};

// src: RTTI (class key)
class TESFullName : public BaseFormComponent {
public:
    // src: PC_PDB_2019 0x140052980
    virtual const char* GetFullName() const;

    // src: PC_PDB_2019 0x1401599b0
    static const char* GetFullName(const TESForm* apForm);

    uint64_t unk08;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm {
public:
    // src: PC_PDB_2019 0x14040bc60
    const char* GetBaseFullName() const;
};

// src: RTTI (class key)
class BGSStoryManagerTreeForm : public TESForm {
public:
    uint64_t unk20;
};

// src: RTTI (class key)
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
};

// src: RTTI (class key)
class TESTopic : public TESForm, public TESFullName {
public:
    uint64_t unk30;
    uint64_t unk38;
    TESQuest* ownerQuest;  // 40  src: modding community
};

// src: RTTI (class key)
class TESTopicInfo : public TESForm {
public:
    TESTopic* parentTopic;  // 20  src: modding community
};

// src: PC_PDB_2019 (class key)
struct SavedFormData {
    // src: PC_PDB_2019 0x140cff900
    void GetFormName(char* apBuffer, uint32_t auiBufferSize);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TESForm* form;  // 18  src: reasoned name
    uint8_t unk20;
    bool unloaded;  // 21  src: reasoned name
};

// src: PC_PDB_2019 0x140cff900
void SavedFormData::GetFormName(char* apBuffer, uint32_t auiBufferSize)
{
    if (!form) {
        strcpy_s(apBuffer, auiBufferSize, "UNLOADED");
        return;
    }
    TESObjectREFR* ref = form->AsReference();
    strcpy_s(apBuffer, auiBufferSize,
             ref && ref->GetBaseFullName() ? ref->GetBaseFullName() : TESFullName::GetFullName(form));
    if (!strlen(apBuffer)) {
        strcpy_s(apBuffer, auiBufferSize, form->GetFormEditorID());
    }
    if (!strlen(apBuffer) && form->formType == kFormType_INFO) {
        strcpy_s(apBuffer, auiBufferSize, static_cast<TESTopicInfo*>(form)->parentTopic->ownerQuest->GetFormEditorID());
    }
    if (unloaded) {
        char name[260] = "UNLOADED - ";
        strcat_s(name, sizeof(name), apBuffer);
        strcpy_s(apBuffer, auiBufferSize, name);
    }
}
}   // namespace ns_SavedFormData_GetFormName

// @f4 0x140cffa60
namespace ns_BGSSaveLoadStatsMap_ctor {
extern "C" void* NiMalloc_u_int64(uint64_t size);
extern "C" void* memset_2(void* dest, int value, uint64_t count);
extern "C" void* NiTMapBase_vftable_7;
extern "C" void* BGSSaveLoadStatsMap_vftable;

struct Cls {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint32_t unk18;
    uint8_t unk1c[4];
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
};

extern "C" Cls* BGSSaveLoadStatsMap_ctor(Cls* self, uint32_t flags)
{
    void* vtbl1 = &NiTMapBase_vftable_7;
    void* vtbl2 = &BGSSaveLoadStatsMap_vftable;
    self->vtable = vtbl1;
    self->unk08 = 0x25;
    self->unk18 = 0;
    void* mem = NiMalloc_u_int64(0x128);
    uint64_t size = static_cast<uint64_t>(self->unk08) << 3;
    self->unk10 = mem;
    memset_2(mem, 0, size);
    self->vtable = vtbl2;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk20 = nullptr;
    self->unk28 = nullptr;
    self->unk30 = nullptr;
    self->unk38 = flags;
    return self;
}
}   // namespace ns_BGSSaveLoadStatsMap_ctor

// @f4 0x140cffae0
namespace ns_BGSSaveLoadStatsMap_dtor {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}void NiFree_void(void*);extern void* BGSSaveLoadStatsMap_vftable[];extern void* NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable[];extern void* NiTMapBase_vftable_7[];struct List{void* data;List* next;void FreeData(){for(List* p=this;p;p=p->next)Free(p->data);}void BSSimpleList_MiscSaveStat_dtor();};struct Item{Item* next;unsigned key;List* value;};struct Owned{virtual ~Owned();};struct Map;struct MapVtable{void* slot0;unsigned (*Hash)(const Map*,unsigned);};struct Map{MapVtable* vtable;unsigned count,field0c;Item** buckets;void* field18;List list;Owned* owned;Item* First()const{for(unsigned i=0;i<count;++i)if(buckets[i])return buckets[i];return 0;}void Next(Item*& pos,unsigned& key,List*& value)const{Item* item=pos;key=item->key;value=item->value;if(item->next){pos=item->next;return;}unsigned i=vtable->Hash(this,item->key);for(++i;i<count;++i){item=buckets[i];if(item){pos=item;return;}}pos=0;}void NiTMapBase_RemoveAll_BGSSaveLoadStructs();void BGSSaveLoadStatsMap_dtor();};void Map::BGSSaveLoadStatsMap_dtor(){vtable=(MapVtable*)BGSSaveLoadStatsMap_vftable;delete owned;Item* pos=First();while(pos){unsigned key;List* value;Next(pos,key,value);if(value)value->FreeData();}list.FreeData();list.BSSimpleList_MiscSaveStat_dtor();vtable=(MapVtable*)NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable;NiTMapBase_RemoveAll_BGSSaveLoadStructs();vtable=(MapVtable*)NiTMapBase_vftable_7;NiTMapBase_RemoveAll_BGSSaveLoadStructs();NiFree_void(buckets);}
}   // namespace ns_BGSSaveLoadStatsMap_dtor

// @f4 0x140cffc70
namespace ns_BGSSaveLoadStatsMap_OutputSaveLoadStats {
struct Map;
struct StatsObject;

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

extern "C" void* NiTMapBase_vftable_7;
extern "C" void* BGSSaveLoadStatsMap_vftable;
extern "C" const char string_319[];
extern "C" const char string_803[];

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
extern "C" void* NiMalloc_u_int64(size_t size);
extern "C" void* memset_2(void* destination, int value, size_t count);
extern "C" StatsObject* BSFile_ctor_char_NiFile_OpenMode_u_int64_bool(void* memory, const char* path, uint32_t mode, uint32_t flags, bool flag);
extern "C" void BGSSaveLoadStatsMap_BuildStatsMap(Map* map);
extern "C" void BGSSaveLoadStatsMap_OutputStats(Map* map);
extern "C" void BGSSaveLoadStatsMap_dtor(Map* map);

extern "C" int (*imp_strcpy_s)(char* destination, size_t size, const char* source);
extern "C" int (*imp_strcat_s)(char* destination, size_t size, const char* source);
extern "C" int (*imp_access)(const char* path, int mode);
extern "C" int (*imp_DeleteFileA)(const char* path);
extern "C" void* (*imp_ShellExecuteA)(void* hwnd, const char* verb, const char* file, const char* parameters, const char* directory, int showCmd);

struct Map
{
    void* vtable;
    uint32_t bucketCount;
    uint32_t unk0c;
    void* buckets;
    uint32_t count;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    StatsObject* stats;
    uint32_t arg2;
    uint32_t unk3c;
};

struct StatsObject
{
    virtual void unk00(uint32_t flags) = 0;
};

// src: PC_PDB_2019 0x140cffc70
void BGSSaveLoadStatsMap_OutputSaveLoadStats(const char* filename, uint32_t arg2)
{
    Map map;
    char path[0x104];

    map.bucketCount = 0x25;
    map.vtable = &NiTMapBase_vftable_7;
    map.count = 0;
    map.buckets = NiMalloc_u_int64(0x128);
    memset_2(map.buckets, 0, (size_t)map.bucketCount << 3);

    map.vtable = &BGSSaveLoadStatsMap_vftable;
    map.unk20 = 0;
    map.unk28 = 0;
    map.stats = 0;
    map.arg2 = arg2;

    imp_strcpy_s(path, 0x104, filename);
    imp_strcat_s(path, 0x104, string_319);

    if (imp_access(path, 0) != -1)
        imp_DeleteFileA(path);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1b0, 0, false);
    StatsObject* stats = 0;
    if (memory)
    {
        stats = BSFile_ctor_char_NiFile_OpenMode_u_int64_bool(memory, path, 1, 0x2800, false);
    }
    else
    {
        stats = 0;
    }
    map.stats = stats;

    BGSSaveLoadStatsMap_BuildStatsMap(&map);
    BGSSaveLoadStatsMap_OutputStats(&map);

    StatsObject* released = map.stats;
    if (released)
        released->unk00(1);

    map.stats = 0;
    imp_ShellExecuteA(0, string_803, path, 0, 0, 5);
    BGSSaveLoadStatsMap_dtor(&map);
}
}   // namespace ns_BGSSaveLoadStatsMap_OutputSaveLoadStats

// @f4 0x140cffe00
namespace ns_BGSSaveLoadStatsMap_CloseFile {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadStatsMap_CloseFile(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
    }
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
}
}   // namespace ns_BGSSaveLoadStatsMap_CloseFile

// @f4 0x140cffe30
namespace ns_BGSSaveLoadStatsMap_AddForm {
struct TESForm;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

static inline void *allocateRecord(size_t bytes) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
}

template <class T> struct PackedField {
  unsigned char storage[sizeof(T)];
  operator T() const {
    T value;
    memcpy(&value, storage, sizeof(T));
    return value;
  }
  PackedField &operator=(T value) {
    memcpy(storage, &value, sizeof(T));
    return *this;
  }
};
struct ChangeFlags {
  unsigned bits;
  operator unsigned() const { return bits; }
};
struct SavedFormData {
  PackedField<unsigned> id, changeFlags, length, source, offset, extra;
  PackedField<TESForm *> data;
  unsigned char version, flags;
  SavedFormData() { changeFlags = 0; }
  static void *operator new(size_t n) throw() { return allocateRecord(n); }
  // Compare the combined size of the three saved-data sections.
  int compare(const SavedFormData &other) const {
    unsigned lhs = length + offset + extra,
             rhs = other.length + other.offset + other.extra;
    return lhs > rhs ? -1 : lhs < rhs ? 1 : 0;
  }
};

static_assert(sizeof(SavedFormData) == 34, "Unexpected saved record layout");
struct SavedFormList {
  SavedFormData *item;
  SavedFormList *next;
  SavedFormList(SavedFormData *item = 0) : item(item), next(0) {}
  static void *operator new(size_t n) throw() { return allocateRecord(n); }
};
struct SavedFormMap;
extern void NiTMapBase_SetAt_ENUM_FORM_ID_BSSimpleList_SavedFormData(SavedFormMap *, unsigned, SavedFormList *);
struct SavedFormMap {
  struct Entry {
    Entry *next;
    unsigned formType;
    SavedFormList *value;
  };
  virtual ~SavedFormMap();
  virtual unsigned bucket(unsigned) const;
  virtual bool equal(unsigned, unsigned) const;
  unsigned bucketCount;
  Entry **buckets;
  void BGSSaveLoadStatsMap_AddForm(unsigned id, struct TESForm *data, unsigned formType,
                     ChangeFlags changes, unsigned length, unsigned source,
                     unsigned offset, unsigned extra, unsigned char version,
                     unsigned char flags);
};

void SavedFormMap::BGSSaveLoadStatsMap_AddForm(unsigned id, struct TESForm *data,
                                 unsigned formType, ChangeFlags changes,
                                 unsigned length, unsigned source,
                                 unsigned offset, unsigned extra,
                                 unsigned char version, unsigned char flags) {
  SavedFormData *record = new SavedFormData;
  record->id = id;
  record->data = data;
  record->changeFlags = changes;
  record->length = length;
  record->source = source;
  record->offset = offset;
  record->extra = extra;
  record->version = version;
  record->flags = flags;

  Entry *entry = buckets[bucket(formType)];
  while (entry && !equal(formType, entry->formType))
    entry = entry->next;
  SavedFormList *list;
  if (entry)
    list = entry->value;
  else {
    list = new SavedFormList;
    NiTMapBase_SetAt_ENUM_FORM_ID_BSSimpleList_SavedFormData(this, formType, list);
  }
  SavedFormList *node = list;
  SavedFormList *prev = 0;
  bool inserted = false;
  for (; node && !inserted; prev = node, node = node->next) {
    if (!node->item) {
      node->item = record;
      inserted = true;
    } else if (record->compare(*node->item) > 0) {
      if (!node->next) {
        node->next = new SavedFormList(record);
        inserted = true;
      }
    } else {
      if (!prev) {
        if (list->item) {
          SavedFormList *old = new SavedFormList(list->item);
          old->next = list->next;
          list->next = old;
        }
        list->item = record;
      } else {
        prev->next = new SavedFormList(record);
        prev->next->next = node;
      }
      inserted = true;
    }
  }
}
}   // namespace ns_BGSSaveLoadStatsMap_AddForm
