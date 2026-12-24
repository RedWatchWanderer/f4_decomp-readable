// Functions of shared/fileio/BGSPluginsFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x1400462d0
namespace ns_PluginsFile_GetPluginsFileAndPath {
// A fixed string buffer with inline storage: the data pointer refers to the
// inline array once the buffer has been grown.  src: FormatFixedString260
struct FixedStringBuffer260 {
    char m_szInline[0x108];     // 0x000
    const char* m_pData;        // 0x108
    uint16_t m_uiLength;        // 0x110
    uint16_t m_uiCapacity;      // 0x112

    FixedStringBuffer260() : m_pData(0), m_uiLength(0), m_uiCapacity(0) {}
};

// The plugin list name prefix and the fallback text.  src: reasoned name
extern "C" char BSUtilities_pLocalAppDataPath[];
extern "C" char string_2[];

// Formats a string into a fixed buffer; the BSFixedString constructor.
// src: symbol table
extern "C" int BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(FixedStringBuffer260* buffer, const char* format, ...);
extern "C" void BSFixedString_ctor_char(void* self, const char* text);

// Names the string that holds the plugin list.  src: reasoned name
void* PluginsFile_GetPluginsFileAndPath(void* self)
{
    FixedStringBuffer260 buffer;
    BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sPlugins.txt", BSUtilities_pLocalAppDataPath);
    const char* text = buffer.m_pData ? buffer.m_pData : string_2;
    BSFixedString_ctor_char(self, text);
    return self;
}
}   // namespace ns_PluginsFile_GetPluginsFileAndPath

// @f4 0x140046330
namespace ns_PluginsFile_WriteOut {
// FixedLengthMemoryManagementPol<char, LEN>  // src: PDB 1.10.155
template <int LEN>
struct FixedLengthMemoryManagementPol
{
    char pMemberString[LEN];
};

// BSStringT<char, LEN, Policy>: an optional heap pointer in front of the policy's inline storage.
// src: PDB 1.10.155
template <class T, int LEN, class Policy>
struct __declspec(align(8)) BSStringT : Policy
{
    T* pString;         // 0x108
    uint16_t sLen;      // 0x110
    uint16_t sMaxLen;   // 0x112
};

// BSStaticStringT<LEN>: the string that keeps its characters inside itself.
// src: PDB 1.10.155
template <int LEN>
struct BSStaticStringT : BSStringT<char, LEN, FixedLengthMemoryManagementPol<LEN> >
{
};

// BSTArray<T, Allocator>  // src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* p) { pItem = p; }
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& r) const { return pItem != r.pItem; }
        const T* pItem;
    };
    const_iterator begin() const { const T* p = 0; if (size) p = (const T*)data; return p; }
    const_iterator end() const { return !size ? 0 : (const T*)data + size; }
};


// BSSystemFile  // src: PDB 1.10.155
struct BSSystemFile
{
    void SetErrorState(unsigned int auiError) { uiFlags = (uiFlags & 0x80000000) | auiError; }
    unsigned int uiFlags;   // 0x00
    void* hFile;            // 0x08
};

// TESFile  // src: PDB 1.10.155
struct TESFile
{
    unsigned char pad000[0x70];                 // 0x000
    char m_Filename[260];                       // 0x070
    unsigned char pad174[0x358 - 0x174];        // 0x174
    unsigned int iMasterCount;                  // 0x358
};

// BSUtilities::pLocalAppDataPath  // src: PDB 1.10.155
extern const char BSUtilities_pLocalAppDataPath[];
// The header line every Plugins.txt starts with, kept by pointer.
extern const char* strPluginsFileHeader_uValue_str;

extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesA(const char* apFileName);
extern "C" __declspec(dllimport) int __stdcall SetFileAttributesA(const char* apFileName, unsigned long auiAttributes);

