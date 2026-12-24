// Functions of bssystem/BSBTar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <cstdint>
#include "MemoryManager.h"

// @f4 0x141b62060
namespace ns_ReadHeader {
namespace BTar
{
    enum Result
    {
        kOK = 0,
        kBadFormat = 1,
        kReadError = 3
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 aBytes, void* apBuffer) const;
    template <class T> __forceinline BSStorageDefs::ErrorCode ReadT(T& arOut) const
    {
        T value;
        BSStorageDefs::ErrorCode eErr = Read(sizeof(T), &value);
        if (eErr == BSStorageDefs::kSuccess)
            arOut = value;
        return eErr;
    }
};

namespace
{
// src: PC_PDB_2019 0x141b62060
BTar::Result ReadHeader(const BSStorage& aSource, unsigned short& arOutVersion, unsigned short& arOutFileCount)
{
    unsigned int uiMagic = 0;
    BTar::Result eResult = aSource.ReadT(uiMagic) ? BTar::kReadError : BTar::kOK;
    if (eResult == BTar::kOK)
    {
        if (uiMagic != 0x52415442)
            eResult = BTar::kBadFormat;
        else
        {
            if (aSource.ReadT(arOutVersion) == BSStorageDefs::kSuccess)
            {
                if (arOutVersion != 1)
                    eResult = BTar::kBadFormat;
                else
                {
                    if (aSource.ReadT(arOutFileCount))
                        eResult = BTar::kReadError;
                }
            }
            else
                eResult = BTar::kReadError;
        }
    }
    return eResult;
}
}
// Keeps the internal function referenced so it is emitted.
BTar::Result (*g_pfnReadHeader)(const BSStorage&, unsigned short&, unsigned short&) = &ReadHeader;
}   // namespace ns_ReadHeader

// @f4 0x141b62120
namespace ns_PassesBlacklist {
// src: PC_PDB_2019 0x141b62120
// BSSystem/BSBTar.cpp

class FixedLengthMemoryManagementPol
{
};

template <int N>
class BSStaticStringT
{
public:
    BSStaticStringT() throw() : pString(0), sLen(0), sMaxLen(0) {}

    char m_buffer[N + 4];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    char m_pad[12];
};

namespace FilePathUtilities
{
    bool SplitExt(char const* apPath, BSStaticStringT<260>& arRoot, BSStaticStringT<260>& arExtension) throw();
}

class BSFixedString
{
public:
    BSFixedString() throw();
    explicit BSFixedString(char const* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& arOther) throw();
    char const* QString() const throw();

    bool operator==(BSFixedString const& arOther) const throw() { return pData == arOther.pData; }

    char const* pData;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    T const* GetData() const throw() { return static_cast<T const*>(data); }
};

extern char const string_2;

namespace
{

    // True when the filename's extension is not in the blacklist (or no blacklist was given).
    bool PassesBlacklist(BSFixedString const& aFilename, BSScrapArray<BSFixedString> const* apExtensionBlacklist) throw()
    {
        bool result = true;
        if (apExtensionBlacklist)
        {
            unsigned int i = 0;
            BSStaticStringT<260> root;
            BSStaticStringT<260> extension;
            BSFixedString extensionCI;

            if (FilePathUtilities::SplitExt(aFilename.QString(), root, extension))
                extensionCI = BSFixedString(extension.pString ? extension.pString : &string_2);

            unsigned int index = 0xFFFFFFFFu;
            unsigned int count = apExtensionBlacklist->size;
            for (; i < count; ++i)
            {
                if (index != 0xFFFFFFFFu)
                    break;
                if (apExtensionBlacklist->GetData()[i] == extensionCI)
                    index = i;
            }
            result = index == 0xFFFFFFFFu;
        }
        return result;
    }
}
}   // namespace ns_PassesBlacklist

