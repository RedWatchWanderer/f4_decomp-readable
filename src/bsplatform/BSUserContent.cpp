// Functions of bsplatform/BSUserContent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>
#include <stdlib.h>
#include <new>
#include <stdint.h>
#include <cassert>
#include <memory>
#include <type_traits>
#include <vector>
#include "Setting.h"
#include "BSSpinLock.h"

// @f4 0x14256d1b0
namespace ns_BSPlatform_BSUserContent_IsDownloadable {
// A user-content record: two identifiers and the size of the file behind it.
struct ContentInfo
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070;
    int32_t projectId;   // 0x78
    int32_t branchId;    // 0x7c
    uint64_t unk080;     // 0x80
    uint64_t fileSize;   // 0x88
};

// True when both identifiers are set and the content has a file behind it.
bool BSPlatform_BSUserContent_IsDownloadable(ContentInfo* info)
{
    bool valid = false;
    if (info->projectId != -1 && info->branchId != -1)
    {
        if (info->fileSize > 0)
            valid = true;
    }
    return valid;
}
}   // namespace ns_BSPlatform_BSUserContent_IsDownloadable

// @f4 0x14256d1e0
namespace ns_BSPlatform_BSUserContent_SetContentIdString {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, const char* str, uint32_t flags);
extern "C" void* imp_strtoi64;
extern "C" char string_2;

struct Cls {
    uint8_t unk00[0x48];
    uint8_t unk48[0x10];
    uint32_t unk58;
};

extern "C" void BSPlatform_BSUserContent_SetContentIdString(Cls* self, const char* str)
{
    if (str != nullptr && *str != 0) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&self->unk48, str, 0);
        typedef long long (__cdecl *StrToI64Fn)(const char*, char**, int);
        self->unk58 = static_cast<uint32_t>(
            reinterpret_cast<StrToI64Fn>(imp_strtoi64)(str, nullptr, 10));
        return;
    }
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&self->unk48, &string_2, 0);
    self->unk58 = 0;
}
}   // namespace ns_BSPlatform_BSUserContent_SetContentIdString

// @f4 0x14256d250
namespace ns_BSPlatform_BSUserContent_AddPlatform {
// Platform values used by the content system.  src: PDB 1.10.155
enum BNetPlatform_ap : int;

struct BSTArrayAllocatorFunctor_ap {
    void* vftable;
    void* allocator;
};

struct BSTArrayBase_ap {
    uint32_t size;
};

struct PlatformArray_ap {
    void* data;
    uint32_t capacity;
    uint32_t size;
    uint8_t pad[4];
};

struct Iterator_ap {
    BNetPlatform_ap* pCurrent;
};

extern "C" {
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
Iterator_ap* BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent(PlatformArray_ap* array, Iterator_ap* result);
Iterator_ap* BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(PlatformArray_ap* array, Iterator_ap* result);
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase_ap* base, BSTArrayAllocatorFunctor_ap* functor, uint32_t capacity, uint32_t itemSize);
}

struct BSUserContent_ap {
    uint8_t pad[0xE0];
    PlatformArray_ap Platforms;
};

// src: PC_PDB_2019 0x14256d250
void BSPlatform_BSUserContent_AddPlatform(BSUserContent_ap* self, BNetPlatform_ap aPlatform)
{
    try {
        PlatformArray_ap* platforms = &self->Platforms;

        Iterator_ap it;
        Iterator_ap result;
        BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent(platforms, &it);
        Iterator_ap* endIt = BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(platforms, &result);

        BNetPlatform_ap* current = it.pCurrent;
        bool hasElements = (current != endIt->pCurrent);
        if (hasElements) {
            for (;;) {
                if (*current == aPlatform)
                    return;
                ++current;
                endIt = BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(platforms, &result);
                bool stillHas = (current != endIt->pCurrent);
                if (!stillHas)
                    break;
            }
        }

        BSTArrayAllocatorFunctor_ap functor;
        functor.vftable = (void*)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = platforms;
        uint32_t index = BSTArrayBase_AddUninitialized((BSTArrayBase_ap*)((char*)platforms + 0x10), &functor,
                                       platforms->capacity, 4);
        __nop();
        if (index != (uint32_t)-1) {
            uint32_t* where = (uint32_t*)platforms->data + index;
            if (where != nullptr)
                *where = aPlatform;
        }
    } catch (...) {
    }
}
}   // namespace ns_BSPlatform_BSUserContent_AddPlatform

// @f4 0x14256d320
namespace ns_BSPlatform_BSUserContent_RemovePlatform {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_RemoveAt(void*, void*, void*);
void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent(void*, void*);
Object2* BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(void*, void*);

void BSPlatform_BSUserContent_RemovePlatform(Object* apArg1, int apArg2)
{
    void* tmp;
    __int64 tmp2;
    void* value3;
    void* value;
    Object3* cur;
    BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent(&apArg1->me0, &tmp);
    value3 = tmp;
    if ((void*)tmp != (void*)((BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(&apArg1->me0, &tmp2))->m0))
    {
        value = tmp;
        cur = (Object3*)value;
        do
        {
            if (cur->m0 == apArg2)
            {
                goto L_6a;
            }
            cur = (Object3*)((uint8_t*)cur + 0x4);
        } while (((void*)(cur)) != (void*)((BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(&apArg1->me0, &tmp2))->m0));
        return;
        L_6a: ;
        tmp = cur;
        BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_RemoveAt(&apArg1->me0, &tmp2, &tmp);
        value3 = cur;
    }
}
}   // namespace ns_BSPlatform_BSUserContent_RemovePlatform

// @f4 0x14256d3b0
namespace ns_BSPlatform_BSUserContent_GetPlatforms {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

void BSTArray_CopyTo_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator(void*);

void BSPlatform_BSUserContent_GetPlatforms(Object* apArg1)
{
    BSTArray_CopyTo_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator(&apArg1->me0);
}
}   // namespace ns_BSPlatform_BSUserContent_GetPlatforms

// @f4 0x14256d3d0
namespace ns_BSPlatform_BSUserContent_ClearPlatforms {
struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Frees the block of the array at +0xE0 and empties it, when it has a block.
void BSPlatform_BSUserContent_ClearPlatforms(char* object)
{
    Array* array = reinterpret_cast<Array*>(object + 0xE0);
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
}
}   // namespace ns_BSPlatform_BSUserContent_ClearPlatforms

// @f4 0x14256d400
namespace ns_BSPlatform_BSUserContent_AddCategory {
extern const char string_2[];      // empty string

struct Entry
{
    const char* name;       // 0x00
    void* extra;            // 0x08
};

struct List
{
    char unknown[1];
};

void BSTArray_begin_MainMenu_ModManager(List* list, Entry** begin);
Entry** BSTArray_end_MainMenu_ModManager(List* list, Entry** end);
void BSTArray_Add_BSUserContent(List* list, const char* name);

class Registry
{
public:
    void BSPlatform_BSUserContent_AddCategory(const char* name);

    char pad00[0xf8];
    List names;               // 0xf8
};

// Adds the name to the list unless an entry with the same name (case-insensitive) exists.
void Registry::BSPlatform_BSUserContent_AddCategory(const char* name)
{
    if (name && *name)
    {
        Entry* first;
        Entry* end;
        BSTArray_begin_MainMenu_ModManager(&names, &first);
        Entry** last = BSTArray_end_MainMenu_ModManager(&names, &end);
        Entry* it = first;
        while (it != *last)
        {
            const char* entryName = it->name ? it->name : "";
            if (_stricmp(entryName, name) == 0)
                return;
            ++it;
            last = BSTArray_end_MainMenu_ModManager(&names, &end);
        }
        BSTArray_Add_BSUserContent(&names, name);
    }
}
}   // namespace ns_BSPlatform_BSUserContent_AddCategory

// @f4 0x14256d4b0
namespace ns_BSPlatform_BSUserContent_RemoveCategory {
// src: PC_PDB_2019 0x14256d4b0

// One engine string: the character block and the allocator that owns it.
class BSString
{
public:
    char const* c_str() const { return pData ? pData : ""; }

    char* pData;        // 0x00
    char* pAllocator;   // 0x08
};

// Walks a BSTArray element by element.
template <class T>
class BSTArrayIterator
{
public:
    T* pCurrent;        // 0x00
};

// A dynamic array of the engine: the heap block, the element count and the operations the game binds to it.
template <class T, class Allocator>
class BSTArray : public BSTArrayBase
{
public:
    BSTArrayIterator<T> BSTArray_begin_MainMenu_ModManager();
    BSTArrayIterator<T> BSTArray_end_MainMenu_ModManager();
    BSTArrayIterator<T> BSTArray_RemoveAt_BSTArrayIterator_BSStringT_char_1_DynamicMemoryManagementPol(BSTArrayIterator<T> const& arWhere);

    Allocator allocator;
};

class BNetImage
{
public:
    void* pData;
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiFormat;
    unsigned int uiMipCount;
};

namespace BSPlatform
{
    class BSUserContent
    {
    public:
        void RemoveCategory(char const* apCategory);

        bool bIsBrief;                                              // 0x000
        BSString sTitle;                                            // 0x008
        BSString sDescription;                                      // 0x018
        BSString sAuthorName;                                       // 0x028
        BSString sAuthorId;                                         // 0x038
        BSString sContentId;                                        // 0x048
        int iContentId;                                             // 0x058
        int iEntitlementId;                                         // 0x05c
        bool bIsPublished;                                          // 0x060
        bool bIsPublic;                                             // 0x061
        bool bIsWIP;                                                // 0x062
        BSString sLastUpdated;                                      // 0x068
        int iProjectId;                                             // 0x078
        int iBranchId;                                              // 0x07c
        int iVersion;                                               // 0x080
        unsigned __int64 uiFileSize;                                // 0x088
        float fRating;                                              // 0x090
        int iRatingCount;                                           // 0x094
        int iViewCount;                                             // 0x098
        int iLikeCount;                                             // 0x09c
        int iFollowerCount;                                         // 0x0a0
        int iTotalDownloadCount;                                    // 0x0a4
        int iWeekDownloadCount;                                     // 0x0a8
        BNetImage PreviewImage;                                     // 0x0b0
        BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;   // 0x0c8
        BSTArray<int, BSTArrayHeapAllocator> Platforms;              // 0x0e0
        BSTArray<BSString, BSTArrayHeapAllocator> Categories;        // 0x0f8
        BSTArray<BSString, BSTArrayHeapAllocator> RequiredMods;      // 0x110
        BSTArray<int, BSTArrayHeapAllocator> RequiredDLC;            // 0x128
        BSTArray<BNetImage, BSTArrayHeapAllocator> ReleaseNotes;     // 0x140
    };
}

void BSPlatform::BSUserContent::RemoveCategory(char const* apCategory)
{
    if (!apCategory || !*apCategory)
        return;

    BSTArrayIterator<BSString> it = Categories.BSTArray_begin_MainMenu_ModManager();
    if (it.pCurrent != Categories.BSTArray_end_MainMenu_ModManager().pCurrent)
    {
        BSString* pCategory = it.pCurrent;
        for (;;)
        {
            if (_stricmp(pCategory->c_str(), apCategory) == 0)
            {
                it.pCurrent = pCategory;
                Categories.BSTArray_RemoveAt_BSTArrayIterator_BSStringT_char_1_DynamicMemoryManagementPol(it);
                return;
            }
            ++pCategory;
            if (pCategory == Categories.BSTArray_end_MainMenu_ModManager().pCurrent)
                break;
        }
    }
}
}   // namespace ns_BSPlatform_BSUserContent_RemoveCategory

// @f4 0x14256d570
namespace ns_BSPlatform_BSUserContent_GetCategories {
struct Object;

struct Object
{
    uint8_t pad0[0xf8];
    unsigned char mf8; // +0xf8
};

void BSTArray_CopyTo_BSUserContent(void*);

void BSPlatform_BSUserContent_GetCategories(Object* apArg1)
{
    BSTArray_CopyTo_BSUserContent(&apArg1->mf8);
}
}   // namespace ns_BSPlatform_BSUserContent_GetCategories

// @f4 0x14256d590
namespace ns_BSPlatform_BSUserContent_ClearCategories {
void operator_delete_array(void* object);

struct Entry
{
    ~Entry()
    {
        if (object)
        {
            operator_delete_array(object);
            object = 0;
        }
    }

    void* object;       // 0x00
    void* extra;        // 0x08
};

class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;      // 0x10
};

class Owner
{
public:
    void BSPlatform_BSUserContent_ClearCategories();

    char pad000[0xf8];
    PointerArray entries;     // 0xf8
};

void Owner::BSPlatform_BSUserContent_ClearCategories()
{
    PointerArray* arr = &entries;
    Entry* element = (Entry*)arr->data;
    if (element)
    {
        uint32_t count = arr->base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].~Entry();
        arr->Deallocate();
        arr->base.size = 0;
    }
}
}   // namespace ns_BSPlatform_BSUserContent_ClearCategories

// @f4 0x14256d600
namespace ns_BSPlatform_BSUserContent_AddRequiredMod {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* first, const char* second);

// One named entry of the name table.  src: reasoned name
struct NameEntry
{
    const char* m_pName;  // 0x00
    uint64_t m_uField08;  // 0x08
};

// An iterator over the name table.  src: reasoned name
struct NameIterator
{
    NameEntry* m_pEntry;

    NameIterator& operator++()
    {
        ++m_pEntry;
        return *this;
    }
};

// The name table at +0x110 of the owner.  src: reasoned name
struct NameTable
{
    NameEntry* m_pData;     // 0x00
    uint32_t m_uCapacity;   // 0x08
    uint32_t m_uField0c;    // 0x0c
    uint32_t m_uSize;       // 0x10