// BSStringT<char,260,FixedLengthMemoryManagementPol>::SPrintF  // src: PDB 1.10.155
int BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(BSStringT<char, 260, FixedLengthMemoryManagementPol<260> >* apString, const char* apFormat, ...);

// TESFile::GetChecked  // src: PDB 1.10.155
bool TESFile_GetChecked(TESFile* apFile);

// BSFixedString::BSFixedString(const char*)  // src: PDB 1.10.155
void BSFixedString_ctor_char(BSFixedString* apThis, const char* apString);
// BSFixedString::~BSFixedString()  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* apThis);
// BSFixedString::QString()  // src: PDB 1.10.155
const char* BSFixedString_QString(BSFixedString* apThis);

// BSSystemFile::BSSystemFile(const char*, AccessMode, OpenMode, bool, unsigned __int64, bool)
// src: PDB 1.10.155
void BSSystemFile_ctor_BSSystemFile(BSSystemFile* apThis, const char* apFileName, unsigned int aeAccessMode,
                   unsigned int aeOpenMode, bool abAsync, unsigned __int64 auiReserved, bool abUnused);
// BSSystemFile::~BSSystemFile()  // src: PDB 1.10.155
void BSSystemFile_dtor(BSSystemFile* apThis);
// BSSystemFile::DeleteFileA(const char*)  // src: PDB 1.10.155
unsigned int BSSystemFile_DeleteFileA(const char* apFileName);
// BSSystemFile::DoWrite(const void*, unsigned int, unsigned __int64*)  // src: PDB 1.10.155
unsigned int BSSystemFile_DoWrite(BSSystemFile* apThis, const void* apvData, unsigned int auiSize,
                           unsigned __int64* apuiWritten);
// BSSystemFile::DoFlush()  // src: PDB 1.10.155
unsigned int BSSystemFile_DoFlush(BSSystemFile* apThis);

// BSGameDataSystemUtility::IsDLCMasterOrCCFile(const char*)  // src: PDB 1.10.155
bool BSGameDataSystemUtility_IsDLCMasterOrCCFile(const char* apFileName);

namespace PluginsFile
{
    // src: PC_PDB_2019 0x140046330
    bool WriteOut(const BSTArray<TESFile*, BSTArrayHeapAllocator>& aFileList)
    {
        bool bOk = true;

        BSStaticStringT<260> strpluginName;
        strpluginName.pString = nullptr;
        strpluginName.sLen = 0;
        strpluginName.sMaxLen = 0;
        BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&strpluginName, "%sPlugins.txt", BSUtilities_pLocalAppDataPath);

        BSFixedString strdataFilename;
        BSFixedString_ctor_char(&strdataFilename, strpluginName.pString ? strpluginName.pString : "");

        unsigned long uiAttributes = GetFileAttributesA(BSFixedString_QString(&strdataFilename));
        if (uiAttributes != 0xFFFFFFFF)
        {
            SetFileAttributesA(BSFixedString_QString(&strdataFilename), uiAttributes & 0xFFFFFFFE);
            if (BSSystemFile_DeleteFileA(BSFixedString_QString(&strdataFilename)) != 0)
                bOk = false;
        }

