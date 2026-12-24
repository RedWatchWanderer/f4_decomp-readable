// Functions of bsresource/BSResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <ctype.h>
#include <string.h>
#include <wctype.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141b7cd40
namespace ns_BSResource_PrepareName {
inline bool IsPathSeparator(char character)
{
    return character == '/' || character == '\\';
}

const char* BSResource_PrepareName(char* buffer, uint32_t bufferSize,
                        const char* path, const char* prefix)
{
    const char* relative = 0;
    const char* cursor = path;
    const size_t prefixLength = strlen(prefix);

    if (tolower(path[0]) == towlower(prefix[0]))
    {
        if (_strnicmp(path, prefix, prefixLength) == 0)
            relative = path;
    }
    else
    {
        int character = *cursor;
        while (character)
        {
            ++cursor;
            if (relative)
                return relative;
            if ((character == '/' || character == '\\') && prefixLength
                && _strnicmp(cursor, prefix, prefixLength - 1) == 0
                && IsPathSeparator(cursor[prefixLength - 1]))
            {
                relative = cursor;
            }
            character = *cursor;
        }
    }

    if (relative)
        return relative;

    strcpy_s(buffer, bufferSize, prefix);
    strcat_s(buffer, bufferSize, path);
    return buffer;
}
}   // namespace ns_BSResource_PrepareName

// @f4 0x141b7ce50
namespace ns_BSResource_SkipPrefix {
void* BSTSingletonImplicit_BSResource_RemapTable_QInstance(void*);
void BSResource_SkipPrefix_RemapTable(void*, void*, void*);

void BSResource_SkipPrefix(void* object, void* object2)
{
    BSResource_SkipPrefix_RemapTable(object, object2, BSTSingletonImplicit_BSResource_RemapTable_QInstance(object));
}
}   // namespace ns_BSResource_SkipPrefix

// @f4 0x141b7ce90
namespace ns_BSResource_ArchiveRegisteredEvent_ctor {
struct Node
{
    uint8_t unknown000[0xc];
    long refCount;
};

struct Wrapper
{
    Node* node;
    void* value;
};

Wrapper* BSResource_ArchiveRegisteredEvent_ctor(Wrapper* result, void* value, Node** source)
{
    result->node = *source;
    Node* node = *source;
    if (node != NULL)
    {
        long count = node->refCount;
        long expected;
        long newRef;
        long previous;
        do
        {
            expected = count;
            newRef = expected + 0x1000;
            previous = _InterlockedCompareExchange(&node->refCount, newRef, expected);
            count = previous;
        } while (previous != expected);
        result->value = value;
        return result;
    }
    result->value = value;
    return result;
}
}   // namespace ns_BSResource_ArchiveRegisteredEvent_ctor

// @f4 0x141b7cee0
namespace ns_BSResource_ArchiveRegisteredEvent_dtor {
struct Cls {
    void** vtable;
    uint8_t unk08[4];
    volatile long refCount;
};

extern "C" void BSResource_ArchiveRegisteredEvent_dtor(Cls** self)
{
    Cls* obj = *self;
    if (obj == nullptr) {
        return;
    }
    long eax = obj->refCount;
    long r8d;
    long edx;
    do {
        edx = eax;
        r8d = eax - 0x1000;
        eax = _InterlockedCompareExchange(&obj->refCount, r8d, edx);
    } while (eax != edx);
    if ((r8d & 0xFFFFF000) != 0) {
        return;
    }
    void** vtbl = obj->vtable;
    typedef void (*Fn)(Cls*, int);
    Fn fn = reinterpret_cast<Fn>(vtbl[0]);
    fn(obj, 1);
}
}   // namespace ns_BSResource_ArchiveRegisteredEvent_dtor

// @f4 0x141b7d050
namespace ns_BSResource_KillSDM {
extern "C" void BSResource_SDirectory2_KillSDM();
extern "C" void BSResource_Archive2_KillSDM();
extern "C" void BSResource_ReadBuffer_KillSDM();
extern "C" void BSResource_Private_UnregisterDefaultLocations();
extern "C" void BSTScatterTableBase_dtor_IEntryDB(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSources;
extern "C" void* BSTSingletonSDMBase_pinstanceS_DevNull;
extern "C" void* BSTSingletonSDMBase_pinstanceS_GlobalPaths;
extern "C" void* BSTSingletonSDMBase_pinstanceS_ExtensionToDB;
extern "C" void* BSTSingletonSDMBase_pinstanceS_GlobalLocations;

extern "C" void BSResource_KillSDM()
{
    BSResource_SDirectory2_KillSDM();
    BSResource_Archive2_KillSDM();

    void* p = BSTSingletonSDMBase_pinstanceS_EventSources;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(p, nullptr);
        BSTSingletonSDMBase_pinstanceS_EventSources = nullptr;
    }

    p = BSTSingletonSDMBase_pinstanceS_DevNull;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(p, nullptr);
        BSTSingletonSDMBase_pinstanceS_DevNull = nullptr;
    }

    p = BSTSingletonSDMBase_pinstanceS_GlobalPaths;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(p, nullptr);
        BSTSingletonSDMBase_pinstanceS_GlobalPaths = nullptr;
    }

    BSResource_ReadBuffer_KillSDM();
    BSResource_Private_UnregisterDefaultLocations();

    p = BSTSingletonSDMBase_pinstanceS_ExtensionToDB;
    if (p != nullptr) {
        BSTScatterTableBase_dtor_IEntryDB(reinterpret_cast<uint8_t*>(p) + 0x18);
        BSTSingletonSDMBase_pinstanceS_ExtensionToDB = nullptr;
    }

    p = BSTSingletonSDMBase_pinstanceS_GlobalLocations;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(p, nullptr);
        BSTSingletonSDMBase_pinstanceS_GlobalLocations = nullptr;
    }
}
}   // namespace ns_BSResource_KillSDM

// @f4 0x141b7d100
namespace ns_BSResource_SetAllowRuntimeStreamCreation {
// mov byte ptr [rip -> BSResource_AllowRuntimeStreamCreation], cl. // src: reasoned name

extern "C" { extern unsigned char BSResource_AllowRuntimeStreamCreation; }

void BSResource_SetAllowRuntimeStreamCreation(char v)
{
    BSResource_AllowRuntimeStreamCreation = v;
}
}   // namespace ns_BSResource_SetAllowRuntimeStreamCreation

// @f4 0x141b7d110
namespace ns_BSResource_RegisterLocation {
namespace BSResource {

class Location;
struct GlobalLocations;

}

extern BSResource::GlobalLocations* BSTSingletonSDMBase_pinstanceS_GlobalLocations;

void BSResource_GlobalLocations_FlushPendingMounts(BSResource::GlobalLocations* locations);
void BSResource_GlobalLocations_Insert(BSResource::GlobalLocations* locations, BSResource::Location* location, uint32_t priority);

namespace BSResource {

// Adds a resource location (a folder or archive set) to the global search list at a priority.  src: modding community (CommonLibF4 + Address Library)
void RegisterLocation(Location* location, uint32_t priority)
{
    GlobalLocations* locations = BSTSingletonSDMBase_pinstanceS_GlobalLocations;
    BSResource_GlobalLocations_FlushPendingMounts(locations);
    BSResource_GlobalLocations_Insert(locations, location, priority);
}

}
}   // namespace ns_BSResource_RegisterLocation

// @f4 0x141b7d160
namespace ns_BSResource_GetLocationRoot {
namespace BSResource
{
    class Location;

    extern unsigned char globalWithDevNull_bMounted;
    extern void* globalWithDevNull;
    extern void* globalWithDevNull_pLhs;
    extern void* globalWithDevNull_pRhs;
    extern unsigned int S1_BSResource;
    extern void* BSTSingletonSDMBase_pinstanceS_GlobalPaths;
    extern void* BSTSingletonSDMBase_pinstanceS_DevNull;
    extern unsigned char atexit_BSResource_GetLocationRoot_globalWithDevNull;
    extern unsigned char BSResource_LocationTree_vftable[];

    extern "C" void __cdecl atexit_atonexit(void (__cdecl*)());

    // src: PC_PDB_2019 0x141b7d160
    void GetLocationRoot(Location* const& arpLocation, bool abIncludeDevNull)
    {
        unsigned int state = S1_BSResource;
        if ((state & 1) == 0)
        {
            globalWithDevNull_bMounted = 0;
            S1_BSResource = state | 1;
            globalWithDevNull = (void*)&BSResource_LocationTree_vftable;
            globalWithDevNull_pLhs = BSTSingletonSDMBase_pinstanceS_GlobalPaths;
            globalWithDevNull_pRhs = BSTSingletonSDMBase_pinstanceS_DevNull;
            atexit_atonexit((void (__cdecl*)())&atexit_BSResource_GetLocationRoot_globalWithDevNull);
        }
        Location* p = (Location*)&globalWithDevNull;
        if (!abIncludeDevNull)
            p = (Location*)BSTSingletonSDMBase_pinstanceS_GlobalPaths;
        const_cast<Location*&>(arpLocation) = p;
    }
}
}   // namespace ns_BSResource_GetLocationRoot

// @f4 0x141b7d1f0
namespace ns_BSResource_UnregisterLocation {
extern void* BSTSingletonSDMBase_pinstanceS_GlobalLocations;
void BSResource_GlobalLocations_Unregister(void*, void*);

void BSResource_UnregisterLocation(void* apArg1)
{
    BSResource_GlobalLocations_Unregister(BSTSingletonSDMBase_pinstanceS_GlobalLocations, apArg1);
}
}   // namespace ns_BSResource_UnregisterLocation

// @f4 0x141b7d210
namespace ns_BSResource_UnmountGlobalLocations {
// src: reasoned; the global at 0x145c07eb8 (an enable flag at +8, vtable slot 2 runs it)
class Runner {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    bool enabled;  // 08
};

extern Runner* BSTSingletonSDMBase_pinstanceS_GlobalLocations;

// src: reasoned; runs the global runner (slot 2) when it is enabled. Name unknown.
void BSResource_UnmountGlobalLocations()
{
    Runner* runner = BSTSingletonSDMBase_pinstanceS_GlobalLocations;
    if (runner->enabled) {
        runner->Slot02();
    }
}
}   // namespace ns_BSResource_UnmountGlobalLocations

// @f4 0x141b7d230
namespace ns_BSResource_RegisterGlobalPath {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct NameTable {
    uint8_t state[0x10];
};

struct NameRegistry {
    uint8_t unk00[0x18];
    NameTable table;        // +0x18
};

extern NameRegistry* BSTSingletonSDMBase_pinstanceS_GlobalPaths;

void BSFixedString_ctor(BSFixedString* name);
void BSResource_GlobalPaths_MakeName(NameRegistry* registry, BSFixedString* name, void* arg);
bool IsInSortedArray_BSFixedString_BSTArrayHeapAllocator(NameTable* table, BSFixedString* name);
void SortedInsert_BSFixedString_BSTArrayHeapAllocator(NameTable* table, BSFixedString* name);

void BSResource_RegisterGlobalPath(void* arg)
{
    ContextSave save(9);
    NameRegistry* registry = BSTSingletonSDMBase_pinstanceS_GlobalPaths;
    void* storage[1];
    BSFixedString* name = (BSFixedString*)storage;
    BSFixedString_ctor(name);
    BSResource_GlobalPaths_MakeName(registry, name, arg);
    if (!IsInSortedArray_BSFixedString_BSTArrayHeapAllocator(&registry->table, name))
        SortedInsert_BSFixedString_BSTArrayHeapAllocator(&registry->table, name);
    name->~BSFixedString();
    save.Restore();
}
}   // namespace ns_BSResource_RegisterGlobalPath

// @f4 0x141b7d2e0
namespace ns_BSResource_UnregisterGlobalPath {
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSResource_GlobalPaths_MakeName(void* self, void* a, void* b);
extern "C" int SortedFind_BSFixedString_BSTArrayHeapAllocator(void* self, void* a);
extern "C" void BSTArray_BSFixedString_BSTArrayHeapAllocator_Remove(void* self, uint32_t a, uint32_t b);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_GlobalPaths;

struct Cls {
    uint8_t unk00[0x18];
};

extern "C" void BSResource_UnregisterGlobalPath(Cls* self)
{
    void* rdi = BSTSingletonSDMBase_pinstanceS_GlobalPaths;
    uint8_t buf[8];
    BSFixedString_ctor(buf);
    BSResource_GlobalPaths_MakeName(rdi, buf, self);
    int idx = SortedFind_BSFixedString_BSTArrayHeapAllocator(reinterpret_cast<uint8_t*>(rdi) + 0x18, buf);
    if (idx != -1) {
        BSTArray_BSFixedString_BSTArrayHeapAllocator_Remove(reinterpret_cast<uint8_t*>(rdi) + 0x18, static_cast<uint32_t>(idx), 1);
    }
    BSFixedString_dtor(buf);
}
}   // namespace ns_BSResource_UnregisterGlobalPath

// @f4 0x141b7d3d0
namespace ns_BSResource_UnregisterDBExtension {
extern void* BSTSingletonSDMBase_pinstanceS_ExtensionToDB;
void BSResource_ExtensionToDB_Unregister(void*, int, void*);

void BSResource_UnregisterDBExtension(int apArg1, void* apArg2)
{
    BSResource_ExtensionToDB_Unregister(BSTSingletonSDMBase_pinstanceS_ExtensionToDB, apArg1, apArg2);
}
}   // namespace ns_BSResource_UnregisterDBExtension

// @f4 0x141b7d440
namespace ns_BSResource_GetOrCreateStream {
void BSResource_TGetOrCreateStream_Stream();

void BSResource_GetOrCreateStream(void)
{
    BSResource_TGetOrCreateStream_Stream();
    return;
}
}   // namespace ns_BSResource_GetOrCreateStream

// @f4 0x141b7d450
namespace ns_BSResource_GetAsyncStream {
struct TableOwner;

void** BSResource_SDirectory2_GetReader(TableOwner** outOwner);
bool BSResource_SDirectory2_Retrieve_AsyncStream(void* item, TableOwner* owner, void* arg);
void ClearTables(TableOwner* owner);

int BSResource_GetAsyncStream(TableOwner* owner, void* arg)
{
    TableOwner* table;
    void** entry = BSResource_SDirectory2_GetReader(&table);
    int found = !BSResource_SDirectory2_Retrieve_AsyncStream(*entry, owner, arg);
    ClearTables(table);
    return found;
}
}   // namespace ns_BSResource_GetAsyncStream

// @f4 0x141b7d650
namespace ns_BSResource_Exists {
namespace BSResource { class Location; class LocationTree; struct Info; }

extern "C" unsigned char BSResource_LocationTree_vftable[];
extern "C" unsigned char BSResource_Location_vftable[];
extern "C" BSResource::Location* BSTSingletonSDMBase_pinstanceS_GlobalPaths;
typedef int (*LocationTreeGetInfoFn)(BSResource::LocationTree*, const char*, BSResource::Info*, void*);
extern "C" LocationTreeGetInfoFn BSResource_Exists_data;
typedef void (*LocationUnmountFn)(BSResource::Location*);
extern "C" LocationUnmountFn lambda_b53adc36_operator_call_data;

namespace BSResource
{

class ID
{
public:
    unsigned __int64 uiFile;
    unsigned __int64 uiExtension;
};

struct Info
{
    unsigned __int64 uiCreateTime;
    unsigned __int64 uiModifyTime;
    unsigned __int64 uiFileSize;
};

class Location
{
public:
    Location() : bMounted(false) {}

    void* pVtable;
    bool bMounted;
};

class LocationTree : public Location
{
public:
    LocationTree() : pLhs(nullptr), pRhs(nullptr)
    {
        pVtable = BSResource_LocationTree_vftable;
    }

    Location* pLhs;
    Location* pRhs;
};

struct Cursor;

struct ReaderPointer
{
    Cursor* pPtr;
};

}

void BSResource_ID_ctor_char_BSResourceID(BSResource::ID* apId, const char* apNameText);
BSResource::ReaderPointer* BSResource_SDirectory2_GetReader(BSResource::ReaderPointer* apOut);
bool BSResource_SDirectory2_Exists(BSResource::Cursor* apCursor, const BSResource::ID* apId);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(BSResource::Cursor* apCursor);

namespace BSResource
{

// src: PC_PDB_2019 0x141b7d650
bool Exists(const char* apNameText, Location* apOptionalStart)
{
    ID id;
    BSResource_ID_ctor_char_BSResourceID(&id, apNameText);

    ReaderPointer reader;
    bool bFound = BSResource_SDirectory2_Exists(BSResource_SDirectory2_GetReader(&reader)->pPtr, &id);
    BSResource_SDirectory2_HandlePolicy_ReleaseReader(reader.pPtr);
    if (!bFound)
    {
        Info scratch;
        // The two timestamps come back from the lookup; the size field is cleared on its own.
        memset(&scratch, 0, 16);
        LocationTree tree;
        scratch.uiFileSize = 0;
        tree.pLhs = apOptionalStart;
        tree.pRhs = BSTSingletonSDMBase_pinstanceS_GlobalPaths;

        int iError = BSResource_Exists_data(&tree, apNameText, &scratch, nullptr);

        tree.pVtable = BSResource_Location_vftable;
        if (tree.bMounted)
            lambda_b53adc36_operator_call_data(&tree);

        // Q14: the conditional expression keeps the success test as the plain comparison it is.
        return iError == 0 ? true : false;
    }
    return bFound;
}

}
}   // namespace ns_BSResource_Exists

// @f4 0x141b7d8a0
namespace ns_BSResource_RegisterStreamAt {
struct ResourceId
{
    uint32_t directoryHash;
    uint32_t fileHash;
    uint32_t extensionHash;
};

struct RegistryContext;
struct ResourceProvider;

struct RegistryLock
{
    RegistryContext* context;
};

ResourceId* BSResource_ID_ctor_char_BSResourceID(ResourceId* id, const char* path);
RegistryLock* BSResource_SDirectory2_GetWriter(RegistryLock* lock);
void BSResource_SDirectory2_Register(RegistryLock* lock, const ResourceId* id, const char* path, ResourceProvider* provider);
void BSResource_SDirectory2_HandlePolicy_ReleaseWriter(RegistryContext* context);

void BSResource_RegisterStreamAt(const char* path, ResourceProvider* provider)
{
    ResourceId id;
    ResourceId* key = BSResource_ID_ctor_char_BSResourceID(&id, path);
    RegistryLock lock;
    RegistryLock* acquired = BSResource_SDirectory2_GetWriter(&lock);
    BSResource_SDirectory2_Register(acquired, key, path, provider);
    BSResource_SDirectory2_HandlePolicy_ReleaseWriter(lock.context);
}
}   // namespace ns_BSResource_RegisterStreamAt

// @f4 0x141b7d900
namespace ns_BSResource_RegisterArchive {
// The two vtables below belong to BSResource::LocationTree and BSResource::Location;
// their identities come from the RTTI vtable symbols in the executable.
extern "C" {
    extern char BSResource_LocationTree_vftable[];        // LocationTree vftable
    extern char BSResource_Location_vftable[];        // Location vftable
    extern void* BSTSingletonSDMBase_pinstanceS_GlobalPaths;
    extern void (*lambda_b53adc36_operator_call_data)(void*);
    void BSResource_Archive2_Register(void* a1, void* a2);
}

struct LocationNode {
    char* vtable;      // 0x00
    bool flag;         // 0x08
    void* arg2;        // 0x10
    void* global;      // 0x18
};

void BSResource_RegisterArchive(char* a1, void* a2)
{
    if (a1 && *a1) {
        LocationNode node;
        node.arg2 = a2;
        node.vtable = BSResource_LocationTree_vftable;
        node.flag = false;
        node.global = BSTSingletonSDMBase_pinstanceS_GlobalPaths;
        BSResource_Archive2_Register(a1, &node);
        node.vtable = BSResource_Location_vftable;
        if (node.flag)
            lambda_b53adc36_operator_call_data(&node);
    }
}
}   // namespace ns_BSResource_RegisterArchive