    NameIterator* BSTArray_begin_MainMenu_ModManager(NameIterator* out);
    NameIterator* BSTArray_end_MainMenu_ModManager(NameIterator* out);
};

// The owner of the name table.  src: reasoned name
struct NameTableOwner
{
    uint8_t m_auGap00[0x110];
    NameTable m_kTable;  // 0x110
};

extern "C" void BSTArray_Add_BSUserContent(NameTable* table, const char* name);

// src: reasoned name — registers a name unless the table already holds it.
void BSPlatform_BSUserContent_AddRequiredMod(NameTableOwner* self, const char* name)
{
    if (!name || !*name)
        return;

    NameTable* table = &self->m_kTable;
    NameIterator temp;
    table->BSTArray_begin_MainMenu_ModManager(&temp);

    NameIterator end;
    NameIterator* stop = table->BSTArray_end_MainMenu_ModManager(&end);
    NameIterator it = temp;
    while (it.m_pEntry != stop->m_pEntry)
    {
        const char* key = it.m_pEntry->m_pName;
        if (_stricmp(key ? key : "", name) == 0)
            return;
        ++it;
        stop = table->BSTArray_end_MainMenu_ModManager(&end);
    }

    BSTArray_Add_BSUserContent(table, name);
}
}   // namespace ns_BSPlatform_BSUserContent_AddRequiredMod

// @f4 0x14256d6b0
namespace ns_BSPlatform_BSUserContent_RemoveRequiredMod {
struct NameEntry {
    const char* name;
    uint64_t unk08;
};

struct NameIter {
    NameEntry* entry;
};

struct NameList {
    uint8_t state[0x10];
};

struct NameOwner {
    uint8_t pad[0x110];
    NameList names;         // +0x110
};

void BSTArray_begin_MainMenu_ModManager(NameList* list, NameIter* out);
NameIter* BSTArray_end_MainMenu_ModManager(NameList* list, NameIter* out);
void BSTArray_RemoveAt_BSTArrayIterator_BSStringT_char_1_DynamicMemoryManagementPol(NameList* list, NameIter* out, NameIter* position);

void BSPlatform_BSUserContent_RemoveRequiredMod(NameOwner* self, const char* name)
{
    if (!name || !*name)
        return;
    NameList* list = &self->names;
    NameIter pos;
    NameIter endTemp;
    BSTArray_begin_MainMenu_ModManager(list, &pos);
    NameIter* last = BSTArray_end_MainMenu_ModManager(list, &endTemp);
    NameEntry* cur = pos.entry;
    if (cur == last->entry)
        return;
    do {
        const char* text = cur->name;
        if (!text)
            text = "";
        if (_stricmp(text, name) == 0) {
            pos.entry = cur;
            BSTArray_RemoveAt_BSTArrayIterator_BSStringT_char_1_DynamicMemoryManagementPol(list, &endTemp, &pos);
            return;
        }
        ++cur;
    } while (cur != BSTArray_end_MainMenu_ModManager(list, &endTemp)->entry);
}
}   // namespace ns_BSPlatform_BSUserContent_RemoveRequiredMod

// @f4 0x14256d770
namespace ns_BSPlatform_BSUserContent_GetRequiredMods {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void BSTArray_CopyTo_BSUserContent(void*);

void BSPlatform_BSUserContent_GetRequiredMods(Object* apArg1)
{
    BSTArray_CopyTo_BSUserContent(&apArg1->m110);
}
}   // namespace ns_BSPlatform_BSUserContent_GetRequiredMods

// @f4 0x14256d790
namespace ns_BSPlatform_BSUserContent_ClearRequiredMods {
extern "C" void operator_delete_array(void* ptr);

struct Element {
    void* ptr;
    uint64_t unk08;
};

struct Array {
    Element* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void BSPlatform_BSUserContent_ClearRequiredMods(char* self)
{
    Array* arr = reinterpret_cast<Array*>(self + 0x110);
    Element* data = arr->data;
    if (data != nullptr) {
        uint32_t size = arr->size;
        if (size != 0) {
            Element* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void* obj = p->ptr;
                if (obj != nullptr) {
                    operator_delete_array(obj);
                    p->ptr = nullptr;
                }
                ++p;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(arr)->Deallocate();
        arr->size = 0;
    }
}
}   // namespace ns_BSPlatform_BSUserContent_ClearRequiredMods

// @f4 0x14256d8d0
namespace ns_BSPlatform_BSUserContent_RemoveRequiredDLC {
// An iterator over a list of 32-bit ids.
struct IdIterator {
    uint32_t* item;
};

struct IdList;
// begin(), end() and erase(where) of the id list (out-of-line in the game).
IdIterator* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager(IdList* list, IdIterator* result);
IdIterator* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(IdList* list, IdIterator* result);
IdIterator* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_RemoveAt(IdList* list, IdIterator* result, IdIterator* where);

struct Owner {
    char pad000[0x128];
    char ids[0x18];  // 128

    void BSPlatform_BSUserContent_RemoveRequiredDLC(uint32_t id);
};

// Remove the first occurrence of `id` from the id list (nothing for id 0).
void Owner::BSPlatform_BSUserContent_RemoveRequiredDLC(uint32_t id)
{
    if (id == 0)
    {
        return;
    }
    IdList* list = reinterpret_cast<IdList*>(ids);
    IdIterator begin;
    BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager(list, &begin);
    IdIterator end;
    IdIterator* last = BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(list, &end);
    uint32_t* item = begin.item;
    if (item == last->item)
    {
        return;
    }
    do
    {
        if (*item == id)
        {
            begin.item = item;
            BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_RemoveAt(list, &end, &begin);
            return;
        }
        ++item;
    } while (item != BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(list, &end)->item);
}
}   // namespace ns_BSPlatform_BSUserContent_RemoveRequiredDLC

// @f4 0x14256d970
namespace ns_BSPlatform_BSUserContent_GetRequiredDLC {
struct Object;

struct Object
{
    uint8_t pad0[0x128];
    unsigned char m128; // +0x128
};

void BSTArray_CopyTo_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator(void*);

void BSPlatform_BSUserContent_GetRequiredDLC(Object* apArg1)
{
    BSTArray_CopyTo_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator(&apArg1->m128);
}
}   // namespace ns_BSPlatform_BSUserContent_GetRequiredDLC

// @f4 0x14256d990
namespace ns_BSPlatform_BSUserContent_ClearRequiredDLC {
struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Frees the block of the array at +0x128 and sets its size to 0, when it has a block.
void BSPlatform_BSUserContent_ClearRequiredDLC(char* object)
{
    Array* array = reinterpret_cast<Array*>(object + 0x128);
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
}
}   // namespace ns_BSPlatform_BSUserContent_ClearRequiredDLC

// @f4 0x14256d9c0
namespace ns_BSPlatform_BSUserContent_GetDetailedImageURL {
extern const char string_2[];  // an empty string

struct Entry {
    const char* name;
    void* data;
    void* value;
};

// Returns the name of entry `index` of the 0x18-byte entry table at +0xC8; the empty string for a missing name or an
// index past the count at +0xD8.
const char* BSPlatform_BSUserContent_GetDetailedImageURL(char* object, uint32_t index)
{
    const char* name = string_2;
    if (index < *reinterpret_cast<uint32_t*>(object + 0xD8)) {
        const char* entry = (*reinterpret_cast<Entry**>(object + 0xC8))[index].name;
        if (entry) {
            name = entry;
        }
    }
    return name;
}
}   // namespace ns_BSPlatform_BSUserContent_GetDetailedImageURL

// @f4 0x14256d9f0
namespace ns_BSPlatform_BSUserContent_GetDetailedImageSize {
struct Entry {
    void* key;
    void* data;
    void* value;
};

// Returns the value (+0x10) of entry `index` of the 0x18-byte entry table at +0xC8, or null past the count at +0xD8.
void* BSPlatform_BSUserContent_GetDetailedImageSize(char* object, uint32_t index)
{
    if (index < *reinterpret_cast<uint32_t*>(object + 0xD8)) {
        return (*reinterpret_cast<Entry**>(object + 0xC8))[index].value;
    }
    return 0;
}
}   // namespace ns_BSPlatform_BSUserContent_GetDetailedImageSize

// @f4 0x14256da20
namespace ns_BSPlatform_BSUserContent_GetReleaseNoteDescription {
// A 0x58-byte table entry; only its name is read here.
struct NamedEntry {
    const char* name;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

struct NamedTable {

    const char* BSPlatform_BSUserContent_GetReleaseNoteDescription(uint32_t index) const;

    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    NamedEntry* entries;
    void* unk148;
    uint32_t count;
};

// Returns the name of the entry at the index, or an empty string.
const char* NamedTable::BSPlatform_BSUserContent_GetReleaseNoteDescription(uint32_t index) const
{
    const char* result = "";
    if (index < count) {
        const NamedEntry& entry = entries[index];
        if (entry.name)
            result = entry.name;
    }
    return result;
}
}   // namespace ns_BSPlatform_BSUserContent_GetReleaseNoteDescription

// @f4 0x14256da60
namespace ns_BSPlatform_BSUserContent_GetReleaseNoteVersion {
extern const char string_2[];  // an empty string

struct Entry {
    void* key;
    void* data;
    const char* name;
    char rest[0x40];
};

// Returns the name (+0x10) of entry `index` of the 0x58-byte entry table at +0x140; the empty string for a missing
// name or an index past the count at +0x150.
const char* BSPlatform_BSUserContent_GetReleaseNoteVersion(char* object, uint32_t index)
{
    const char* name = string_2;
    if (index < *reinterpret_cast<uint32_t*>(object + 0x150)) {
        const char* entry = (*reinterpret_cast<Entry**>(object + 0x140))[index].name;
        if (entry) {
            name = entry;
        }
    }
    return name;
}
}   // namespace ns_BSPlatform_BSUserContent_GetReleaseNoteVersion

// @f4 0x14256da90
namespace ns_BSPlatform_BSUserContent_GetReleaseNotePublishedDate {
extern const char string_2[];  // an empty string

struct Entry {
    void* key;
    void* data;
    void* value;
    void* extra;
    const char* label;
    char rest[0x30];
};

// Returns the label (+0x20) of entry `index` of the 0x58-byte entry table at +0x140; the empty string for a missing
// label or an index past the count at +0x150.
const char* BSPlatform_BSUserContent_GetReleaseNotePublishedDate(char* object, uint32_t index)
{
    const char* label = string_2;
    if (index < *reinterpret_cast<uint32_t*>(object + 0x150)) {
        const char* entry = (*reinterpret_cast<Entry**>(object + 0x140))[index].label;
        if (entry) {
            label = entry;
        }
    }
    return label;
}
}   // namespace ns_BSPlatform_BSUserContent_GetReleaseNotePublishedDate

// @f4 0x14256dac0
namespace ns_BSPlatform_BSUserContent_GetReleaseNoteUpdatedDate {
extern const char string_2[];  // an empty string

struct Entry {
    void* key;
    void* data;
    void* value;
    void* extra;
    void* other;
    void* more;
    const char* text;
    char rest[0x20];
};

// Returns the text (+0x30) of entry `index` of the 0x58-byte entry table at +0x140; the empty string for missing text
// or an index past the count at +0x150.
const char* BSPlatform_BSUserContent_GetReleaseNoteUpdatedDate(char* object, uint32_t index)
{
    const char* text = string_2;
    if (index < *reinterpret_cast<uint32_t*>(object + 0x150)) {
        const char* entry = (*reinterpret_cast<Entry**>(object + 0x140))[index].text;
        if (entry) {
            text = entry;
        }
    }
    return text;
}
}   // namespace ns_BSPlatform_BSUserContent_GetReleaseNoteUpdatedDate

// @f4 0x14256e320
namespace ns_BSPlatform_BSUserContent_Clear {
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void *, const char *, size_t);
extern void operator_delete_array(void *) throw();
extern void BSPlatform_BSUserContent_ClearCategories(void *);
extern void BSPlatform_BSUserContent_ClearRequiredMods(void *);
extern const char string_2[];

template <class Char, int MaxLength> class DynamicMemoryManagementPol {};
template <class Char, int MaxLength, template <class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  void clear() { BSStringT_char_1_DynamicMemoryManagementPol_Set(this, string_2, 0); }
  ~BSStringT() {
    if (pString) {
      operator_delete_array(pString);
      pString = 0;
    }
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> ContentString;
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Clear() {
    if (data) {
      unsigned count = size;
      if (count) {
        T *item = static_cast<T *>(data);
        for (size_t remaining = count; remaining; --remaining, ++item)
          item->~T();
      }
      Deallocate();
      size = 0;
    }
  }
};
namespace BSPlatform {
struct BNetImage {
  ContentString sImageURL;
  unsigned __int64 uiImageSize;
  void clear() {
    sImageURL.clear();
    uiImageSize = 0;
  }
};
class BSUserContent {
public:
  struct ReleaseNote {
    ContentString text1, text2, text3, text4, text5;
    unsigned __int64 releaseData;
  };
  bool bIsBrief;
  ContentString sTitle;
  ContentString sDescription;
  ContentString sAuthorName;
  ContentString sAuthorId;
  ContentString sContentId;
  int iContentId;
  int iEntitlementId;
  bool bIsPublished;
  bool bIsPublic;
  bool bIsWIP;
  ContentString sLastUpdated;
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  float fRating;
  int iRatingCount;
  int iViewCount;
  int iLikeCount;
  int iFollowerCount;
  int iTotalDownloadCount;
  int iWeekDownloadCount;
  BSPlatform::BNetImage PreviewImage;
  BSTArray<BNetImage> DetailedImages;
  BSTArray<int> Platforms;
  BSTArray<ContentString> Categories;
  BSTArray<ContentString> RequiredMods;
  BSTArray<int> RequiredDLC;
  BSTArray<ReleaseNote> ReleaseNotes;
  void Clear();
};

// src: PC_PDB_2019 0x14256e320
void BSUserContent::Clear() {
  bIsBrief = false;
  sTitle.clear();
  sDescription.clear();
  sAuthorName.clear();
  sAuthorId.clear();
  sContentId.clear();
  iContentId = 0;
  iEntitlementId = 0;
  bIsPublished = false;
  bIsPublic = false;
  bIsWIP = false;
  sLastUpdated.clear();
  iProjectId = -1;
  iBranchId = -1;
  iVersion = -1;
  uiFileSize = 0;
  fRating = 0;
  iRatingCount = 0;
  iViewCount = 0;
  iLikeCount = 0;
  iFollowerCount = 0;
  iTotalDownloadCount = 0;
  iWeekDownloadCount = 0;
  PreviewImage.clear();
  {
    BSTArray<BNetImage> &array = DetailedImages;
    if (array.data) {
      unsigned count = array.size;
      if (count) {
        BNetImage *item = static_cast<BNetImage *>(array.data);
        for (size_t remaining = count; remaining; --remaining, ++item)
          item->~BNetImage();
      }
      array.Deallocate();
      array.size = 0;
    }
  }
  Platforms.Clear();
  BSPlatform_BSUserContent_ClearCategories(this);
  BSPlatform_BSUserContent_ClearRequiredMods(this);
  RequiredDLC.Clear();
  {
    BSTArray<ReleaseNote> &array = ReleaseNotes;
    if (array.data) {
      unsigned count = array.size;
      if (count) {
        ReleaseNote *item = static_cast<ReleaseNote *>(array.data);
        for (size_t remaining = count; remaining; --remaining, ++item)
          item->~ReleaseNote();
      }
      array.Deallocate();
      array.size = 0;
    }
  }
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSUserContent_Clear

// @f4 0x14256e550
namespace ns_BSPlatform_BSUserContent_operator_assign {
extern unsigned char string_2[];
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, const void*, uint64_t);
bool BSTArray_CopyTo_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator(const void*, void*);
bool BSTArray_CopyTo_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator(const void*, void*);
bool BSTArray_CopyTo_BSUserContent(const void*, void*);
bool BSTArray_CopyTo_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator(const void*, void*);
bool BSTArray_CopyTo_BSUserContent_2(const void*, void*);

struct BSString
{
    const char* data;
    uint32_t len;
    uint32_t cap;

    const char* c_str() const
    {
        return data ? data : (const char*)string_2;
    }

    BSString& operator=(const BSString& rhs)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, rhs.c_str(), 0);
        return *this;
    }
};

struct BNetImage
{
    BSString sUrl;
    uint64_t unk10;
};

struct Arr : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct BSUserContent
{
    bool bIsBrief;
    BSString sTitle;
    BSString sDescription;
    BSString sAuthorName;
    BSString sAuthorId;
    BSString sContentId;
    int iContentId;
    int iEntitlementId;
    bool bIsPublished;
    bool bIsPublic;
    bool bIsWIP;
    BSString sLastUpdated;
    int iProjectId;
    int iBranchId;
    int iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount;
    int iViewCount;
    int iLikeCount;
    int iFollowerCount;
    int iTotalDownloadCount;
    int iWeekDownloadCount;
    BNetImage PreviewImage;
    Arr DetailedImages;
    Arr Platforms;
    Arr Categories;
    Arr RequiredMods;
    Arr RequiredDLC;
    Arr ReleaseNotes;