        if (aFileList.size != 0 && bOk)
        {
            BSSystemFile pluginFile;
            BSSystemFile_ctor_BSSystemFile(&pluginFile, BSFixedString_QString(&strdataFilename), 2, 2, false, 0, false);

            if ((pluginFile.uiFlags & 0x3FFFFFFF) == 0)
            {
                unsigned __int64 written = 0;
                const char* pHeader = strPluginsFileHeader_uValue_str;
                pluginFile.SetErrorState(BSSystemFile_DoWrite(&pluginFile, pHeader, (unsigned int)strlen(pHeader), &written));

                for (BSTArray<TESFile*, BSTArrayHeapAllocator>::const_iterator pIter = aFileList.begin(), pEnd = aFileList.end(); pIter != pEnd; ++pIter)
                {
                    TESFile* pPlugin = *pIter;
                    if (pPlugin != nullptr
                        && pPlugin->iMasterCount != 0
                        && !BSGameDataSystemUtility_IsDLCMasterOrCCFile(pPlugin->m_Filename))
                    {
                        strpluginName.pString = nullptr;
                        strpluginName.sLen = 0;
                        strpluginName.sMaxLen = 0;

                        bool bChecked = TESFile_GetChecked(pPlugin);
                        BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&strpluginName, "%s%s\n", bChecked ? "*" : "", pPlugin->m_Filename);

                        unsigned int uiLength = strpluginName.sLen == 0xFFFF
                                                    ? (unsigned int)strlen(strpluginName.pString)
                                                    : (unsigned int)strpluginName.sLen;
                        pluginFile.SetErrorState(BSSystemFile_DoWrite(&pluginFile, strpluginName.pString ? strpluginName.pString : "", uiLength, &written));
                    }
                }
            }
            else
            {
                bOk = false;
            }

            pluginFile.SetErrorState(BSSystemFile_DoFlush(&pluginFile));
            BSSystemFile_dtor(&pluginFile);
        }

        BSFixedString_dtor(&strdataFilename);
        return bOk;
    }
}
}   // namespace ns_PluginsFile_WriteOut

// @f4 0x1400467d0
namespace ns_AddUnique_BSFixedString_BSTArrayHeapAllocator {
struct SearchContext {
    void** items;         // +0x00
    uint8_t pad_08[0x08]; // +0x08
    uint32_t count;       // +0x10

    int32_t Find(void** key) const
    {
        uint32_t n = count;
        int32_t result = -1;
        for (uint32_t index = 0; index < n && result == -1; ++index) {
            if (items[index] == *key)
                result = (int32_t)index;
        }
        return result;
    }
};

int32_t BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(SearchContext* context, void** key);
int32_t AddUnique_BSFixedString_BSTArrayHeapAllocator(SearchContext* context, void** key)
{
    int32_t result = context->Find(key);
    if (result == -1)
        result = BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(context, key);
    return result;
}
}   // namespace ns_AddUnique_BSFixedString_BSTArrayHeapAllocator

// @f4 0x140046830
namespace ns_BSTArray_ConstructItems_BGSPluginsFile {
// A fixed string handle: one pointer to the interned string data.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);

    void* data;
};

// The block an array of fixed strings lives in.
struct FixedStringArray {
    BSFixedString* data;
};

// Constructs count strings at data[index], copying each one from value.
void BSTArray_ConstructItems_BGSPluginsFile(FixedStringArray* array, uint32_t index, uint32_t count, const BSFixedString& value)
{
    BSFixedString* slot = array->data + index;
    if (count == 0)
        return;

    uint64_t remaining = count;
    do {
        if (slot)
            slot->BSFixedString::BSFixedString(value);
        ++slot;
    } while (--remaining);
}
}   // namespace ns_BSTArray_ConstructItems_BGSPluginsFile