// @f4 0x141b7d970
namespace ns_BSResource_RegisterArchive2 {
uint64_t BSResource_Archive2_Register(uint64_t, uint64_t);
extern uint64_t (*lambda_b53adc36_operator_call_data)(uint64_t);

extern unsigned char BSResource_LocationTree_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_GlobalPaths;
extern unsigned char BSResource_Location_vftable[];

uint64_t BSResource_RegisterArchive2(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint8_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSResource_LocationTree_vftable);
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_GlobalPaths;
    localState1.value2 = 0;
    localState1.value4 = value3;
    BSResource_Archive2_Register(arg1, reinterpret_cast<uintptr_t>(&localState1));
    const uint8_t value7 = localState1.value2;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSResource_Location_vftable);
    if (value7 == 0) {
        return reinterpret_cast<uintptr_t>(BSResource_Location_vftable);
    }
    const uint64_t callResult2 = lambda_b53adc36_operator_call_data(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace ns_BSResource_RegisterArchive2

// @f4 0x141b7d9d0
namespace ns_BSResource_RegisterArchiveList {
// src: reasoned; a two-word value passed by value
struct Pair {
    void* first;
    void* second;
    Pair(void* first, void* second) : first(first), second(second) {}
};

void* BSResource_TraverseNameTextList_lambda_b84b2d7c(void* object, const Pair& pair);

// src: reasoned; BSResource_TraverseNameTextList_lambda_b84b2d7c with the two values packed into a pair. Name unknown.
void* BSResource_RegisterArchiveList(void* object, void* first, void* second)
{
    return BSResource_TraverseNameTextList_lambda_b84b2d7c(object, Pair(first, second));
}
}   // namespace ns_BSResource_RegisterArchiveList

// @f4 0x141b7da00
namespace ns_BSResource_RegisterArchive2List {
// src: reasoned; a two-word value passed by value
struct Pair {
    void* first;
    void* second;
    Pair(void* first, void* second) : first(first), second(second) {}
};

void* BSResource_TraverseNameTextList_lambda_b53adc36(void* object, const Pair& pair);

// src: reasoned; BSResource_TraverseNameTextList_lambda_b53adc36 with the two values packed into a pair. Name unknown.
void* BSResource_RegisterArchive2List(void* object, void* first, void* second)
{
    return BSResource_TraverseNameTextList_lambda_b53adc36(object, Pair(first, second));
}
}   // namespace ns_BSResource_RegisterArchive2List

// @f4 0x141b7da30
namespace ns_BSResource_RegisterNameFoundEventSink {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Object* BSTSingletonSDMBase_pinstanceS_EventSources;

void BSTEventSource_BSResource_NameFoundEvent_RegisterSink(uint8_t* field, void* object);

void BSResource_RegisterNameFoundEventSink(void* object)
{
    BSTEventSource_BSResource_NameFoundEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_EventSources->unknown010, object);
}
}   // namespace ns_BSResource_RegisterNameFoundEventSink

// @f4 0x141b7da50
namespace ns_BSResource_UnregisterNameFoundEventSink {
extern void *BSTSingletonSDMBase_pinstanceS_EventSources;
void BSTEventSource_BSResource_NameFoundEvent_UnregisterSink(void *adjusted, void *object);

void BSResource_UnregisterNameFoundEventSink(void *object) {
  char *adjusted = static_cast<char *>(BSTSingletonSDMBase_pinstanceS_EventSources) + 0x10;
  BSTEventSource_BSResource_NameFoundEvent_UnregisterSink(adjusted, object);
}
}   // namespace ns_BSResource_UnregisterNameFoundEventSink

// @f4 0x141b7da70
namespace ns_BSResource_RegisterPrefix {
extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_GlobalPaths;
    extern uint8_t BSResource_RegisterPrefix_Traverser_vftable;
    extern uint8_t BSResource_LocationTree_vftable;
    extern uint8_t BSResource_LocationTraverser_vftable;
    extern uint8_t BSResource_Location_vftable;
    extern void (*lambda_b53adc36_operator_call_data)(void* context);
}

void BSResource_SDirectory2_GetWriter(void** child);
uint64_t BSTSingletonImplicit_BSResource_RemapTable_QInstance();
void BSResource_SDirectory2_HandlePolicy_ReleaseWriter(void* child);

struct Context {
    void* vptr;
    bool flag;
    void* unk10;
    void* unk18;
    void* unk20;
    void* child;
    void* unk30;
    uint64_t unk38;
};

struct VisitorView {
    virtual void unk00();
    virtual void unk08();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual void LocalUnk20();
    virtual void visit(void* value, void* out);
};

void BSResource_RegisterPrefix(void* value, void* arg2, void* arg3)
{
    Context context;
    context.flag = false;
    context.vptr = &BSResource_LocationTree_vftable;
    context.unk10 = arg3;
    context.unk18 = BSTSingletonSDMBase_pinstanceS_GlobalPaths;
    context.unk20 = &BSResource_RegisterPrefix_Traverser_vftable;
    BSResource_SDirectory2_GetWriter(&context.child);
    context.unk30 = arg2;
    context.unk38 = BSTSingletonImplicit_BSResource_RemapTable_QInstance();
    ((VisitorView*)&context)->visit(value, &context.unk20);
    context.unk20 = &BSResource_RegisterPrefix_Traverser_vftable;
    BSResource_SDirectory2_HandlePolicy_ReleaseWriter(context.child);
    context.unk20 = &BSResource_LocationTraverser_vftable;
    context.vptr = &BSResource_Location_vftable;
    if (context.flag)
        lambda_b53adc36_operator_call_data(&context);
}
}   // namespace ns_BSResource_RegisterPrefix

// @f4 0x141b7db30
namespace ns_BSResource_RegisterPrefixList {
// src: reasoned; a two-word value passed by value
struct Pair {
    void* first;
    void* second;
    Pair(void* first, void* second) : first(first), second(second) {}
};

void* BSResource_TraverseNameTextList_lambda_6be0af57(void* object, const Pair& pair);

// src: reasoned; BSResource_TraverseNameTextList_lambda_6be0af57 with the two values packed into a pair. Name unknown.
void* BSResource_RegisterPrefixList(void* object, void* first, void* second)
{
    return BSResource_TraverseNameTextList_lambda_6be0af57(object, Pair(first, second));
}
}   // namespace ns_BSResource_RegisterPrefixList

// @f4 0x141b7db60
namespace ns_BSResource_Update {
extern void* BSTSingletonSDMBase_pinstanceS_GlobalLocations;
void BSResource_GlobalLocations_FlushPendingMounts(void*);

void BSResource_Update()
{
    BSResource_GlobalLocations_FlushPendingMounts(BSTSingletonSDMBase_pinstanceS_GlobalLocations);
}
}   // namespace ns_BSResource_Update

// @f4 0x141b7db80
namespace ns_UnitTestBSResource {
// Does nothing (an empty override or callback).
void UnitTestBSResource()
{
}
}   // namespace ns_UnitTestBSResource

// @f4 0x141b7db90
namespace ns_BSResource_DAP_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSResource_DAP_Allocate(uint32_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
}
}   // namespace ns_BSResource_DAP_Allocate

// @f4 0x141b7dbe0
namespace ns_BSResource_DAP_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSResource_DAP_Deallocate(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSResource_DAP_Deallocate

// @f4 0x141b7dc30
namespace ns_BSResource_SkipPrefix_RemapTable {
namespace BSResource
{
    class RemapTable
    {
    public:
        char TableA[256];
    };

    // src: PC_PDB_2019 0x141b7dc30
    const char* SkipPrefix(const char* apNameText, const char* apPrefix, const RemapTable& arTable);
}

// src: PC_PDB_2019 0x141b7dc30
const char* BSResource::SkipPrefix(const char* apNameText, const char* apPrefix, const RemapTable& arTable)
{
    const char* pResult = apNameText;
    const char* pName = apNameText;
    const char* pPrefix = apPrefix;
    int eState = 0;

    while (eState != 2)
    {
        int c = *pName++;
        if (c == 0)
        {
            break;
        }
        if (arTable.TableA[c & 0xFF] == arTable.TableA[*pPrefix & 0xFF])
        {
            ++pPrefix;
            if (*pPrefix == '\0')
            {
                pResult = pName;
                eState = 2;
            }
            else if (eState == 0)
            {
                eState = 1;
            }
        }
        else if (eState == 1)
        {
            pPrefix = apPrefix;
            eState = 0;
        }
    }

    return pResult;
}
}   // namespace ns_BSResource_SkipPrefix_RemapTable

// @f4 0x141b7dd00
namespace ns_BSResource_ReplicateAt_ReplicateFoundFunctor_ProcessName {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
};

void BSResource_SDirectory2_Register(void*, unsigned __int64, unsigned __int64, unsigned __int64);
void BSResource_SDirectory2_ReplicateTo(void*, unsigned __int64);

void BSResource_ReplicateAt_ReplicateFoundFunctor_ProcessName(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	BSResource_SDirectory2_Register(&apThis->k18, apThis->u8, auiArg1, auiArg2);
	BSResource_SDirectory2_ReplicateTo(&apThis->k18, apThis->u10);
}
}   // namespace ns_BSResource_ReplicateAt_ReplicateFoundFunctor_ProcessName

// @f4 0x141b7dd40
namespace ns_BSResource_GetInfo {
struct Location {
    const void* vftable; // 0x00
    bool bMounted;       // 0x08
    void* pLhs;          // 0x10
    void* pRhs;          // 0x18
};

typedef unsigned int (__fastcall *DoGetInfoFn)(void* self, const char* name, void* result, void* extra);
typedef void (__fastcall *DoUnmountFn)(void* self);

extern "C" const unsigned char BSResource_LocationTree_vftable[];
extern "C" const unsigned char BSResource_Location_vftable[];
extern "C" DoGetInfoFn BSResource_Exists_data;
extern "C" DoUnmountFn lambda_b53adc36_operator_call_data;
extern "C" void* BSTSingletonSDMBase_pinstanceS_GlobalPaths;

// BSResource::GetInfo  // src: PDB 1.10.155
unsigned int GetInfo(const char* apNameText, void* arResult, void* apOptionalStart)
{
    Location locs;
    locs.pLhs = apOptionalStart;
    locs.vftable = BSResource_LocationTree_vftable;
    locs.bMounted = false;
    locs.pRhs = BSTSingletonSDMBase_pinstanceS_GlobalPaths;

    unsigned int info = BSResource_Exists_data(&locs, apNameText, arResult, nullptr);

    locs.vftable = BSResource_Location_vftable;
    if (locs.bMounted)
        lambda_b53adc36_operator_call_data(&locs);

    return info;
}
}   // namespace ns_BSResource_GetInfo

// @f4 0x141b7ddd0
namespace ns_BSResource_lambda_b84b2d7c_operator_call {
namespace BSResource
{
class ArchiveFoundStreamCB;
class Location;

namespace Archive2
{
class Manager;

// src: PC_PDB_2019 0x141b6f6c0
void Register(const char* apPath, Location* location, ArchiveFoundStreamCB* callback) throw(); // Q14: Preserves the cleanup layout.
}

extern Archive2::Manager* BSTSingletonSDMBase_pinstanceS_GlobalPaths; // src: PC_PDB_2019, pinstanceS

// src: RTTI
class Location
{
public:
    Location() : mounted(false) {}

    virtual ~Location()
    {
        Unmount();
    }

    void Unmount()
    {
        if (mounted)
            DoUnmount();
    }

    virtual void DoMount(); // src: reasoned from the location lifecycle
    virtual void DoUnmount(); // src: reasoned from the location lifecycle

private:
    bool mounted; // src: reasoned from conditional cleanup
};

namespace
{
// src: RTTI
struct LocationTree : Location
{
    LocationTree(Location* root, Archive2::Manager* archiveManager)
        : root(root), archiveManager(archiveManager)
    {
    }

    Location* root; // src: reasoned from the tree location
    Archive2::Manager* archiveManager; // src: reasoned from archive registration
};
}
}

// src: reasoned from the closure's captures and archive registration
struct RegisterArchivePath
{
    BSResource::Location* root;
    BSResource::ArchiveFoundStreamCB* callback;

    void operator()(const char* apPath) const;
};

// src: PC_PDB_2019 0x141b7ddd0
void RegisterArchivePath::operator()(const char* apPath) const
{
    const RegisterArchivePath registration = *this;
    if (apPath && *apPath)
    {
        BSResource::LocationTree tree(registration.root, BSResource::BSTSingletonSDMBase_pinstanceS_GlobalPaths);
        BSResource::Archive2::Register(apPath, &tree, registration.callback);
    }
}
}   // namespace ns_BSResource_lambda_b84b2d7c_operator_call

// @f4 0x141b7de60
namespace ns_BSResource_lambda_b53adc36_operator_call {
// src: PC_PDB_2019 0x141b7de60 (declaration types; members are read and written at byte offsets)

extern uint64_t BSTSingletonSDMBase_pinstanceS_GlobalPaths;
extern uint8_t BSResource_Location_vftable[];
extern uint8_t BSResource_LocationTree_vftable[];
extern uint8_t* lambda_b53adc36_operator_call_data;
void BSResource_Archive2_Register(uint8_t*, uint8_t*, uint8_t*);

void BSResource_lambda_b53adc36_operator_call(uint8_t* a0, uint64_t a1)
{
    uint64_t l28[4];
    uint64_t t0;
    uint8_t t1;
    t0 = *(uint64_t*)(a0 + 0x8);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)BSResource_LocationTree_vftable;
    *(uint64_t*)((uint8_t*)l28 + 0x10) = *(uint64_t*)(a0);
    *(uint64_t*)((uint8_t*)l28 + 0x18) = BSTSingletonSDMBase_pinstanceS_GlobalPaths;
    *(uint8_t*)((uint8_t*)l28 + 0x8) = (uint8_t)0x0;
    BSResource_Archive2_Register((uint8_t*)a1, ((uint8_t*)l28), (uint8_t*)t0);
    t1 = *(uint8_t*)((uint8_t*)l28 + 0x8);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)BSResource_Location_vftable;
    if ((t1 != (uint8_t)0x0)) {
        ((void (*)(uint8_t*))lambda_b53adc36_operator_call_data)(((uint8_t*)l28));
    }
}
}   // namespace ns_BSResource_lambda_b53adc36_operator_call

// @f4 0x141b7ded0
namespace ns_BSResource_RegisterPrefix_Traverser_ctor {
extern void* BSResource_RegisterPrefix_Traverser_vftable[]; // the vtable

struct BSResource_RegisterPrefix_Traverser_ctor_Member
{
    void BSResource_SDirectory2_GetWriter(); // constructor
    uint64_t data;
};

void* BSTSingletonImplicit_BSResource_RemapTable_QInstance();

// Reasoned: an object holding an owner pointer and a value fetched at construction.
struct BSResource_RegisterPrefix_Traverser_ctor_Object
{
    BSResource_RegisterPrefix_Traverser_ctor_Object* BSResource_RegisterPrefix_Traverser_ctor(void* owner);

    void**               vtable; // 0x00
    BSResource_RegisterPrefix_Traverser_ctor_Member member; // 0x08
    void*                owner;  // 0x10
    void*                value;  // 0x18
};

// Constructor.
BSResource_RegisterPrefix_Traverser_ctor_Object* BSResource_RegisterPrefix_Traverser_ctor_Object::BSResource_RegisterPrefix_Traverser_ctor(void* o)
{
    vtable = BSResource_RegisterPrefix_Traverser_vftable;
    member.BSResource_SDirectory2_GetWriter();
    owner = o;
    value = BSTSingletonImplicit_BSResource_RemapTable_QInstance();
    return this;
}
}   // namespace ns_BSResource_RegisterPrefix_Traverser_ctor

// @f4 0x141b7df20
namespace ns_BSResource_RegisterPrefix_Traverser_dtor {
uint64_t BSResource_SDirectory2_HandlePolicy_ReleaseWriter(uint64_t);

extern unsigned char BSResource_RegisterPrefix_Traverser_vftable[];
extern unsigned char BSResource_LocationTraverser_vftable[];

uint64_t BSResource_RegisterPrefix_Traverser_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSResource_RegisterPrefix_Traverser_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BSResource_SDirectory2_HandlePolicy_ReleaseWriter(value2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSResource_LocationTraverser_vftable);
    return reinterpret_cast<uintptr_t>(BSResource_LocationTraverser_vftable);
}
}   // namespace ns_BSResource_RegisterPrefix_Traverser_dtor

// @f4 0x141b7df80
namespace ns_BSResource_RegisterPrefix_Traverser_ctor_2 {
extern "C" uint8_t BSResource_RegisterPrefix_Traverser_vftable[];
extern "C" void*   BSTSingletonImplicit_BSResource_RemapTable_QInstance(void* self);

// src: reasoned name
struct Self
{
    void*   m_pVtable;   // 0x00
    void*   m_pField8;   // 0x08
    uint8_t m_auGap10[8];
    void*   m_pField18;  // 0x18
};

// src: reasoned name — installs the vtable and the two members.
Self* BSResource_RegisterPrefix_Traverser_ctor_2(Self* self)
{
    void** slot = &self->m_pVtable;
    *slot = BSResource_RegisterPrefix_Traverser_vftable;
    self->m_pField8 = NULL;
    self->m_pField18 = BSTSingletonImplicit_BSResource_RemapTable_QInstance(self);
    return self;
}
}   // namespace ns_BSResource_RegisterPrefix_Traverser_ctor_2

// @f4 0x141b7dfd0
namespace ns_BSResource_RegisterPrefix_Traverser_ProcessName {
extern "C" void* BSResource_SkipPrefix_RemapTable(void* self, void* a, void* b);
extern "C" void BSResource_ID_ctor_char_BSResourceID(void* self, const char* name);
extern "C" void BSResource_SDirectory2_Register(void* self, void* id, void* a, void* b);
extern "C" void BSTEventSource_BSResource_NameFoundEvent_Notify(void* self, void* a);
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSources;

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[8];
    void* unk10;
    void* unk18;
};

struct LocalID {
    uint8_t unk00[0x10];
};

extern "C" void BSResource_RegisterPrefix_Traverser_ProcessName(Cls* self, void* a, void* b)
{
    void* r = BSResource_SkipPrefix_RemapTable(a, self->unk10, self->unk18);
    LocalID id;
    BSResource_ID_ctor_char_BSResourceID(&id, static_cast<const char*>(r));
    BSResource_SDirectory2_Register(self->unk08, &id, a, b);
    void* base = BSTSingletonSDMBase_pinstanceS_EventSources;
    void* args[3];
    args[0] = a;
    args[1] = &id;
    args[2] = b;
    BSTEventSource_BSResource_NameFoundEvent_Notify(static_cast<uint8_t*>(base) + 0x10, args);
}
}   // namespace ns_BSResource_RegisterPrefix_Traverser_ProcessName

// @f4 0x141b7e0d0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_IEntryDB {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_IEntryDB

// @f4 0x141b7e1e0
namespace ns_Find_BSResource_NameFoundEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSResource_NameFoundEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSResource_NameFoundEvent_ArrayEqualFunctor