    BSUserContent& BSPlatform_BSUserContent_operator_assign(const BSUserContent& rhs);
};

BSUserContent& BSUserContent::BSPlatform_BSUserContent_operator_assign(const BSUserContent& rhs)
{
    if (this != &rhs)
    {
        bIsBrief = rhs.bIsBrief;
        sTitle = rhs.sTitle;
        sDescription = rhs.sDescription;
        sAuthorName = rhs.sAuthorName;
        sAuthorId = rhs.sAuthorId;
        sContentId = rhs.sContentId;
        iContentId = rhs.iContentId;
        iEntitlementId = rhs.iEntitlementId;
        bIsPublished = rhs.bIsPublished;
        bIsPublic = rhs.bIsPublic;
        bIsWIP = rhs.bIsWIP;
        sLastUpdated = rhs.sLastUpdated;
        iProjectId = rhs.iProjectId;
        iBranchId = rhs.iBranchId;
        iVersion = rhs.iVersion;
        uiFileSize = rhs.uiFileSize;
        fRating = rhs.fRating;
        iRatingCount = rhs.iRatingCount;
        iViewCount = rhs.iViewCount;
        iLikeCount = rhs.iLikeCount;
        iFollowerCount = rhs.iFollowerCount;
        iTotalDownloadCount = rhs.iTotalDownloadCount;
        iWeekDownloadCount = rhs.iWeekDownloadCount;
        PreviewImage = rhs.PreviewImage;
        BSTArray_CopyTo_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator(&rhs.DetailedImages, &DetailedImages);
        BSTArray_CopyTo_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator(&rhs.Platforms, &Platforms);
        BSTArray_CopyTo_BSUserContent(&rhs.Categories, &Categories);
        BSTArray_CopyTo_BSUserContent(&rhs.RequiredMods, &RequiredMods);
        BSTArray_CopyTo_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator(&rhs.RequiredDLC, &RequiredDLC);
        BSTArray_CopyTo_BSUserContent_2(&rhs.ReleaseNotes, &ReleaseNotes);
    }
    return *this;
}
}   // namespace ns_BSPlatform_BSUserContent_operator_assign

// @f4 0x14256e790
namespace ns_BSPlatform_BSUserContent_ConvertDLC {
__declspec(dllimport) int __cdecl _stricmp(const char *s1, const char *s2);

extern const char string_2701[];  // "automatron"
extern const char string_2702[];  // "wasteland_workshop"
extern const char string_2703[];  // "far_harbor"
extern const char string_2704[];  // "contraptions"
extern const char string_2705[];  // "vault-tec"
extern const char string_2706[];  // "nuka-world"

struct BSUserContent;  // src: PDB 1.10.155

unsigned int __fastcall BSPlatform_BSUserContent_ConvertDLC(BSUserContent *restrict /*this*/, const char *apDLC)  // src: PDB 1.10.155 (BSPlatform::BSUserContent::ConvertDLC)
{
    unsigned int result = 0;
    if (apDLC != nullptr && *apDLC != 0)
    {
        if (_stricmp(apDLC, string_2701) == 0)
            return 1;
        if (_stricmp(apDLC, string_2702) == 0)
            return 2;
        if (_stricmp(apDLC, string_2703) == 0)
            return 3;
        if (_stricmp(apDLC, string_2704) == 0)
            return 4;
        if (_stricmp(apDLC, string_2705) == 0)
            return 5;
        if (_stricmp(apDLC, string_2706) == 0)
            result = 6;
    }
    return result;
}
}   // namespace ns_BSPlatform_BSUserContent_ConvertDLC

// @f4 0x14256e890
namespace ns_BSPlatform_BSCreation_ctor_void {
class DynamicMemoryManagementPol;
template<class C,int Limit,class Policy> class BSStringT {
    C* data;
    unsigned short size,capacity;
public:
    bool Set(const C*,size_t);
    BSStringT(const C* text) : data(0),size(0),capacity(0) { Set(text,0); }
    ~BSStringT();
};
typedef BSStringT<char,-1,DynamicMemoryManagementPol> BSString;
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase&);
template<class T> class ArrayStorage : public BSTArrayHeapAllocator {
public:
    ArrayStorage() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayStorage();
};
template<class T,class A=BSTArrayHeapAllocator> class BSTArray : public ArrayStorage<T> {
    BSTArrayBase entries;
public:
    BSTArray() { BSTArrayBase_ctor(entries); }
    ~BSTArray();
};
namespace BSPlatform {
enum BNetPlatform : int;
BNetPlatform GetCurrentPlatform();
struct BNetImage {
    BSString url;
    unsigned width,height;
    BNetImage() : url(""), width(0),height(0) {}
};
class BSCreation {
    bool bIsBrief,bIsOwned,bIsBundle;
    BSString sTitle,sDescription,sAuthorName,sAuthorEmail;
    BNetImage PreviewImage;
    BSTArray<BNetImage> DetailedImages;
    BNetPlatform Platform;
    BSTArray<BSString> Categories;
    BSString sContentId;
    int iContentId,iEntitlementId;
    BSString sCatalogItemId;
    bool bIsPublished,bIsPublic;
    BSString sLastUpdated;
    int iProjectId,iBranchId,iVersion;
    uint64_t uiFileSize;
    bool bOnSale;
    unsigned uiPriceId;
    uint64_t uiOriginalPrice,uiCurrentPrice;
public:
    BSCreation();
};
// src: PC_PDB_2019 0x14256e890
BSCreation::BSCreation() : bIsBrief(false),bIsOwned(false),bIsBundle(false),
    sTitle(""),sDescription(""),sAuthorName(""),sAuthorEmail(""),Platform(GetCurrentPlatform()),
    sContentId(""),iContentId(0),iEntitlementId(0),sCatalogItemId(""),bIsPublished(),
    bIsPublic(),sLastUpdated(""),iProjectId(-1),iBranchId(-1),iVersion(-1),uiFileSize(0),
    bOnSale(),uiPriceId(0),uiOriginalPrice(0),uiCurrentPrice(0) {}
}
}   // namespace ns_BSPlatform_BSCreation_ctor_void

// @f4 0x14256ea40
namespace ns_BSPlatform_BSCreation_ctor_bnet_UgcContent {
class DynamicMemoryManagementPol {};

template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(nullptr), usLen(0), usMax(0) { Set("", 0); }
    ~BSStringT() { Set("", 0); }

    bool Set(const T* apString, unsigned __int64 auiMaxLength);