// @f4 0x140046880
namespace ns_Find_BGSPluginsFile {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_BGSPluginsFile(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.
int32_t BSTPointerArray::Find_BGSPluginsFile(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSPluginsFile

// @f4 0x1400468d0
namespace ns_Find_BSFixedString_BSTArrayHeapAllocator_BSFixedString {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSFixedString_BSTArrayHeapAllocator_BSFixedString(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSFixedString_BSTArrayHeapAllocator_BSFixedString

// @f4 0x140046930
namespace ns_SettingT_INISettingCollection_ctor_BGSPluginsFile {
extern "C" {
    extern void* SettingT_INISettingCollection_vftable[];
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void __fastcall SettingT_INISettingCollection_InitCollection();
}

struct _140046930_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _140046930_Coll* SettingT_INISettingCollection_pCollection;

struct _140046930_Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    _140046930_Setting(void* a2, void* a3);
};

_140046930_Setting::_140046930_Setting(void* a2, void* a3)
    : defVal(a2), name(a3), vtbl(SettingT_INISettingCollection_vftable)
{
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(this);
    etMemContextS_2 = saved;
}
}   // namespace ns_SettingT_INISettingCollection_ctor_BGSPluginsFile

// @f4 0x140046a20
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile {
struct SharedString
{
    const void* entry;
    SharedString* BSFixedString_ctor_BSFixedString(const SharedString& source);
};

struct StringArrayStorage
{
    SharedString* entries;
    uint32_t capacity;
};

struct StringArray : StringArrayStorage
{
    uint32_t size;
};

struct AllocatorOperations;
struct ArrayAllocator
{
    const AllocatorOperations* operations;
    StringArray* array;
};

extern const AllocatorOperations BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const AllocatorOperations BSTArrayBase_IAllocatorFunctor_vftable;

uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, ArrayAllocator* allocator,
                      uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(StringArray* array, const SharedString& value)
{
    ArrayAllocator allocator = { &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, array };
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->size, &allocator, array->capacity, sizeof(SharedString));
    allocator.operations = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != uint32_t(-1))
    {
        SharedString* slot = array->entries + index;
        if (slot)
            slot->BSFixedString_ctor_BSFixedString(value);
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile

// @f4 0x140046aa0
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_AddUninitialized {
struct BSFixedString;  // BSFixedString

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFixedStringArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSFixedString) */);
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140046b00
namespace ns_BSSystemFile_Flush {
extern "C" uint32_t BSSystemFile_DoFlush();

void BSSystemFile_Flush(uint32_t* self)
{
    uint32_t v = BSSystemFile_DoFlush();
    *self = (*self & 0x80000000u) | v;
}
}   // namespace ns_BSSystemFile_Flush

// @f4 0x140046b70
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF {
class FixedStringBuffer260;
int BSStringT_char_260_FixedLengthMemoryManagementPol_VSPrintF(FixedStringBuffer260* output, const char* format, va_list args);

// src: the formatting helper assigns the formatted text to a 260-byte inline buffer.
int FormatFixedString260(FixedStringBuffer260* output, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int length = BSStringT_char_260_FixedLengthMemoryManagementPol_VSPrintF(output, format, args);
    va_end(args);
    return length;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x140046bc0
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_VSPrintF {
struct _140046bc0_BSString {
    uint8_t inlineBuf[0x108];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format(char* fmt, va_list args);
};

int _140046bc0_BSString::Format(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x104;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x140046cf0
namespace ns_BSSystemFile_Write {
extern "C" uint32_t BSSystemFile_DoWrite();

struct S { uint32_t v; };

void BSSystemFile_Write(S* self)
{
    uint32_t r = BSSystemFile_DoWrite();
    self->v &= 0x80000000;
    self->v |= r;
}
}   // namespace ns_BSSystemFile_Write

// @f4 0x1429a2790
namespace ns_init_strPluginsFileHeader {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting strPluginsFileHeader_2;   // INISetting "strPluginsFileHeader:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_strPluginsFileHeader();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "strPluginsFileHeader:General": registers it with the INISettingCollection.
// src: STRING "strPluginsFileHeader:General" (the key of the setting at strPluginsFileHeader_2)
void InitINISetting_strPluginsFileHeader_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&strPluginsFileHeader_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_strPluginsFileHeader);
}
}   // namespace ns_init_strPluginsFileHeader

// @f4 0x142b52770
namespace ns_atexit_strPluginsFileHeader {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "strPluginsFileHeader:General".
extern SettingT<INISettingCollection> strPluginsFileHeader_2;

// Exit-time destructor of the INI setting "strPluginsFileHeader:General".  src: STRING "strPluginsFileHeader:General" (the setting's key)
void DestroyINISetting_strPluginsFileHeader_General()
{
    strPluginsFileHeader_2.~SettingT();
}
}   // namespace ns_atexit_strPluginsFileHeader