// @f4 0x141b7e230
namespace ns_Find_BSTEventSink_BSResource_NameFoundEvent {
struct Entry;

struct EntryArray
{
    Entry** entries;
    size_t capacity;
    uint32_t count;
};

uint32_t Find_BSTEventSink_BSResource_NameFoundEvent(const EntryArray& array, Entry* const& entry)
{
    const uint32_t count = array.count;
    const uint32_t missing = uint32_t(-1);
    uint32_t found = missing;
    for (uint32_t index = 0; index < count && found == missing; ++index)
    {
        if (array.entries[index] == entry)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSTEventSink_BSResource_NameFoundEvent

// @f4 0x141b7e280
namespace ns_FindFirstGreaterEqualSorted_BSFixedString {
void FindFirstGreaterEqualSorted_BSFixedString_bool(void* apA, void* apB, void* apC, void* apOut);

void FindFirstGreaterEqualSorted_BSFixedString_ArrayQuickSortFunctor(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FindFirstGreaterEqualSorted_BSFixedString_bool(apA, apB, apC, acBuffer);
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSFixedString

// @f4 0x141b7e2a0
namespace ns_FindFirstGreaterEqualSorted_BSFixedString_ArrayQuickSortFunctor_bool {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) { if (iFound != -1) return iFound;
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        const T& current = arArray[iMid]; if (!arFunctor(current, arValue)) {
            if (arFunctor(arValue, current)) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141b7e2a0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class BSFixedString {
public:
    const char* QString() const;
    bool operator>(const BSFixedString& other) const { const char* lhs = QString(); const char* rhs = other.QString(); return lhs > rhs; }
private:
    const char* data;
};
typedef BSFixedString SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template<> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
 const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const SearchKey& key, const CompareKeys& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSFixedString_ArrayQuickSortFunctor_bool

// @f4 0x141b7e380
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource

// @f4 0x141b7e3f0
namespace ns_IsInArray_BSResource_NameFoundEvent_ArrayEqualFunctor {
struct BSTEventSinkBSResource_NameFoundEvent;  // BSTEventSink<BSResource::NameFoundEvent>

// BSTArray<BSTEventSink<BSResource::NameFoundEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_NameFoundEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSResource::NameFoundEvent>*, BSTEventSink<BSResource::NameFoundEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSResource_NameFoundEventEqualFunctor {
    bool operator()(const BSTEventSinkBSResource_NameFoundEvent* a, const BSTEventSinkBSResource_NameFoundEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSResource_NameFoundEventPtrArray& array, BSTEventSinkBSResource_NameFoundEvent*& key, BSTEventSinkBSResource_NameFoundEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSResource_NameFoundEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSResource_NameFoundEvent_ArrayEqualFunctor

// @f4 0x141b7e450
namespace ns_IsInArray_BSTEventSink_BSResource_NameFoundEvent {
struct BSTEventSinkBSResource_NameFoundEvent;  // BSTEventSink<BSResource::NameFoundEvent>

// BSTArray<BSTEventSink<BSResource::NameFoundEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_NameFoundEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSResource_NameFoundEventPtrArray& array, BSTEventSinkBSResource_NameFoundEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_NameFoundEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSResource_NameFoundEvent

// @f4 0x141b7e4b0
namespace ns_IsInSortedArray_BSFixedString {
int FindFirstGreaterEqualSorted_BSFixedString_bool(void* a, void* b, void* c, bool* found);

// src: reasoned; true when FindFirstGreaterEqualSorted_BSFixedString_bool reports found with a valid index. Name unknown.
bool IsInSortedArray_BSFixedString(void* a, void* b, void* c)
{
    bool found = false;
    int index = FindFirstGreaterEqualSorted_BSFixedString_bool(a, b, c, &found);
    return (found ? index : -1) != -1;
}
}   // namespace ns_IsInSortedArray_BSFixedString

// @f4 0x141b7e4e0
namespace ns_IsInSortedArray_BSFixedString_BSTArrayHeapAllocator {
namespace BSStringPool {
    struct Entry;
}

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    const char* QString() const;

    bool operator>(const BSFixedString& arRHS) const {
        const char* pLHS = QString();
        return pLHS > arRHS.QString();
    }

    BSStringPool::Entry* pData;  // 00
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

// Binary search of a sorted array: the index of the value, or where it would go.
template <class T, class Allocator>
__forceinline unsigned int BinarySearchSortedArray(const BSTArray<T, Allocator>& arArray, const T& arValue, bool& abFound)
{
    unsigned int uiIndex = (unsigned int)-1;
    abFound = false;
    if (arArray.GetSize() == 0) {
        uiIndex = 0;
    } else {
        int iLow = 0;
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiIndex == (unsigned int)-1) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            const T& rMid = arArray[iMid];
            if (!(arValue > rMid)) {
                if (rMid > arValue) {
                    iHigh = iMid - 1;
                } else {
                    uiIndex = iMid;
                    abFound = true;
                }
            } else {
                iLow = iMid + 1;
            }
        }
        if (uiIndex == (unsigned int)-1)
            uiIndex = iLow;
    }
    return uiIndex;
}

template <class T, class Allocator>
bool IsInSortedArray(const BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x141b7e4e0
template <>
bool IsInSortedArray<BSFixedString, BSTArrayHeapAllocator>(const BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray,
                                                          const BSFixedString& arValue)
{
    bool bFound;
    unsigned int uiIndex = BinarySearchSortedArray(arArray, arValue, bFound);
    return (bFound ? uiIndex : (unsigned int)-1) != (unsigned int)-1;
}
}   // namespace ns_IsInSortedArray_BSFixedString_BSTArrayHeapAllocator

// @f4 0x141b7e5d0
namespace ns_BSTScatterTableBase_KillTable_IEntryDB {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_IEntryDB(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0xc18);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0xc18) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_IEntryDB

// @f4 0x141b7e670
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_IEntryDB(ScatterTable* table, ScatterEntry* entries);

struct ScatterTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    static void SetEntry(ScatterEntry* entry, const uint32_t* key, const uint64_t* value, ScatterEntry* next) {
        entry->key = *key;
        entry->value = *value;
        entry->next = next;
    }

    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

// src: reasoned name (BSTScatterTable::InsertEntry identity-hash 24B entry)
bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            SetEntry(entry, key, value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IEntryDB(this, entries);
                if (freeEntry) {
                    ScatterEntry* home = &entries[entry->key & (capacity - 1)];
                    if (entry == home) {
                        SetEntry(freeEntry, key, value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != entry) {
                            prev = prev->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        prev->next = freeEntry;
                        SetEntry(entry, key, value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource

// @f4 0x141b7e7e0
namespace ns_BSTScatterTableBase_SetAtImpl_IEntryDB {
// Scatter-table entry: 32-bit key, 64-bit value, chain link (null when the slot is free).
struct ScatterEntry
{
    uint32_t key;
    uint32_t unk04;
    uint64_t value;
    ScatterEntry* next;
};

// Scatter table whose entries live in a fixed inline buffer.
struct FixedScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterEntry* sentinel;
    ScatterEntry storage[128];
    ScatterEntry* entries;

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource(ScatterEntry* table, uint32_t hash, const uint32_t& key, const uint64_t& value, void* hint);
    void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource_2(ScatterEntry* table, uint32_t hash, ScatterEntry* entry);

    ScatterEntry* Allocate() { return storage; }

    // Doubles the capacity (128 when empty), clears the new slots and re-inserts the old entries.
    void Grow()
    {
        uint32_t oldCapacity = capacity;
        ScatterEntry* oldEntries = entries;
        uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 0x80;
        ScatterEntry* newEntries = Allocate();
        entries = newEntries;
        capacity = newCapacity;
        freeCount = newCapacity;
        freeOffset = newCapacity;
        if (newEntries && newCapacity)
        {
            ScatterEntry* entry = newEntries;
            for (uint32_t count = newCapacity; count != 0; --count)
            {
                entry->next = 0;
                ++entry;
            }
        }
        if (oldEntries && oldCapacity)
        {
            ScatterEntry* entry = oldEntries;
            uint32_t remaining = oldCapacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                    BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource_2(entries, entry->key, entry);
                ++entry;
            }
        }
    }

    void BSTScatterTableBase_SetAtImpl_IEntryDB(const uint32_t& key, const uint64_t& value, void* hint);
};

// Inserts key/value, growing the table and retrying until the insert succeeds.
void FixedScatterTable::BSTScatterTableBase_SetAtImpl_IEntryDB(const uint32_t& key, const uint64_t& value, void* hint)
{
    uint32_t hash = key;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource(entries, hash, key, value, hint))
        Grow();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_IEntryDB

// @f4 0x141b7e900
namespace ns_SortedFind_BSFixedString_ArrayQuickSortFunctor {
int FindFirstGreaterEqualSorted_BSFixedString_bool(void* a, void* b, void* c, bool* found);

// src: reasoned; FindFirstGreaterEqualSorted_BSFixedString_bool's index when it reports found, else -1. Name unknown.
int SortedFind_BSFixedString_ArrayQuickSortFunctor(void* a, void* b, void* c)
{
    bool found = false;
    int index = FindFirstGreaterEqualSorted_BSFixedString_bool(a, b, c, &found);
    return found ? index : -1;
}
}   // namespace ns_SortedFind_BSFixedString_ArrayQuickSortFunctor

// @f4 0x141b7e930
namespace ns_SortedFind_BSFixedString_BSTArrayHeapAllocator {
// src: PC_PDB_2019 0x141b7e930

class BSFixedString
{
public:
    const char* QString() const;

    void* pData;    // 0x00
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(data)[index];
    }
};

// Index of arValue in the sorted array arArray, or -1 when it is absent.
template <class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int index = (unsigned int)-1;
    bool found = false;
    int low = 0;
    int high = (int)arArray.size;

    if (high == 0)
        index = low;
    else
    {
        --high;
        while (low <= high && index == (unsigned int)-1)
        {
            int mid = low + ((high - low) >> 1);
            const T& entry = arArray[mid];
            const char* pValue = arValue.QString();
            if (pValue <= entry.QString())
            {
                const char* pEntry = entry.QString();
                if (pEntry > arValue.QString())
                    high = mid - 1;
                else
                {
                    index = mid;
                    found = true;
                }
            }
            else
                low = mid + 1;
        }
        if (index == (unsigned int)-1)
            index = low;
    }
    return found ? index : (unsigned int)-1;
}

template unsigned int SortedFind<BSFixedString, BSTArrayHeapAllocator>(
    const BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray, const BSFixedString& arValue);
}   // namespace ns_SortedFind_BSFixedString_BSTArrayHeapAllocator

// @f4 0x141b7ea20
namespace ns_SortedInsert_BSFixedString {
extern "C" int32_t FindFirstGreaterEqualSorted_BSFixedString_bool(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void BSTArray_BSFixedString_BSTArrayHeapAllocator_Insert(void* self, uint32_t index, void* value);

extern "C" int32_t SortedInsert_BSFixedString(void* self, void* param_rdx, void* param_r8)
{
    void* local;
    int32_t index = FindFirstGreaterEqualSorted_BSFixedString_bool(self, param_rdx, param_r8, &local);
    if (index != -1) {
        BSTArray_BSFixedString_BSTArrayHeapAllocator_Insert(self, (uint32_t)index, param_rdx);
    }
    return index;
}
}   // namespace ns_SortedInsert_BSFixedString

// @f4 0x141b7ea70
namespace ns_SortedInsert_BSFixedString_BSTArrayHeapAllocator {
class BSFixedString;
extern char const* BSFixedString_QString(BSFixedString const* self);
extern bool BSTArray_BSFixedString_BSTArrayHeapAllocator_Insert(void* self, unsigned int aiIndex, BSFixedString const& aValue);

class BSFixedString {
    const char* data;
public:
    bool operator>(const BSFixedString& other) const {
        const char* left = BSFixedString_QString(this);
        return left > BSFixedString_QString(&other);
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x141b7ea70
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    int index = -1;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == -1) {
            unsigned middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == -1)
            index = low;
    }
    if (index != -1)
        BSTArray_BSFixedString_BSTArrayHeapAllocator_Insert(&arArray, index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BSFixedString, BSTArrayHeapAllocator>&, const BSFixedString&);
}   // namespace ns_SortedInsert_BSFixedString_BSTArrayHeapAllocator

// @f4 0x141b7eb40
namespace ns_BSResource_TGetOrCreateStream_AsyncStream {
extern unsigned char BSResource_Location_vftable[];
extern unsigned char lambda_b53adc36_operator_call_data[];
extern unsigned char BSResource_LocationTraverser_vftable[];
extern unsigned char BSResource_RegisterFoundStreamTraverser_vftable[];
extern unsigned char BSResource_LocationTree_vftable[];
extern unsigned char BSResource_TGetOrCreateStream_data_2[];
extern unsigned char BSResource_AllowRuntimeStreamCreation[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_GlobalPaths[];
void BSResource_ID_ctor_char_BSResourceID(__int64, __int64);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(__int64);
__int64 BSResource_SDirectory2_GetReader(__int64);
unsigned char BSResource_SDirectory2_Retrieve_AsyncStream(__int64, __int64, __int64);

int BSResource_TGetOrCreateStream_AsyncStream(__int64 a0, __int64 a1, unsigned char a2, __int64 a3)
{
    struct { __int64 q[9]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned char v1011;
    unsigned int v1025;
    __int64 v1026;
    __int64 v1031;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1047;
    __int64 v1056;
    __int64 v1070;
    unsigned char v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    unsigned int v1084;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1109;
    unsigned int v1110;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)&lframe + (__int64)8);
    v1010 = (__int64)((__int64)(a3));
    v1011 = (unsigned int)((unsigned char)(a2));
    BSResource_ID_ctor_char_BSResourceID((__int64)(v1009), (__int64)(v1008));
    v1025 = (unsigned int)((int)1);
    if ((unsigned char)(v1011) == (unsigned char)0) {
        v1026 = (__int64)((__int64)&lframe);
        v1031 = (__int64)BSResource_SDirectory2_GetReader((__int64)(v1026));
        v1040 = (__int64)((__int64)&lframe + (__int64)8);
        v1041 = (__int64)(v1006);
        v1042 = (__int64)(*(__int64*)((char*)(v1031)));
        v1047 = (unsigned char)BSResource_SDirectory2_Retrieve_AsyncStream((__int64)(v1042), (__int64)(v1040), (__int64)(v1041));
        v1056 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1025 = (unsigned char)(v1047 == (unsigned char)0);
        BSResource_SDirectory2_HandlePolicy_ReleaseReader((__int64)(v1056));
        if (v1025 == (unsigned int)0) goto LocalL;
    }
    if ((unsigned char)(*(unsigned char*)BSResource_AllowRuntimeStreamCreation) == (unsigned char)0) {
        if ((unsigned char)(v1011) == (unsigned char)0) goto LocalL;
    }
    v1070 = (__int64)((__int64)BSResource_LocationTree_vftable);
    v1071 = (unsigned char)((unsigned char)0);
    *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1070);
    v1072 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_GlobalPaths));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1072);
    v1073 = (__int64)((__int64)BSResource_RegisterFoundStreamTraverser_vftable);
    *(unsigned char*)((char*)((__int64)&lframe) + 48) = (unsigned char)((unsigned char)(v1071));
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1073);
    v1074 = (__int64)((__int64)&lframe + (__int64)8);
    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1074);
    if (v1007 != (__int64)0) {
        v1075 = (__int64)((__int64)&lframe + (__int64)24);
        v1076 = (__int64)((__int64)&lframe);
        v1077 = (__int64)((__int64)&lframe + (__int64)40);
        v1078 = (__int64)(v1006);
        v1079 = (__int64)(v1007);
        v1084 = (int)((int (*)(__int64, __int64, __int64, __int64, unsigned char, __int64))((__int64)(*(__int64*)BSResource_TGetOrCreateStream_data_2)))((__int64)(v1077), (__int64)(v1079), (__int64)(v1078), (__int64)(v1076), (unsigned char)((unsigned char)(v1011)), (__int64)(v1075));
        v1071 = (unsigned int)(*(unsigned char*)((char*)((__int64)&lframe) + 48));
        v1025 = (unsigned int)(v1084);
    } else {
        v1025 = (unsigned int)((int)2);
    }
    v1093 = (__int64)((__int64)BSResource_LocationTraverser_vftable);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1093);
    v1094 = (__int64)((__int64)BSResource_Location_vftable);
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1094);
    if ((unsigned char)(v1071) != (unsigned char)0) {
        v1095 = (__int64)((__int64)&lframe + (__int64)40);
        ((void (*)(__int64))((__int64)(*(__int64*)lambda_b53adc36_operator_call_data)))((__int64)(v1095));
    }
    LocalL:;
    v1109 = (__int64)((__int64)&v_l8);
    v1110 = (unsigned int)(v1025);
    (*(__int64*)((char*)(v1109) + 16));
    (*(__int64*)((char*)(v1109) + 24));
    (*(__int64*)((char*)(v1109) + 32));
    (*(__int64*)((char*)(v1109) + 40));
    v_w_rsp = (__int64)(v1109);
    return (int)((int)(v1110));
}
}   // namespace ns_BSResource_TGetOrCreateStream_AsyncStream

// @f4 0x141b7ec90
namespace ns_BSResource_TGetOrCreateStream_Stream {
extern unsigned char BSResource_Location_vftable[];
extern unsigned char lambda_b53adc36_operator_call_data[];
extern unsigned char BSResource_LocationTraverser_vftable[];
extern unsigned char BSResource_RegisterFoundStreamTraverser_vftable[];
extern unsigned char BSResource_LocationTree_vftable[];
extern unsigned char BSResource_TGetOrCreateStream_data[];
extern unsigned char BSResource_AllowRuntimeStreamCreation[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_GlobalPaths[];
void BSResource_ID_ctor_char_BSResourceID(__int64, __int64);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(__int64);
__int64 BSResource_SDirectory2_GetReader(__int64);
unsigned char BSResource_SDirectory2_Retrieve_ID_Stream(__int64, __int64, __int64);

int BSResource_TGetOrCreateStream_Stream(__int64 a0, __int64 a1, unsigned char a2, __int64 a3)
{
    struct { __int64 q[9]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned char v1011;
    unsigned int v1025;
    __int64 v1026;
    __int64 v1031;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1047;
    __int64 v1056;
    __int64 v1070;
    unsigned char v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    unsigned int v1084;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1109;
    unsigned int v1110;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)&lframe + (__int64)8);
    v1010 = (__int64)((__int64)(a3));
    v1011 = (unsigned int)((unsigned char)(a2));
    BSResource_ID_ctor_char_BSResourceID((__int64)(v1009), (__int64)(v1008));
    v1025 = (unsigned int)((int)1);
    if ((unsigned char)(v1011) == (unsigned char)0) {
        v1026 = (__int64)((__int64)&lframe);
        v1031 = (__int64)BSResource_SDirectory2_GetReader((__int64)(v1026));
        v1040 = (__int64)((__int64)&lframe + (__int64)8);
        v1041 = (__int64)(v1006);
        v1042 = (__int64)(*(__int64*)((char*)(v1031)));
        v1047 = (unsigned char)BSResource_SDirectory2_Retrieve_ID_Stream((__int64)(v1042), (__int64)(v1040), (__int64)(v1041));
        v1056 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1025 = (unsigned char)(v1047 == (unsigned char)0);
        BSResource_SDirectory2_HandlePolicy_ReleaseReader((__int64)(v1056));
        if (v1025 == (unsigned int)0) goto LocalL;
    }
    if ((unsigned char)(*(unsigned char*)BSResource_AllowRuntimeStreamCreation) == (unsigned char)0) {
        if ((unsigned char)(v1011) == (unsigned char)0) goto LocalL;
    }
    v1070 = (__int64)((__int64)BSResource_LocationTree_vftable);
    v1071 = (unsigned char)((unsigned char)0);
    *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1070);
    v1072 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_GlobalPaths));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1072);
    v1073 = (__int64)((__int64)BSResource_RegisterFoundStreamTraverser_vftable);
    *(unsigned char*)((char*)((__int64)&lframe) + 48) = (unsigned char)((unsigned char)(v1071));
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1073);
    v1074 = (__int64)((__int64)&lframe + (__int64)8);
    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1074);
    if (v1007 != (__int64)0) {
        v1075 = (__int64)((__int64)&lframe + (__int64)24);
        v1076 = (__int64)((__int64)&lframe);
        v1077 = (__int64)((__int64)&lframe + (__int64)40);
        v1078 = (__int64)(v1006);
        v1079 = (__int64)(v1007);
        v1084 = (int)((int (*)(__int64, __int64, __int64, __int64, unsigned char, __int64))((__int64)(*(__int64*)BSResource_TGetOrCreateStream_data)))((__int64)(v1077), (__int64)(v1079), (__int64)(v1078), (__int64)(v1076), (unsigned char)((unsigned char)(v1011)), (__int64)(v1075));
        v1071 = (unsigned int)(*(unsigned char*)((char*)((__int64)&lframe) + 48));
        v1025 = (unsigned int)(v1084);
    } else {
        v1025 = (unsigned int)((int)2);
    }
    v1093 = (__int64)((__int64)BSResource_LocationTraverser_vftable);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1093);
    v1094 = (__int64)((__int64)BSResource_Location_vftable);
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1094);
    if ((unsigned char)(v1071) != (unsigned char)0) {
        v1095 = (__int64)((__int64)&lframe + (__int64)40);
        ((void (*)(__int64))((__int64)(*(__int64*)lambda_b53adc36_operator_call_data)))((__int64)(v1095));
    }
    LocalL:;
    v1109 = (__int64)((__int64)&v_l8);
    v1110 = (unsigned int)(v1025);
    (*(__int64*)((char*)(v1109) + 16));
    (*(__int64*)((char*)(v1109) + 24));
    (*(__int64*)((char*)(v1109) + 32));
    (*(__int64*)((char*)(v1109) + 40));
    v_w_rsp = (__int64)(v1109);
    return (int)((int)(v1110));
}
}   // namespace ns_BSResource_TGetOrCreateStream_Stream

// @f4 0x141b7ede0
namespace ns_BSResource_TGetStream_AsyncStream {
struct TableOwner;

void** BSResource_SDirectory2_GetReader(TableOwner** outOwner);
bool BSResource_SDirectory2_Retrieve_AsyncStream(void* item, TableOwner* owner, void* arg);
void ClearTables(TableOwner* owner);

int BSResource_TGetStream_AsyncStream(TableOwner* owner, void* arg)
{
    TableOwner* table;
    void** entry = BSResource_SDirectory2_GetReader(&table);
    int found = !BSResource_SDirectory2_Retrieve_AsyncStream(*entry, owner, arg);
    ClearTables(table);
    return found;
}
}   // namespace ns_BSResource_TGetStream_AsyncStream