    T* pString;
    unsigned short usLen;
    unsigned short usMax;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// BSTArrayBase::~BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// Stand-ins for the allocator and count base classes with their out-of-line constructors and destructors.
struct BSTArrayHeapAllocatorBase : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorBase() { BSTArrayHeapAllocator_ctor(this); }
    ~BSTArrayHeapAllocatorBase() { BSTArrayHeapAllocator_dtor(this); }
};
struct BSTArrayCountBase : BSTArrayBase {
    BSTArrayCountBase() { BSTArrayBase_ctor(this); }
    ~BSTArrayCountBase() { BSTArrayBase_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocatorBase, public BSTArrayCountBase {
public:
    BSTArray() {}
};

namespace bnet {
class UgcContent;
}

namespace BSPlatform {

enum BNetPlatform {};
BNetPlatform GetCurrentPlatform();

struct BNetImage {
    BNetImage() : uiSize(0) {}
    BSString sUrl;
    unsigned __int64 uiSize;
};

class BSCreation {
public:
    BSCreation(const bnet::UgcContent& arContent);
    void SetCreation(const bnet::UgcContent& arContent);

    bool bIsBrief;
    bool bIsOwned;
    bool bIsBundle;
    BSString sTitle;
    BSString sDescription;
    BSString sAuthorName;
    BSString sAuthorEmail;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BNetPlatform Platform;
    BSTArray<BSString, BSTArrayHeapAllocator> Categories;
    BSString sContentId;
    int iContentId;
    int iEntitlementId;
    BSString sCatalogItemId;
    bool bIsPublished;
    bool bIsPublic;
    BSString sLastUpdated;
    int iProjectId;
    int iBranchId;
    int iVersion;
    unsigned __int64 uiFileSize;
    bool bOnSale;
    unsigned int uiPriceId;
    unsigned __int64 uiOriginalPrice;
    unsigned __int64 uiCurrentPrice;
};

// src: PC_PDB_2019 0x14256ea40
BSCreation::BSCreation(const bnet::UgcContent& arContent)
    : bIsBrief(false), bIsOwned(false), bIsBundle(false),
      Platform(GetCurrentPlatform()),
      iContentId(0), iEntitlementId(0),
      bIsPublished(false), bIsPublic(false),
      iProjectId(-1), iBranchId(-1), iVersion(-1),
      uiFileSize(0), bOnSale(false), uiPriceId(0),
      uiOriginalPrice(0), uiCurrentPrice(0) {
    SetCreation(arContent);
}

}  // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCreation_ctor_bnet_UgcContent

// @f4 0x14256ec00
namespace ns_BSPlatform_BSCreation_GetDetailedImageURL {
extern const char string_2[];  // an empty string

struct Entry {
    const char* name;
    void* data;
    void* value;
};

// Returns the name of entry `index` of the 0x18-byte entry table at +0x60; the empty string for a missing name or an
// index past the count at +0x70.
const char* BSPlatform_BSCreation_GetDetailedImageURL(char* object, uint32_t index)
{
    const char* name = string_2;
    if (index < *reinterpret_cast<uint32_t*>(object + 0x70)) {
        const char* entry = (*reinterpret_cast<Entry**>(object + 0x60))[index].name;
        if (entry) {
            name = entry;
        }
    }
    return name;
}
}   // namespace ns_BSPlatform_BSCreation_GetDetailedImageURL

// @f4 0x14256ec30
namespace ns_BSPlatform_BSCreation_GetDetailedImageSize {
struct Entry {
    void* key;
    void* data;
    void* value;
};

// Returns the value (+0x10) of entry `index` of the 0x18-byte entry table at +0x60, or null past the count at +0x70.
void* BSPlatform_BSCreation_GetDetailedImageSize(char* object, uint32_t index)
{
    if (index < *reinterpret_cast<uint32_t*>(object + 0x70)) {
        return (*reinterpret_cast<Entry**>(object + 0x60))[index].value;
    }
    return 0;
}
}   // namespace ns_BSPlatform_BSCreation_GetDetailedImageSize

// @f4 0x14256ec50
namespace ns_BSPlatform_BSCreation_AddCategory {
extern const char string_2[];      // empty string

struct Entry
{
    const char* name;       // 0x00
    void* extra;            // 0x08
};

struct List
{
    char unknown[1];
};

void BSTArray_begin_MainMenu_ModManager(List* list, Entry** begin);
Entry** BSTArray_end_MainMenu_ModManager(List* list, Entry** end);
void BSTArray_Add_BSUserContent(List* list, const char* name);

class Registry
{
public:
    void BSPlatform_BSCreation_AddCategory(const char* name);

    char pad00[0x80];
    List names;               // 0x80
};

// Adds the name to the list unless an entry with the same name (case-insensitive) exists.
void Registry::BSPlatform_BSCreation_AddCategory(const char* name)
{
    if (name && *name)
    {
        Entry* first;
        Entry* end;
        BSTArray_begin_MainMenu_ModManager(&names, &first);
        Entry** last = BSTArray_end_MainMenu_ModManager(&names, &end);
        Entry* it = first;
        while (it != *last)
        {
            const char* entryName = it->name ? it->name : "";
            if (_stricmp(entryName, name) == 0)
                return;
            ++it;
            last = BSTArray_end_MainMenu_ModManager(&names, &end);
        }
        BSTArray_Add_BSUserContent(&names, name);
    }
}
}   // namespace ns_BSPlatform_BSCreation_AddCategory

// @f4 0x14256ed00
namespace ns_BSPlatform_BSCreation_RemoveCategory {
struct CategoryString {
    char* text;
    uint16_t length;
    uint16_t capacity;
    uint32_t unk0c;
};

struct CategoriesArray {
    uint64_t unk00;
    uint64_t unk08;
};

struct Creation {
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
    CategoriesArray categories;
};

void BSTArray_begin_MainMenu_ModManager(CategoriesArray* array, CategoryString** beginOut);
CategoryString** BSTArray_end_MainMenu_ModManager(CategoriesArray* array, CategoryString** endOut);
void BSTArray_RemoveAt_BSTArrayIterator_BSStringT_char_1_DynamicMemoryManagementPol(CategoriesArray* array, CategoryString** end, CategoryString** iter);

// src: PC_PDB_2019 0x14256ed00
void BSPlatform_BSCreation_RemoveCategory(Creation* creation, const char* category)
{
    if (!category || !*category)
        return;

    CategoriesArray* categories = &creation->categories;
    CategoryString* iterator;
    CategoryString* end;
    BSTArray_begin_MainMenu_ModManager(categories, &iterator);
    CategoryString** endPtr = BSTArray_end_MainMenu_ModManager(categories, &end);

    CategoryString* current = iterator;
    while (current != *endPtr) {
        char* text = current->text;
        if (_stricmp(text ? text : "", category) == 0) {
            iterator = current;
            BSTArray_RemoveAt_BSTArrayIterator_BSStringT_char_1_DynamicMemoryManagementPol(categories, &end, &iterator);
            return;
        }
        ++current;
        endPtr = BSTArray_end_MainMenu_ModManager(categories, &end);
    }
}
}   // namespace ns_BSPlatform_BSCreation_RemoveCategory

// @f4 0x14256edc0
namespace ns_BSPlatform_BSCreation_GetCategories {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void BSTArray_CopyTo_BSUserContent(void*);

void BSPlatform_BSCreation_GetCategories(Object* apArg1)
{
    BSTArray_CopyTo_BSUserContent(&apArg1->m80);
}
}   // namespace ns_BSPlatform_BSCreation_GetCategories

// @f4 0x14256edd0
namespace ns_BSPlatform_BSCreation_ClearCategories {
void operator_delete_array(void* block) throw();

struct BSStringT
{
    ~BSStringT() throw() { Free(); }
    void Free() throw() { if (pString) { operator_delete_array(pString); pString = 0; } }
    char* pString;
    uint16_t sLen;
};

template <class T>
struct BSTArrayOf : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear() throw()
    {
        if (data)
        {
            T* items = (T*)data;
            for (uint32_t i = 0; i < size; i++)
                items[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {
class BSCreation
{
public:
    void ClearCategories();
    char pad[0x80];
    BSTArrayOf<BSStringT> Categories;
};

// src: PC_PDB_2019 0x14256edd0
void BSCreation::ClearCategories()
{
    BSTArrayOf<BSStringT>* array = &Categories;
    BSStringT* items = (BSStringT*)array->data;
    if (items)
    {
        uint32_t n = array->size;
        if (n != 0)
        {
            size_t count = n;
            for (BSStringT* it = items; count != 0; --count, ++it)
                it->~BSStringT();
        }
        array->Deallocate();
        array->size = 0;
    }
}
}
}   // namespace ns_BSPlatform_BSCreation_ClearCategories

// @f4 0x14256ee40
namespace ns_BSPlatform_BSCreation_SetContentIdString {
struct BSFixedString;
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSFixedString* string, const char* text, bool caseSensitive);

struct IntSetting {
    void BSPlatform_BSCreation_SetContentIdString(const char* text);

    uint8_t unk00[0x98];
    uint8_t name[0x10];
    int32_t value;
};

// Stores the text and its integer value.
void IntSetting::BSPlatform_BSCreation_SetContentIdString(const char* text) {
    if (text && *text) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(reinterpret_cast<BSFixedString*>(name), text, false);
        value = static_cast<int32_t>(_strtoi64(text, 0, 10));
    } else {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(reinterpret_cast<BSFixedString*>(name), "", false);
        value = 0;
    }
}
}   // namespace ns_BSPlatform_BSCreation_SetContentIdString

// @f4 0x14256eec0
namespace ns_BSPlatform_BSCreation_IsDownloadable {
struct Unknown
{
    uint8_t unknown000[0xd8];
    uint32_t unknown0d8;
    uint32_t unknown0dc;
    uint8_t unknown0e0[8];
    uint64_t unknown0e8;
};

bool BSPlatform_BSCreation_IsDownloadable(Unknown* object)
{
    bool result = false;
    if (object->unknown0d8 != -1 && object->unknown0dc != -1 && object->unknown0e8 > 0)
        result = true;
    return result;
}
}   // namespace ns_BSPlatform_BSCreation_IsDownloadable

// @f4 0x14256f2e0
namespace ns_BSPlatform_BSCreation_Clear {
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void *, const char *, size_t);
extern void operator_delete_array(void *) throw();
extern const char string_2[];

template <class Char, int MaxLength> class DynamicMemoryManagementPol {};
template <class Char, int MaxLength, template <class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  void clear() { BSStringT_char_1_DynamicMemoryManagementPol_Set(this, string_2, 0); }
  ~BSStringT() {
    if (pString) {
      operator_delete_array(pString);
      pString = 0;
    }
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> ContentString;
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline void Clear() {
    if (data) {
      unsigned count = size;
      if (count) {
        T *item = static_cast<T *>(data);
        for (unsigned i = 0; i < count; ++i)
          item[i].~T();
      }
      Deallocate();
      size = 0;
    }
  }
};
namespace BSPlatform {
enum BNetPlatform {
  BNET_PLATFORM_INVALID = -1
};
BNetPlatform GetCurrentPlatform();
struct BNetImage {
  ContentString sImageURL;
  unsigned __int64 uiImageSize;
  void clear() {
    sImageURL.clear();
    uiImageSize = 0;
  }
};
class BSCreation {
public:
  bool bIsBrief;
  bool bIsOwned;
  bool bIsBundle;
  ContentString sTitle;
  ContentString sDescription;
  ContentString sAuthorName;
  ContentString sAuthorEmail;
  BNetImage PreviewImage;
  BSTArray<BNetImage> DetailedImages;
  BNetPlatform Platform;
  BSTArray<ContentString> Categories;
  ContentString sContentId;
  int iContentId;
  int iEntitlementId;
  ContentString sCatalogItemId;
  bool bIsPublished;
  bool bIsPublic;
  ContentString sLastUpdated;
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  bool bOnSale;
  unsigned int uiPriceId;
  unsigned __int64 uiOriginalPrice;
  unsigned __int64 uiCurrentPrice;
  void Clear();
};

// src: PC_PDB_2019 0x14256f2e0
void BSCreation::Clear() {
  bIsBrief = false;
  bIsOwned = false;
  bIsBundle = false;
  sTitle.clear();
  sDescription.clear();
  sAuthorName.clear();
  sAuthorEmail.clear();
  PreviewImage.clear();
  DetailedImages.Clear();
  Platform = GetCurrentPlatform();
  Categories.Clear();
  sContentId.clear();
  iContentId = 0;
  iEntitlementId = 0;
  sCatalogItemId.clear();
  bIsPublished = false;
  bIsPublic = false;
  sLastUpdated.clear();
  iProjectId = -1;
  iBranchId = -1;
  iVersion = -1;
  uiFileSize = 0;
  bOnSale = false;
  uiPriceId = 0;
  uiOriginalPrice = 0;
  uiCurrentPrice = 0;
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCreation_Clear

// @f4 0x14256f4a0
namespace ns_BSPlatform_BSCreation_operator_assign {
// src: PDB 1.10.155 (function name; members, the string's and the array's members, the enum, parameter names)
// src: RTTI (BSPlatform::BSCreation, BSPlatform::BNetImage, BSTArray, BSStringT, DynamicMemoryManagementPol)
// Private stand-ins until include/ has these types.

template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    bool Set(const Character* apString, unsigned __int64 auiLength);

    const Character* QString() const { return pString ? pString : ""; }

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template <class Item, class HeapAllocator>
class BSTArray : protected HeapAllocator, public BSTArrayBase
{
public:
    template <class DestItem, class DestHeapAllocator>
    bool CopyTo(BSTArray<DestItem, DestHeapAllocator>& arDest) const;

    const BSTArray& operator=(const BSTArray& arArray)
    {
        arArray.CopyTo(*this);
        return *this;
    }
};

namespace BSPlatform
{
    enum BNetPlatform
    {
        BNET_WINDOWS = 0,
        BNET_PS4 = 1,
        BNET_XB1 = 2
    };

    class BNetImage
    {
    public:
        BSStringT<char, -1, DynamicMemoryManagementPol> sImageURL;
        unsigned __int64 uiImageSize;
    };

    class BSCreation
    {
    public:
        BSCreation& operator=(const BSCreation& rhs);

        bool bIsBrief;
        bool bIsOwned;
        bool bIsBundle;
        BSStringT<char, -1, DynamicMemoryManagementPol> sTitle;
        BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorEmail;
        BNetImage PreviewImage;
        BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
        BNetPlatform Platform;
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;
        BSStringT<char, -1, DynamicMemoryManagementPol> sContentId;
        int iContentId;
        int iEntitlementId;
        BSStringT<char, -1, DynamicMemoryManagementPol> sCatalogItemId;
        bool bIsPublished;
        bool bIsPublic;
        BSStringT<char, -1, DynamicMemoryManagementPol> sLastUpdated;
        int iProjectId;
        int iBranchId;
        int iVersion;
        unsigned __int64 uiFileSize;
        bool bOnSale;
        unsigned int uiPriceId;
        unsigned __int64 uiOriginalPrice;
        unsigned __int64 uiCurrentPrice;
    };

    // Copies every field of another creation (a user-content entry of the Bethesda.net catalog) into this one.
    BSCreation& BSCreation::operator=(const BSCreation& rhs)
    {
        if (this != &rhs)
        {
            bIsBrief = rhs.bIsBrief;
            bIsOwned = rhs.bIsOwned;
            bIsBundle = rhs.bIsBundle;
            sTitle = rhs.sTitle;
            sDescription = rhs.sDescription;
            sAuthorName = rhs.sAuthorName;
            sAuthorEmail = rhs.sAuthorEmail;
            PreviewImage = rhs.PreviewImage;
            DetailedImages = rhs.DetailedImages;
            Platform = rhs.Platform;
            Categories = rhs.Categories;
            sContentId = rhs.sContentId;
            iContentId = rhs.iContentId;
            iEntitlementId = rhs.iEntitlementId;
            sCatalogItemId = rhs.sCatalogItemId;
            bIsPublished = rhs.bIsPublished;
            bIsPublic = rhs.bIsPublic;
            sLastUpdated = rhs.sLastUpdated;
            iProjectId = rhs.iProjectId;
            iBranchId = rhs.iBranchId;
            iVersion = rhs.iVersion;
            uiFileSize = rhs.uiFileSize;
            bOnSale = rhs.bOnSale;
            uiPriceId = rhs.uiPriceId;
            uiOriginalPrice = rhs.uiOriginalPrice;
            uiCurrentPrice = rhs.uiCurrentPrice;
        }
        return *this;
    }
}
}   // namespace ns_BSPlatform_BSCreation_operator_assign

// @f4 0x14256f6c0
namespace ns_BSPlatform_BSSearchParams_AddCategory {
extern const char string_2[];      // empty string

struct Entry
{
    const char* name;       // 0x00
    void* extra;            // 0x08
};

struct List
{
    char unknown[1];
};

void BSTArray_begin_MainMenu_ModManager(List* list, Entry** begin);
Entry** BSTArray_end_MainMenu_ModManager(List* list, Entry** end);
void BSTArray_Add_BSUserContent(List* list, const char* name);

class Registry
{
public:
    void BSPlatform_BSSearchParams_AddCategory(const char* name);

    char pad00[0x30];
    List names;               // 0x30
};

// Adds the name to the list unless an entry with the same name (case-insensitive) exists.
void Registry::BSPlatform_BSSearchParams_AddCategory(const char* name)
{
    if (name && *name)
    {
        Entry* first;
        Entry* end;
        BSTArray_begin_MainMenu_ModManager(&names, &first);
        Entry** last = BSTArray_end_MainMenu_ModManager(&names, &end);
        Entry* it = first;
        while (it != *last)
        {
            const char* entryName = it->name ? it->name : "";
            if (_stricmp(entryName, name) == 0)
                return;
            ++it;
            last = BSTArray_end_MainMenu_ModManager(&names, &end);
        }
        BSTArray_Add_BSUserContent(&names, name);
    }
}
}   // namespace ns_BSPlatform_BSSearchParams_AddCategory

// @f4 0x14256f770
namespace ns_BSPlatform_BSSearchParams_GetCategories {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BSTArray_CopyTo_BSUserContent(void*);

void BSPlatform_BSSearchParams_GetCategories(Object* apArg1)
{
    BSTArray_CopyTo_BSUserContent(&apArg1->m30);
}
}   // namespace ns_BSPlatform_BSSearchParams_GetCategories

// @f4 0x14256f780
namespace ns_BSPlatform_BSSearchParams_ClearCategories {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
};

void operator_delete_array(void*);
void BSTArrayHeapAllocator_Deallocate(Object2*);

void BSPlatform_BSSearchParams_ClearCategories(Object* apArg1)
{
    Object3* value7 = (Object3*)apArg1->m30;
    Object2* value8 = (Object2*)&apArg1->m30;
    if (apArg1->m30 != 0)
    {
        Object2* sub = (Object2*)&apArg1->m30;
        Object3* value6 = (Object3*)apArg1->m30;
        if (sub->m10 != 0)
        {
            void* value2 = apArg1->m30;
            int value3 = sub->m10;
            Object3* cur = (Object3*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    operator_delete_array(cur->m0);
                    cur->m0 = 0;
                }
                cur = (Object3*)((uint8_t*)cur + 0x10);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value7 = value6;
        value8 = sub;
    }
}
}   // namespace ns_BSPlatform_BSSearchParams_ClearCategories

// @f4 0x14256f7f0
namespace ns_BSPlatform_BSSearchParams_Clear {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, const char* name, uint32_t flags);
extern "C" void BSPlatform_BSSearchParams_ClearCategories(void* self);
extern "C" const char string_2;

extern "C" void BSPlatform_BSSearchParams_Clear(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p) = 0;
    *reinterpret_cast<uint32_t*>(p + 8) = 0;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(p + 0x10, &string_2, 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(p + 0x20, &string_2, 0);
    BSPlatform_BSSearchParams_ClearCategories(p);
}
}   // namespace ns_BSPlatform_BSSearchParams_Clear

// @f4 0x14256f8e0
namespace ns_BSTArray_ConstructItems_BSUserContent {
class DynamicMemoryManagementPol;

template <class Char, int N, class Pol>
class BSStringT
{
public:
    BSStringT(const Char* s) : pString(0), sLen(0) { Set(s, 0); }
    bool Set(const Char* s, size_t maxLen);

    Char* pString;      // 0x00
    uint32_t sLen;      // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    template <class U>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0);
};

// src: PC_PDB_2019 0x14256f8e0
template <class T, class Allocator>
template <class U>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0)
{
    T* ploc = (T*)this->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (ploc) T(aP0);
        ++ploc;
    }
}

template void BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::ConstructItems<const char*>(uint32_t, uint32_t, const char*);
}   // namespace ns_BSTArray_ConstructItems_BSUserContent

// @f4 0x142570160
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_ctor_void {
struct BSTArrayHeapAllocator_ctor_ : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocator_ctor_();
    ~BSTArrayHeapAllocator_ctor_();
};

struct BSTArrayBase_ctor_ : BSTArrayBase
{
    BSTArrayBase_ctor_();
};

namespace BSPlatform
{
    namespace BSUserContent
    {
        class ReleaseNote;
    }
}

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    BSTArray();
};

// src: PC_PDB_2019 0x142570160
template <>
BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::BSTArray()
{
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_ctor_void

// @f4 0x142570190
namespace ns_BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_ctor_void {
// src: PC_PDB_2019 0x142570190
class _BSTArrayHeapAllocator_ctor {
public:
    _BSTArrayHeapAllocator_ctor();
    ~_BSTArrayHeapAllocator_ctor();
    unsigned char pad[16];
};

class _BSTArrayBase_ctor {
public:
    _BSTArrayBase_ctor();
    ~_BSTArrayBase_ctor();
    unsigned char pad[8];
};

class BSTArray : public _BSTArrayHeapAllocator_ctor, public _BSTArrayBase_ctor {
public:
    BSTArray();
};

BSTArray::BSTArray() {}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_ctor_void

// @f4 0x1425701c0
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_ctor_void {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

namespace BSPlatform
{
namespace BSUserContent
{
enum DLC { DLC_AutumnLeaves = 0 };
} // namespace BSUserContent
} // namespace BSPlatform

// The heap block base of the array, constructed first and destroyed if a later base throws.
template <class Allocator>
struct ArrayHeapGuard : Allocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

template <class T, class Allocator>
class BSTArray : public ArrayHeapGuard<Allocator>, public ArrayBaseGuard
{
public:
    BSTArray() {}
};

// src: PC_PDB_2019 0x1425701c0
template class BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_ctor_void

// @f4 0x1425701f0
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_void {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

namespace BSPlatform
{
namespace BSUserContent
{
enum DLC { DLC_AutumnLeaves = 0 };
} // namespace BSUserContent
} // namespace BSPlatform

// The heap block base of the array, constructed first and destroyed if a later base throws.
template <class Allocator>
struct ArrayHeapGuard : Allocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

template <class T, class Allocator>
class BSTArrayCopy : public ArrayHeapGuard<Allocator>, public ArrayBaseGuard
{
public:
    BSTArrayCopy() {}
};

// src: PC_PDB_2019 0x1425701f0
// A second, byte-identical copy of BSTArray<DLC, BSTArrayHeapAllocator>. The shared symbol map binds that
// constructor name to 0x1425701c0, one name per address (Q6), so this copy keeps its own class name.
template class BSTArrayCopy<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_void

// @f4 0x142570290
namespace ns_BSPlatform_BNetImage_ctor_char_u_int64 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(Object*, unsigned __int64, unsigned int);

Object* BSPlatform_BNetImage_ctor_char_u_int64(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	BSStringT_char_1_DynamicMemoryManagementPol_Set(apThis, auiArg1, 0);
	apThis->u10 = auiArg2;
	return apThis;
}
}   // namespace ns_BSPlatform_BNetImage_ctor_char_u_int64

// @f4 0x1425702d0
namespace ns_BSPlatform_BNetImage_ctor_void {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The empty string.  src: reasoned (.rdata)
extern const char string_2[];

// A string that owns its characters.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSStringT {
public:
    BSStringT() : data(0), length(0), capacity(0) { BSStringT_char_1_DynamicMemoryManagementPol_Set(string_2, 0); }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set  // src: modding community (Buffout 4 PDB)
    void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char* text, uint64_t length);

    char* data;
    uint16_t length;
    uint16_t capacity;
};

namespace BSPlatform {
// An image downloaded from Bethesda.net.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BNetImage {
public:
    BNetImage();

    BSStringT url;
    void* texture;
};

// src: modding community (Buffout 4 PDB)
BNetImage::BNetImage() : texture(0)
{
}
}
}   // namespace ns_BSPlatform_BNetImage_ctor_void

// @f4 0x142570310
namespace ns_BSPlatform_BSUserContent_ReleaseNote_ctor_bnet_UgcReleaseNote {
namespace bnet {
class UgcReleaseNote {};
}

struct BSString {
    char* data;
    uint32_t sizeAndCapacity;