// @f4 0x141b625a0
namespace ns_Find_BSBTar {
int32_t Find_BSBTar(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_BSBTar

// @f4 0x141b625f0
namespace ns_Find_BSFixedString_BSScrapArrayAllocator_BSFixedString {
struct ListedObject;

// Pointer array (heap block at 0x08, count at 0x18).
struct ObjectArray
{
    void* allocatorHeader;
    ListedObject** data;  // 0x08
    uint32_t capacity;    // 0x10
    uint32_t pad14;
    uint32_t size;        // 0x18

    uint32_t Find_BSFixedString_BSScrapArrayAllocator_BSFixedString(ListedObject* const* object) const;
};

// Returns the index of the first slot holding the object, or -1.
uint32_t ObjectArray::Find_BSFixedString_BSScrapArrayAllocator_BSFixedString(ListedObject* const* object) const
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i)
    {
        if (data[i] == *object)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_BSFixedString_BSScrapArrayAllocator_BSFixedString

// @f4 0x141b62690
namespace ns_BTar_ArchiveInfo_FileInfo_ctor_BTar_ArchiveInfo_FileInfo {
void BSFixedString_ctor_BSFixedString(void*);
void* BTar_ArchiveInfo_FileInfo_ctor(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_BSFixedString(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BTar_ArchiveInfo_FileInfo_ctor_BTar_ArchiveInfo_FileInfo

// @f4 0x141b626c0
namespace ns_BTar_ArchiveInfo_FileInfo_ctor_BSFixedString_u_int64 {
// The engine's interned string; its copy constructor is in the shared symbol map.
// src: reasoned name (shared symbol map)
class BSFixedString {
public:
    void* data;  // +0x00
    __declspec(nothrow) BSFixedString(const BSFixedString& other);
};

// A named value: a string followed by a pointer payload.
// src: reasoned name
class NamedValue {
public:
    BSFixedString name;  // +0x00
    void* value;         // +0x08

    NamedValue(const BSFixedString& a_name, void* a_value);
};

// Stores a copy of the name and the payload.
// src: reasoned name
NamedValue::NamedValue(const BSFixedString& a_name, void* a_value)
    : name(a_name), value(a_value)
{
}
}   // namespace ns_BTar_ArchiveInfo_FileInfo_ctor_BSFixedString_u_int64

// @f4 0x141b62700
namespace ns_std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_dtor(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_dtor

// @f4 0x141b62780
namespace ns_std_default_delete_unsigned_char_0_operator_call {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_default_delete_unsigned_char_0_operator_call(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_default_delete_unsigned_char_0_operator_call

// @f4 0x141b627c0
namespace ns_BTar_ArchiveInfo_FileInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BTar_ArchiveInfo_FileInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BTar_ArchiveInfo_FileInfo_scalar_deleting_dtor

// @f4 0x141b62820
namespace ns_BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall BSFixedString_ctor_BSFixedString(void* a1, void* a2);

struct Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_Add(void* pThis, void* a2) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 0x10);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    uint8_t* elem = *reinterpret_cast<uint8_t**>(pThis) + static_cast<uint64_t>(idx) * 0x10;
    if (elem) {
        BSFixedString_ctor_BSFixedString(elem, a2);
        *reinterpret_cast<uint64_t*>(elem + 8) = *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(a2) + 8);
    }
    return idx;
}
}   // namespace ns_BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_Add

// @f4 0x141b628b0
namespace ns_BSTArray_AddUninitialized_BSBTar {
struct BTar_ArchiveInfo_FileInfo;  // BTar::ArchiveInfo::FileInfo

// BSTArray<BTar::ArchiveInfo::FileInfo, BSTArrayHeapAllocator>
struct BTar_ArchiveInfo_FileInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BTar_ArchiveInfo_FileInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BTar::ArchiveInfo::FileInfo) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSBTar

// @f4 0x141b628f0
namespace ns_BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedString_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_Clear

// @f4 0x141b62960
namespace ns_BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_DestructItems {
void BSFixedString_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSFixedString_dtor(entry);
        ++entry;
    }
}
}   // namespace ns_BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_DestructItems

// @f4 0x141b629c0
namespace ns_std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_Delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_Delete(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_Delete