// @f4 0x141b7ee30
namespace ns_BSResource_TGetStream_Stream {
struct TableOwner;

void** BSResource_SDirectory2_GetReader(TableOwner** outOwner);
bool BSResource_SDirectory2_Retrieve_ID_Stream(void* item, TableOwner* owner, void* arg);
void ClearTables(TableOwner* owner);

int BSResource_TGetStream_Stream(TableOwner* owner, void* arg)
{
    TableOwner* table;
    void** entry = BSResource_SDirectory2_GetReader(&table);
    int found = !BSResource_SDirectory2_Retrieve_ID_Stream(*entry, owner, arg);
    ClearTables(table);
    return found;
}
}   // namespace ns_BSResource_TGetStream_Stream

// @f4 0x141b7ef40
namespace ns_BSResource_GlobalPaths_Traverse_AsyncStream {
// src: PC_PDB_2019 0x141b7ef40
// BSResource::`anonymous namespace'::GlobalPaths::Traverse<TCreateStreamFunctor<BSTSmartPointer<AsyncStream>>>
// (BSResource/BSResource.cpp): tries the path under every global search path, then as given.

// src: PC_PDB_2019
class BSFixedString
{
public:
    const char* QString() const;

    void* pData;   // 00 BSStringPool::Entry*
};

class BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator> : Allocator, BSTArrayBase)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
};

namespace BSResource
{
    // src: modding community
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1,
        kInvalidPath = 2
    };

    class AsyncStream;
    class LocationTraverser;

    // src: PC_PDB_2019 (Location; slot order from its vtable)
    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream();
        virtual ErrorCode DoCreateAsyncStream(const char* apName, BSTSmartPointer<AsyncStream>& aStream,
            Location*& apLocation, bool abWritable, LocationTraverser* apTraverser);
    };

    // src: PC_PDB_2019 (BSResource::DoCreateAsyncStream)
    inline ErrorCode DoCreateAsyncStream(Location* apLoc, const char* apName, BSTSmartPointer<AsyncStream>& aStream,
        Location*& apLocation, bool abWritable, LocationTraverser* apTraverser)
    {
        if (apName)
            return apLoc->DoCreateAsyncStream(apName, aStream, apLocation, abWritable, apTraverser);
        return kInvalidPath;
    }

    namespace
    {
        // src: PC_PDB_2019
        template <class T>
        struct TCreateStreamFunctor
        {
            ErrorCode operator()(Location* apLocation, const char* apName)
            {
                return DoCreateAsyncStream(apLocation, apName, *pStream, *ppLocation, bWritable, pTraverser);
            }

            T* pStream;                       // 00
            Location** ppLocation;            // 08
            LocationTraverser* pTraverser;    // 10
            bool bWritable;                   // 18
        };

        // src: PC_PDB_2019
        class GlobalPaths
        {
        public:
            template <class Functor>
            ErrorCode Traverse(const char* apPath, Functor& arFunctor);

            void* pUnused00[3];                                        // 00
            BSTArray<BSFixedString, BSTArrayHeapAllocator> Paths;      // 18
            Location* pLocation;                                       // 30
        };

        template <class Functor>
        ErrorCode GlobalPaths::Traverse(const char* apPath, Functor& arFunctor)
        {
            ErrorCode eResult = kNotExist;
            for (uint32_t i = 0; i < Paths.size && eResult != kNone; i++)
            {
                char cbuffer[260];
                strcpy_s(cbuffer, sizeof(cbuffer), Paths.GetData()[i].QString());
                strcat_s(cbuffer, apPath);
                eResult = arFunctor(pLocation, cbuffer);
            }
            if (eResult != kNone)
                eResult = arFunctor(pLocation, apPath);
            return eResult;
        }

        template ErrorCode GlobalPaths::Traverse<TCreateStreamFunctor<BSTSmartPointer<AsyncStream> > >(
            const char*, TCreateStreamFunctor<BSTSmartPointer<AsyncStream> >&);
    }
}
}   // namespace ns_BSResource_GlobalPaths_Traverse_AsyncStream

// @f4 0x141b7f030
namespace ns_BSResource_LocationTree_Traverse_AsyncStream {
// The arguments passed on to each handler.
struct BSResource_LocationTree_Traverse_AsyncStream_Args
{
    void* a;     // 0x00
    void* b;     // 0x08
    void* c;     // 0x10
    bool  flag;  // 0x18
};

// A handler (Handle is virtual 0x20; 0 means handled).
class BSResource_LocationTree_Traverse_AsyncStream_Handler
{
public:
    virtual void    Unk00();
    virtual void    Unk01();
    virtual void    Unk02();
    virtual void    Unk03();
    virtual int32_t Handle(void* target, void* a, void* b, bool flag, void* c); // 0x20
};

// Reasoned: tries the primary handler, then the fallback; 2 means there was no target.
struct BSResource_LocationTree_Traverse_AsyncStream_Dispatcher
{
    int32_t BSResource_LocationTree_Traverse_AsyncStream(void* target, const BSResource_LocationTree_Traverse_AsyncStream_Args& args);

    uint8_t                unk00[0x10];
    BSResource_LocationTree_Traverse_AsyncStream_Handler* primary;  // 0x10
    BSResource_LocationTree_Traverse_AsyncStream_Handler* fallback; // 0x18
};

int32_t BSResource_LocationTree_Traverse_AsyncStream_Dispatcher::BSResource_LocationTree_Traverse_AsyncStream(void* target, const BSResource_LocationTree_Traverse_AsyncStream_Args& args)
{
    int32_t result = 0;
    if (primary)
    {
        void* c = args.c;
        bool  flag = args.flag;
        void* b = args.b;
        void* a = args.a;
        if (target)
        {
            result = primary->Handle(target, a, b, flag, c);
            if (result == 0)
                return 0;
        }
        else
            result = 2;
    }
    if (fallback)
    {
        void* c = args.c;
        bool  flag = args.flag;
        void* b = args.b;
        void* a = args.a;
        if (target)
            return fallback->Handle(target, a, b, flag, c);
        return 2;
    }
    return result;
}
}   // namespace ns_BSResource_LocationTree_Traverse_AsyncStream

// @f4 0x141b7f1b0
namespace ns_BSResource_GlobalPaths_Traverse_Stream {
const char* BSFixedString_QString(void*);

struct BSFixedString
{
    void* data;

    const char* QString() const
    {
        return BSFixedString_QString((void*)this);
    }
};

template <class T>
struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    T& operator[](uint32_t i)
    {
        return ((T*)data)[i];
    }
};

struct Location
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual uint32_t vf3(const char*, void*, void*, uint8_t, uint64_t);

    uint32_t CreateStream(const char* apPath, void* a2, void* a3, uint8_t a4, uint64_t a5)
    {
        if (apPath)
        {
            return vf3(apPath, a2, a3, a4, a5);
        }
        return 2;
    }
};

struct Functor
{
    void* m0;
    void* m8;
    uint64_t m10;
    uint8_t m18;
};

struct GlobalPaths : public Location
{
    uint64_t m8;
    uint64_t m10;
    BSTArray<BSFixedString> m18;
    Location* m30;

    uint32_t Traverse(const char* apPath, Functor& arFunctor);
};

uint32_t GlobalPaths::Traverse(const char* apPath, Functor& arFunctor)
{
    char cbuffer[260];
    uint32_t result = 1;
    for (uint32_t i = 0; i < m18.size && result != 0; ++i)
    {
        BSFixedString* arr = (BSFixedString*)m18.data;
        strcpy_s(cbuffer, 0x104, BSFixedString_QString(&arr[i]));
        strcat_s(cbuffer, 0x104, apPath);
        result = m30->CreateStream(cbuffer, arFunctor.m0, arFunctor.m8, arFunctor.m18, arFunctor.m10);
    }
    if (result != 0)
    {
        Location* loc = (&m30)[0];
        result = loc->CreateStream(apPath, arFunctor.m0, arFunctor.m8, arFunctor.m18, arFunctor.m10);
    }
    return result;
}
}   // namespace ns_BSResource_GlobalPaths_Traverse_Stream

// @f4 0x141b7f2a0
namespace ns_BSResource_LocationTree_Traverse_Stream {
struct Target
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual int Handle(void* item, uint64_t a, uint64_t b, uint8_t flag, uint64_t c);
};

struct Request
{
    uint64_t first;     // 0x00
    uint64_t second;    // 0x08
    uint64_t third;     // 0x10
    uint8_t flag;       // 0x18
};

class Router
{
public:
    int BSResource_LocationTree_Traverse_Stream(void* item, Request* request);

    char pad00[0x10];
    Target* primary;      // 0x10
    Target* secondary;    // 0x18
};

int Router::BSResource_LocationTree_Traverse_Stream(void* item, Request* request)
{
    int result = 0;
    if (primary)
    {
        uint64_t c = request->third;
        uint8_t flag = request->flag;
        uint64_t b = request->second;
        uint64_t a = request->first;
        if (item)
        {
            result = primary->Handle(item, a, b, flag, c);
            if (!result)
                return result;
        }
        else
            result = 2;
    }
    if (secondary)
    {
        uint64_t c = request->third;
        uint8_t flag = request->flag;
        uint64_t b = request->second;
        uint64_t a = request->first;
        if (item)
            return secondary->Handle(item, a, b, flag, c);
        result = 2;
    }
    return result;
}
}   // namespace ns_BSResource_LocationTree_Traverse_Stream

// @f4 0x141b7f360
namespace ns_BSResource_GlobalLocations_Traverse_BSResource_DeleteFunctor {
// Acquires the spin lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    if (lock != NULL) {
        uint32_t oldCount = lock->lockCount;
        uint32_t newCount = oldCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// The lock scope, released at the end of the function.  src: reasoned name
struct Guard
{
    BSSpinLock* lock;   // 0x00
};

// The handler the list nodes point at; Invoke is slot 0x40.  src: reasoned name
struct ListHandler
{
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void unused20();
    virtual void unused28();
    virtual void unused30();
    virtual void unused38();
    virtual int32_t Invoke(void* arg);  // 0x40
};

// One node of the handler list.  src: reasoned name
struct ListNode
{
    ListNode* next;       // 0x00
    ListHandler* handler; // 0x08
};

// The object that owns the lock and the list head.  src: reasoned name
struct ListOwner
{
    uint8_t pad000[0x14];  // 0x000
    BSSpinLock lock;       // 0x014
    uint8_t pad01c[0x04];  // 0x01c
    ListNode* head;        // 0x020
};

// Runs every handler in the list under the lock until one reports failure.
// src: reasoned name
int32_t BSResource_GlobalLocations_Traverse_BSResource_DeleteFunctor(ListOwner* self, void* arg)
{
    Guard guard;
    guard.lock = &self->lock;
    BSSpinLock_Lock(guard.lock, 0);

    int32_t result = 1;
    for (ListNode* node = self->head; node != NULL && result != 0; node = node->next)
        result = node->handler->Invoke(arg);

    if (guard.lock != NULL)
        Unlock(guard.lock);
    return result;
}
}   // namespace ns_BSResource_GlobalLocations_Traverse_BSResource_DeleteFunctor

// @f4 0x141b7f400
namespace ns_BSResource_GlobalPaths_Traverse_BSResource_DeleteFunctor {
class BSFixedString
{
public:
    const char* QString() const;
    const char* data;
};

namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1
    };

    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode vf1();
        virtual ErrorCode vf2();
        virtual ErrorCode vf3();
        virtual ErrorCode vf4();
        virtual ErrorCode vf5();
        virtual ErrorCode vf6();
        virtual ErrorCode vf7();
        virtual ErrorCode DoDelete(const char* apPath);
    };

    struct DeleteFunctor
    {
        ErrorCode operator()(Location* apLocation, const char* apPath)
        {
            return apLocation->DoDelete(apPath);
        }
    };

    class GlobalPaths
    {
    public:
        void* vtable;
        int64_t unk08;
        int64_t unk10;
        void* namesData;
        uint32_t namesCapacity;
        uint32_t namesPad24;
        uint32_t namesSize;
        uint32_t namesPad2C;
        Location* pRootLocation;

        BSFixedString* getNamesData() const { return static_cast<BSFixedString*>(namesData); }

        ErrorCode Traverse(const char* apPath, DeleteFunctor& arFunctor);
    };

    ErrorCode GlobalPaths::Traverse(const char* apPath, DeleteFunctor& arFunctor)
    {
        ErrorCode result = kNotExist;
        char cbuffer[260];
        for (uint32_t i = 0; i < namesSize && result != kNone; ++i)
        {
            strcpy_s(cbuffer, (getNamesData() + i)->QString());
            strcat_s(cbuffer, apPath);
            result = arFunctor(pRootLocation, cbuffer);
        }

        if (result != kNone)
        {
            result = arFunctor(pRootLocation, apPath);
        }

        return result;
    }
}
}   // namespace ns_BSResource_GlobalPaths_Traverse_BSResource_DeleteFunctor

// @f4 0x141b7f4a0
namespace ns_BSResource_LocationTree_Traverse_BSResource_DeleteFunctor {
class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual int unknown040(void* target);
};

struct Object
{
    uint8_t unknown000[0x10];
    Interface* first;
    Interface* second;
};

int BSResource_LocationTree_Traverse_BSResource_DeleteFunctor(Object* object, void* target)
{
    Interface* first = object->first;
    int result = 0;
    if (!first || (result = first->unknown040(target)) != 0)
    {
        Interface* second = object->second;
        if (second)
            result = second->unknown040(target);
    }
    return result;
}
}   // namespace ns_BSResource_LocationTree_Traverse_BSResource_DeleteFunctor

// @f4 0x141b7f590
namespace ns_BSResource_GlobalPaths_Traverse_BSResource_GetInfoFunctor {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char*, size_t, const char*);

struct CallbackObject {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual int unk38(const char* path, void* arg3, void* arg4);
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSFixedString* elements;
    uint64_t unk20;
    uint32_t count;
    uint32_t unk2c;
    CallbackObject* callback;
};

struct ExtraArgs {
    void* arg3;
    void* arg4;
};

extern "C" const char* BSFixedString_QString(BSFixedString* element);

void BSResource_GlobalPaths_Traverse_BSResource_GetInfoFunctor(Source* source, const char* suffix, ExtraArgs* extra)
{
    int result = 1;
    for (uint32_t index = 0; index < source->count; ++index) {
        if (!result)
            return;
        char path[0x104];
        BSFixedString* arr = source->elements;
        strcpy_s(path, 0x104, BSFixedString_QString(&arr[index]));
        strcat_s(path, 0x104, suffix);
        result = source->callback->unk38(path, extra->arg3, extra->arg4);
    }
    if (result)
        source->callback->unk38(suffix, extra->arg3, extra->arg4);
}
}   // namespace ns_BSResource_GlobalPaths_Traverse_BSResource_GetInfoFunctor

// @f4 0x141b7f650
namespace ns_BSResource_LocationTree_Traverse_BSResource_GetInfoFunctor {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual __int64 Unk_07(__int64, __int64, __int64);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual __int64 Unk_07(__int64, __int64, __int64);
};

__int64 BSResource_LocationTree_Traverse_BSResource_GetInfoFunctor(__int64 obj, __int64 value, __int64 obj2)
{
    __int64 ptr;
    __int64 result;
    __int64 ptr2;
    __int64 value2;
    ptr = *(__int64*)((char*)obj + 0x10);
    result = 0;
    if (ptr != 0) {
        result = ((VObject*)ptr)->Unk_07(value, *(__int64*)obj2, *(__int64*)((char*)obj2 + 8));
        if ((unsigned int)result == 0) goto done;
    }
    ptr2 = *(__int64*)((char*)obj + 0x18);
    if (ptr2 != 0) {
        value2 = *(__int64*)((char*)obj2 + 8);
        result = ((VObject2*)ptr2)->Unk_07(value, *(__int64*)obj2, value2);
    }
    done:
    return result;
}
}   // namespace ns_BSResource_LocationTree_Traverse_BSResource_GetInfoFunctor

// @f4 0x141b7f6b0
namespace ns_BSResource_GlobalLocations_Traverse_BSResource_GetInfoLocationFunctor {
struct VisitRequest;

struct SpinLockState
{
    uint32_t owningThread;
    uint32_t lockCount;
};

struct VisitArguments
{
    void* value;
    void* context;
};

struct RegisteredVisitor
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual uint32_t Visit(const VisitRequest* request, void* value, void* context);
};

struct VisitorNode
{
    VisitorNode* next;
    RegisteredVisitor* visitor;
};

struct VisitorRegistry
{
    void* dispatch;
    void* allocator;
    uint32_t flags;
    SpinLockState lock;
    VisitorNode* head;

    uint32_t BSResource_GlobalLocations_Traverse_BSResource_GetInfoLocationFunctor(const VisitRequest* request, const VisitArguments& arguments);
};

void BSSpinLock_Lock(SpinLockState* lock, int32_t spinCount);

inline void ReleaseLock(SpinLockState* lock)
{
    if (lock)
    {
        uint32_t count = lock->lockCount;
        uint32_t remaining = count - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(reinterpret_cast<long*>(&lock->lockCount), remaining, count);
        }
        else
        {
            _InterlockedDecrement(reinterpret_cast<long*>(&lock->lockCount));
        }
    }
}

struct VisitorLockScope
{
    SpinLockState* lock;

    void Enter(SpinLockState* source)
    {
        lock = source;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        ReleaseLock(lock);
    }
};

uint32_t VisitorRegistry::BSResource_GlobalLocations_Traverse_BSResource_GetInfoLocationFunctor(const VisitRequest* request, const VisitArguments& arguments)
{
    VisitorLockScope scope;
    scope.Enter(&lock);
    VisitorNode* node = head;
    uint32_t result = 1;
    for (; node; node = node->next)
    {
        if (!result)
            break;
        result = node->visitor->Visit(request, arguments.value, arguments.context);
    }
    scope.Leave();
    return result;
}
}   // namespace ns_BSResource_GlobalLocations_Traverse_BSResource_GetInfoLocationFunctor

// @f4 0x141b7f750
namespace ns_BSResource_GlobalPaths_Traverse_BSResource_GetInfoLocationFunctor {
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int strcat_s(char* dst, size_t size, const char* src);

struct Str
{
	const char* value;
};

struct Handler
{
	virtual void v00();
	virtual void v08();
	virtual void v10();
	virtual void v18();
	virtual void v20();
	virtual void v28();
	virtual int Handle(const char* path, int64_t a, int64_t b);
};

struct Args
{
	int64_t a;
	int64_t b;
};

struct Roots
{
	char pad00[0x18];
	Str* roots;		// 0x18
	char pad20[8];
	uint32_t count;				// 0x28
	char pad2c[4];
	Handler* handler;	// 0x30
};

const char* BSFixedString_QString(Str* s);

int BSResource_GlobalPaths_Traverse_BSResource_GetInfoLocationFunctor(Roots* self, const char* name, Args* args)
{
	int result = 1;
	uint32_t i = 0;
	while (i < self->count && result) {
		char path[0x104];
		Str* root = self->roots;
		strcpy_s(path, sizeof(path), BSFixedString_QString(&root[i]));
		strcat_s(path, sizeof(path), name);
		result = self->handler->Handle(path, args->a, args->b);
		++i;
	}
	if (result)
		result = self->handler->Handle(name, args->a, args->b);
	return result;
}
}   // namespace ns_BSResource_GlobalPaths_Traverse_BSResource_GetInfoLocationFunctor

// @f4 0x141b7f810
namespace ns_BSResource_LocationTree_Traverse_BSResource_GetInfoLocationFunctor {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual __int64 Unk_06(__int64, __int64, __int64);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual __int64 Unk_06(__int64, __int64, __int64);
};

__int64 BSResource_LocationTree_Traverse_BSResource_GetInfoLocationFunctor(__int64 obj, __int64 value, __int64 obj2)
{
    __int64 ptr;
    __int64 result;
    __int64 ptr2;
    __int64 value2;
    ptr = *(__int64*)((char*)obj + 0x10);
    result = 0;
    if (ptr != 0) {
        result = ((VObject*)ptr)->Unk_06(value, *(__int64*)obj2, *(__int64*)((char*)obj2 + 8));
        if ((unsigned int)result == 0) goto done;
    }
    ptr2 = *(__int64*)((char*)obj + 0x18);
    if (ptr2 != 0) {
        value2 = *(__int64*)((char*)obj2 + 8);
        result = ((VObject2*)ptr2)->Unk_06(value, *(__int64*)obj2, value2);
    }
    done:
    return result;
}
}   // namespace ns_BSResource_LocationTree_Traverse_BSResource_GetInfoLocationFunctor