    BSString() : data(0), sizeAndCapacity(0) {}
    ~BSString();
};

namespace BSPlatform {
namespace BSUserContent {

struct ReleaseNote;
extern void BSPlatform_BSUserContent_ReleaseNote_SetReleaseNote(ReleaseNote* self, const bnet::UgcReleaseNote& arReleaseNote);

struct ReleaseNote {
    BSString str0;
    BSString str1;
    BSString str2;
    BSString str3;
    BSString str4;

    ReleaseNote(const bnet::UgcReleaseNote& arReleaseNote);
};

// src: PC_PDB_2019 0x142570310
ReleaseNote::ReleaseNote(const bnet::UgcReleaseNote& arReleaseNote) {
    BSPlatform_BSUserContent_ReleaseNote_SetReleaseNote(this, arReleaseNote);
}

}
}
}   // namespace ns_BSPlatform_BSUserContent_ReleaseNote_ctor_bnet_UgcReleaseNote

// @f4 0x1425703a0
namespace ns_BSPlatform_BNetImage_operator_assign {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, void* str, uint32_t flags);
extern "C" char string_2;

struct Cls {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Cls* BSPlatform_BNetImage_operator_assign(Cls* self, Cls* src)
{
    void* str = src->unk00;
    void* p = str != nullptr ? str : &string_2;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, p, 0);
    self->unk10 = src->unk10;
    return self;
}
}   // namespace ns_BSPlatform_BNetImage_operator_assign

// @f4 0x1425703e0
namespace ns_BSPlatform_BSUserContent_ReleaseNote_operator_assign {
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern unsigned char string_2[];

uint64_t BSPlatform_BSUserContent_ReleaseNote_operator_assign(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1, (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(string_2), 0);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1 + 0x10, (value3 != 0) ? value3 : reinterpret_cast<uintptr_t>(string_2), 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1 + 0x20, (value5 != 0) ? value5 : reinterpret_cast<uintptr_t>(string_2), 0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1 + 0x30, (value7 != 0) ? value7 : reinterpret_cast<uintptr_t>(string_2), 0);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x40);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1 + 0x40, (value9 != 0) ? value9 : reinterpret_cast<uintptr_t>(string_2), 0);
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x50);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = value11;
    return arg1;
}
}   // namespace ns_BSPlatform_BSUserContent_ReleaseNote_operator_assign

// @f4 0x1425705d0
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_Add_BSUserContent {
// src: PDB 1.10.155

namespace BSPlatform { enum BNetPlatform { kNone = 0 }; }

extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct LocalFunctor {
    void* vftable;
    BSTArrayHeapAllocator* allocator;
    __forceinline LocalFunctor(BSTArrayHeapAllocator* a) : vftable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
    __forceinline ~LocalFunctor() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(BSPlatform::BNetPlatform&& item);
};

template <>
uint32_t BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::Add(BSPlatform::BNetPlatform&& item) {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(BSPlatform::BNetPlatform));
    }
    ::new (static_cast<BSPlatform::BNetPlatform*>(data) + idx) BSPlatform::BNetPlatform(item);
    return idx;
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_Add_BSUserContent

// @f4 0x142570650
namespace ns_BSPlatform_BNetImage_Clear {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char string_2[];
unsigned __int64 BSStringT_char_1_DynamicMemoryManagementPol_Set(Object*, void*, unsigned int);

void BSPlatform_BNetImage_Clear(Object* apThis)
{
	unsigned __int64 r0 = BSStringT_char_1_DynamicMemoryManagementPol_Set(apThis, string_2, 0);
	unsigned __int64 v0 = r0;
	apThis->u10 = 0;
}
}   // namespace ns_BSPlatform_BNetImage_Clear

