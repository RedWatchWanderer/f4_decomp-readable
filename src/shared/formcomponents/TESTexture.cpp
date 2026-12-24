// Functions of shared/formcomponents/TESTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include "TESForm.h"
#include <stddef.h>
#include <typeinfo>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140169080
namespace ns_TESTexture_ctor {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* TESTexture_vftable[];
void BSFixedString_ctor(void* apThis);
void TESTexture_InitializeDataComponent(Object* apThis);

Object* TESTexture_ctor(Object* apThis)
{
	apThis->pVtable = TESTexture_vftable;
	BSFixedString_ctor(&apThis->k8);
	TESTexture_InitializeDataComponent(apThis);
	return apThis;
}
}   // namespace ns_TESTexture_ctor

// @f4 0x1401690c0
namespace ns_TESTexture_dtor {
extern "C" {
    void BSFixedString_dtor(void* param1);
}

extern "C" {
    const void* TESTexture_vftable[];
    const void* BaseFormComponent_vftable[];
}

void TESTexture_dtor(void* param1) {
    *(const void**)param1 = TESTexture_vftable;
    BSFixedString_dtor((uint8_t*)param1 + 0x8);
    *(const void**)param1 = BaseFormComponent_vftable;
}
}   // namespace ns_TESTexture_dtor

// @f4 0x140169100
namespace ns_TESTexture_InitializeDataComponent {
// AlchemyItem, virtual function slot 2 (src: RTTI).
struct BSFixedString {
    void BSFixedString_ctor_char(const char* text);   // BSFixedString::BSFixedString(char const*)
    void* data;
};

// Stand-in for the subobject at offset 8 of the item.
struct ItemSubobject {
    void BSFixedString_operator_assign(const BSFixedString& text);
};

struct AlchemyItem {
    void* vtable;                 // 0x00
    ItemSubobject sub;            // 0x08