// @f4 0x141b7f910
namespace ns_BSResource_GlobalPaths_Traverse_BSResource_TraversePrefixFunctor {
const char* BSFixedString_QString(void* p);

class Sink
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int Handle(const char* path, void* arg);
};

struct Searcher
{
    char pad0[0x18];
    void* prefixes;            // 0x18
    uint32_t capacity;          // 0x20
    uint32_t pad24;
    uint32_t count;             // 0x28
    uint32_t pad2c;
    Sink* sink;       // 0x30

    void BSResource_GlobalPaths_Traverse_BSResource_TraversePrefixFunctor(const char* path, void** arg);
};

void Searcher::BSResource_GlobalPaths_Traverse_BSResource_TraversePrefixFunctor(const char* path, void** arg)
{
    char buffer[0x104];
    int result = 1;
    for (uint32_t i = 0; i < count && result; ++i) {
        uint64_t* base = (uint64_t*)prefixes;
        strcpy_s(buffer, 0x104, BSFixedString_QString(&base[i]));
        strcat_s(buffer, 0x104, path);
        result = sink->Handle(buffer, *arg);
    }
    if (result)
        sink->Handle(path, *arg);
}
}   // namespace ns_BSResource_GlobalPaths_Traverse_BSResource_TraversePrefixFunctor

// @f4 0x141b7f9c0
namespace ns_BSResource_LocationTree_Traverse_BSResource_TraversePrefixFunctor {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);

uint64_t BSResource_LocationTree_Traverse_BSResource_TraversePrefixFunctor(int64_t argument1,uint64_t argument2,uint64_t *argument3)

{

  int64_t *value1;

  uint64_t value2;

  value1 = *(int64_t **)(argument1 + 0x10);

  value2 = 0;

  if ((value1 != (int64_t *)0x0) &&

     (value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(*argument3)), (int)value2 == 0)) {

    return value2;

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(*argument3));

  }

  return value2;

}
}   // namespace ns_BSResource_LocationTree_Traverse_BSResource_TraversePrefixFunctor

// @f4 0x141b7fe20
namespace ns_BSTArray_ctor_NameFoundEvent {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_NameFoundEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_NameFoundEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_NameFoundEvent

// @f4 0x141b7fe60
namespace ns_BSTEventSource_BSResource_NameFoundEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B7FE60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B7FE60();
};

// Starts unlocked with empty lists.
LockedLists141B7FE60::LockedLists141B7FE60() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSResource_NameFoundEvent_ctor

// @f4 0x141b80270
namespace ns_BSResource_DevNull_ctor {
// src: PC_PDB_2019
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer; // src: PC_PDB_2019 cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // src: PC_PDB_2019 uiinitFence

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

public:
    static void* AllocateUnaligned(size_t size)
    {
        return Instance().Allocate(size, 0, false);
    }
};

namespace BSResource
{
// src: reasoned names for the engine's dispatch tables
struct LocationVTable;
struct StreamVTable;

extern const LocationVTable BSResource_Location_vftable; // src: RTTI Location
extern const LocationVTable BSResource_DevNull_vftable; // src: RTTI DevNull
extern const StreamVTable BSResource_DevNull_NullStream_vftable; // src: RTTI NullStream

// src: RTTI
class Location
{
protected:
    Location() : dispatchTable(&BSResource_Location_vftable), mounted(false) {}

    const LocationVTable* dispatchTable;

    bool mounted; // src: reasoned name for the location state
};

// src: RTTI
class Stream
{
public:
    void AddRef()
    {
        const long refCountIncrement = 0x1000;
        long previous = flags;
        long expected;
        do {
            expected = previous;
            previous = _InterlockedCompareExchange(&flags, expected + refCountIncrement, expected);
        } while (previous != expected);
    }

protected:
    explicit Stream(long initialFlags) : totalSize(0), flags(initialFlags) {}

    const StreamVTable* dispatchTable;

    unsigned int totalSize; // src: reasoned name for the empty stream size
    long flags; // src: reasoned name for the packed stream state and reference count
};

// src: reasoned name for the stream ownership wrapper
class StreamPtr
{
public:
    explicit StreamPtr(Stream* stream) : stream(stream)
    {
        if (stream)
            stream->AddRef();
    }

private:
    Stream* stream;
};

namespace
{
// src: RTTI
class DevNull;
}

} // namespace BSResource

extern BSResource::DevNull* BSTSingletonSDMBase_pinstanceS_DevNull; // src: PC_PDB_2019 pinstanceS

// src: RTTI
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{};

// src: RTTI
template <class T, class Operation>
struct BSTSDMTraits
{
    typedef T Singleton;
    typedef Operation SingletonOperation;
};

// src: RTTI
template <class Traits>
struct BSTSingletonSDMBase : Traits, Traits::SingletonOperation
{
    BSTSingletonSDMBase()
    {
        BSTSingletonSDMBase_pinstanceS_DevNull = static_cast<typename Traits::Singleton*>(this);
    }
};

// src: RTTI
template <class T>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>>
{};

namespace BSResource
{
namespace
{
// src: RTTI
class DevNull : public Location, public BSTSingletonSDM<DevNull>
{
public:
    DevNull();

private:
    // src: RTTI
    struct NullStream : Stream
    {
        explicit NullStream(long initialFlags) : Stream(initialFlags)
        {
            dispatchTable = &BSResource_DevNull_NullStream_vftable;
        }

        static void* operator new(size_t size)
        {
            return MemoryManager::AllocateUnaligned(size);
        }
    };

    StreamPtr readStream; // src: reasoned name for the default null stream
    StreamPtr writeStream; // src: reasoned name for the writable null stream
};

// src: PC_PDB_2019 0x141b80270
DevNull::DevNull()
    : readStream((dispatchTable = &BSResource_DevNull_vftable, new NullStream(0))), writeStream(new NullStream(1))
{}
}
}
}   // namespace ns_BSResource_DevNull_ctor

// @f4 0x141b803d0
namespace ns_BSResource_EventSources_ctor {
extern "C" char BSResource_EventSources_vftable[];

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

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }

    uint64_t unknown00;
};

struct VtblStore {
    VtblStore(void* self) { *(void**)self = BSResource_EventSources_vftable; }
};

class BSResource_EventSources_ctor;
// The one BSTGlobalEvent.  src: reasoned (.data)
extern BSResource_EventSources_ctor* BSTSingletonSDMBase_pinstanceS_EventSources;
extern "C" char BSResource_EventSources_vftable[];

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTEventSourceData : VtblStore {
    BSTEventSourceData(void* self) : VtblStore(self), notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// Keeps the event sources that anyone can reach.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class __declspec(novtable) BSResource_EventSources_ctor : public BSTSingletonSDM<BSResource_EventSources_ctor, &BSTSingletonSDMBase_pinstanceS_EventSources>,
                                          public BSTEventSourceData {
public:
    BSResource_EventSources_ctor();

    virtual ~BSResource_EventSources_ctor();
};

BSResource_EventSources_ctor::BSResource_EventSources_ctor() : BSTEventSourceData(this)
{
}
}   // namespace ns_BSResource_EventSources_ctor

// @f4 0x141b80460
namespace ns_BSResource_ExtensionToDB_ctor {
struct RegisteredTable;

extern RegisteredTable* BSTSingletonSDMBase_pinstanceS_ExtensionToDB;
extern const void* BSTScatterTableKernel_deadbeef_IEntryDB[];

// Publishes the instance as soon as it is constructed.
template <class T>
struct RegisteredInstance {
    RegisteredInstance() { BSTSingletonSDMBase_pinstanceS_ExtensionToDB = static_cast<T*>(this); }
};

// The engine's spin lock, constructed out of line (both words zeroed).
struct SpinLock_BSReadWriteLock_ctor : BSSpinLock {
    SpinLock_BSReadWriteLock_ctor();
};

struct RegisteredTable : RegisteredInstance<RegisteredTable> {
    uint32_t unk00;
    SpinLock_BSReadWriteLock_ctor lock;     // 0x04
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    const void* const* table;   // 0x28

    RegisteredTable();
};

RegisteredTable::RegisteredTable()
{
    unk1C = 0;
    unk20 = 0;
    table = BSTScatterTableKernel_deadbeef_IEntryDB;
    unk24 = 0;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(this) + 0xC30) = 0;
}
}   // namespace ns_BSResource_ExtensionToDB_ctor

// @f4 0x141b80520
namespace ns_BSResource_GlobalPaths_ctor {
extern unsigned char BSResource_Location_vftable[];
extern unsigned char BSResource_GlobalPaths_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_GlobalPaths;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

struct BSResource_GlobalPaths_ctor {
    void* vt;
    uint8_t flag;
    BSResource_GlobalPaths_ctor();
};

BSResource_GlobalPaths_ctor::BSResource_GlobalPaths_ctor()
{
    (&this->flag)[0] = 0;
    ((void**)this)[0] = (void*)BSResource_Location_vftable;
    void* node = (uint8_t*)this + 0x10;
    if (node != nullptr)
        BSTSingletonSDMBase_pinstanceS_GlobalPaths = (uint8_t*)node - 0x10;
    else
        BSTSingletonSDMBase_pinstanceS_GlobalPaths = nullptr;
    void* array = (uint8_t*)this + 0x18;
    ((void**)this)[0] = (void*)BSResource_GlobalPaths_vftable;
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((uint8_t*)array + 0x10);
    *((uint64_t*)((uint8_t*)this + 0x30)) = 0;
}
}   // namespace ns_BSResource_GlobalPaths_ctor

// @f4 0x141b80650
namespace ns_BSTArray_dtor_NameFoundEvent {
struct BSTEventSinkBSResource_NameFoundEvent;  // BSTEventSink<BSResource::NameFoundEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::NameFoundEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_NameFoundEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_NameFoundEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_NameFoundEventPtrArray::BSTArray_dtor_NameFoundEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_NameFoundEvent

// @f4 0x141b806b0
namespace ns_BSTEventSource_BSResource_NameFoundEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSResource_NameFoundEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSResource_NameFoundEvent_dtor

// @f4 0x141b80780
namespace ns_BSTScatterTableBase_dtor_IEntryDB {
struct TableEntry
{
    const void* key;
    void* value;
    TableEntry* chain;
};

struct InlineTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const TableEntry* chainEnd;
    TableEntry inlineEntries[128];
    TableEntry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_IEntryDB(TableEntry* entry, void** value);

void BSTScatterTableBase_dtor_IEntryDB(InlineTable* table)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining--)
        {
            if (entry->chain)
            {
                BSTScatterTableKernel_NoOpFunctor_IEntryDB(entry, &entry->value);
                entry->chain = nullptr;
            }
            ++entry;
        }
        table->capacity = table->freeCount = 0;
        table->entries = nullptr;
        table->nextProbe = 0;
    }
    else
    {
        table->capacity = table->freeCount = 0;
        table->nextProbe = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_IEntryDB

// @f4 0x141b80a40
namespace ns_BSResource_EventSources_dtor {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EventSources;
extern void* BSResource_EventSources_vftable[];
unsigned __int64 BSTEventSource_BSResource_NameFoundEvent_dtor(void*);

void BSResource_EventSources_dtor(Object* apThis)
{
	apThis->pVtable = BSResource_EventSources_vftable;
	unsigned __int64 r0 = BSTEventSource_BSResource_NameFoundEvent_dtor(&apThis->k10);
	unsigned __int64 v0 = r0;
	BSTSingletonSDMBase_pinstanceS_EventSources = 0;
}
}   // namespace ns_BSResource_EventSources_dtor

// @f4 0x141b80a70
namespace ns_BSResource_ExtensionToDB_dtor {
extern "C" {
    void BSTScatterTableBase_dtor_IEntryDB(void* param_rcx);
}

extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_ExtensionToDB;

void BSResource_ExtensionToDB_dtor(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x18);
    BSTScatterTableBase_dtor_IEntryDB(param_rcx_adj);
    BSTSingletonSDMBase_pinstanceS_ExtensionToDB = 0;
}
}   // namespace ns_BSResource_ExtensionToDB_dtor

// @f4 0x141b80ab0
namespace ns_BSResource_GlobalLocations_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSResource_GlobalLocations_vftable;
extern "C" void* BSResource_Location_vftable;
extern "C" void* lambda_b53adc36_operator_call_data;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_GlobalLocations;

struct Cls {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09[0x17];
    void* unk20;
    void* unk28;
    void* unk30;
};

extern "C" void BSResource_GlobalLocations_dtor(Cls* self)
{
    void* node = self->unk20;
    self->vtable = &BSResource_GlobalLocations_vftable;
    while (node != nullptr) {
        void* cur = node;
        node = *reinterpret_cast<void**>(node);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cur, false);
    }
    node = self->unk28;
    while (node != nullptr) {
        void* cur = node;
        node = *reinterpret_cast<void**>(node);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cur, false);
    }
    node = self->unk30;
    while (node != nullptr) {
        void* cur = node;
        node = *reinterpret_cast<void**>(node);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cur, false);
    }
    BSTSingletonSDMBase_pinstanceS_GlobalLocations = 0;
    self->vtable = &BSResource_Location_vftable;
    if (self->unk08 != 0) {
        reinterpret_cast<void(*)(void*)>(lambda_b53adc36_operator_call_data)(self);
    }
}
}   // namespace ns_BSResource_GlobalLocations_dtor

// @f4 0x141b80d10
namespace ns_BSResource_ReplicateAt_ReplicateFoundFunctor_dtor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern void* BSResource_LocationTraverser_vftable[];
void BSResource_SDirectory2_HandlePolicy_ReleaseWriter(unsigned __int64);

void BSResource_ReplicateAt_ReplicateFoundFunctor_dtor(Object* apThis)
{
	BSResource_SDirectory2_HandlePolicy_ReleaseWriter(apThis->u18);
	apThis->pVtable = BSResource_LocationTraverser_vftable;
}
}   // namespace ns_BSResource_ReplicateAt_ReplicateFoundFunctor_dtor

// @f4 0x141b80db0
namespace ns_ArrayQuickSortFunctor_BSFixedString_operator_call {
extern "C" uint64_t BSFixedString_QString(void* self);

extern "C" int ArrayQuickSortFunctor_BSFixedString_operator_call(void* self, void* a, void* b)
{
    int edi = 0;
    uint64_t rbx = BSFixedString_QString(a);
    uint64_t rax = BSFixedString_QString(b);
    if (rbx > rax) {
        return edi + 1;
    }
    uint64_t rbx2 = BSFixedString_QString(b);
    uint64_t rax2 = BSFixedString_QString(a);
    if (rbx2 > rax2) {
        edi = -1;
    }
    return edi;
}
}   // namespace ns_ArrayQuickSortFunctor_BSFixedString_operator_call

// @f4 0x141b80e20
namespace ns_BSResource_TCreateStreamFunctor_operator_call_AsyncStream {
namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1,
        kInvalidPath = 2
    };

    class Stream;
    class AsyncStream;
    class Location;
    struct Info;

    // src: modding community (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
    template <class T>
    class BSTSmartPointer
    {
    public:
        T* ptr;
    };

    // src: PC_PDB_2019 (BSResource::Location; slot 3 opens a stream on a path)
    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& arStream, Location*& arpLocation,
            bool abWritable, Info* apInfo);
        virtual ErrorCode DoCreateAsyncStream(const char* apPath, BSTSmartPointer<AsyncStream>& arStream,
            Location*& arpLocation, bool abWritable, Info* apInfo);

        bool bMounted;  // 08
    };

    namespace
    {
        // Opens an asynchronous stream on one location; a null path is invalid.
        inline ErrorCode CreateStreamOn(Location* apLocation, const char* apPath, BSTSmartPointer<AsyncStream>& arStream,
            Location*& arpLocation, bool abWritable, Info* apInfo)
        {
            if (apPath)
                return apLocation->DoCreateAsyncStream(apPath, arStream, arpLocation, abWritable, apInfo);
            return kInvalidPath;
        }

        // Opens a stream on the first location that has the path.  src: PC_PDB_2019
        template <class T>
        class TCreateStreamFunctor
        {
        public:
            ErrorCode operator()(Location* apLocation, const char* apPath);

            T& rStream;                // 00
            Location*& rpLocation;     // 08
            Info* pInfo;               // 10
            bool bWritable;            // 18
        };

        // src: PC_PDB_2019 0x141b80e20
        template <class T>
        ErrorCode TCreateStreamFunctor<T>::operator()(Location* apLocation, const char* apPath)
        {
            return CreateStreamOn(apLocation, apPath, rStream, rpLocation, bWritable, pInfo);
        }

        template class TCreateStreamFunctor<BSTSmartPointer<AsyncStream> >;
    }
}
}   // namespace ns_BSResource_TCreateStreamFunctor_operator_call_AsyncStream

// @f4 0x141b80e70
namespace ns_BSResource_TCreateStreamFunctor_operator_call_Stream {
namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1,
        kInvalidPath = 2
    };

    class Stream;
    class Location;
    struct Info;

    // src: modding community (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
    template <class T>
    class BSTSmartPointer
    {
    public:
        T* ptr;
    };

    // src: PC_PDB_2019 (BSResource::Location; slot 3 opens a stream on a path)
    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& arStream, Location*& arpLocation,
            bool abWritable, Info* apInfo);

        bool bMounted;  // 08
    };

    namespace
    {
        // Opens a stream on one location; a null path is invalid.
        template <class T>
        inline ErrorCode CreateStreamOn(Location* apLocation, const char* apPath, T& arStream, Location*& arpLocation,
            bool abWritable, Info* apInfo)
        {
            if (apPath)
                return apLocation->DoCreateStream(apPath, arStream, arpLocation, abWritable, apInfo);
            return kInvalidPath;
        }

        // Opens a stream on the first location that has the path.  src: PC_PDB_2019
        template <class T>
        class TCreateStreamFunctor
        {
        public:
            ErrorCode operator()(Location* apLocation, const char* apPath);

            T& rStream;                // 00
            Location*& rpLocation;     // 08
            Info* pInfo;               // 10
            bool bWritable;            // 18
        };

        // src: PC_PDB_2019 0x141b80e70
        template <class T>
        ErrorCode TCreateStreamFunctor<T>::operator()(Location* apLocation, const char* apPath)
        {
            return CreateStreamOn(apLocation, apPath, rStream, rpLocation, bWritable, pInfo);
        }

        template class TCreateStreamFunctor<BSTSmartPointer<Stream> >;
    }
}
}   // namespace ns_BSResource_TCreateStreamFunctor_operator_call_Stream

// @f4 0x141b80f40
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IEntryDB {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_IEntryDB(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IEntryDB

// @f4 0x141b80f90
namespace ns_BSResource_DevNull_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_DevNull_dtor(void*, int);

void* BSResource_DevNull_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_DevNull_dtor(apArg1, apArg2);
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
}   // namespace ns_BSResource_DevNull_scalar_deleting_dtor

// @f4 0x141b80ff0
namespace ns_BSResource_EventSources_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSResource_EventSources_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSources;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTEventSource_BSResource_NameFoundEvent_dtor(void*, int);

void* BSResource_EventSources_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSResource_EventSources_vftable;
    BSTEventSource_BSResource_NameFoundEvent_dtor(&apArg1->m10, apArg2);
    BSTSingletonSDMBase_pinstanceS_EventSources = 0;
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
}   // namespace ns_BSResource_EventSources_scalar_deleting_dtor

// @f4 0x141b81060
namespace ns_BSResource_ExtensionToDB_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141b81060
// BSResource::`anonymous namespace'::ExtensionToDB::`scalar deleting destructor'

extern "C" {
    void BSTScatterTableBase_dtor_IEntryDB(void* table);
    void MemoryManager_Deallocate(char* mgr, void* pData, bool align);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    extern void* BSTSingletonSDMBase_pinstanceS_ExtensionToDB;   // BSResource::pinstanceS
}

typedef struct {
    unsigned char pad0[0x18];
    void* table;   // +0x18 (scatter-table subobject)
} ExtensionToDB;

void* BSResource_scalar_deleting_destructor(ExtensionToDB* this_, unsigned int flags)
{
    BSTScatterTableBase_dtor_IEntryDB(&this_->table);
    BSTSingletonSDMBase_pinstanceS_ExtensionToDB = 0;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this_, false);
    }
    return this_;
}
}   // namespace ns_BSResource_ExtensionToDB_scalar_deleting_dtor

// @f4 0x141b810d0
namespace ns_BSResource_GlobalLocations_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_GlobalLocations_dtor(void*, int);