// @f4 0x1425706b0
namespace ns_BSTArray_ConstructDefaultItems_BSUserContent {
// src: PC_PDB_2019 0x1425706b0
#pragma pack(push, 4)
class DynamicMemoryManagementPol {};
template <typename CharT, int MaxLen, class MemoryPolicy>
class BSStringT {
public:
    char* pString; unsigned short sLen; unsigned short sMaxLen;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    bool Set(char const* s, size_t n);
};
struct BNetImage {
    BSStringT<char, -1, DynamicMemoryManagementPol> name;
    char pad0c[4]; unsigned long long field10;
    BNetImage() : name() { name.Set("", 0); field10 = 0; }
};
#pragma pack(pop)
static unsigned int loadN(unsigned int n) { return n; }
void BSTArray_ConstructDefaultItems_BSUserContent(void* ar, unsigned int aiStartIndex, unsigned int aiCount) {
    if (aiCount == 0) return;
    BNetImage* base = *(BNetImage**)ar;
    unsigned int idx = aiStartIndex;
    ar = (void*)(base + idx * 1);
    size_t n = loadN(aiCount);
    do { ::new (ar) BNetImage(); ar = (void*)((BNetImage*)ar + 1); } while (--n != 0);
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSUserContent

// @f4 0x142570730
namespace ns_BSTArray_ConstructDefaultItems_BSUserContent_2 {
// A pointer with a 32-bit count.
struct F4PtrCount {
    void*    ptr;
    uint32_t count;

    F4PtrCount() : ptr(0), count(0) {}
};

// A pointer with two 16-bit values.
struct F4PtrPair {
    void*    ptr;
    uint16_t lo;
    uint16_t hi;

    F4PtrPair() : ptr(0), lo(0), hi(0) {}
};

struct F4Slot58 {
    F4PtrCount entry00;
    F4PtrPair  entry10;
    F4PtrCount entry20;
    F4PtrCount entry30;
    F4PtrCount entry40;
    uint32_t   value50;
    uint32_t   value54;

    F4Slot58() : value50(0) {}
};

struct F4SlotHolder {
    F4Slot58* slots;
};

// Default-constructs count slots in place, starting at slot index.
void BSTArray_ConstructDefaultItems_BSUserContent_2(F4SlotHolder* holder, uint32_t index, uint32_t count)
{
    F4Slot58* slot = holder->slots + index;
    for (uint32_t i = 0; i < count; ++i, ++slot)
        new (slot) F4Slot58;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSUserContent_2

// @f4 0x142570790
namespace ns_BSTArray_ConstructDefaultItems_BSUserContent_3 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_BSUserContent_3()
{
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSUserContent_3

// @f4 0x1425707a0
namespace ns_BSTArray_ConstructDefaultItems_BSUserContent_4 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_BSUserContent_4()
{
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSUserContent_4

// @f4 0x1425707b0
namespace ns_bnet_VCCS_Price_GetAmount {
// The holder whose second pointer field this accessor returns.
struct Holder {
    void* unk00;
    void* unk08;
};

// Return the pointer stored at offset 8 of the holder.
void* bnet_VCCS_Price_GetAmount(Holder* self)
{
    return self->unk08;
}
}   // namespace ns_bnet_VCCS_Price_GetAmount

// @f4 0x1425707c0
namespace ns_bnet_UgcContent_GetAuthorId {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x2128];
    Item* first;
    char unknown2130[0x8];
    Item* other;
    char unknown2140[0x8];
    Item storage;

    Item* bnet_UgcContent_GetAuthorId();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_UgcContent_GetAuthorId()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_UgcContent_GetAuthorId

// @f4 0x1425707e0
namespace ns_bnet_UgcContent_GetBranchId {
struct Object
{
    uint32_t bnet_UgcContent_GetBranchId() const;

    uint8_t  unk0000[0x21D4];
    uint32_t value; // 0x21D4
};

// Returns the value at 0x21D4.
uint32_t Object::bnet_UgcContent_GetBranchId() const
{
    return value;
}
}   // namespace ns_bnet_UgcContent_GetBranchId

// @f4 0x1425707f0
namespace ns_bnet_UgcContent_GetCategories {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetCategories(Obj* self) { return (Obj*)((char*)self + 0x420); }
}   // namespace ns_bnet_UgcContent_GetCategories

// @f4 0x142570800
namespace ns_bnet_UgcContent_GetContentId {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_UgcContent_GetContentId(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_UgcContent_GetContentId

// @f4 0x142570810
namespace ns_bnet_UgcContent_GetCreationClubCatalogItemId {
struct Obj {
    char m_pad_0x0[0x8734];
    int m_value;
};

int bnet_UgcContent_GetCreationClubCatalogItemId(Obj* self) { return self->m_value; }
}   // namespace ns_bnet_UgcContent_GetCreationClubCatalogItemId

// @f4 0x142570820
#pragma push_macro("BNET_ASSERT_MSG")
namespace ns_bnet_VCCS_Price_GetCurrencyInfo {
// src: PC_PDB_2019 0x142570820
// bnet::VCCS::Price::GetCurrencyInfo, 137 bytes.
// A price only has currency information once the shop has filled it in: the accessor answers null until then,
// and the two Optional accessors it then goes through each re-check the flag through BNET_ASSERT (Optional.h
// lines 192 and 327). The assertion helper takes the stringised expression, the message, the header and the
// line, and breaks when it asks to.

extern "C"
{
    // bool bnet_impl_OnAssertFail(char const* expression, char const* message, char const* file, int line)
    bool bnet_impl_OnAssertFail(const char* apExpression, const char* apMessage, const char* apFile, int aLine);
}

inline void BNetAssertFailed(const char* apExpression, const char* apMessage, const char* apFile, int aLine)
{
    if (bnet_impl_OnAssertFail(apExpression, apMessage, apFile, aLine))
        __debugbreak();
}

#define BNET_ASSERT_MSG(aExpression, aMessage) { bool const bExpressionOk = (aExpression); if (!bExpressionOk) { BNetAssertFailed(#aExpression, aMessage, "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Optional.h", __LINE__); } }

namespace bnet
{
    namespace VCCS
    {
        namespace Currency
        {
            class Info
            {
            public:
                char m_kFields[0xd8];  // +0x000 the currency and currency type strings, the id and the external id
            };
        }

        // bnet::Optional<T,1>: the value followed by its flag.
        template <class T, int N>
        class Optional
        {
        public:
            bool HasData() const { return m_bHasData; }

            T const& Get() const
            {
#line 192
                BNET_ASSERT_MSG(HasData(), "Optional did not have valid data, check HasData()");
                return *operator->();
            }

            T const* operator->() const
            {
#line 327
                BNET_ASSERT_MSG(HasData(), "Optional did not have valid data, fix the implementation!");
                return &m_data;
            }

            T m_data;        // +0x000
            bool m_bHasData;  // +0x0D8
        };

        class Price
        {
        public:
            Currency::Info const* GetCurrencyInfo() const;

            char m_kHead[0x630];                         // +0x000 the id, amount, tag, times and media
            Optional<Currency::Info, 1> m_currencyInfo;  // +0x630
        };
    }
}

bnet::VCCS::Currency::Info const* bnet::VCCS::Price::GetCurrencyInfo() const
{
    if (m_currencyInfo.HasData())
        return &m_currencyInfo.Get();

    return 0;
}
}   // namespace ns_bnet_VCCS_Price_GetCurrencyInfo
#pragma pop_macro("BNET_ASSERT_MSG")

// @f4 0x1425708b0
namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_GetData {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" char string_2697;
extern "C" char string_2698;
extern "C" char string_2700;

struct Cls {
    uint8_t unk00[0xd8];
    uint8_t hasData;
};

extern "C" Cls* bnet_detail_Optional_bnet_VCCS_Currency_Info_GetData(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &string_2698, &string_2697, 0xc0)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &string_2700, &string_2697, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_GetData

// @f4 0x142570a80
namespace ns_bnet_UgcContent_GetPrice {
extern "C" int bnet_impl_StringUtil_AsciiCaseCompare_char_char(const char* left, const char* right);

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155 (class template FixedString: members, c_str and IsUsingDynamicBuffer)
template <int N>
class FixedString
{
public:
    const char* c_str() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : m_buffer; }
    bool IsUsingDynamicBuffer() const { return m_dynamicBuffer.capacity() != 0; }

    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
};

// src: PDB 1.10.155 (class template FixedVector: members, data, size, begin)
template <class T, int N>
class FixedVector
{
public:
    bool IsUsingDynamicBuffer() const { return !m_dynamicBuffer.empty(); }
    const T* data() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : reinterpret_cast<const T*>(m_buffer); }
    size_t size() const { return m_size; }
    const T* begin() const { return data(); }

    std::vector<T> m_dynamicBuffer;
    size_t m_size;
    unsigned char m_buffer[N * sizeof(T)];
};
}

namespace detail
{
// src: PDB 1.10.155 (class template Optional: members, HasData and GetPtrData)
template <class T>
class Optional
{
public:
    bool HasData() const { return m_hasData; }
    const T* GetPtrData() const { return HasData() ? std::addressof(GetRefData()) : nullptr; }
    const T& GetRefData() const
    {
        assert(m_hasData);
        return reinterpret_cast<const T&>(m_data);
    }

    typename std::aligned_storage<0xd8, 8>::type m_data;
    bool m_hasData;
};
}

namespace VCCS
{
// src: PDB 1.10.155 (class Currency::Info, member m_currencyExternalId and GetExternalId)
class Info
{
public:
    const char* GetExternalId() const { return m_currencyExternalId.c_str(); }

    unsigned char unknown000[0x68];
    _impl::FixedString<80> m_currencyExternalId;
};

// src: PDB 1.10.155 (class Price, member m_currencyInfo and GetCurrencyInfo)
class Price
{
public:
    const Info* GetCurrencyInfo() const { return m_currencyInfo.GetPtrData(); }

    unsigned char unknown000[0x630];
    detail::Optional<Info> m_currencyInfo;
};
}

// src: PDB 1.10.155 (class UgcContent, member m_priceList)
class UgcContent
{
public:
    const VCCS::Price* GetPrice(const char* externalCurrencyId) const;

    unsigned char unknown000[0x8738];
    _impl::FixedVector<VCCS::Price, 8> m_priceList;
};

// src: PC_PDB_2019 0x142570a80
const VCCS::Price* UgcContent::GetPrice(const char* externalCurrencyId) const
{
    const size_t priceCount = m_priceList.size(); // Q14: count read before the element pointer
    const VCCS::Price* price = m_priceList.begin();
    const VCCS::Price* end = price + priceCount;
    for (; price != end; ++price)
    {
        if (price->GetCurrencyInfo() && bnet_impl_StringUtil_AsciiCaseCompare_char_char(price->GetCurrencyInfo()->GetExternalId(), externalCurrencyId) == 0)
            return price;
    }
    return nullptr;
}
}
}   // namespace ns_bnet_UgcContent_GetPrice

// @f4 0x142570b40
namespace ns_bnet_VCCS_GetPrice {
extern "C" int bnet_impl_StringUtil_AsciiCaseCompare_char_char(const char* left, const char* right);

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155 (class template FixedString: members, c_str and IsUsingDynamicBuffer)
template <int N>
class FixedString
{
public:
    const char* c_str() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : m_buffer; }
    bool IsUsingDynamicBuffer() const { return m_dynamicBuffer.capacity() != 0; }

    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
};
}

namespace detail
{
// src: PDB 1.10.155 (class template Optional: members, HasData and GetPtrData)
template <class T>
class Optional
{
public:
    bool HasData() const { return m_hasData; }
    const T* GetPtrData() const { return HasData() ? std::addressof(GetRefData()) : nullptr; }
    const T& GetRefData() const
    {
        assert(m_hasData);
        return reinterpret_cast<const T&>(m_data);
    }

    typename std::aligned_storage<0xd8, 8>::type m_data;
    bool m_hasData;
};
}

template <class T>
class ArrayView
{
public:
    const T* m_array;
    size_t m_size;
};

namespace VCCS
{
// src: PDB 1.10.155 (class Currency::Info, member m_currencyExternalId and GetExternalId)
class Info
{
public:
    const char* GetExternalId() const { return m_currencyExternalId.c_str(); }

    unsigned char unknown000[0x68];
    _impl::FixedString<80> m_currencyExternalId;
};

// src: PDB 1.10.155 (class Price, member m_currencyInfo and GetCurrencyInfo)
class Price
{
public:
    const Info* GetCurrencyInfo() const { return m_currencyInfo.GetPtrData(); }

    unsigned char unknown000[0x630];
    detail::Optional<Info> m_currencyInfo;
};

const Price* GetPrice(const ArrayView<Price>& priceArray, const char* externalCurrencyId);

// src: PC_PDB_2019 0x142570b40
const Price* GetPrice(const ArrayView<Price>& priceArray, const char* externalCurrencyId)
{
    const Price* price = priceArray.m_array;
    const Price* end = price + priceArray.m_size;
    for (; price != end; ++price)
    {
        if (price->GetCurrencyInfo() && bnet_impl_StringUtil_AsciiCaseCompare_char_char(price->GetCurrencyInfo()->GetExternalId(), externalCurrencyId) == 0)
            return price;
    }
    return nullptr;
}
}
}
}   // namespace ns_bnet_VCCS_GetPrice

// @f4 0x142570c60
namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_GetRefData_BSUserContent {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" char string_2697;
extern "C" char string_2700;

struct Cls {
    uint8_t unk00[0xD8];
    uint8_t hasData;
};

extern "C" Cls* bnet_detail_Optional_bnet_VCCS_Currency_Info_GetRefData_BSUserContent(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &string_2700, &string_2697, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_GetRefData_BSUserContent

// @f4 0x142570e80
namespace ns_bnet_UgcContent_IsCreationClubContent {
uint32_t bnet_UgcContent_IsCreationClubContent(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x8730);
}
}   // namespace ns_bnet_UgcContent_IsCreationClubContent

// @f4 0x142570e90
namespace ns_bnet_VCCS_Price_IsOnSale {
struct FlagByteView
{
    void *field00;
    void *field08;
    void *field10;
    uint8_t value;
};

uint8_t bnet_VCCS_Price_IsOnSale(const FlagByteView *object)
{
    return object->value;
}
}   // namespace ns_bnet_VCCS_Price_IsOnSale

// @f4 0x142570ea0
namespace ns_bnet_UgcContent_IsPublic {
uint32_t bnet_UgcContent_IsPublic(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x2326);
}
}   // namespace ns_bnet_UgcContent_IsPublic

// @f4 0x142570eb0
namespace ns_bnet_UgcContent_IsPublished {
uint32_t bnet_UgcContent_IsPublished(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x2324);
}
}   // namespace ns_bnet_UgcContent_IsPublished

// @f4 0x142570ec0
namespace ns_bnet_UgcContent_IsSubscribed {
uint32_t bnet_UgcContent_IsSubscribed(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x2325);
}
}   // namespace ns_bnet_UgcContent_IsSubscribed

// @f4 0x142570ed0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent

// @f4 0x142570ee0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_2 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_2() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_2() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_2

// @f4 0x142570ef0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_3 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_3() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_3() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_3

// @f4 0x142570f00
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_4 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_4() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_4() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_4

// @f4 0x142570f10
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_5 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_5() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_5() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_5

// @f4 0x142570f20
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_6 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_6() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_6() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_6

// @f4 0x142570f30
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_7 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_7() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_7() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_7

// @f4 0x142570f40
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_8 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_8() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_8() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_BSUserContent_8

// @f4 0x142570f50
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
};