    void TESTexture_InitializeDataComponent();
};

extern int BSFixedString_QEmptyString_local_static_guard;                        // one-time initialization flag
extern BSFixedString BSFixedString_QEmptyString_empty;              // lazily constructed static string
extern char str_empty[];                     // string used to build the static
extern char atexit_BSFixedString_QEmptyString_empty[];                     // argument passed to atexit_atonexit
extern __declspec(thread) int etMemContextS;     // thread-local slot (SECREL 0x9c0)
void atexit_atonexit(void* arg);

struct TlsSave { int value; };

void AlchemyItem::TESTexture_InitializeDataComponent() {
    TlsSave saved;
    saved.value = etMemContextS;
    etMemContextS = 0x62;
    int flags = BSFixedString_QEmptyString_local_static_guard;
    if (!(flags & 1)) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_QEmptyString_empty.BSFixedString_ctor_char(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    sub.BSFixedString_operator_assign(BSFixedString_QEmptyString_empty);
    etMemContextS = saved.value;
}
}   // namespace ns_TESTexture_InitializeDataComponent

// @f4 0x140169190
namespace ns_TESTexture_ClearDataComponent {
// Does nothing (an empty override or callback).
void TESTexture_ClearDataComponent()
{
}
}   // namespace ns_TESTexture_ClearDataComponent

// @f4 0x1401691a0
namespace ns_TESTexture_CopyComponent {
struct FixedString
{
    const char* text;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESTexture : public BaseFormComponent
{
public:
    FixedString path;
};

extern __declspec(thread) int32_t etMemContextS;
FixedString* BSFixedString_operator_assign(FixedString* destination, const FixedString& source);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t next)
    {
        previous = etMemContextS;
        etMemContextS = next;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void TESTexture_CopyComponent(TESTexture* destination, const BaseFormComponent* source)
{
    AllocationContextScope scope;
    scope.Enter(0x62);
    if (const TESTexture* texture = dynamic_cast<const TESTexture*>(source))
        BSFixedString_operator_assign(&destination->path, texture->path);
    scope.Leave();
}
}   // namespace ns_TESTexture_CopyComponent

// @f4 0x140169230
namespace ns_TESTexture_CompareComponent {
extern "C" __declspec(dllimport) int _stricmp(const char*,const char*);
extern char TESTexture_RTTI_Type_Descriptor,BaseFormComponent_RTTI_Type_Descriptor;
void* RTDynamicCast(void*,int,const void*,const void*,int);
struct String {unsigned BSFixedString_QLength();const char* BSFixedString_QString();};
struct Component {void* vtable;String name;bool TESTexture_CompareComponent(Component*);};
bool Component::TESTexture_CompareComponent(Component* other){
 Component* compared=(Component*)RTDynamicCast(other,0,&BaseFormComponent_RTTI_Type_Descriptor,&TESTexture_RTTI_Type_Descriptor,0);
 if(!compared)return true;
 if(name.BSFixedString_QLength()||compared->name.BSFixedString_QLength()){
  unsigned length=name.BSFixedString_QLength();
  if(length!=compared->name.BSFixedString_QLength())return true;
  if(_stricmp(name.BSFixedString_QString(),compared->name.BSFixedString_QString()))return true;
 }
 return false;
}
}   // namespace ns_TESTexture_CompareComponent

// @f4 0x140169300
namespace ns_TESTexture_GetAsNormalFile_BSStringT_1_DynamicMemoryManagementPol {
unsigned __int64 BSFixedString_QString(unsigned __int64);
void TESTexture_GetAsNormalFile_2(unsigned __int64, unsigned __int64);

void TESTexture_GetAsNormalFile(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = BSFixedString_QString(auiArg0 + 8);
	TESTexture_GetAsNormalFile_2(auiArg1, r0);
}
}   // namespace ns_TESTexture_GetAsNormalFile_BSStringT_1_DynamicMemoryManagementPol

// @f4 0x140169330
namespace ns_TESTexture_GetAsNormalFile_BSStringT_1_DynamicMemoryManagementPol_2 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct StringHolder {
    char* data;
};

extern const char str_empty;

void BSStringT_char_1_DynamicMemoryManagementPol_Set(StringHolder* holder, const char* text, int flags);

const char* TESTexture_GetAsNormalFile_2(StringHolder* holder, const char* path)
{
    if (!path)
        return 0;

    char buffer[0x104];
    strcpy_s(buffer, 0x104, path);

    char* dot = strrchr(buffer, '.');
    if (!dot)
        return 0;

    *dot = 0;

    char formatted[0x104];
    FormatTextBuffer(formatted, 0x104, "%s_n.dds", buffer);

    BSStringT_char_1_DynamicMemoryManagementPol_Set(holder, formatted, 0);

    char* result = holder->data;
    const char* fallback = &str_empty;
    return result ? result : fallback;
}
}   // namespace ns_TESTexture_GetAsNormalFile_BSStringT_1_DynamicMemoryManagementPol_2

// @f4 0x1401693d0
namespace ns_TESTexture_GetAsNormalFile {
// src: replaces the final extension with the texture suffix "_n.dds".
void BuildNormalMapPath(const char* sourcePath, char* texturePath)
{
    const size_t pathCapacity = 260;
    strcpy_s(texturePath, pathCapacity, sourcePath);
    char* extension = strrchr(texturePath, '.');
    if (extension)
        strcpy_s(extension, pathCapacity - (extension - texturePath), "_n.dds");
}
}   // namespace ns_TESTexture_GetAsNormalFile

// @f4 0x140169430
namespace ns_TESTexture_NormalFileToRegularFile {
struct BSString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

extern "C" int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSString* out, const char* format, ...);
extern "C" char str_empty[];

// addr: 0x140169430
// src: public PC_PDB_2019 0x140169430
const char* TESTexture_NormalFileToRegularFile(BSString& aOutFilename, const char* apTextureName)
{
    if (!apTextureName)
        return 0;

    char porigFilename[0x104];
    strcpy_s(porigFilename, 0x104, apTextureName);

    char* dot = strrchr(porigFilename, '.');
    if (!dot)
        return 0;

    *dot = 0;

    size_t length = strlen(porigFilename);
    if (length >= 2) {
        char* end = porigFilename + length;
        if (end[-2] == '_' && isalpha((unsigned char)end[-1]))
            end[-2] = 0;
    }

    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&aOutFilename, "%s.dds", porigFilename);
    return aOutFilename.pString ? aOutFilename.pString : str_empty;
}
}   // namespace ns_TESTexture_NormalFileToRegularFile

// @f4 0x140169500
namespace ns_TESTexture_GetAsSkinFile {
// src: replaces the final extension with the texture suffix "_sk.dds".
void BuildSkTexturePath(const char* sourcePath, char* texturePath)
{
    const size_t pathCapacity = 260;
    strcpy_s(texturePath, pathCapacity, sourcePath);
    char* extension = strrchr(texturePath, '.');
    if (extension)
        strcpy_s(extension, pathCapacity - (extension - texturePath), "_sk.dds");
}
}   // namespace ns_TESTexture_GetAsSkinFile

// @f4 0x140169570
namespace ns_TESTexture_LoadTextureChunk {
void MemoryManager_AutoScrapBuffer_ctor_uint64(void*, size_t, size_t) throw();
void MemoryManager_AutoScrapBuffer_dtor(void*) throw();

struct AutoScrapBuffer
{
    char* ptr;
    AutoScrapBuffer(size_t size, size_t align) { MemoryManager_AutoScrapBuffer_ctor_uint64(this, size, align); }
    ~AutoScrapBuffer() { MemoryManager_AutoScrapBuffer_dtor(this); }
};

struct TESFile
{
    uint8_t pad0[0x2b8];
    uint32_t m2b8;
};

struct TESTexture
{
    uint8_t pad0[0x8];
    void* TextureName;
};

extern __declspec(thread) int etMemContextS;
void TESTexture_SetTextureName(void*, char*) throw();
bool TESFile_GetChunkData_char(void*, char*) throw();
void* BSFixedString_operator_shl(void*, const char*) throw();

struct ContextGuard
{
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void TESTexture_LoadTextureChunk(TESTexture* apTexture, TESFile* apFile)
{
    if (apFile != 0)
    {
        if (apTexture != 0)
        {
            uint32_t size = apFile->m2b8;
            if (size != 0)
            {
                AutoScrapBuffer buff(size, 8);
                char* ptr = buff.ptr;
                TESFile_GetChunkData_char(apFile, ptr);
                TESTexture_SetTextureName(apTexture, ptr);
                return;
            }
            ContextGuard guard(0x62);
            BSFixedString_operator_shl(&apTexture->TextureName, 0);
        }
    }
}
}   // namespace ns_TESTexture_LoadTextureChunk

// @f4 0x140169630
namespace ns_TESTexture_GetTextureNameLength_TESForm {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t BSFixedString_QLength(uint64_t);

extern unsigned char TESTexture_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t TESTexture_GetTextureNameLength_TESForm(uint64_t arg1)
{
    const uint64_t callResult1 = RTDynamicCast(arg1, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESTexture_RTTI_Type_Descriptor), 0);
    if (!(callResult1 == 0)) {
        return BSFixedString_QLength(callResult1 + 0x8);
    }
    return callResult1;
}
}   // namespace ns_TESTexture_GetTextureNameLength_TESForm

// @f4 0x140169670
namespace ns_TESTexture_GetTextureName_TESForm {
// Pooled engine string.
struct BSFixedString {
    const char* BSFixedString_QString() const;

    void* data;
};

// Form component holding a texture path.  src: RTTI (class name)
class TESTexture {
public:
    virtual ~TESTexture();