void* BSResource_GlobalLocations_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_GlobalLocations_dtor(apArg1, apArg2);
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
}   // namespace ns_BSResource_GlobalLocations_scalar_deleting_dtor

// @f4 0x141b81130
namespace ns_BSResource_GlobalPaths_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_GlobalPaths_dtor(void*, int);

void* BSResource_GlobalPaths_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_GlobalPaths_dtor(apArg1, apArg2);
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
}   // namespace ns_BSResource_GlobalPaths_scalar_deleting_dtor

// @f4 0x141b81190
namespace ns_BSResource_LocationTraverser_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVLocationTraverser@BSResource@@)
namespace BSResource {
    class LocationTraverser {
    public:
        virtual ~LocationTraverser() {}
    };
}

// src: RTTI (slot 0 of BSResource::LocationTraverser's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::LocationTraverser* object, unsigned int flags)
{
    object->BSResource::LocationTraverser::~LocationTraverser();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_LocationTraverser_scalar_deleting_dtor

// @f4 0x141b811e0
namespace ns_BSResource_LocationTree_scalar_deleting_dtor {
// Table BSResource::Location's subobjects are entered on. Only the entry at +0x10 is reached here.
struct LocationVftable
{
    void* entry0;
    void* entry1;
    void (*entry10)(void);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern const LocationVftable BSResource_Location_vftable;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

namespace BSResource
{
    namespace
    {
        // src: RTTI ".?AULocationTree@?A0xf274e698@BSResource@@"
        struct LocationTree
        {
            void* Destroy(unsigned int flags);

            const LocationVftable* vftable;   // +0x00
            unsigned char state;              // +0x08
        };

        // Slot 0 of LocationTree's table. Lets go of the subobject: it puts the object back on
        // BSResource::Location's table, runs the table's routine while the state byte is set and,
        // when asked, hands the block back to the allocator. The object pointer comes back.
        void* LocationTree::Destroy(unsigned int flags)
        {
            this->vftable = &BSResource_Location_vftable;

            if (this->state != 0)
            {
                this->vftable->entry10();
            }

            if ((flags & 1) != 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }

                MemoryManager_Instance_cbuffer.Deallocate(this, false);
            }

            return this;
        }
    }
}
}   // namespace ns_BSResource_LocationTree_scalar_deleting_dtor

// @f4 0x141b81250
namespace ns_BSResource_DevNull_NullStream_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSResource
{
    // src: RTTI
    class StreamBase
    {
    public:
        // Only installs the vtable.
        StreamBase() {}
        virtual void unk00();

        void* BSResource_DevNull_NullStream_scalar_deleting_dtor(uint32_t flags);
    };
}

// The deleting destructor of the null stream, written out by hand.
void* BSResource::StreamBase::BSResource_DevNull_NullStream_scalar_deleting_dtor(uint32_t flags)
{
    this->StreamBase::StreamBase();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_BSResource_DevNull_NullStream_scalar_deleting_dtor

// @f4 0x141b812a0
namespace ns_BSResource_RegisterFoundStreamTraverser_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSResource_LocationTraverser_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSResource_RegisterFoundStreamTraverser_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSResource_LocationTraverser_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSResource_RegisterFoundStreamTraverser_scalar_deleting_dtor

// @f4 0x141b812f0
namespace ns_BSResource_ReplicateAt_ReplicateFoundFunctor_scalar_deleting_dtor {
extern void* BSResource_LocationTraverser_vftable[];extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;void BSResource_SDirectory2_HandlePolicy_ReleaseWriter(void*);struct Object{void* vtable;void* field08;void* field10;void* data;Object* BSResource_ReplicateAt_ReplicateFoundFunctor_scalar_deleting_dtor(unsigned);};Object* Object::BSResource_ReplicateAt_ReplicateFoundFunctor_scalar_deleting_dtor(unsigned flags){BSResource_SDirectory2_HandlePolicy_ReleaseWriter(data);vtable=BSResource_LocationTraverser_vftable;if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace ns_BSResource_ReplicateAt_ReplicateFoundFunctor_scalar_deleting_dtor

// @f4 0x141b81360
namespace ns_BSResource_RegisterPrefix_Traverser_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSResource_LocationTraverser_vftable[];
extern unsigned char BSResource_RegisterPrefix_Traverser_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSResource_SDirectory2_HandlePolicy_ReleaseWriter(void*, int);

void* BSResource_RegisterPrefix_Traverser_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSResource_RegisterPrefix_Traverser_vftable;
    BSResource_SDirectory2_HandlePolicy_ReleaseWriter(apArg1->m8, apArg2);
    apArg1->m0 = BSResource_LocationTraverser_vftable;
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
}   // namespace ns_BSResource_RegisterPrefix_Traverser_scalar_deleting_dtor

// @f4 0x141b81400
namespace ns_BSTArray_Add_NameFoundEvent {
struct BSTEventSinkBSResource_NameFoundEvent;  // BSTEventSink<BSResource::NameFoundEvent>

// BSTArray<BSTEventSink<BSResource::NameFoundEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_NameFoundEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSResource_NameFoundEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSResource_NameFoundEventPtrArray::Add(BSTEventSinkBSResource_NameFoundEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSResource_NameFoundEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSResource_NameFoundEvent**>(data)[index]) BSTEventSinkBSResource_NameFoundEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_NameFoundEvent

// @f4 0x141b81460
namespace ns_BSResource_GlobalPaths_AddPath {
void BSFixedString_ctor(uint64_t);
void BSResource_GlobalPaths_MakeName(uint64_t, uint64_t, uint64_t);
uint64_t IsInSortedArray_BSFixedString_BSTArrayHeapAllocator(uint64_t, uint64_t);
void SortedInsert_BSFixedString_BSTArrayHeapAllocator(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

void BSResource_GlobalPaths_AddPath(int64_t argument1,uint64_t argument2)

{
  char value1;
  uint8_t auStackX_8 [8];

  BSFixedString_ctor((uint64_t)(auStackX_8));
  BSResource_GlobalPaths_MakeName((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(argument2));
  value1 = (char)(IsInSortedArray_BSFixedString_BSTArrayHeapAllocator((uint64_t)(argument1 + 0x18),(uint64_t)(auStackX_8)));
  if (value1 == '\0') {
    SortedInsert_BSFixedString_BSTArrayHeapAllocator((uint64_t)(argument1 + 0x18),(uint64_t)(auStackX_8));
  }
  BSFixedString_dtor((uint64_t)(auStackX_8));
  return;
}
}   // namespace ns_BSResource_GlobalPaths_AddPath

// @f4 0x141b814c0
namespace ns_BSTArray_AddUninitialized_NameFoundEvent {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_NameFoundEvent(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_AddUninitialized_NameFoundEvent

// @f4 0x141b81510
namespace ns_BSTArray_Clear_NameFoundEvent {
struct BSTEventSinkBSResource_NameFoundEvent;  // BSTEventSink<BSResource::NameFoundEvent>

// BSTArray<BSTEventSink<BSResource::NameFoundEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_NameFoundEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_NameFoundEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_NameFoundEvent

// @f4 0x141b81540
namespace ns_BSResource_GlobalLocations_ClearList {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
};

extern "C" void BSResource_GlobalLocations_ClearList(void* self, Node** head)
{
    Node* node = *head;
    if (node != nullptr) {
        do {
            Node* cur = node;
            node = node->next;
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cur, false);
        } while (node != nullptr);
    }
}
}   // namespace ns_BSResource_GlobalLocations_ClearList

// @f4 0x141b815f0
namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_Create {
extern unsigned char BSTScatterTableKernel_deadbeef_IEntryDB[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_ExtensionToDB[];
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_QBuffer_cBuffer[];
extern unsigned char cBuffer_4_BSResource[];
extern unsigned char cBuffer_28_BSResource[];
extern unsigned char cBuffer_36_BSResource[];
extern unsigned char cBuffer_40_BSResource[];
extern unsigned char cBuffer_3120[];

struct LockState {
    volatile uint64_t owner; // +0x0
};

LockState* BSReadWriteLock_ctor(void* storage);

void* BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_Create()
{
    uint8_t* buffer = (uint8_t*)BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_QBuffer_cBuffer;
    void* storage = cBuffer_4_BSResource;
    *(void**)BSTSingletonSDMBase_pinstanceS_ExtensionToDB = buffer;
    *BSReadWriteLock_ctor(storage);
    uint64_t zero = 0;
    uint64_t dataAddress = (uint64_t)(uintptr_t)BSTScatterTableKernel_deadbeef_IEntryDB;
    *(uint64_t*)cBuffer_28_BSResource = zero;
    *(uint64_t*)cBuffer_40_BSResource = dataAddress;
    *(uint32_t*)cBuffer_36_BSResource = (uint32_t)zero;
    *(uint64_t*)cBuffer_3120 = zero;
    return buffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_Create

// @f4 0x141b81700
namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_Destroy {
extern "C" {
    void BSTScatterTableBase_dtor_IEntryDB(void* param_rcx);
}

extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_ExtensionToDB;

void BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_Destroy(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x18);
    BSTScatterTableBase_dtor_IEntryDB(param_rcx_adj);
    BSTSingletonSDMBase_pinstanceS_ExtensionToDB = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_Destroy

// @f4 0x141b81760
namespace ns_BSResource_DevNull_NullStream_DoClone {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	unsigned int u8;
	unsigned int uc;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSResource_StreamBase_vftable[];
extern void* BSResource_DevNull_NullStream_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSTSmartPointer_operator_assign_BGSLocalizedString(unsigned __int64, Result1*);

void BSResource_DevNull_NullStream_DoClone(Object* apThis, unsigned __int64 auiArg1)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->pVtable = BSResource_StreamBase_vftable;
	r1->u8 = apThis->u8;
	r1->uc = apThis->uc & 1;
	r1->pVtable = BSResource_DevNull_NullStream_vftable;
	}
	BSTSmartPointer_operator_assign_BGSLocalizedString(auiArg1, r1);
}
}   // namespace ns_BSResource_DevNull_NullStream_DoClone

// @f4 0x141b817e0
namespace ns_BSResource_DevNull_NullStream_DoClose {
// Does nothing (an empty override or callback).
void BSResource_DevNull_NullStream_DoClose()
{
}
}   // namespace ns_BSResource_DevNull_NullStream_DoClose

// @f4 0x141b817f0
namespace ns_BSResource_GlobalLocations_DoCreateAsyncStream {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void BSResource_GlobalLocations_Traverse_AsyncStream(uint64_t object, uint64_t source, ArgumentBlock* block);

void BSResource_GlobalLocations_DoCreateAsyncStream(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    BSResource_GlobalLocations_Traverse_AsyncStream(object, source, &block);
}
}   // namespace ns_BSResource_GlobalLocations_DoCreateAsyncStream

// @f4 0x141b81820
namespace ns_BSResource_GlobalPaths_DoCreateAsyncStream {
// Arguments forwarded to every search path's location.
struct LocationStreamArgs
{
    void* stream;
    void* location;
    void* unk10;
    bool readOnly;
};

class GlobalPaths
{
public:
    int DoCreateAsyncStream(const char* path, void* stream, void* location, bool readOnly, void* unk10);
    int Traverse(const char* path, const LocationStreamArgs& args);
};

int GlobalPaths::DoCreateAsyncStream(const char* path, void* stream, void* location, bool readOnly, void* unk10)
{
    LocationStreamArgs args = { stream, location, unk10, readOnly };
    return Traverse(path, args);
}
}   // namespace ns_BSResource_GlobalPaths_DoCreateAsyncStream

// @f4 0x141b81850
namespace ns_BSResource_LocationTree_DoCreateAsyncStream {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void BSResource_LocationTree_Traverse_AsyncStream(uint64_t object, uint64_t source, ArgumentBlock* block);

void BSResource_LocationTree_DoCreateAsyncStream(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    BSResource_LocationTree_Traverse_AsyncStream(object, source, &block);
}
}   // namespace ns_BSResource_LocationTree_DoCreateAsyncStream

// @f4 0x141b81880
namespace ns_BSResource_DevNull_DoCreateStream {
// A reference-counted pointer slot.  src: reasoned name
struct SmartPtr {
    void* ptr;  // +0x00
};

// The null resource of the BSResource stream layer.  src: RTTI (BSResource::`anonymous namespace'::DevNull)
struct DevNull {
    char pad00[0x18];
    SmartPtr stream18;  // +0x18
    SmartPtr stream20;  // +0x20
};

void* BSTSmartPointer_operator_assign_BSResource_TESDataHandler(void* dst, const void* src);

// Copies the selected stream pointer into the destination slot and reports the object.  src: reasoned name
int BSResource_DevNull_DoCreateStream(DevNull* self, void* unused, SmartPtr* dst, DevNull** out, bool upper)
{
    SmartPtr* src = upper ? &self->stream20 : &self->stream18;
    BSTSmartPointer_operator_assign_BSResource_TESDataHandler(dst, src);
    *out = self;
    return 0;
}
}   // namespace ns_BSResource_DevNull_DoCreateStream

// @f4 0x141b818c0
namespace ns_BSResource_GlobalLocations_DoCreateStream {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void BSResource_GlobalLocations_Traverse_Stream(uint64_t object, uint64_t source, ArgumentBlock* block);

void BSResource_GlobalLocations_DoCreateStream(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    BSResource_GlobalLocations_Traverse_Stream(object, source, &block);
}
}   // namespace ns_BSResource_GlobalLocations_DoCreateStream

// @f4 0x141b818f0
namespace ns_BSResource_GlobalPaths_DoCreateStream {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void BSResource_GlobalPaths_Traverse_Stream(uint64_t object, uint64_t source, ArgumentBlock* block);

void BSResource_GlobalPaths_DoCreateStream(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    BSResource_GlobalPaths_Traverse_Stream(object, source, &block);
}
}   // namespace ns_BSResource_GlobalPaths_DoCreateStream

// @f4 0x141b81920
namespace ns_BSResource_LocationTree_DoCreateStream {
struct ArgumentBlock
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018;
};

void BSResource_LocationTree_Traverse_Stream(uint64_t object, uint64_t source, ArgumentBlock* block);

void BSResource_LocationTree_DoCreateStream(uint64_t object, uint64_t source, uint64_t primary, uint64_t secondary, uint8_t flag, uint64_t value)
{
    ArgumentBlock block;
    block.unknown000 = primary;
    block.unknown008 = secondary;
    block.unknown010 = value;
    block.unknown018 = flag;
    BSResource_LocationTree_Traverse_Stream(object, source, &block);
}
}   // namespace ns_BSResource_LocationTree_DoCreateStream

// @f4 0x141b819f0
namespace ns_BSResource_GlobalPaths_DoDelete {
extern char* BSFixedString_QString(void* slot);

struct FileSystem {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual int Method(char* path);
};

void BSResource_GlobalPaths_DoDelete(void* self, char* suffix) {
    char buffer[260];
    int ok = 1;
    uint32_t i = 0;
    while (i < *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x28) && ok) {
        void** entries = *reinterpret_cast<void***>(static_cast<char*>(self) + 0x18);
        char* path = BSFixedString_QString(entries + i);
        strcpy_s(buffer, 260, path);
        strcat_s(buffer, 260, suffix);
        ok = reinterpret_cast<FileSystem*>(*reinterpret_cast<void**>(static_cast<char*>(self) + 0x30))->Method(buffer);
        ++i;
    }
    if (ok) {
        reinterpret_cast<FileSystem*>(*reinterpret_cast<void**>(static_cast<char*>(self) + 0x30))->Method(suffix);
    }
}
}   // namespace ns_BSResource_GlobalPaths_DoDelete

// @f4 0x141b81a90
namespace ns_BSResource_LocationTree_DoDelete {
class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual int unknown040(void* target);
};

struct Object
{
    uint8_t unknown000[0x10];
    Interface* first;
    Interface* second;
};

int BSResource_LocationTree_DoDelete(Object* object, void* target)
{
    Interface* first = object->first;
    int result = 0;
    if (!first || (result = first->unknown040(target)) != 0)
    {
        Interface* second = object->second;
        if (second)
            result = second->unknown040(target);
    }
    return result;
}
}   // namespace ns_BSResource_LocationTree_DoDelete

// @f4 0x141b81c40
namespace ns_BSResource_GlobalPaths_DoGetInfo_Location {
// src: reasoned; a two-word value passed by value
struct Pair {
    void* first;
    void* second;
    Pair(void* first, void* second) : first(first), second(second) {}
};

void* BSResource_GlobalPaths_Traverse_BSResource_GetInfoLocationFunctor(void* object, void* key, const Pair& pair);

// src: reasoned; BSResource_GlobalPaths_Traverse_BSResource_GetInfoLocationFunctor with the last two values packed into a pair. Name unknown.
void* BSResource_GlobalPaths_DoGetInfo_Location(void* object, void* key, void* first, void* second)
{
    return BSResource_GlobalPaths_Traverse_BSResource_GetInfoLocationFunctor(object, key, Pair(first, second));
}
}   // namespace ns_BSResource_GlobalPaths_DoGetInfo_Location

// @f4 0x141b81c60
namespace ns_BSResource_GlobalPaths_DoGetInfo_LocationTraverser {
// src: reasoned; a two-word value passed by value
struct Pair {
    void* first;
    void* second;
    Pair(void* first, void* second) : first(first), second(second) {}
};

void* BSResource_GlobalPaths_Traverse_BSResource_GetInfoFunctor(void* object, void* key, const Pair& pair);

// src: reasoned; BSResource_GlobalPaths_Traverse_BSResource_GetInfoFunctor with the last two values packed into a pair. Name unknown.
void* BSResource_GlobalPaths_DoGetInfo_LocationTraverser(void* object, void* key, void* first, void* second)
{
    return BSResource_GlobalPaths_Traverse_BSResource_GetInfoFunctor(object, key, Pair(first, second));
}
}   // namespace ns_BSResource_GlobalPaths_DoGetInfo_LocationTraverser

// @f4 0x141b81c80
namespace ns_BSResource_LocationTree_DoGetInfo_Location {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSResource_LocationTree_DoGetInfo_Location(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)

{

  int64_t *value1;

  uint64_t value2;

  value2 = 0;

  if ((*(int64_t **)(argument1 + 0x10) != (int64_t *)0x0) &&

     (value2 = (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)(argument1 + 0x10) + 0x30)))(), (int)value2 == 0)) {

    return value2;

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));

  }

  return value2;

}
}   // namespace ns_BSResource_LocationTree_DoGetInfo_Location

// @f4 0x141b81cf0
namespace ns_BSResource_LocationTree_DoGetInfo_LocationTraverser {
namespace BSResource {

enum ErrorCode
{
    kErrorSuccess = 0,
};

struct Info;
struct LocationTraverser;
struct Location;

struct LocationVTable
{
    void* reserved[7];
    ErrorCode (*DoGetInfo_2)(Location* aThis, const char* apPath, Info* arResult, LocationTraverser* apTraverser);
};

struct Location
{
    LocationVTable* vtable; // src: PDB 1.10.155
};

struct LocationTree : Location
{
    void* basePadding;
    Location* pLhs; // src: PDB 1.10.155
    Location* pRhs; // src: PDB 1.10.155
};

} // namespace BSResource

// BSResource::`anonymous namespace'::LocationTree::DoGetInfo_2  // src: PDB 1.10.155
BSResource::ErrorCode BSResource_LocationTree_DoGetInfo_LocationTraverser(BSResource::LocationTree* pThis, const char* apPath, BSResource::Info* arResult, BSResource::LocationTraverser* apTraverser)
{
    BSResource::Location* pLhs = pThis->pLhs;
    BSResource::ErrorCode result = BSResource::kErrorSuccess;
    if (!pLhs || (result = pLhs->vtable->DoGetInfo_2(pLhs, apPath, arResult, apTraverser)) != 0)
    {
        BSResource::Location* pRhs = pThis->pRhs;
        if (pRhs)
            return pRhs->vtable->DoGetInfo_2(pRhs, apPath, arResult, apTraverser);
    }
    return result;
}
}   // namespace ns_BSResource_LocationTree_DoGetInfo_LocationTraverser

// @f4 0x141b81d60
namespace ns_BSResource_DevNull_DoMount {
namespace BSResource {
namespace {

// Null-object resource standing in where a real resource would be. (src: RTTI)
class DevNull {
public:
    virtual int DoMount();
};

} // namespace
} // namespace BSResource

int BSResource::DevNull::DoMount()
{
    return 0;
}
}   // namespace ns_BSResource_DevNull_DoMount

// @f4 0x141b81e50
namespace ns_BSResource_DevNull_NullStream_DoOpen {
int BSResource_DevNull_NullStream_DoOpen()
{
    return 0;
}
}   // namespace ns_BSResource_DevNull_NullStream_DoOpen

// @f4 0x141b81e60
namespace ns_BSResource_DevNull_NullStream_DoRead {
// A callback that has nothing to give: clears the pointer it is handed in its fourth argument and returns 0.
// The first three arguments are not read.
int BSResource_DevNull_NullStream_DoRead(void* a_unused1, void* a_unused2, void* a_unused3, void** a_out)
{
	*a_out = 0;
	return 0;
}
}   // namespace ns_BSResource_DevNull_NullStream_DoRead

// @f4 0x141b81e70
namespace ns_BSResource_DevNull_NullStream_DoSeek {
// A callback that has nothing to give: clears the pointer it is handed in its fourth argument and returns 0.
// The first three arguments are not read.
int BSResource_DevNull_NullStream_DoSeek(void* a_unused1, void* a_unused2, void* a_unused3, void** a_out)
{
	*a_out = 0;
	return 0;
}
}   // namespace ns_BSResource_DevNull_NullStream_DoSeek

// @f4 0x141b81e80
namespace ns_BSResource_DevNull_DoTraversePrefix {
namespace BSResource {
namespace { class DevNull; }
class LocationTraverser;
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };

// src: RTTI and the modding community virtual interface.
ErrorCode DoTraversePrefix(DevNull*, const char*, LocationTraverser&)
{
    return ErrorCode::kNotExist;
}
}
}   // namespace ns_BSResource_DevNull_DoTraversePrefix

// @f4 0x141b81f30
namespace ns_BSResource_GlobalPaths_DoTraversePrefix {
void* BSResource_GlobalPaths_Traverse_BSResource_TraversePrefixFunctor(void* object, void* key, void** value);

// src: reasoned; BSResource_GlobalPaths_Traverse_BSResource_TraversePrefixFunctor with the address of the third argument. Name unknown.
void* BSResource_GlobalPaths_DoTraversePrefix(void* object, void* key, void* value)
{
    void* local = value;
    return BSResource_GlobalPaths_Traverse_BSResource_TraversePrefixFunctor(object, key, &local);
}
}   // namespace ns_BSResource_GlobalPaths_DoTraversePrefix

// @f4 0x141b81f50
namespace ns_BSResource_LocationTree_DoTraversePrefix {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);

uint64_t BSResource_LocationTree_DoTraversePrefix(int64_t argument1,uint64_t argument2,uint64_t argument3)

{

  int64_t *value1;

  uint64_t value2;

  value2 = 0;

  if ((*(int64_t **)(argument1 + 0x10) != (int64_t *)0x0) &&

     (value2 = (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)(argument1 + 0x10) + 0x28)))(), (int)value2 == 0)) {

    return value2;

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3));

  }

  return value2;

}
}   // namespace ns_BSResource_LocationTree_DoTraversePrefix

// @f4 0x141b81fb0
namespace ns_BSResource_DevNull_DoUnmount {
// Does nothing (an empty override or callback).
void BSResource_DevNull_DoUnmount()
{
}
}   // namespace ns_BSResource_DevNull_DoUnmount

// @f4 0x141b82030
namespace ns_BSResource_DevNull_NullStream_DoWrite {
// A callback that has nothing to give: clears the pointer it is handed in its fourth argument and returns 0.
// The first three arguments are not read.
int BSResource_DevNull_NullStream_DoWrite(void* a_unused1, void* a_unused2, void* a_unused3, void** a_out)
{
	*a_out = 0;
	return 0;
}
}   // namespace ns_BSResource_DevNull_NullStream_DoWrite

// @f4 0x141b82150
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource_2

// @f4 0x141b82210
namespace ns_BSResource_ExtensionToDB_GetDB {
// The lock's acquire and release entry points.  src: traced callees
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// One hash bucket: a key, the stored value and the chain link.  src: reasoned name
struct HashNode {
    int32_t key;      // +0x00
    uint32_t pad04;   // +0x04
    void* value;      // +0x08
    HashNode* next;   // +0x10
};

// The hashed table and the lock that guards it.  src: reasoned name
struct HashTable {
    uint32_t field00;      // +0x00
    BSSpinLock lock;       // +0x04
    char pad00c[0x10];
    uint32_t bucketCount;  // +0x1c
    char pad020[8];
    HashNode* chainEnd;    // +0x28
    char pad030[0xc00];
    HashNode* buckets;     // +0xc30
};

// Holds the spin lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    // Acquires the lock through the reference; the member keeps it for release.
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// Looks a key up under the table's lock and reports the stored value.
// src: reasoned name
bool BSResource_ExtensionToDB_GetDB(HashTable* self, int32_t key, void** out)
{
    LockGuard guard(self->lock);

    HashNode* found = NULL;
    HashNode* buckets = self->buckets;
    if (buckets != NULL) {
        HashNode* node = &buckets[key & (self->bucketCount - 1)];
        if (node != NULL) {
            if (node->next != NULL) {
                do {
                    if (node->key == key) {
                        found = node;
                        break;
                    }
                    node = node->next;
                } while (node != NULL && node != self->chainEnd);
            }
        }
    }

    bool ok = found != NULL;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace ns_BSResource_ExtensionToDB_GetDB

// @f4 0x141b822d0
namespace ns_BSTScatterTableKernel_GetNewEntry_IEntryDB {
// BSTScatterTableEntry<uint, BSResource::IEntryDB*>: one slot of the hash table.
struct UintBSResource_IEntryDBEntry {
    uint32_t key;
    void* value;
    UintBSResource_IEntryDBEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSResource::IEntryDB*: the counts of a hash table.
struct UintBSResource_IEntryDBEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSResource_IEntryDBEntry* GetNewEntry(UintBSResource_IEntryDBEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSResource_IEntryDBEntry* UintBSResource_IEntryDBEntryKernel::GetNewEntry(UintBSResource_IEntryDBEntry* entries)
{
    UintBSResource_IEntryDBEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_IEntryDB

// @f4 0x141b82390
namespace ns_BSTSingletonSDM_BSResource_DevNull_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSResource_DevNull_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_DevNull;
void* BSResource_DevNull_ctor(void*);

void BSTSingletonSDM_BSResource_DevNull_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_DevNull == 0)
    {
        BSTSingletonSDMBase_pinstanceS_DevNull = BSResource_DevNull_ctor(BSTSingletonSDMOpStaticBuffer_BSResource_DevNull_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_BSResource_DevNull_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x141b823c0
namespace ns_BSTSingletonSDM_InitSDM_EventSources {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSResource_EventSources_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSources;
void* BSResource_EventSources_ctor(void*);

void BSTSingletonSDM_InitSDM_EventSources()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSources == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSources = BSResource_EventSources_ctor(BSTSingletonSDMOpStaticBuffer_BSResource_EventSources_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_EventSources

// @f4 0x141b82470
namespace ns_BSTSingletonSDM_InitSDM_GlobalPaths {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSResource_GlobalPaths_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_GlobalPaths;
void* BSResource_GlobalPaths_ctor(void*);

void BSTSingletonSDM_InitSDM_GlobalPaths()
{
    if (BSTSingletonSDMBase_pinstanceS_GlobalPaths == 0)
    {
        BSTSingletonSDMBase_pinstanceS_GlobalPaths = BSResource_GlobalPaths_ctor(BSTSingletonSDMOpStaticBuffer_BSResource_GlobalPaths_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_GlobalPaths

// @f4 0x141b824a0
namespace ns_BSTSingletonSDMBase_InitSDM_DevNull {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSResource_DevNull_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_DevNull;
void* BSResource_DevNull_ctor(void*);

void BSTSingletonSDMBase_InitSDM_DevNull()
{
    if (BSTSingletonSDMBase_pinstanceS_DevNull == 0)
    {
        BSTSingletonSDMBase_pinstanceS_DevNull = BSResource_DevNull_ctor(BSTSingletonSDMOpStaticBuffer_BSResource_DevNull_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DevNull

// @f4 0x141b824d0
namespace ns_BSTSingletonSDMBase_InitSDM_EventSources {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSResource_EventSources_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSources;
void* BSResource_EventSources_ctor(void*);

void BSTSingletonSDMBase_InitSDM_EventSources()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSources == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSources = BSResource_EventSources_ctor(BSTSingletonSDMOpStaticBuffer_BSResource_EventSources_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSources

// @f4 0x141b82500
namespace ns_BSTSingletonSDMBase_InitSDM_ExtensionToDB {
struct BSSpinLock_BSReadWriteLock_ctor : BSSpinLock {
    BSSpinLock_BSReadWriteLock_ctor() throw();
};

extern void* BSTSingletonSDMBase_pinstanceS_ExtensionToDB;
extern char BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_QBuffer_cBuffer[];
extern BSSpinLock_BSReadWriteLock_ctor cBuffer_4_BSResource;
extern const char BSTScatterTableKernel_deadbeef_IEntryDB[];
extern const void* cBuffer_40_BSResource;
extern uint64_t cBuffer_28_BSResource;
extern uint32_t cBuffer_36_BSResource;
extern uint64_t cBuffer_3120;


void BSTSingletonSDMBase_InitSDM_ExtensionToDB()
{
	if (!BSTSingletonSDMBase_pinstanceS_ExtensionToDB) {
		BSTSingletonSDMBase_pinstanceS_ExtensionToDB = BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_QBuffer_cBuffer;
		cBuffer_4_BSResource.BSSpinLock_BSReadWriteLock_ctor::BSSpinLock_BSReadWriteLock_ctor();
		BSTSingletonSDMBase_pinstanceS_ExtensionToDB = BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_QBuffer_cBuffer;
		cBuffer_28_BSResource = 0;
		cBuffer_40_BSResource = BSTScatterTableKernel_deadbeef_IEntryDB;
		cBuffer_36_BSResource = 0;
		cBuffer_3120 = 0;
	}
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ExtensionToDB

// @f4 0x141b825e0
namespace ns_BSTSingletonSDMBase_InitSDM_GlobalPaths {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSResource_GlobalPaths_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_GlobalPaths;
void* BSResource_GlobalPaths_ctor(void*);

void BSTSingletonSDMBase_InitSDM_GlobalPaths()
{
    if (BSTSingletonSDMBase_pinstanceS_GlobalPaths == 0)
    {
        BSTSingletonSDMBase_pinstanceS_GlobalPaths = BSResource_GlobalPaths_ctor(BSTSingletonSDMOpStaticBuffer_BSResource_GlobalPaths_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_GlobalPaths

// @f4 0x141b82630
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Insert {
// The engine's fixed string; only its copy constructor is needed here.
// src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs) throw();

    void* handle;                    // 0x00
};

// A BSTArray of fixed strings with the heap allocator: data@0, capacity@8
// through the allocator, element count at 0x10 through the base.
// src: modding community (BSTArray)
struct BSFixedStringArray {
    BSTArrayHeapAllocator alloc;     // 0x00
    BSTArrayBase base;               // 0x10
};

extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase* apBase, BSTArrayBase::IAllocatorFunctor* apFunctor,
                              void* apData, uint32_t aCapacity, uint32_t aIndex, uint32_t aItemSize);

// Inserts a copy of the string at the given index.  src: reasoned name
// (BSTArray<BSFixedString, BSTArrayHeapAllocator>::Insert)
bool BSFixedStringArray_Insert(BSFixedStringArray* self, uint32_t index, const BSFixedString& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->alloc);
    bool inserted = BSTArrayBase_InsertUninitialized(&self->base, &functor, self->alloc.data, self->alloc.capacity,
                                  index, sizeof(BSFixedString));

    if (inserted) {
        BSFixedString* pElement = &((BSFixedString*)self->alloc.data)[index];
        if (pElement)
            new (pElement) BSFixedString(value);
    }

    return inserted;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Insert

// @f4 0x141b82830
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSFixedString_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_BSFixedString_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x141b82870
namespace ns_BSTSingletonSDM_BSResource_DevNull_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct GlobalService
{
    virtual void Destroy(unsigned flags);
};

extern GlobalService* BSTSingletonSDMBase_pinstanceS_DevNull;

void BSTSingletonSDM_BSResource_DevNull_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_DevNull)
    {
        BSTSingletonSDMBase_pinstanceS_DevNull->Destroy(0);
        BSTSingletonSDMBase_pinstanceS_DevNull = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BSResource_DevNull_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141b828a0
namespace ns_BSTSingletonSDM_KillSDM_EventSources {
// BSResource::`anonymous_namespace'::EventSources: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_EventSources {
public:
    virtual ~BSResource_Anonymous_namespace_EventSources();
};

extern BSResource_Anonymous_namespace_EventSources* BSTSingletonSDMBase_pinstanceS_EventSources_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::`anonymous_namespace'::EventSources,BSTSingletonSDMOpStaticBuffer>
struct BSResource_Anonymous_namespace_EventSourcesSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_EventSourcesSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSources_global) {
        BSTSingletonSDMBase_pinstanceS_EventSources_global->~BSResource_Anonymous_namespace_EventSources();
        BSTSingletonSDMBase_pinstanceS_EventSources_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_EventSources

// @f4 0x141b828d0
namespace ns_BSTSingletonSDM_KillSDM_ExtensionToDB {
extern void* BSTSingletonSDMBase_pinstanceS_ExtensionToDB;

void BSTScatterTableBase_dtor_IEntryDB(void* object);

void BSTSingletonSDM_KillSDM_ExtensionToDB()
{
    void* object = BSTSingletonSDMBase_pinstanceS_ExtensionToDB;
    if (object != 0)
    {
        BSTScatterTableBase_dtor_IEntryDB((char*)object + 0x18);
        BSTSingletonSDMBase_pinstanceS_ExtensionToDB = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_ExtensionToDB

// @f4 0x141b82900
namespace ns_BSTSingletonSDM_KillSDM_GlobalLocations {
// Polymorphic singleton owned by a global pointer.
class GlobalSingletonObject {
public:
    virtual ~GlobalSingletonObject();
};

extern GlobalSingletonObject* BSTSingletonSDMBase_pinstanceS_GlobalLocations;

// src: reasoned name; destroys the global singleton in place and clears the pointer.
void ShutdownGlobalSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_GlobalLocations) {
        BSTSingletonSDMBase_pinstanceS_GlobalLocations->~GlobalSingletonObject();
        BSTSingletonSDMBase_pinstanceS_GlobalLocations = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_GlobalLocations

// @f4 0x141b82930
namespace ns_BSTSingletonSDM_KillSDM_GlobalPaths {
// BSResource::`anonymous_namespace'::GlobalPaths: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_GlobalPaths {
public:
    virtual ~BSResource_Anonymous_namespace_GlobalPaths();
};

extern BSResource_Anonymous_namespace_GlobalPaths* BSTSingletonSDMBase_pinstanceS_GlobalPaths_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::`anonymous_namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer>
struct BSResource_Anonymous_namespace_GlobalPathsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_GlobalPathsSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_GlobalPaths_global) {
        BSTSingletonSDMBase_pinstanceS_GlobalPaths_global->~BSResource_Anonymous_namespace_GlobalPaths();
        BSTSingletonSDMBase_pinstanceS_GlobalPaths_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_GlobalPaths

// @f4 0x141b82960
namespace ns_BSTSingletonSDMBase_KillSDM_DevNull {
// BSResource::`anonymous_namespace'::DevNull: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_DevNull {
public:
    virtual ~BSResource_Anonymous_namespace_DevNull();
};

extern BSResource_Anonymous_namespace_DevNull* BSTSingletonSDMBase_pinstanceS_DevNull_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::DevNull,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::DevNull>>>
struct BSResource_Anonymous_namespace_DevNullSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_DevNullSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_DevNull_global) {
        BSTSingletonSDMBase_pinstanceS_DevNull_global->~BSResource_Anonymous_namespace_DevNull();
        BSTSingletonSDMBase_pinstanceS_DevNull_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DevNull

// @f4 0x141b82990
namespace ns_BSTSingletonSDMBase_KillSDM_EventSources {
// BSResource::`anonymous_namespace'::EventSources: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_EventSources {
public:
    virtual ~BSResource_Anonymous_namespace_EventSources();
};

extern BSResource_Anonymous_namespace_EventSources* BSTSingletonSDMBase_pinstanceS_EventSources_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::EventSources,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::EventSources>>>
struct BSResource_Anonymous_namespace_EventSourcesSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_EventSourcesSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSources_global) {
        BSTSingletonSDMBase_pinstanceS_EventSources_global->~BSResource_Anonymous_namespace_EventSources();
        BSTSingletonSDMBase_pinstanceS_EventSources_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSources

// @f4 0x141b829c0
namespace ns_BSTSingletonSDMBase_KillSDM_ExtensionToDB {
extern void* BSTSingletonSDMBase_pinstanceS_ExtensionToDB;

void BSTScatterTableBase_dtor_IEntryDB(void* object);

void BSTSingletonSDMBase_KillSDM_ExtensionToDB()
{
    void* object = BSTSingletonSDMBase_pinstanceS_ExtensionToDB;
    if (object != 0)
    {
        BSTScatterTableBase_dtor_IEntryDB((char*)object + 0x18);
        BSTSingletonSDMBase_pinstanceS_ExtensionToDB = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ExtensionToDB

// @f4 0x141b829f0
namespace ns_BSTSingletonSDMBase_KillSDM_GlobalLocations {
// BSResource::`anonymous_namespace'::GlobalLocations: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_GlobalLocations {
public:
    virtual ~BSResource_Anonymous_namespace_GlobalLocations();
};

extern BSResource_Anonymous_namespace_GlobalLocations* BSTSingletonSDMBase_pinstanceS_GlobalLocations_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::GlobalLocations,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::GlobalLocations>>>
struct BSResource_Anonymous_namespace_GlobalLocationsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_GlobalLocationsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_GlobalLocations_global) {
        BSTSingletonSDMBase_pinstanceS_GlobalLocations_global->~BSResource_Anonymous_namespace_GlobalLocations();
        BSTSingletonSDMBase_pinstanceS_GlobalLocations_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_GlobalLocations

// @f4 0x141b82a20
namespace ns_BSTSingletonSDMBase_KillSDM_GlobalPaths {
// BSResource::`anonymous_namespace'::GlobalPaths: the singleton object (destroyed through its virtual destructor).
class BSResource_Anonymous_namespace_GlobalPaths {
public:
    virtual ~BSResource_Anonymous_namespace_GlobalPaths();
};

extern BSResource_Anonymous_namespace_GlobalPaths* BSTSingletonSDMBase_pinstanceS_GlobalPaths_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::`anonymous_namespace'::GlobalPaths,BSTSingletonSDMOpStaticBuffer<BSResource::`anonymous_namespace'::GlobalPaths>>>
struct BSResource_Anonymous_namespace_GlobalPathsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_Anonymous_namespace_GlobalPathsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_GlobalPaths_global) {
        BSTSingletonSDMBase_pinstanceS_GlobalPaths_global->~BSResource_Anonymous_namespace_GlobalPaths();
        BSTSingletonSDMBase_pinstanceS_GlobalPaths_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_GlobalPaths

// @f4 0x141b82a50
namespace ns_BSResource_GlobalPaths_MakeName {
// src: PC_PDB_2019 0x141b82a50
// BSResource::`anonymous namespace'::GlobalPaths::MakeName (BSResource/BSResource.cpp): copies a path with its separators
// normalised and makes sure it ends in a separator.

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    void* pData;   // 00 BSStringPool::Entry*
};

namespace BSResource
{
    unsigned int QPathSeparator();

    namespace
    {
        // src: PC_PDB_2019
        class GlobalPaths
        {
        public:
            void MakeName(BSFixedString& aResult, const char* apPath);
        };

        void GlobalPaths::MakeName(BSFixedString& aResult, const char* apPath)
        {
            char buffer[260];
            const char* pSrc = apPath;
            char* pDest = buffer;
            unsigned int uiLeft = 258;
            for (int c = *pSrc; c && uiLeft--; c = *++pSrc)
            {
                if (c == '/' || c == '\\')
                    *pDest = char(QPathSeparator());
                else
                    *pDest = char(c);
                ++pDest;
            }
            if (pSrc > apPath)
            {
                if (pDest[-1] == '/' || pDest[-1] == '\\')
                {
                    pDest[-1] = char(QPathSeparator());
                }
                else
                {
                    *pDest++ = char(QPathSeparator());
                    *pDest = 0;
                }
            }
            aResult = buffer;
        }
    }
}
}   // namespace ns_BSResource_GlobalPaths_MakeName

// @f4 0x141b82b10
namespace ns_BSResource_Location_Mount {
class Job {
public:
    virtual void Slot00();
    virtual int Slot01();
    bool done;  // 08
};

// src: reasoned; runs the job once (slot 1) and marks it done on success; returns the job result. Name unknown.
int BSResource_Location_Mount(Job* job)
{
    if (!job->done) {
        int result = job->Slot01();
        if (result == 0) {
            job->done = true;
        }
        return result;
    }
    return 0;
}
}   // namespace ns_BSResource_Location_Mount

// @f4 0x141b82b40
namespace ns_BSTArray_MoveItems_NameFoundEvent {
struct BSTEventSinkBSResource_NameFoundEvent;  // BSTEventSink<BSResource::NameFoundEvent>

// BSTArray<BSTEventSink<BSResource::NameFoundEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_NameFoundEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_NameFoundEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSResource_NameFoundEvent*));
}
}   // namespace ns_BSTArray_MoveItems_NameFoundEvent

// @f4 0x141b82b70
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_MoveItems {
struct BSFixedString;  // BSFixedString

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSFixedStringArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSFixedString) */);
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_MoveItems

// @f4 0x141b82ba0
namespace ns_BSTScatterTableKernel_NoOpFunctor_IEntryDB {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_IEntryDB()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_IEntryDB

// @f4 0x141b82bb0
namespace ns_BSTEventSource_BSResource_NameFoundEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSResource_NameFoundEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSResource_NameFoundEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_NameFoundEvent_Notify

// @f4 0x141b82eb0
namespace ns_BSResource_RegisterFoundStreamTraverser_ProcessName {
extern "C" void* BSResource_SDirectory2_GetWriter(void* self);
extern "C" void BSResource_SDirectory2_Register(void* self, void* a, void* b, void* c);
extern "C" void BSResource_SDirectory2_HandlePolicy_ReleaseWriter(void* self);

extern "C" void BSResource_RegisterFoundStreamTraverser_ProcessName(void* self, void* a, void* b)
{
    void* local;
    void* result = BSResource_SDirectory2_GetWriter(&local);
    BSResource_SDirectory2_Register(result, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8), a, b);
    BSResource_SDirectory2_HandlePolicy_ReleaseWriter(local);
}
}   // namespace ns_BSResource_RegisterFoundStreamTraverser_ProcessName

// @f4 0x141b82f00
namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_DevNull_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_BSResource_DevNull_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_BSResource_DevNull_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_BSResource_DevNull_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_BSResource_DevNull_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_DevNull_QBuffer

// @f4 0x141b82f10
namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_EventSources_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_BSResource_EventSources_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_BSResource_EventSources_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_BSResource_EventSources_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_BSResource_EventSources_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_EventSources_QBuffer

// @f4 0x141b82f20
namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_ExtensionToDB_QBuffer

// @f4 0x141b82f30
namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_GlobalLocations_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_BSResource_GlobalLocations_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_BSResource_GlobalLocations_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_BSResource_GlobalLocations_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_BSResource_GlobalLocations_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_GlobalLocations_QBuffer

// @f4 0x141b82f40
namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_GlobalPaths_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_BSResource_GlobalPaths_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_BSResource_GlobalPaths_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_BSResource_GlobalPaths_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_BSResource_GlobalPaths_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSResource_GlobalPaths_QBuffer

// @f4 0x141b82f50
namespace ns_BSTSingletonSDM_QInstance_DevNull {
extern void* BSTSingletonSDMBase_pinstanceS_DevNull;

void* BSTSingletonSDM_QInstance_DevNull()
{
    return BSTSingletonSDMBase_pinstanceS_DevNull;
}
}   // namespace ns_BSTSingletonSDM_QInstance_DevNull

// @f4 0x141b82f60
namespace ns_BSTSingletonSDM_QInstance_EventSources {
extern void* BSTSingletonSDMBase_pinstanceS_EventSources;

void* BSTSingletonSDM_QInstance_EventSources()
{
    return BSTSingletonSDMBase_pinstanceS_EventSources;
}
}   // namespace ns_BSTSingletonSDM_QInstance_EventSources

// @f4 0x141b82f70
namespace ns_BSTSingletonSDM_QInstance_ExtensionToDB {
extern void* BSTSingletonSDMBase_pinstanceS_ExtensionToDB;

void* BSTSingletonSDM_QInstance_ExtensionToDB()
{
    return BSTSingletonSDMBase_pinstanceS_ExtensionToDB;
}
}   // namespace ns_BSTSingletonSDM_QInstance_ExtensionToDB

// @f4 0x141b82f80
namespace ns_BSTSingletonSDM_QInstance_GlobalLocations {
extern void* BSTSingletonSDMBase_pinstanceS_GlobalLocations;

void* BSTSingletonSDM_QInstance_GlobalLocations()
{
    return BSTSingletonSDMBase_pinstanceS_GlobalLocations;
}
}   // namespace ns_BSTSingletonSDM_QInstance_GlobalLocations

// @f4 0x141b82f90
namespace ns_BSTSingletonSDM_QInstance_GlobalPaths {
extern void* BSTSingletonSDMBase_pinstanceS_GlobalPaths;

void* BSTSingletonSDM_QInstance_GlobalPaths()
{
    return BSTSingletonSDMBase_pinstanceS_GlobalPaths;
}
}   // namespace ns_BSTSingletonSDM_QInstance_GlobalPaths

// @f4 0x141b82fa0
namespace ns_BSTSingletonSDMBase_QInstance_DevNull {
extern void* BSTSingletonSDMBase_pinstanceS_DevNull;

void* BSTSingletonSDMBase_QInstance_DevNull()
{
    return BSTSingletonSDMBase_pinstanceS_DevNull;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_DevNull

// @f4 0x141b82fb0
namespace ns_BSTSingletonSDMBase_QInstance_EventSources {
extern void* BSTSingletonSDMBase_pinstanceS_EventSources;

void* BSTSingletonSDMBase_QInstance_EventSources()
{
    return BSTSingletonSDMBase_pinstanceS_EventSources;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_EventSources

// @f4 0x141b82fc0
namespace ns_BSTSingletonSDMBase_QInstance_ExtensionToDB {
extern void* BSTSingletonSDMBase_pinstanceS_ExtensionToDB;

void* BSTSingletonSDMBase_QInstance_ExtensionToDB()
{
    return BSTSingletonSDMBase_pinstanceS_ExtensionToDB;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_ExtensionToDB

// @f4 0x141b82fd0
namespace ns_BSTSingletonSDMBase_QInstance_GlobalLocations {
extern void* BSTSingletonSDMBase_pinstanceS_GlobalLocations;

void* BSTSingletonSDMBase_QInstance_GlobalLocations()
{
    return BSTSingletonSDMBase_pinstanceS_GlobalLocations;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_GlobalLocations

// @f4 0x141b82fe0
namespace ns_BSTSingletonSDMBase_QInstance_GlobalPaths {
extern void* BSTSingletonSDMBase_pinstanceS_GlobalPaths;

void* BSTSingletonSDMBase_QInstance_GlobalPaths()
{
    return BSTSingletonSDMBase_pinstanceS_GlobalPaths;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_GlobalPaths

// @f4 0x141b82ff0
namespace ns_BSTSingletonSDMBase_QInstancePtr_DevNull {
extern char BSTSingletonSDMBase_pinstanceS_DevNull;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_DevNull() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_DevNull() const
{
    return &BSTSingletonSDMBase_pinstanceS_DevNull;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_DevNull

// @f4 0x141b83000
namespace ns_BSTSingletonSDMBase_QInstancePtr_EventSources {
extern char BSTSingletonSDMBase_pinstanceS_EventSources;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_EventSources() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_EventSources() const
{
    return &BSTSingletonSDMBase_pinstanceS_EventSources;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_EventSources

// @f4 0x141b83010
namespace ns_BSTSingletonSDMBase_QInstancePtr_ExtensionToDB {
extern char BSTSingletonSDMBase_pinstanceS_ExtensionToDB;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_ExtensionToDB() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_ExtensionToDB() const
{
    return &BSTSingletonSDMBase_pinstanceS_ExtensionToDB;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_ExtensionToDB

// @f4 0x141b83020
namespace ns_BSTSingletonSDMBase_QInstancePtr_GlobalLocations {
extern char BSTSingletonSDMBase_pinstanceS_GlobalLocations;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_GlobalLocations() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_GlobalLocations() const
{
    return &BSTSingletonSDMBase_pinstanceS_GlobalLocations;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_GlobalLocations

// @f4 0x141b83030
namespace ns_BSTSingletonSDMBase_QInstancePtr_GlobalPaths {
extern char BSTSingletonSDMBase_pinstanceS_GlobalPaths;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_GlobalPaths() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_GlobalPaths() const
{
    return &BSTSingletonSDMBase_pinstanceS_GlobalPaths;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_GlobalPaths

// @f4 0x141b83040
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSResource_IEntryDB_QKey {
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BSResource_IEntryDB_QKey(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSResource_IEntryDB_QKey

// @f4 0x141b83050
namespace ns_BSTScatterTableEntry_QKey_IEntryDB {
void* BSTScatterTableEntry_QKey_IEntryDB(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_IEntryDB

// @f4 0x141b83060
namespace ns_BSTScatterTableKernel_QTerminatorAddr_IEntryDB {
extern char BSTScatterTableKernel_deadbeef_IEntryDB;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_IEntryDB() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_IEntryDB() const
{
    return &BSTScatterTableKernel_deadbeef_IEntryDB;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_IEntryDB

// @f4 0x141b83070
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSResource_IEntryDB_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_BSResource_IEntryDB_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSResource_IEntryDB_QValue

// @f4 0x141b83080
namespace ns_BSTScatterTableEntry_QValue_IEntryDB {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_IEntryDB(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_IEntryDB

// @f4 0x141b83090
namespace ns_BSResource_ExtensionToDB_Register {
class BSReadWriteLock
{
public:
    void LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Table
{
    char data[0x20];
};

bool BSTScatterTableBase_SetAtImpl_IEntryDB(Table* table, int* key, void** value, void** extra) throw();

struct Owner
{
    char pad00[4];
    BSReadWriteLock lock;           // 4
    char pad0c[0x18 - 0xc];
    Table table;          // 0x18

    bool BSResource_ExtensionToDB_Register(int key, void* value);
};

bool Owner::BSResource_ExtensionToDB_Register(int key, void* value)
{
    BSAutoWriteLock guard(&lock);
    void* extra;
    bool result = BSTScatterTableBase_SetAtImpl_IEntryDB(&table, &key, &value, &extra);
    return result;
}
}   // namespace ns_BSResource_ExtensionToDB_Register

// @f4 0x141b830f0
namespace ns_BSResource_GlobalLocations_Register {
void BSResource_GlobalLocations_FlushPendingMounts(void*, void*, int);
void BSResource_GlobalLocations_Insert(void*, void*, int);

void BSResource_GlobalLocations_Register(void* apArg1, void* apArg2, int apArg3)
{
    BSResource_GlobalLocations_FlushPendingMounts(apArg1, apArg2, apArg3);
    BSResource_GlobalLocations_Insert(apArg1, apArg2, apArg3);
}
}   // namespace ns_BSResource_GlobalLocations_Register

// @f4 0x141b83130
namespace ns_BSTEventSource_BSResource_NameFoundEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSResource_NameFoundEvent_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_NameFoundEvent_RegisterSink

// @f4 0x141b832e0
namespace ns_BSTScatterTableBase_Rehash_IEntryDB {
struct TableEntry {
    uint32_t hash;
    uint32_t unk04;
    void* value;
    void* key;
};

class EntryTable {
public:
    void BSTScatterTableBase_Rehash_IEntryDB();
    void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource_2(TableEntry* entries, uint32_t hash, TableEntry* entry);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t growSize;
    uint32_t threshold;
    void* unk10;
    TableEntry inlineEntries[128];
    TableEntry* entries;
};

void EntryTable::BSTScatterTableBase_Rehash_IEntryDB()
{
    uint32_t oldCount = capacity;
    TableEntry* old = entries;
    uint32_t newCount = oldCount ? oldCount * 2 : 0x80;
    TableEntry* fresh = inlineEntries;
    capacity = newCount;
    growSize = newCount;
    entries = fresh;
    threshold = newCount;
    if (fresh && newCount) {
        TableEntry* e = fresh;
        for (uint32_t n = newCount; n; --n) {
            e->key = 0;
            ++e;
        }
    }
    if (old && oldCount) {
        do {
            --oldCount;
            if (old->key)
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource_2(entries, old->hash, old);
            ++old;
        } while (oldCount);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_IEntryDB

// @f4 0x141b83380
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Remove {
// BSTArray_BSFixedString_BSTArrayHeapAllocator_Remove: removes a run of strings from an array of BSFixedString, keeping the order. When the run is as long
// as the array, every string is destroyed and the size becomes 0; otherwise the run's strings are destroyed, the
// strings after the run move down over it and the size drops by the run's length. The array uses include/BSTArray.h;
// BSFixedString's destructor is bound by name in the symbol map (its one pointer member as in CommonLibF4).

// src: symbol map (class and destructor names); member after CommonLibF4 BSFixedString.h
class BSFixedString
{
public:
    ~BSFixedString();

    const char* _data;
};

struct FixedStringArray
{
    void BSTArray_BSFixedString_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);

    BSFixedString* data() { return static_cast<BSFixedString*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FixedStringArray::BSTArray_BSFixedString_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count)
{
    uint32_t size = base.size;
    if (count == size)
    {
        BSFixedString* strings = data();
        if (strings)
        {
            for (uint32_t i = 0; i < size; ++i)
                strings[i].~BSFixedString();
            base.size = 0;
        }
    }
    else
    {
        BSFixedString* strings = data() + index;
        for (uint32_t i = 0; i < count; ++i)
            strings[i].~BSFixedString();
        base.MoveItems(allocator.data, index, index + count, base.size - index - count, sizeof(BSFixedString));
        base.size -= count;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Remove

// @f4 0x141b83440
namespace ns_BSTHashMapBase_RemoveAt_IEntryDB {
struct Arg;
struct Table;

// src: reasoned name
struct Key {
    uint32_t id;
};

struct Inner {
    char unknown000[0xc18];
    Table* table;
};

struct Object {
    void* unknown000;
    Inner inner;

    void BSTHashMapBase_RemoveAt_IEntryDB(const Key* key, Arg* arg);
};

void BSTScatterTableKernel_ConditionalRemoveAt_IEntryDB(Inner* inner, Table* table, uint32_t id, const Key* key, Arg** arg);

// Forwards the key and argument to the inner table.
void Object::BSTHashMapBase_RemoveAt_IEntryDB(const Key* key, Arg* arg)
{
    Inner* target = &inner;
    Arg* copy = arg;
    BSTScatterTableKernel_ConditionalRemoveAt_IEntryDB(target, target->table, key->id, key, &copy);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_IEntryDB

// @f4 0x141b83470
namespace ns_BSTScatterTableKernel_RemoveAt_IEntryDB {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_IEntryDB(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_IEntryDB(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_IEntryDB(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_IEntryDB

// @f4 0x141b834a0
namespace ns_BSTScatterTableBase_RemoveAtImpl_IEntryDB {
uint64_t BSTScatterTableKernel_ConditionalRemoveAt_IEntryDB(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t BSTScatterTableBase_RemoveAtImpl_IEntryDB(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = arg3;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc18);
    const uint64_t callResult1 = BSTScatterTableKernel_ConditionalRemoveAt_IEntryDB(arg1, value3, value2, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_IEntryDB

// @f4 0x141b834d0
namespace ns_BSTArray_RemoveFast_NameFoundEvent {
void BSTArray_RemoveFast_NameFoundEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_NameFoundEvent

// @f4 0x141b83530
namespace ns_BSResource_GlobalPaths_RemovePath {
struct FixedString
{
    const char* text;
};

struct NameList;
struct Registry;
struct RegistryEntry;

void BSFixedString_ctor(FixedString* name);
void BSFixedString_dtor(FixedString* name);
void BSResource_GlobalPaths_MakeName(Registry* registry, FixedString* name, RegistryEntry* entry);
uint32_t SortedFind_BSFixedString_BSTArrayHeapAllocator(NameList* names, const FixedString* name);
void BSTArray_BSFixedString_BSTArrayHeapAllocator_Remove(NameList* names, uint32_t index, uint32_t count);

struct Registry
{
    NameList* Names()
    {
        const size_t namesOffset = 0x18;
        return reinterpret_cast<NameList*>(reinterpret_cast<char*>(this) + namesOffset);
    }

    void BSResource_GlobalPaths_RemovePath(RegistryEntry* entry);
};

void Registry::BSResource_GlobalPaths_RemovePath(RegistryEntry* entry)
{
    FixedString name;
    BSFixedString_ctor(&name);
    BSResource_GlobalPaths_MakeName(this, &name, entry);
    const uint32_t index = SortedFind_BSFixedString_BSTArrayHeapAllocator(Names(), &name);
    if (index != static_cast<uint32_t>(-1))
        BSTArray_BSFixedString_BSTArrayHeapAllocator_Remove(Names(), index, 1);
    BSFixedString_dtor(&name);
}
}   // namespace ns_BSResource_GlobalPaths_RemovePath

// @f4 0x141b835b0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource_2 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_IEntryDB(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IEntryDB(table);
            HashEntry* home = &entries[size_t(bucket->key) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_IEntryDB_BSResource_2

// @f4 0x141b83770
namespace ns_BSResource_ExtensionToDB_Unregister {
struct BSReadWriteLock
{
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    int32_t lockCount;
};

struct BSWriteLockScope
{
    void Enter(BSReadWriteLock* writeLock) { lock = writeLock; writeLock->LockForWrite(); }
    void Leave() { if (lock) lock->UnlockWrite(); }

    BSReadWriteLock* lock;
};

namespace BSResource
{
    struct IEntryDB;

    struct ExtensionEntry
    {
        uint32_t extension;
        IEntryDB* database;
        ExtensionEntry* next;
    };

    struct ExtensionToDB
    {
        bool Unregister(unsigned int auiExt, IEntryDB*& arpDB);

        uint32_t flags;
        BSReadWriteLock lock;
        uint32_t pad0C;
        uint64_t pad10;
        uint32_t pad18;
        uint32_t capacity;
        uint32_t freeCount;
        uint32_t freeOffset;
        ExtensionEntry* sentinel;
        uint8_t buckets[0xc30 - 0x30];
        ExtensionEntry* entries;
    };

    bool ExtensionToDB::Unregister(unsigned int auiExt, IEntryDB*& arpDB)
    {
        BSWriteLockScope writeScope;
        writeScope.Enter(&lock);
        bool removed = false;
        if (entries)
        {
            ExtensionEntry* entry = &entries[auiExt & (capacity - 1)];
            if (entry->next)
            {
                ExtensionEntry* previous = 0;
                do
                {
                    if (entry->extension == auiExt)
                    {
                        arpDB = entry->database;
                        removed = true;
                        ExtensionEntry* next = entry->next;
                        if (next == sentinel)
                        {
                            if (previous)
                                previous->next = sentinel;
                            entry->next = 0;
                        }
                        else
                        {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ExtensionEntry), next, sizeof(ExtensionEntry));
                            next->next = 0;
                        }
                        ++freeCount;
                        break;
                    }
                    previous = entry;
                    entry = entry->next;
                }
                while (entry != sentinel);
            }
        }
        writeScope.Leave();
        return removed;
    }
}
}   // namespace ns_BSResource_ExtensionToDB_Unregister

// @f4 0x141b83900
namespace ns_BSTEventSource_BSResource_NameFoundEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_NameFoundEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSResource_NameFoundEvent_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_NameFoundEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_NameFoundEvent_UnregisterSink

// @f4 0x142bfdf30
namespace ns_atexit_BSResource_GetLocationRoot_globalWithDevNull {
namespace BSResource {

// A place that resource files are read from.
class Location
{
public:
    virtual ~Location()
    {
        if (mounted)
            Unmount();
    }
    virtual unsigned int DoMount();
    virtual void DoUnmount();
    // nine more slots follow

    void Unmount() { DoUnmount(); }

    bool mounted;               // 0x8
};

namespace {
// The root location: hands requests on to the registered locations.
class LocationTree : public Location
{
public:
    virtual ~LocationTree() {}

    Location* pFirst;           // 0x10
    Location* pLast;            // 0x18
};
}

}
extern BSResource::LocationTree globalWithDevNull;

// Exit-time destructor of the root location in BSResource::GetLocationRoot.
void atexit_BSResource_GetLocationRoot_globalWithDevNull()
{
    globalWithDevNull.LocationTree::~LocationTree();
}
}   // namespace ns_atexit_BSResource_GetLocationRoot_globalWithDevNull