bool bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent(Object* object)
{
    return object->unknown000 != object->unknown008;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent

// @f4 0x142570f60
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_2 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_2();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_2()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_2

// @f4 0x142570f70
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_3 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_3();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_3()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_3

// @f4 0x142570f80
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_4 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_4();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_4()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_4

// @f4 0x142570f90
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_5 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_5();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_5()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_5

// @f4 0x142570fa0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_6 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_6();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_6()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_6

// @f4 0x142570fb0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_7 {
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_7();

    void* vtable;
    void* unk08;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_7()
{
    return vtable != unk08;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BSUserContent_7

// @f4 0x142570fc0
namespace ns_bnet_UgcContent_IsWorkInProgress {
uint32_t bnet_UgcContent_IsWorkInProgress(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x2370);
}
}   // namespace ns_bnet_UgcContent_IsWorkInProgress

// @f4 0x142570fd0
namespace ns_BSTArray_MoveItems_BSUserContent {
struct BSStringTChar1DynamicMemoryManagementPol;  // BSStringT<char,-1,DynamicMemoryManagementPol>

// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>, BSTArrayHeapAllocator>
struct BSStringTChar1DynamicMemoryManagementPolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSStringTChar1DynamicMemoryManagementPolArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSStringT<char,-1,DynamicMemoryManagementPol>) */);
}
}   // namespace ns_BSTArray_MoveItems_BSUserContent

// @f4 0x142571000
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_MoveItems {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPlatform_BNetPlatformArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPlatform::BNetPlatform) */);
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_MoveItems

// @f4 0x142571030
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_MoveItems {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPlatform_BSUserContent_DLCArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPlatform::BSUserContent::DLC) */);
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_MoveItems