    BSFixedString textureName;
};

const char* TESBipedModelForm_GetIcon_TESForm(TESForm* form, void* owner);

// Returns the form's texture path when it has a texture component, otherwise its model path or an empty string.
const char* TESTexture_GetTextureName_TESForm(TESForm* form, void* owner)
{
    TESTexture* texture = dynamic_cast<TESTexture*>(form);
    if (!texture) {
        const char* path = TESBipedModelForm_GetIcon_TESForm(form, owner);
        return path ? path : "";
    }
    return texture->textureName.BSFixedString_QString();
}
}   // namespace ns_TESTexture_GetTextureName_TESForm

// @f4 0x1401696f0
namespace ns_TESTexture_GetMessageIconName {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t BSFixedString_QString(uint64_t);
uint64_t TESBipedModelForm_GetMessageIcon(uint64_t, uint64_t);

extern unsigned char BGSMessageIcon_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char str_empty[];

uint64_t TESTexture_GetMessageIconName(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = RTDynamicCast(arg1, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSMessageIcon_RTTI_Type_Descriptor), 0);
    if (!(callResult1 != 0)) {
        const uint64_t callResult2 = TESBipedModelForm_GetMessageIcon(arg1, arg2);
        return (callResult2 != 0) ? callResult2 : reinterpret_cast<uintptr_t>(str_empty);
    }
    return BSFixedString_QString(callResult1 + 0x10);
}
}   // namespace ns_TESTexture_GetMessageIconName

// @f4 0x140169770
namespace ns_TESTexture_GetDefaultPath {
class TESTexture;

// src: CommonLibF4 TESTexture::GetDefaultPath and the TESTexture vtable.
const char* GetTextureDefaultPath(const TESTexture*)
{
    return "Textures\\";
}
}   // namespace ns_TESTexture_GetDefaultPath

// @f4 0x140169780
namespace ns_TESTexture_lambda_291d3e6e_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESTexture_lambda_291d3e6e_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TESTexture_lambda_291d3e6e_ctor

// @f4 0x140169790
namespace ns_TESTexture_lambda_291d3e6e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESTexture_lambda_291d3e6e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESTexture_lambda_291d3e6e_operator_call

// @f4 0x140169810
namespace ns_TESTexture_lambda_29740d57_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESTexture_lambda_29740d57_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESTexture_lambda_29740d57_operator_call

// @f4 0x1401698a0
namespace ns_TESTexture_lambda_e17b6d89_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESTexture_lambda_e17b6d89_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESTexture_lambda_e17b6d89_operator_call

// @f4 0x1401698f0
namespace ns_TESTexture_lambda_e17b6d89_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESTexture_lambda_e17b6d89_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESTexture_lambda_e17b6d89_helper_func_cdecl

// @f4 0x140169970
namespace ns_TESTexture_lambda_13f0742c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESTexture_lambda_13f0742c_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESTexture_lambda_13f0742c_operator_call

// @f4 0x140169990
namespace ns_TESTexture_lambda_13f0742c_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESTexture_lambda_13f0742c_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESTexture_lambda_13f0742c_helper_func_cdecl

// @f4 0x1401699c0
namespace ns_TESTexture_scalar_deleting_dtor {
extern const void* const TESTexture_vftable[];
void BSFixedString_dtor(void* subobject);
extern const void* const BaseFormComponent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI TESTexture; REASONED destroys the object and conditionally releases its storage.
void* DeleteTESTexture(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = TESTexture_vftable;
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 8);
    *static_cast<const void* const**>(object) = BaseFormComponent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TESTexture_scalar_deleting_dtor

// @f4 0x1429acea0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTexture {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTexture;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTexture(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTexture);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTexture

// @f4 0x1429aceb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTexture {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTexture;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTexture(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTexture);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTexture

// @f4 0x1429acec0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESTexture {
extern unsigned char EmptyIdentifierSC_TESTexture[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESTexture()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESTexture, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESTexture

// @f4 0x142b584b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTexture {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTexture()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTexture

// @f4 0x142b584c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTexture {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTexture()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTexture
