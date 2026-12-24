// Functions of bsmain/BSStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include "NiRefObject.h"
#include <new>

// @f4 0x141ce01a0
namespace ns_BSStream_Load_char_u_int64 {
void NiStream_Load_char_u_int64();

void BSStream_Load_char_u_int64(void)
{
    NiStream_Load_char_u_int64();
    return;
}
}   // namespace ns_BSStream_Load_char_u_int64

// @f4 0x141ce01b0
namespace ns_BSStream_Save_char_u_int64 {
void NiStream_Save_char_u_int64();

void BSStream_Save_char_u_int64(void)
{
    NiStream_Save_char_u_int64();
    return;
}
}   // namespace ns_BSStream_Save_char_u_int64

// @f4 0x141ce01c0
namespace ns_BSStream_Load_NiBinaryStream {
void NiStream_Load_NiBinaryStream();

void BSStream_Load_NiBinaryStream(void)
{
    NiStream_Load_NiBinaryStream();
    return;
}
}   // namespace ns_BSStream_Load_NiBinaryStream

// @f4 0x141ce01d0
namespace ns_BSStream_Save_NiBinaryStream {
void NiStream_Save_NiBinaryStream();

void BSStream_Save_NiBinaryStream(void)
{
    NiStream_Save_NiBinaryStream();
    return;
}
}   // namespace ns_BSStream_Save_NiBinaryStream

// @f4 0x141ce01e0
namespace ns_BSStream_RegisterLoadersINI {
class CreatorMap;

extern char string_5[];
extern char string_27[];
extern char string_2[];
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

typedef void* (*LoaderFactory)();

struct LoaderNode
{
    LoaderNode* next;
    void* unk08;
    LoaderFactory loader;
};

struct LoaderRegistry
{
    virtual void unk00();
    virtual uint32_t unk08(const char* name);
    virtual bool unk10(const char* name, void* data);
    void* unk08Data;
    LoaderNode** nodes;
};

extern CreatorMap* NiStream_ms_pkLoaders;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
int NiStream_RegisterLoader(const char* name, LoaderFactory factory);

void BSStream_RegisterLoadersINI(const char* filename)
{
    char path[0x104];
    char parserName[0x80];
    char sectionNames[0x1000];

    strcpy_s(path, 0x104, filename);
    size_t pathLength = strlen(path);
    if (pathLength < 4 || path[pathLength - 4] != '.')
    {
        if (path[pathLength - 1] != '\\')
            strcat_s(path, 0x104, string_5);
        strcat_s(path, 0x104, "Loaders.ini");
    }

    if (GetPrivateProfileStringA("Loaders", 0, string_27, sectionNames, 0x400, path) == 0)
        return;

    const char* section = sectionNames;
    if (sectionNames[0] == 0)
        return;

    do
    {
        if (GetPrivateProfileStringA("Loaders", section, string_2, parserName, 0x80, path) != 0)
        {
            LoaderRegistry* registry = (*reinterpret_cast<LoaderRegistry**>(&NiStream_ms_pkLoaders));
            uint32_t index = registry->unk08(parserName);
            for (LoaderNode* node = registry->nodes[index]; node; node = node->next)
            {
                if (registry->unk10(parserName, node->unk08))
                {
                    LoaderFactory factory = node->loader;
                    if (factory)
                    {
                        size_t nameLength = strlen(section);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        char* name = (char*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, nameLength + 1, 0, false);
                        strcpy_s(name, nameLength + 1, section);
                        NiStream_RegisterLoader(name, factory);
                    }
                    break;
                }
            }
        }
        section += strlen(section) + 1;
    } while (*section);
}
}   // namespace ns_BSStream_RegisterLoadersINI

// @f4 0x141ce0420
namespace ns_BSStream_GetCreatorFunction {
// src: RTTI
class NiObject;

typedef NiObject* (*CreateFunction)();

struct CreatorItem
{
    CreatorItem* pNext;
    const char* pKey;
    CreateFunction pfnCreate;
};

class CreatorMap
{
public:
    virtual ~CreatorMap();
    // src: PC_PDB_2019 0x141bbe910
    virtual uint32_t KeyToHashIndex(const char* apKey) const;
    // src: PC_PDB_2019 0x141bbe8a0
    virtual bool IsKeysEqual(const char* apKey1, const char* apKey2) const;

    // src: PC_PDB_2019 0x141bbe5c0
    bool GetAt(const char* apKey, CreateFunction& arValue) const
    {
        uint32_t uiIndex = KeyToHashIndex(apKey);
        CreatorItem* pItem = ppHashTable[uiIndex];
        while (pItem)
        {
            if (IsKeysEqual(apKey, pItem->pKey))
            {
                arValue = pItem->pfnCreate;
                return true;
            }
            pItem = pItem->pNext;
        }
        return false;
    }

    uint32_t uiHashSize;
    CreatorItem** ppHashTable;
};

extern CreatorMap* NiStream_ms_pkLoaders;

// src: RTTI
class BSStream
{
public:
    static NiObject* (*GetCreatorFunction(const char* apObjectName))();
};

// src: PC_PDB_2019 0x141ce0420
NiObject* (*BSStream::GetCreatorFunction(const char* apObjectName))()
{
    CreateFunction pfnCreate = 0;
    NiStream_ms_pkLoaders->GetAt(apObjectName, pfnCreate);
    return pfnCreate;
}
}   // namespace ns_BSStream_GetCreatorFunction

// @f4 0x141ce04b0
namespace ns_BSStream_InitLoaders {
class NiObject;
class NiStream;
typedef NiObject* (*ObjectFactory)(NiStream&);
extern __declspec(thread) unsigned int etMemContextS_2;
void NiStream_RegisterLoader(const char* typeName, ObjectFactory factory);

NiObject* CreateNS_BSReference_Create(NiStream&);
NiObject* CreateNS_BSNodeReferences_Create(NiStream&);
NiObject* CreateNS_BSBound_Create(NiStream&);
NiObject* CreateNS_BSXFlags_Create(NiStream&);
NiObject* CreateNS_BSWindModifier_Create(NiStream&);
NiObject* CreateNS_BSParentVelocityModifier_Create(NiStream&);
NiObject* BSFurnitureMarkerNode_CreateObject(NiStream&);
NiObject* CreateNS_BSInvMarker_Create(NiStream&);
NiObject* CreateNS_BSPSysArrayEmitter_Create(NiStream&);
NiObject* CreateNS_BSWArray_Create(NiStream&);
NiObject* CreateNS_BSDamageStage_Create(NiStream&);
NiObject* CreateNS_BSBlastNode_Create(NiStream&);
NiObject* CreateNS_BSValueNode_Create(NiStream&);
NiObject* CreateNS_BSPSysMultiTargetEmitterCtlr_Create(NiStream&);
NiObject* CreateNS_BSMasterParticleSystem_Create(NiStream&);
NiObject* CreateNS_BSMultiBound_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundNode_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundAABB_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundOBB_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundCapsule_Create(NiStream&);
NiObject* CreateNS_BSMultiBoundSphere_Create(NiStream&);
NiObject* CreateNS_BSDebrisNode_Create(NiStream&);
NiObject* CreateNS_BSPSysStripUpdateModifier_Create(NiStream&);
NiObject* CreateNS_BSPSysSubTexModifier_Create(NiStream&);
NiObject* CreateNS_BSPSysScaleModifier_Create(NiStream&);
NiObject* CreateNS_BSBoneLODExtraData_Create(NiStream&);
NiObject* CreateNS_BSBehaviorGraphExtraData_Create(NiStream&);
NiObject* CreateNS_BSProceduralLightningController_Create(NiStream&);
NiObject* CreateNS_BSLagBoneController_Create(NiStream&);
NiObject* CreateNS_BSNonUniformScaleExtraData_Create(NiStream&);
NiObject* CreateNS_BSSubIndexTriShape_Create(NiStream&);
NiObject* CreateNS_BSCombinedTriShape_Create(NiStream&);
NiObject* CreateNS_BSDistantObjectInstanceDataBlock_Create(NiStream&);

// src: reasoned from the BS class names registered with their factories.
void RegisterBethesdaSceneObjectFactories()
{
    const unsigned int previous = etMemContextS_2;
    etMemContextS_2 = 9;

    NiStream_RegisterLoader("BSReference", CreateNS_BSReference_Create);
    NiStream_RegisterLoader("BSNodeReferences", CreateNS_BSNodeReferences_Create);
    NiStream_RegisterLoader("BSBound", CreateNS_BSBound_Create);
    NiStream_RegisterLoader("BSXFlags", CreateNS_BSXFlags_Create);
    NiStream_RegisterLoader("BSWindModifier", CreateNS_BSWindModifier_Create);
    NiStream_RegisterLoader("BSParentVelocityModifier", CreateNS_BSParentVelocityModifier_Create);
    NiStream_RegisterLoader("BSFurnitureMarkerNode", BSFurnitureMarkerNode_CreateObject);
    NiStream_RegisterLoader("BSInvMarker", CreateNS_BSInvMarker_Create);
    NiStream_RegisterLoader("BSPSysArrayEmitter", CreateNS_BSPSysArrayEmitter_Create);
    NiStream_RegisterLoader("BSWArray", CreateNS_BSWArray_Create);
    NiStream_RegisterLoader("BSDamageStage", CreateNS_BSDamageStage_Create);
    NiStream_RegisterLoader("BSBlastNode", CreateNS_BSBlastNode_Create);
    NiStream_RegisterLoader("BSValueNode", CreateNS_BSValueNode_Create);
    NiStream_RegisterLoader("BSPSysMultiTargetEmitterCtlr", CreateNS_BSPSysMultiTargetEmitterCtlr_Create);
    NiStream_RegisterLoader("BSMasterParticleSystem", CreateNS_BSMasterParticleSystem_Create);
    NiStream_RegisterLoader("BSMultiBound", CreateNS_BSMultiBound_Create);
    NiStream_RegisterLoader("BSMultiBoundNode", CreateNS_BSMultiBoundNode_Create);
    NiStream_RegisterLoader("BSMultiBoundAABB", CreateNS_BSMultiBoundAABB_Create);
    NiStream_RegisterLoader("BSMultiBoundOBB", CreateNS_BSMultiBoundOBB_Create);
    NiStream_RegisterLoader("BSMultiBoundCapsule", CreateNS_BSMultiBoundCapsule_Create);
    NiStream_RegisterLoader("BSMultiBoundSphere", CreateNS_BSMultiBoundSphere_Create);
    NiStream_RegisterLoader("BSDebrisNode", CreateNS_BSDebrisNode_Create);
    NiStream_RegisterLoader("BSPSysStripUpdateModifier", CreateNS_BSPSysStripUpdateModifier_Create);
    NiStream_RegisterLoader("BSPSysSubTexModifier", CreateNS_BSPSysSubTexModifier_Create);
    NiStream_RegisterLoader("BSPSysScaleModifier", CreateNS_BSPSysScaleModifier_Create);
    NiStream_RegisterLoader("BSBoneLODExtraData", CreateNS_BSBoneLODExtraData_Create);
    NiStream_RegisterLoader("BSBehaviorGraphExtraData", CreateNS_BSBehaviorGraphExtraData_Create);
    NiStream_RegisterLoader("BSProceduralLightningController", CreateNS_BSProceduralLightningController_Create);
    NiStream_RegisterLoader("BSLagBoneController", CreateNS_BSLagBoneController_Create);
    NiStream_RegisterLoader("BSNonUniformScaleExtraData", CreateNS_BSNonUniformScaleExtraData_Create);
    NiStream_RegisterLoader("BSSubIndexTriShape", CreateNS_BSSubIndexTriShape_Create);
    NiStream_RegisterLoader("BSCombinedTriShape", CreateNS_BSCombinedTriShape_Create);
    NiStream_RegisterLoader("BSDistantObjectInstanceDataBlock", CreateNS_BSDistantObjectInstanceDataBlock_Create);

    etMemContextS_2 = previous;
}
}   // namespace ns_BSStream_InitLoaders

// @f4 0x141ce0770
namespace ns_BSStream_LoadStream {
struct NiRTTI {
    const char* name;      // src: PDB 1.10.155
    const NiRTTI* base;    // src: PDB 1.10.155
};
extern const NiRTTI NiObjectNET_ms_RTTI;

struct NiObject;
struct BSStream;

struct StreamObjectMethods {
    void* saved0[2];
    const NiRTTI* (*GetRTTI)(const NiObject*);
    void* saved3[24];
    void (*LoadObjects)(NiObject*, BSStream*);
    void (*LinkObjects)(NiObject*, BSStream*);
    void* saved29[4];
    void (*PostLinkObjects)(NiObject*, BSStream*);
};

struct NiObject {
    const StreamObjectMethods* methods;
    unsigned char reserved[8];
    const void* name;
};

struct StreamMethods {
    void* saved0[12];
    bool (*Begin)(BSStream*);
    void* saved13[4];
    void (*CompleteLoading)(BSStream*);
};

// src: PDB 1.10.155  (BSStream : NiStream)
struct BSStream {
    bool LoadStream() throw();  // src: PC_PDB_2019 0x141ce0770

    const StreamMethods* methods;
    unsigned char preObjects[0x318];
    NiObject** objects;
    uint32_t objectCount;
    unsigned char progressState[0xac];
    uint32_t loadIndex;
    uint32_t linkIndex;
    uint32_t postLinkIndex;
    unsigned char afterIndices[0x314];
    void* pObjectRefMap;
};

bool NiStream_LoadStream(BSStream*) throw();
void NiStream_RemoveAllObjects(BSStream*) throw();
bool NiStream_LoadRTTI(BSStream*) throw();
void NiStream_LoadObjectGroups(BSStream*) throw();
void NiStream_SetSelectiveUpdateFlagsForOldVersions(BSStream*) throw();
void NiStream_FreeLoadData(BSStream*) throw();
const char* BSFixedString_QString(const void*) throw();
NiObject* BSStream_GetObjectReference(BSStream*, const char*) throw();

static __forceinline bool IsNamedObject(NiObject* object) throw()
{
    for (const NiRTTI* type = object->methods->GetRTTI(object); type != nullptr; type = type->base) {
        if (type == &NiObjectNET_ms_RTTI)
            return true;
    }
    return false;
}

bool BSStream::LoadStream() throw()
{
    if (pObjectRefMap != nullptr) {
        if (!methods->Begin(this))
            return false;

        linkIndex = 0;
        postLinkIndex = 0;
        loadIndex = 0;
        NiStream_RemoveAllObjects(this);
        if (!NiStream_LoadRTTI(this))
            return false;
        NiStream_LoadObjectGroups(this);

        unsigned int count = objectCount;
        for (; loadIndex < count; ++loadIndex) {
            NiObject* object = objects[loadIndex];
            object->methods->LoadObjects(object, this);
        }
        methods->CompleteLoading(this);

        for (; linkIndex < count; ++linkIndex) {
            NiObject* object = objects[linkIndex];
            if (object != nullptr) {
                NiObject* named = IsNamedObject(object) ? object : nullptr;
                if (named != nullptr && BSStream_GetObjectReference(this, BSFixedString_QString(&named->name)) != nullptr)
                    continue;
            }
            object->methods->LinkObjects(object, this);
        }
        for (; postLinkIndex < count; ++postLinkIndex) {
            NiObject* object = objects[postLinkIndex];
            if (object != nullptr) {
                NiObject* named = IsNamedObject(object) ? object : nullptr;
                if (named != nullptr && BSStream_GetObjectReference(this, BSFixedString_QString(&named->name)) != nullptr)
                    continue;
            }
            object->methods->PostLinkObjects(object, this);
        }

        NiStream_SetSelectiveUpdateFlagsForOldVersions(this);
        NiStream_FreeLoadData(this);
        return true;
    }
    return NiStream_LoadStream(this);
}
}   // namespace ns_BSStream_LoadStream