// @f4 0x142571130
namespace ns_BSTArray_Remove_BSUserContent {
extern "C" void operator_delete_array(void*);

struct Item {
    void* ptr;
    uint64_t unk08;
};

struct Arr {
    Item* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void BSTArray_Remove_BSUserContent(Arr* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        if (arr->data) {
            Item* it = arr->data;
            if (size) {
                size_t i = size;
                do {
                    if (it->ptr) {
                        operator_delete_array(it->ptr);
                        it->ptr = 0;
                    }
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            if (it->ptr) {
                operator_delete_array(it->ptr);
                it->ptr = 0;
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Item));
    arr->base.size -= count;
}
}   // namespace ns_BSTArray_Remove_BSUserContent

// @f4 0x142571210
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_Remove {
void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_Remove

// @f4 0x142571270
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_Remove {
void BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_Remove

// @f4 0x142571340
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_RemoveAt {
namespace BSPlatform
{
    // The platform identifiers stored in the array.  // src: PDB 1.10.155
    enum BNetPlatform
    {
        BNetPlatform_Unknown = 0
    };
}

// Points at the element to remove.  // src: PDB 1.10.155
template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
};

// The byte distance from the buffer, narrowed when passed to the element helpers.  // src: PDB 1.10.155
struct ArrayIndex
{
    __int64 value;
    ArrayIndex(__int64 v) : value(v) {}
    operator uint32_t() const { return (uint32_t)value; }
};

// Computes the iterator past the last element.  // src: PDB 1.10.155
void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(void* self, BSTArrayIterator<BSPlatform::BNetPlatform>* result);

template <class T, class Alloc>
struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    // Remove the element at aWhere and return the iterator for the next element.  // src: PC_PDB_2019 0x142571340
    BSTArrayIterator<T>* RemoveAt(BSTArrayIterator<T>* result, const BSTArrayIterator<T>& where)
    {
        uint32_t oldSize = size;
        T* items = (T*)data;
        ArrayIndex index = ((__int64)where.pCurrent - (__int64)items) >> 2;

        if (oldSize == 1)
        {
            if (items != nullptr)
                size = 0;
        }
        else
        {
            MoveItems(items, index, (uint32_t)index + 1, oldSize - index - 1, sizeof(T));
            --size;
        }

        if (size == 0)
            BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(this, result);
        else
            result->pCurrent = (T*)data + (uint32_t)index;
        return result;
    }
};

// Instantiate only the platform-id array.  // src: PC_PDB_2019 0x142571340
template struct BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1425713e0
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_RemoveAt {
namespace BSPlatform
{
    namespace BSUserContent
    {
        enum DLC
        {
            DLC_Unknown = 0
        };
    }
}

// Points at the element to remove.  // src: PDB 1.10.155
template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
};

// The byte distance from the buffer, narrowed when passed to the element helpers.  // src: PDB 1.10.155
struct ArrayIndex
{
    __int64 value;
    ArrayIndex(__int64 v) : value(v) {}
    operator uint32_t() const { return (uint32_t)value; }
};

// Computes the iterator past the last element.  // src: PDB 1.10.155
void BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(void* self, BSTArrayIterator<BSPlatform::BSUserContent::DLC>* result);

template <class T, class Alloc>
struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    // Remove the element at aWhere and return the iterator for the next element.  // src: PC_PDB_2019 0x142571340
    BSTArrayIterator<T>* RemoveAt(BSTArrayIterator<T>* result, const BSTArrayIterator<T>& where)
    {
        uint32_t oldSize = size;
        T* items = (T*)data;
        ArrayIndex index = ((__int64)where.pCurrent - (__int64)items) >> 2;

        if (oldSize == 1)
        {
            if (items != nullptr)
                size = 0;
        }
        else
        {
            MoveItems(items, index, (uint32_t)index + 1, oldSize - index - 1, sizeof(T));
            --size;
        }

        if (size == 0)
            BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(this, result);
        else
            result->pCurrent = (T*)data + (uint32_t)index;
        return result;
    }
};

// Instantiate only the platform-id array.  // src: PC_PDB_2019 0x142571340
template struct BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_RemoveAt

// @f4 0x142571480
namespace ns_BSTArray_SetAllocSize_BSUserContent {
// src: PC_PDB_2019 0x142571480
// bool BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)


// BSTArrayBase::SetAllocSize, 0x141b10f40: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int capacity, unsigned int allocSize, unsigned int itemSize);

class BSStringT
{
	unsigned char m_storage[16];
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool SetAllocSize(unsigned int allocSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase_SetAllocSize(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSTArrayHeapAllocator)), functor, capacity, allocSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<BSStringT, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
}   // namespace ns_BSTArray_SetAllocSize_BSUserContent

// @f4 0x1425714d0
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_SetAllocSize {
// src: PC_PDB_2019 0x1425714d0
// bool BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)


// BSTArrayBase::SetAllocSize, 0x141b10f40: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int capacity, unsigned int allocSize, unsigned int itemSize);

namespace BSPlatform
{
	class BNetImage
	{
		unsigned char m_storage[24];
	};
}

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool SetAllocSize(unsigned int allocSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase_SetAllocSize(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSTArrayHeapAllocator)), functor, capacity, allocSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142571520
namespace ns_BSTArray_SetAllocSize_BSUserContent_2 {
// src: PC_PDB_2019 0x142571520 (BSPlatform/BSUserContent.cpp)
// BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::SetAllocSize(unsigned int)


namespace BSPlatform
{
	namespace BSUserContent
	{
		class ReleaseNote
		{
			unsigned char m_storage[88];
		};
	}
}

// BSTArrayBase::SetAllocSize, 0x141b10f40: not declared in the shared header.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int capacity, unsigned int allocSize, unsigned int itemSize);

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool SetAllocSize(unsigned int allocSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			// the BSTArrayBase subobject follows the allocator base
			return BSTArrayBase_SetAllocSize(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(BSTArrayHeapAllocator)),
								 functor, capacity, allocSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
}   // namespace ns_BSTArray_SetAllocSize_BSUserContent_2

// @f4 0x142571570
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetAllocSize {
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" bool BSTArrayBase_SetAllocSize(void* self, const void* functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

struct Functor
{
    void* vtable;
    void* owner;
};

struct Array
{
    void* vtable;
    uint32_t capacity;
    uint32_t size;
};

bool BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetAllocSize(Array* self, uint32_t newSize)
{
    try {
        Functor functor;
        functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.owner = self;
        return BSTArrayBase_SetAllocSize((char*)self + 0x10, &functor, self->capacity, newSize, 4);
    } catch (...) {
        throw;
    }
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1425715c0
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_SetAllocSize {
// src: PC_PDB_2019 0x1425715c0
// bool BSTArray<BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)


// BSTArrayBase::SetAllocSize, 0x141b10f40: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int capacity, unsigned int allocSize, unsigned int itemSize);

namespace BSPlatform
{
	namespace BSUserContent
	{
		class DLC
		{
			unsigned char m_storage[4];
		};
}
}

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool SetAllocSize(unsigned int allocSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase_SetAllocSize(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSTArrayHeapAllocator)), functor, capacity, allocSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142571610
namespace ns_BSTArray_SetSize_BSUserContent {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_DestructItems_CreationClubMenu_4(void* arr, uint32_t idx, uint32_t count);

struct BSStr {
    BSStr() : data(0), len(0), maxLen(0) {}
    ~BSStr() {
        if (data) {
            operator_delete_array(data);
            data = 0;
        }
    }
    char* data;
    uint16_t len;
    uint16_t maxLen;
};

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t startIndex, uint32_t count) {
        BSStr* p = static_cast<BSStr*>(data) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) BSStr();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x142571610
bool Arr::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            uint32_t count = size;
            BSStr* p = static_cast<BSStr*>(data);
            for (uint32_t i = 0; i < count; ++i) {
                p->~BSStr();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(BSStr));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(BSStr));
        }
        if (ok) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_CreationClubMenu_4(this, newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BSUserContent

// @f4 0x142571740
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_SetSize {
namespace BSPlatform
{
    class BNetImage
    {
    public:
        ~BNetImage() { if (pixels) { delete[] pixels; pixels = 0; } }

        unsigned char* pixels;
        char pad08[0x10];
    };
}

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    void DestructItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                p->~T();
                ++p;
            } while (--i);
        }
    }
};

// src: PC_PDB_2019 0x142571740
template <>
bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPlatform::BNetImage));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BNetImage));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_SetSize

// @f4 0x142571830
namespace ns_BSTArray_SetSize_BSUserContent_2 {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_ConstructDefaultItems_BSUserContent_2(void* arr, uint32_t idx, uint32_t count);
extern "C" void BSTArray_DestructItems_MainMenu_ModManager_2(void* arr, uint32_t idx, uint32_t count);

struct BSStr {
    char* data;
    uint16_t len;
    uint16_t maxLen;
    uint32_t unk0c;
};

struct ReleaseNote {
    BSStr s[5];
    uint64_t unk50;
};

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x142571830
bool Arr::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            uint32_t count = size;
            ReleaseNote* p = static_cast<ReleaseNote*>(data);
            for (uint32_t i = 0; i < count; ++i) {
                if (p->s[4].data) { operator_delete_array(p->s[4].data); p->s[4].data = 0; }
                if (p->s[3].data) { operator_delete_array(p->s[3].data); p->s[3].data = 0; }
                if (p->s[2].data) { operator_delete_array(p->s[2].data); p->s[2].data = 0; }
                if (p->s[1].data) { operator_delete_array(p->s[1].data); p->s[1].data = 0; }
                if (p->s[0].data) { operator_delete_array(p->s[0].data); p->s[0].data = 0; }
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(ReleaseNote));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ReleaseNote));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_BSUserContent_2(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_MainMenu_ModManager_2(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems_BSUserContent_2(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BSUserContent_2

// @f4 0x142571960
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetSize {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPlatform_BNetPlatformArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 4  /* sizeof(BSPlatform::BNetPlatform) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 4  /* sizeof(BSPlatform::BNetPlatform) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_SetSize

// @f4 0x1425719f0
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_SetSize {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPlatform_BSUserContent_DLCArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 4  /* sizeof(BSPlatform::BSUserContent::DLC) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 4  /* sizeof(BSPlatform::BSUserContent::DLC) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_SetSize

// @f4 0x142571b10
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_BSUserContent

// @f4 0x142571b30
namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_BSUserContent(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent

// @f4 0x142571b40
namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_2 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_BSUserContent_2(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_2

// @f4 0x142571b50
namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_3 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_BSUserContent_3(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_3

// @f4 0x142571b60
namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_4 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_BSUserContent_4(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_4

// @f4 0x142571b70
namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_5 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_BSUserContent_5(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_5

// @f4 0x142571b80
namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_6 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_BSUserContent_6(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_6

// @f4 0x142571b90
namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_7 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_BSUserContent_7(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_7

// @f4 0x142571ba0
namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_8 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_BSUserContent_8(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_BSUserContent_8

// @f4 0x142571bb0
namespace ns_bnet_ArrayView_bnet_VCCS_Price_cbegin {
__int64 bnet_ArrayView_bnet_VCCS_Price_cbegin(const __int64* value)
{
    return *value;
}
}   // namespace ns_bnet_ArrayView_bnet_VCCS_Price_cbegin

// @f4 0x142571bc0
namespace ns_bnet_impl_FixedVector_cbegin_BSUserContent {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_BSUserContent(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_BSUserContent

// @f4 0x142571bd0
namespace ns_bnet_impl_FixedVector_cbegin_BSUserContent_2 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_BSUserContent_2(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_BSUserContent_2

// @f4 0x142571be0
namespace ns_bnet_impl_FixedVector_cbegin_BSUserContent_3 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_BSUserContent_3(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_BSUserContent_3

// @f4 0x142571bf0
namespace ns_bnet_impl_FixedVector_cbegin_BSUserContent_4 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_BSUserContent_4(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_BSUserContent_4

// @f4 0x142571c00
namespace ns_bnet_impl_FixedVector_cbegin_BSUserContent_5 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_BSUserContent_5(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_BSUserContent_5

// @f4 0x142571c10
namespace ns_bnet_impl_FixedVector_cbegin_BSUserContent_6 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_BSUserContent_6(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_BSUserContent_6

// @f4 0x142571c20
namespace ns_bnet_ArrayView_bnet_VCCS_Price_cend {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

unsigned __int64 bnet_ArrayView_bnet_VCCS_Price_cend(Object* apThis)
{

	return (apThis->u8 * 0x710) + apThis->u0;
}
}   // namespace ns_bnet_ArrayView_bnet_VCCS_Price_cend

// @f4 0x142571c30
namespace ns_bnet_impl_FixedVector_cend_BSUserContent {
int64_t * bnet_impl_FixedVector_cend_BSUserContent(int64_t *argument1)

{

  if (*argument1 != argument1[1]) {

    return (int64_t *)(argument1[3] * 0x30 + *argument1);

  }

  return argument1 + argument1[3] * 6 + 4;

}
}   // namespace ns_bnet_impl_FixedVector_cend_BSUserContent

// @f4 0x142571c60
namespace ns_bnet_impl_FixedVector_cend_BSUserContent_2 {
int64_t * bnet_impl_FixedVector_cend_BSUserContent_2(int64_t *argument1)

{

  if (*argument1 != argument1[1]) {

    return (int64_t *)(argument1[3] * 0x60 + *argument1);

  }

  return argument1 + argument1[3] * 0xc + 4;

}
}   // namespace ns_bnet_impl_FixedVector_cend_BSUserContent_2

// @f4 0x142571c90
namespace ns_bnet_impl_FixedVector_cend_BSUserContent_3 {
int64_t * bnet_impl_FixedVector_cend_BSUserContent_3(int64_t *argument1)

{

  if (*argument1 != argument1[1]) {

    return (int64_t *)(argument1[3] * 0xa0 + *argument1);

  }

  return argument1 + argument1[3] * 0x14 + 4;

}
}   // namespace ns_bnet_impl_FixedVector_cend_BSUserContent_3

// @f4 0x142571cc0
namespace ns_bnet_impl_FixedVector_cend_BSUserContent_4 {
uint64_t bnet_impl_FixedVector_cend_BSUserContent_4(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value2 == value3)) {
        return ((value1 * 0x4f0) + value2);
    }
    return (((value1 * 0x4f0) + 0x20) + arg1);
}
}   // namespace ns_bnet_impl_FixedVector_cend_BSUserContent_4

// @f4 0x142571ce0
namespace ns_bnet_impl_FixedVector_cend_BSUserContent_5 {
uint64_t bnet_impl_FixedVector_cend_BSUserContent_5(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value2 == value3)) {
        return ((value1 * 0x330) + value2);
    }
    return (((value1 * 0x330) + 0x20) + arg1);
}
}   // namespace ns_bnet_impl_FixedVector_cend_BSUserContent_5

// @f4 0x142571d00
namespace ns_bnet_impl_FixedVector_cend_BSUserContent_6 {
struct Buffer {
    int* begin;
    int* end;
    void* unused10;
    int64_t index;
    int local[1];
};

// Returns the address of the current element (+0x18): in the heap block while one is in use, otherwise in the inline
// storage at +0x20.
int* bnet_impl_FixedVector_cend_BSUserContent_6(Buffer* buffer)
{
    if (buffer->begin != buffer->end) {
        return &buffer->begin[buffer->index];
    }
    return &buffer->local[buffer->index];
}
}   // namespace ns_bnet_impl_FixedVector_cend_BSUserContent_6

// @f4 0x142571d20
namespace ns_bnet_impl_FixedVector_data {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_data(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_data

// @f4 0x142571d30
namespace ns_std_vector_data_BSUserContent {
__int64 std_vector_data_BSUserContent(const __int64* value)
{
    return *value;
}
}   // namespace ns_std_vector_data_BSUserContent

// @f4 0x142571d40
namespace ns_std_vector_data_BSUserContent_2 {
__int64 std_vector_data_BSUserContent_2(const __int64* value)
{
    return *value;
}
}   // namespace ns_std_vector_data_BSUserContent_2

// @f4 0x142571d50
namespace ns_std_vector_data_BSUserContent_3 {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t std_vector_data_BSUserContent_3(const Object* object)
{
    return object->value;
}
}   // namespace ns_std_vector_data_BSUserContent_3

// @f4 0x142571d60
namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_data_BSUserContent {
__int64 std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_data_BSUserContent(const __int64* value)
{
    return *value;
}
}   // namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_data_BSUserContent

// @f4 0x142571d70
namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_data {
__int64 std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_data(const __int64* value)
{
    return *value;
}
}   // namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_data

// @f4 0x142571d80
namespace ns_std_vector_data_BSUserContent_4 {
__int64 std_vector_data_BSUserContent_4(const __int64* value)
{
    return *value;
}
}   // namespace ns_std_vector_data_BSUserContent_4

// @f4 0x142571d90
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_data {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_data(const Object* object)
{
    return object->value;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_data

// @f4 0x142571da0
namespace ns_std_vector_empty_BSUserContent {
struct Object
{
    bool std_vector_empty_BSUserContent() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_empty_BSUserContent() const
{
    return first == last;
}
}   // namespace ns_std_vector_empty_BSUserContent

// @f4 0x142571db0
namespace ns_std_vector_empty_BSUserContent_2 {
struct Object
{
    bool std_vector_empty_BSUserContent_2() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_empty_BSUserContent_2() const
{
    return first == last;
}
}   // namespace ns_std_vector_empty_BSUserContent_2

// @f4 0x142571dc0
namespace ns_std_vector_empty_BSUserContent_3 {
struct Object
{
    bool std_vector_empty_BSUserContent_3() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_empty_BSUserContent_3() const
{
    return first == last;
}
}   // namespace ns_std_vector_empty_BSUserContent_3

// @f4 0x142571dd0
namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_empty {
struct Object
{
    bool std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_empty() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_empty() const
{
    return first == last;
}
}   // namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_empty

// @f4 0x142571de0
namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_empty {
struct Object
{
    bool std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_empty() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_empty() const
{
    return first == last;
}
}   // namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_empty

// @f4 0x142571df0
namespace ns_std_vector_empty_BSUserContent_4 {
struct Object
{
    bool std_vector_empty_BSUserContent_4() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_empty_BSUserContent_4() const
{
    return first == last;
}
}   // namespace ns_std_vector_empty_BSUserContent_4

// @f4 0x142571e00
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_empty {
struct Object
{
    bool std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_empty() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_empty() const
{
    return first == last;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_empty

// @f4 0x142571e10
namespace ns_bnet_ArrayView_bnet_VCCS_Price_end {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

unsigned __int64 bnet_ArrayView_bnet_VCCS_Price_end(Object* apThis)
{

	return (apThis->u8 * 0x710) + apThis->u0;
}
}   // namespace ns_bnet_ArrayView_bnet_VCCS_Price_end

// @f4 0x142571e20
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {

        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];

        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_BSUserContent

// @f4 0x142571e50
namespace ns_bnet_impl_FixedVector_front {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_front(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_front

// @f4 0x142571e60
namespace ns_bnet_impl_detail_FixedString_length_BSUserContent {
struct Object
{
    void *field00;
    void *field08;
    void *field10;
    void *value;
};

void *bnet_impl_detail_FixedString_length_BSUserContent(const Object *object)
{
    return object->value;
}
}   // namespace ns_bnet_impl_detail_FixedString_length_BSUserContent

// @f4 0x142571e70
namespace ns_bnet_impl_detail_FixedString_size_BSUserContent {
// A node with three leading pointers and a payload pointer at offset 0x18.
struct PayloadHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_impl_detail_FixedString_size_BSUserContent(PayloadHolder* self)
{
    return self->payload;
}
}   // namespace ns_bnet_impl_detail_FixedString_size_BSUserContent

// @f4 0x142571e80
namespace ns_bnet_impl_FixedVector_size_BSUserContent {
// A node with three leading pointers and a payload pointer at offset 0x18.
struct PayloadHolderB {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_impl_FixedVector_size_BSUserContent(PayloadHolderB* self)
{
    return self->payload;
}
}   // namespace ns_bnet_impl_FixedVector_size_BSUserContent

// @f4 0x142571e90
namespace ns_bnet_impl_FixedVector_size_BSUserContent_2 {
// A node with three leading pointers and a payload pointer at offset 0x18.
struct PayloadHolderC {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_impl_FixedVector_size_BSUserContent_2(PayloadHolderC* self)
{
    return self->payload;
}
}   // namespace ns_bnet_impl_FixedVector_size_BSUserContent_2

// @f4 0x142571ea0
namespace ns_bnet_impl_FixedVector_size_BSUserContent_3 {
struct PointerView
{
    void *field00;
    void *field08;
    void *field10;
    void *value;
};

void *bnet_impl_FixedVector_size_BSUserContent_3(const PointerView *object)
{
    return object->value;
}
}   // namespace ns_bnet_impl_FixedVector_size_BSUserContent_3

// @f4 0x142571eb0
namespace ns_bnet_impl_FixedVector_size_BSUserContent_4 {
// A node with three leading pointers and a payload pointer at offset 0x18.
struct PayloadHolderD {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_impl_FixedVector_size_BSUserContent_4(PayloadHolderD* self)
{
    return self->payload;
}
}   // namespace ns_bnet_impl_FixedVector_size_BSUserContent_4

// @f4 0x142b40fa0
namespace ns_init_DEG_10_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_10_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_10_BSUserContent()
{
    DEG_10_BSUserContent = DEG_1_BSUserContent * 10.0f;
}
}   // namespace ns_init_DEG_10_BSUserContent

// @f4 0x142b40fc0
namespace ns_init_DEG_120_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_120_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_120_BSUserContent()
{
    DEG_120_BSUserContent = DEG_1_BSUserContent * 120.0f;
}
}   // namespace ns_init_DEG_120_BSUserContent

// @f4 0x142b40fe0
namespace ns_init_DEG_135_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_135_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_135_BSUserContent()
{
    DEG_135_BSUserContent = DEG_1_BSUserContent * 135.0f;
}
}   // namespace ns_init_DEG_135_BSUserContent

// @f4 0x142b41000
namespace ns_init_DEG_150_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_150_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_150_BSUserContent()
{
    DEG_150_BSUserContent = DEG_1_BSUserContent * 150.0f;
}
}   // namespace ns_init_DEG_150_BSUserContent

// @f4 0x142b41020
namespace ns_init_DEG_15_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_15_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_15_BSUserContent()
{
    DEG_15_BSUserContent = DEG_1_BSUserContent * 15.0f;
}
}   // namespace ns_init_DEG_15_BSUserContent

// @f4 0x142b41040
namespace ns_init_DEG_180_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_180_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_180_BSUserContent()
{
    DEG_180_BSUserContent = DEG_1_BSUserContent * 180.0f;
}
}   // namespace ns_init_DEG_180_BSUserContent

// @f4 0x142b41060
namespace ns_init_DEG_1_BSUserContent {
extern "C" float DEG_TO_RAD_BSUserContent;
extern "C" float DEG_1_BSUserContent;

void init_DEG_1_BSUserContent()
{
    float val = DEG_TO_RAD_BSUserContent;
    DEG_1_BSUserContent = val;
}
}   // namespace ns_init_DEG_1_BSUserContent

// @f4 0x142b41080
namespace ns_init_DEG_270_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_270_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_270_BSUserContent()
{
    DEG_270_BSUserContent = DEG_1_BSUserContent * 270.0f;
}
}   // namespace ns_init_DEG_270_BSUserContent

// @f4 0x142b410a0
namespace ns_init_DEG_30_BSUserContent {
extern float DEG_1_BSUserContent;
extern const float real_41f00000;
extern float DEG_30_BSUserContent;

// Static initializer: the derived value is a scaled copy of the base value.
void init_DEG_30_BSUserContent()
{
    DEG_30_BSUserContent = real_41f00000 * DEG_1_BSUserContent;
}
}   // namespace ns_init_DEG_30_BSUserContent

// @f4 0x142b410c0
namespace ns_init_DEG_360_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_360_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_360_BSUserContent()
{
    DEG_360_BSUserContent = DEG_1_BSUserContent * 360.0f;
}
}   // namespace ns_init_DEG_360_BSUserContent

// @f4 0x142b410e0
namespace ns_init_DEG_45_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_45_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_45_BSUserContent()
{
    DEG_45_BSUserContent = DEG_1_BSUserContent * 45.0f;
}
}   // namespace ns_init_DEG_45_BSUserContent

// @f4 0x142b41100
namespace ns_init_DEG_5_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_5_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_5_BSUserContent()
{
    DEG_5_BSUserContent = DEG_1_BSUserContent * 5.0f;
}
}   // namespace ns_init_DEG_5_BSUserContent

// @f4 0x142b41120
namespace ns_init_DEG_60_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_60_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_60_BSUserContent()
{
    DEG_60_BSUserContent = DEG_1_BSUserContent * 60.0f;
}
}   // namespace ns_init_DEG_60_BSUserContent

// @f4 0x142b41140
namespace ns_init_DEG_75_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_75_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_75_BSUserContent()
{
    DEG_75_BSUserContent = DEG_1_BSUserContent * 75.0f;
}
}   // namespace ns_init_DEG_75_BSUserContent

// @f4 0x142b41160
namespace ns_init_DEG_90_BSUserContent {
extern float DEG_1_BSUserContent;
extern float DEG_90_BSUserContent;

// Derives one global setting from another at startup.
void init_DEG_90_BSUserContent()
{
    DEG_90_BSUserContent = DEG_1_BSUserContent * 90.0f;
}
}   // namespace ns_init_DEG_90_BSUserContent