// @f4 0x141ce0aa0
namespace ns_BSStream_LoadShaderTextures {
struct Counted
{
    virtual void Dummy0();
    virtual void DeleteThis() throw();
    volatile long count;            // 0x08
};

struct Request
{
    char data[0x110];
};

struct Source;

extern Source* scpSuffixes[];     // null-terminated

void BSStream_GetModifiedTextureFilename(Request* request, void* context, Source* source) throw();
void BSTextureDB_Demand(Request* request, Counted** result, bool a, uint64_t b, uint32_t c, bool d, bool e, bool f) throw();

void BSStream_LoadShaderTextures(void* unused, void* context, void* unused2)
{
    for (Source** it = scpSuffixes; *it; ++it)
    {
        Request request;
        BSStream_GetModifiedTextureFilename(&request, context, *it);
        Counted* result = 0;
        BSTextureDB_Demand(&request, &result, true, 0, 0, false, false, true);
        Counted* object = result;
        if (object && _InterlockedDecrement(&object->count) == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_BSStream_LoadShaderTextures

// @f4 0x141ce0b60
namespace ns_BSStream_GetModifiedTextureFilename {
class BSStream
{
protected:
    // src: PC_PDB_2019 0x141ce0b60
    static void GetModifiedTextureFilename(char* out, const char* path, const char* suffix);
};

// src: PC_PDB_2019 0x141ce0b60
void BSStream::GetModifiedTextureFilename(char* out, const char* path, const char* suffix)
{
    char filename[0x104];
    strcpy_s(filename, 0x104, path);
    out[0] = 0;

    char* dot = strrchr(filename, '.');
    char* slash = strrchr(filename, '\\');
    char* underscore = strrchr(filename, '_');
    if (slash && underscore && underscore < slash)
        underscore = 0;

    if (dot) {
        char extension[0xa];
        strcpy_s(extension, 0xa, dot);
        if (underscore)
            *underscore = 0;
        *dot = 0;

        if (filename[0] == '\\' || filename[1] == ':' || _strnicmp(filename, "data", 4) == 0) {
            strcpy_s(out, 0x104, filename);
        } else {
            strcpy_s(out, 0x104, "DATA\\");
            strcat_s(out, 0x104, filename);
        }
        strcat_s(out, 0x104, suffix);
        strcat_s(out, 0x104, extension);
    }
}
}   // namespace ns_BSStream_GetModifiedTextureFilename

// @f4 0x141ce0cd0
namespace ns_lambda_a599df83_operator_call {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    ResourcePriorityQueue& GetPriorityQueue()
    {
        const size_t priorityQueueOffset = 0x200;
        return *reinterpret_cast<ResourcePriorityQueue*>(reinterpret_cast<char*>(this) + priorityQueueOffset);
    }
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool lambda_a599df83_operator_call(Resource* const& entry) const;
};

bool SetResourcePriority::lambda_a599df83_operator_call(Resource* const& entry) const
{
    Resource* resource = entry;
    if (resource)
        BSResource_Streamer_RescheduleEntry_TES_2(&BSTSingletonSDMBase_pinstanceS_23->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace ns_lambda_a599df83_operator_call

// @f4 0x141ce0d60
namespace ns_lambda_e53af82e_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_e53af82e_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_e53af82e_operator_call

// @f4 0x141ce0d80
namespace ns_lambda_e53af82e_helper_func_cdecl {
struct Manager {
    void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* item);
};

extern Manager* BSTSingletonSDMBase_pinstanceS_23;

// Hands the item to the manager; always returns true.
bool lambda_e53af82e_helper_func_cdecl(void* item)
{
    BSTSingletonSDMBase_pinstanceS_23->BSResource_EntryDB_BSTextureDB_DBTraits_Force(item);
    return true;
}
}   // namespace ns_lambda_e53af82e_helper_func_cdecl

// @f4 0x141ce0db0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSStream {
struct ScatterTableEntry
{
    uint64_t key;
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
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSStream

// @f4 0x141ce0e90
namespace ns_BSTScatterTableKernel_GetAt_BSStream {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_BSStream(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSStream

// @f4 0x141ce0f00
namespace ns_BSTScatterTableKernel_SetAt_BSStream {
// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; QString 0x141b41fe0)
class BSFixedString
{
public:
    const char* QString() const throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    void* pData;
};

class NiObject : public NiRefObject
{
};

class NiTimeController;
class NiExtraDataContainer;

// src: PC_PDB_2019 (NiObjectNET: the object's name at +0x10)
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;                 // 0x10
    NiTimeController* m_spControllers;     // 0x18
    NiExtraDataContainer* pExtra;          // 0x20
};

namespace BSCRC32
{
enum ForceCaseMode
{
    FORCE_NONE
};
unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apData, ForceCaseMode aeMode, unsigned int auiLength);   // the map spells the pointer __restrict
}

// src: PC_PDB_2019 (BSStreamObjectRefMap::KVSPol: the entry's key is its object's name)
class BSStreamObjectRefMap
{
public:
    struct KVSPol
    {
    };
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

// An object reference map entry: the key is the object's name string (24 bytes: key, value, next).
template <>
struct BSTScatterTableEntry<const char*, NiObjectNET*, BSStreamObjectRefMap::KVSPol>
{
    BSTScatterTableEntry(const char* const&, NiObjectNET* apValue, BSTScatterTableEntry* apNext)
        : key(apValue->m_kName.QString()), value(apValue), pNext(apNext)
    {
    }

    const char* key;
    NiObjectNET* value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, BSCRC32::FORCE_NONE, 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<const char*, NiObjectNET*, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<const char*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const char*, NiObjectNET*, BSStreamObjectRefMap::KVSPol> >, 8>
    ObjectRefMapTraits_t;
typedef BSTScatterTableKernel<ObjectRefMapTraits_t> ObjectRefMapKernel_t;

// src: PC_PDB_2019 0x141ce0f00
template bool ObjectRefMapKernel_t::SetAt<ObjectRefMapKernel_t::NoOpPreviousValueFunctor>(
    ObjectRefMapKernel_t::Entry* apTable, unsigned int auiHashValue, const ObjectRefMapKernel_t::Key& aKey, const ObjectRefMapKernel_t::Value& aValue, ObjectRefMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSStream
