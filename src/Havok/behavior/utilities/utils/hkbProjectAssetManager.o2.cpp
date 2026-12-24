// Functions of Havok/behavior/utilities/utils/hkbProjectAssetManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141991450
namespace ns_hkbProjectAssetManager_linkCharacter {
extern uint64_t hkCachedHashMap_getWithDefault_hkStringMap(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbCharacterSetup_getCharacterPropertyIdMap(uint64_t);
extern void hkbBehaviorLinkingUtils_linkCharacterProperties(uint64_t, uint64_t);

void hkbProjectAssetManager_linkCharacter(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  uint64_t value1;
  uint64_t *value2;
  int64_t value3;

  value2 = (uint64_t *)hkCachedHashMap_getWithDefault_hkStringMap((uint64_t)(argument1 + 0x40), (uint64_t)(argument2), (uint64_t)(0));
  value1 = *value2;
  value3 = hkbCharacterSetup_getCharacterPropertyIdMap((uint64_t)(value1));
  if (value3 == 0) {
    hkbBehaviorLinkingUtils_linkCharacterProperties((uint64_t)(value1), (uint64_t)(argument3 + 0xb8));
  }
  return;
}
}   // namespace ns_hkbProjectAssetManager_linkCharacter

// @f4 0x1419914a0
namespace ns_hkbProjectAssetManager_linkBehavior {
struct Object {
    uint8_t unk00[0x1ab];
    uint8_t flag1ab;
};

struct Source {
    uint8_t unk00[0x40];
    uint8_t field40[0x28];
    uint8_t field68[0x28];
    uint8_t field90[0x28];
    uint8_t fieldb8[8];
};

void* hkbProjectAssetManager_findBehavior(void* a, void* b);
void hkbProjectAssetManager_unlinkBehavior(void* obj, void* other);
void hkbBehaviorLinkingUtils_linkBehavior(Object* obj, void* rdx, void* r8, void* r9, void* stack);
void hkbBehaviorGraph_computeUniqueNodeIds(Object* obj, int* out);
void hkbBehaviorGraph_initializeGlobalTransitionData(Object* obj);

void hkbProjectAssetManager_linkBehavior(void* a, void* b, Source* source)
{
    void* result = hkbProjectAssetManager_findBehavior(a, b);
    Object* obj = (Object*)result;
    hkbProjectAssetManager_unlinkBehavior(a, result);

    if (obj->flag1ab == 0)
    {
        hkbBehaviorLinkingUtils_linkBehavior(obj, &source->field90, &source->field68, &source->field40, &source->fieldb8);
        int local = 0;
        hkbBehaviorGraph_computeUniqueNodeIds(obj, &local);
    }

    hkbBehaviorGraph_initializeGlobalTransitionData(obj);
}
}   // namespace ns_hkbProjectAssetManager_linkBehavior

// @f4 0x141991530
namespace ns_hkbProjectAssetManager_linkAll_hkbProjectAssetManager {
class Dummy;
struct hkStringMapOperations {};
class hkbSymbolIdMap;
class hkbSymbolLinker;
class hkbCharacterSetup;
class hkbBehaviorGraph;

template <class Ops, class A> class hkCachedHashMap {
public:
  Dummy *getIterator() const throw();
  hkBool isValid(Dummy *it) const;
  hkUlong getValue(Dummy *it) const throw();
  Dummy *getNext(Dummy *it) const throw();
  __forceinline bool valid(Dummy *it) const throw() { hkBool b = isValid(it); return b; }
  hkUlong m_pad[3];
};

class hkbCharacterSetup {
public:
  const hkbSymbolIdMap *getCharacterPropertyIdMap() const throw();
};

class hkbBehaviorGraph {
public:
  void computeUniqueNodeIds(int &nextIdInOut) throw();
  void initializeGlobalTransitionData() throw();
  char m_pad[0x1ab];
  hkBool m_isLinked;
};

class hkbBehaviorLinkingUtils {
public:
  static void linkCharacterProperties(hkbCharacterSetup &characterSetup, hkbSymbolLinker &characterPropertyLinker) throw();
  static void linkBehavior(hkbBehaviorGraph &rootBehavior, hkbSymbolLinker *attributeLinker,
                           hkbSymbolLinker *variableLinker, hkbSymbolLinker *eventLinker,
                           hkbSymbolLinker *characterPropertyLinker) throw();
};

class hkbProjectAssetManager {
public:
  void linkAll(hkbSymbolLinker *eventLinker, hkbSymbolLinker *variableLinker, hkbSymbolLinker *attributeLinker,
               hkbSymbolLinker *characterPropertyLinker);
private:
  void unlinkBehavior(hkbBehaviorGraph *rootBehaviorTemplate) throw();
  char m_pad[0x10];
  hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_projectDatas;
  hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_behaviorGraphs;
  hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_characterInfos;
};

struct CharacterInfo {
  hkbCharacterSetup *m_characterSetup;
};

// src: PC_PDB_2019 0x141991530
void hkbProjectAssetManager::linkAll(hkbSymbolLinker *eventLinker, hkbSymbolLinker *variableLinker,
                                     hkbSymbolLinker *attributeLinker, hkbSymbolLinker *characterPropertyLinker)
{
  if (characterPropertyLinker) {
    for (Dummy *it = m_characterInfos.getIterator(); m_characterInfos.valid(it);
         it = m_characterInfos.getNext(it)) {
      hkbCharacterSetup *setup = ((CharacterInfo *)m_characterInfos.getValue(it))->m_characterSetup;
      if (!setup->getCharacterPropertyIdMap()) {
        hkbBehaviorLinkingUtils::linkCharacterProperties(*setup, *characterPropertyLinker);
      }
    }
  }

  int nextId = 0;
  for (Dummy *it = m_behaviorGraphs.getIterator(); m_behaviorGraphs.valid(it); it = m_behaviorGraphs.getNext(it)) {
    unlinkBehavior((hkbBehaviorGraph *)m_behaviorGraphs.getValue(it));
  }

  for (Dummy *it = m_behaviorGraphs.getIterator(); m_behaviorGraphs.valid(it); it = m_behaviorGraphs.getNext(it)) {
    hkbBehaviorGraph *graph = (hkbBehaviorGraph *)m_behaviorGraphs.getValue(it);
    if (!graph->m_isLinked) {
      hkbBehaviorLinkingUtils::linkBehavior(*graph, attributeLinker, variableLinker, eventLinker,
                                            characterPropertyLinker);
      graph->computeUniqueNodeIds(nextId);
    }
    graph->initializeGlobalTransitionData();
  }
}
}   // namespace ns_hkbProjectAssetManager_linkAll_hkbProjectAssetManager

// @f4 0x141991730
namespace ns_hkbProjectAssetManager_linkAll_hkbWorld {
extern void hkbProjectAssetManager_linkAll_hkbProjectAssetManager(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbProjectAssetManager_linkAll_hkbWorld(uint64_t argument1,int64_t argument2)
{
  hkbProjectAssetManager_linkAll_hkbProjectAssetManager((uint64_t)(argument1), (uint64_t)(argument2 + 0x40), (uint64_t)(argument2 + 0x68), (uint64_t)(argument2 + 0x90), (uint64_t)(argument2 + 0xb8));
  return;
}
}   // namespace ns_hkbProjectAssetManager_linkAll_hkbWorld

// @f4 0x141991c20
namespace ns_hkbProjectAssetManager_createCharacter_hkbProjectAssetManager_2 {
class hkbAnimationBindingSet;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbCharacterStringData;
class hkbProjectData;
class hkbRagdollInterface;
class hkbWorld;

template <class T, class ALLOCATOR>
class hkStringMap;

struct hkStringMapOperations
{
};

template <class OPERATIONS, class ALLOCATOR>
class hkCachedHashMap
{
public:
    struct Elem
    {
        unsigned __int64 m_hash;
        unsigned __int64 m_key;
        unsigned __int64 m_value;
    };

    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 defaultValue) const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    OPERATIONS m_ops;
};

template <class T, class ALLOCATOR>
class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations, ALLOCATOR> m_map;
};

template <class T, class ALLOCATOR>
class hkStorageStringMap : public hkStringMap<T, ALLOCATOR>
{
};

// src: PDB 1.10.155
class hkbCharacterSetup : public hkReferencedObject
{
public:
    unsigned char m_skeletonMappers[0x30];   // 0x10: skeleton mappers, skeletons and the binding set
    hkRefPtr<hkbCharacterData> m_data;       // 0x40
};

// src: PDB 1.10.155
class hkbCharacterStringData : public hkReferencedObject
{
public:
    unsigned char m_stringArrays[0x90];   // 0x10: skin, bundle, property, lod and mirrored-name arrays
    hkStringPtr m_name;                   // 0xa0
    hkStringPtr m_rigName;                // 0xa8
    hkStringPtr m_ragdollName;            // 0xb0
    hkStringPtr m_behaviorFilename;       // 0xb8
};

// src: PDB 1.10.155
class hkbCharacterData : public hkReferencedObject
{
public:
    unsigned char m_controllerSetupAndVectors[0xa0];   // 0x10: controller setup, model axes, property arrays, driver infos
    hkRefPtr<hkbCharacterStringData> m_stringData;     // 0xb0
};

// src: PDB 1.10.155
class hkbProjectAssetManager : public hkReferencedObject
{
public:
    class CharacterInfo
    {
    public:
        hkRefPtr<hkbCharacterSetup> m_characterSetup;      // 0x00
        hkRefPtr<hkbRagdollInterface> m_ragdollInterface;  // 0x08
        hkStringPtr m_projectName;                         // 0x10
    };

    hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator> m_projectDatas;      // 0x10
    hkStorageStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator> m_behaviorGraphs;  // 0x28
    hkStorageStringMap<CharacterInfo*, hkContainerHeapAllocator> m_characterInfos;     // 0x40

    // src: PC_PDB_2019 0x141991c20
    hkbCharacter* createCharacter(char const* characterName, hkbWorld* world, int characterCapabilities,
                                  hkStringMap<int, hkContainerHeapAllocator> const* annotationToEventIdMap,
                                  hkStringMap<int, hkContainerHeapAllocator> const* eventNameToEventIdMap,
                                  hkArrayBase<char const*> const* assetsToLoad,
                                  hkbAnimationBindingSet* uniqueAnimationBindingSet);

    // src: PC_PDB_2019 0x141991760
    hkbCharacter* createCharacter(char const* projectName, char const* characterName, char const* behaviorFilename,
                                  hkbWorld* world, int characterCapabilities,
                                  hkStringMap<int, hkContainerHeapAllocator> const* annotationToEventIdMap,
                                  hkStringMap<int, hkContainerHeapAllocator> const* eventNameToEventIdMap,
                                  hkArrayBase<char const*> const* assetsToLoad,
                                  hkbAnimationBindingSet* uniqueAnimationBindingSet);
};

hkbCharacter* hkbProjectAssetManager::createCharacter(char const* characterName, hkbWorld* world,
                                                      int characterCapabilities,
                                                      hkStringMap<int, hkContainerHeapAllocator> const* annotationToEventIdMap,
                                                      hkStringMap<int, hkContainerHeapAllocator> const* eventNameToEventIdMap,
                                                      hkArrayBase<char const*> const* assetsToLoad,
                                                      hkbAnimationBindingSet* uniqueAnimationBindingSet)
{
    CharacterInfo* characterInfo = (CharacterInfo*)m_characterInfos.m_map.getWithDefault((unsigned __int64)characterName, 0);
    hkbCharacterData* characterData = characterInfo->m_characterSetup->m_data;
    return characterData ? createCharacter(characterInfo->m_projectName.cString(), characterName,
                                          characterData->m_stringData->m_behaviorFilename.cString(), world,
                                          characterCapabilities, annotationToEventIdMap, eventNameToEventIdMap,
                                          assetsToLoad, uniqueAnimationBindingSet)
                         : 0;
}
}   // namespace ns_hkbProjectAssetManager_createCharacter_hkbProjectAssetManager_2

// @f4 0x141991d00
namespace ns_hkbProjectAssetManager_findCharacterData {
// src: PC_PDB_2019 0x141991d00
// hkbProjectAssetManager::findCharacterData(char const* characterName) const

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

// The string map's cached-hash base. The map values are hkUlongs.
template <class OPS, class ALLOC>
struct hkCachedHashMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;

    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
};

template <class T, class ALLOC>
struct hkStorageStringMap : hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
{
    void* m_storage;
};

struct hkReferencedObject
{
    void* m_vtable;
    int m_refCount;
    int m_unused;
};

struct hkbCharacterData {};

struct hkbProjectData
{
    void* m_stringData;
    void* m_worldData;
    void* m_unk10;
    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
    void* m_unk30;
    void* m_unk38;
    hkbCharacterData* m_characterData;
};

struct CharacterInfo
{
    hkbProjectData* m_projectData;
};

class hkbProjectAssetManager
{
public:
    hkReferencedObject m_base;
    hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator> m_projectDatas;
    hkStorageStringMap<void*, hkContainerHeapAllocator> m_behaviorGraphs;
    hkStorageStringMap<CharacterInfo*, hkContainerHeapAllocator> m_characterInfos;

    const hkbCharacterData* findCharacterData(const char* characterName) const;
};

const hkbCharacterData* hkbProjectAssetManager::findCharacterData(const char* characterName) const
{
    CharacterInfo* info = reinterpret_cast<CharacterInfo*>(
        m_characterInfos.getWithDefault(reinterpret_cast<unsigned __int64>(characterName), 0));
    if (info)
    {
        return info->m_projectData->m_characterData;
    }
    return 0;
}
}   // namespace ns_hkbProjectAssetManager_findCharacterData

// @f4 0x141991d30
namespace ns_hkbProjectAssetManager_findCharacterSetup {
// src: PC_PDB_2019 0x141991d30

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    unsigned long long getWithDefault(unsigned long long key, unsigned long long defaultValue) const;
};

class hkbCharacterSetup;

class hkbProjectAssetManager
{
public:
    const hkbCharacterSetup* findCharacterSetup(const char* characterName) const;

private:
    unsigned char m_state[0x40];
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
};

const hkbCharacterSetup* hkbProjectAssetManager::findCharacterSetup(const char* characterName) const
{
    const hkbCharacterSetup* const* entry = (const hkbCharacterSetup* const*)m_map.getWithDefault(
        (unsigned long long)characterName, 0);
    return entry ? *entry : 0;
}
}   // namespace ns_hkbProjectAssetManager_findCharacterSetup

// @f4 0x141991d60
namespace ns_hkbProjectAssetManager_findBehavior {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void hkCachedHashMap_getWithDefault_hkStringMap(void*, void*, int);

void hkbProjectAssetManager_findBehavior(Object* apArg1, void* apArg2)
{
    hkCachedHashMap_getWithDefault_hkStringMap(&apArg1->m28, apArg2, 0);
}
}   // namespace ns_hkbProjectAssetManager_findBehavior

// @f4 0x141991d80
namespace ns_hkbProjectAssetManager_getDependentResources {
// src: PC_PDB_2019 0x141991d80 hkbProjectAssetManager::getDependentResources
struct hkAllocObj;
struct hkAllocVT { void* v0; void* v1; void* v2; void* v3; void (*bufFreeAlt)(hkAllocObj*, void*, int); };
struct hkAllocObj { hkAllocVT* vt; };
extern hkAllocObj hkContainerTempAllocator_s_alloc;
extern char hkContainerHeapAllocator_s_alloc;
struct hkStringBuf { char* data; int size; int capAndFlags; char buf[0x80]; };
struct hkStringPtr { const char* p; };
struct hkStrArr { hkStringPtr* data; int size; int capAndFlags; };
struct hkbProjectAssetManager;
void hkStringBuf_ctor_char(hkStringBuf* b, const char* s);
void hkStringBuf_pathNormalize(hkStringBuf* b);
hkStrArr* hkCachedHashMap_getWithDefault_hkStringMap(void* map, const char* key, hkStrArr* def);
void hkStringPtr_ctor_hkStringPtr(hkStringPtr* dst, const hkStringPtr* src);
void hkArrayUtil_reserveMore(void* alloc, void* arr, int elemSize);
void hkbProjectAssetManager_getDependentResources(char* self, const char* projectPath, hkStrArr* out)
{
  hkStringBuf path;
  hkStringBuf_ctor_char(&path, projectPath);
  hkStringBuf_pathNormalize(&path);
  hkStrArr* deps = hkCachedHashMap_getWithDefault_hkStringMap(self + 0x90, path.data, 0);
  if (deps) {
    for (int i = 0; i < deps->size; i++) {
      hkStringPtr* src = &deps->data[i];
      if (out->size == (out->capAndFlags & 0x3fffffff)) hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, out, 8);
      hkStringPtr* dst = out->data + out->size;
      if (dst) hkStringPtr_ctor_hkStringPtr(dst, src);
      out->size++;
    }
  }
  path.size = 0;
  if (path.capAndFlags >= 0) hkContainerTempAllocator_s_alloc.vt->bufFreeAlt(&hkContainerTempAllocator_s_alloc, path.data, path.capAndFlags & 0x3fffffff);
}
}   // namespace ns_hkbProjectAssetManager_getDependentResources

// @f4 0x141991ea0
namespace ns_hkbProjectAssetManager_setAssetLoader {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbAssetLoader : public hkReferencedObject
{
};

class hkbProjectAssetManager : public hkReferencedObject
{
public:
    void setAssetLoader(hkbAssetLoader* assetLoader);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    hkRefPtr<hkbAssetLoader> m_behaviorAssetLoader;
};

// src: PC_PDB_2019 0x141991ea0
void hkbProjectAssetManager::setAssetLoader(hkbAssetLoader* assetLoader)
{
    m_behaviorAssetLoader = assetLoader;
}
}   // namespace ns_hkbProjectAssetManager_setAssetLoader

// @f4 0x141991f30
namespace ns_hkbProjectAssetManager_accessScriptAssetLoader {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    void* ma8; // +0xa8
};


void* hkbProjectAssetManager_accessScriptAssetLoader(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace ns_hkbProjectAssetManager_accessScriptAssetLoader

// @f4 0x141991f40
namespace ns_hkbProjectAssetManager_setScriptAssetLoader {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbScriptAssetLoader : public hkReferencedObject
{
};

class hkbProjectAssetManager : public hkReferencedObject
{
public:
    void setScriptAssetLoader(hkbScriptAssetLoader* scriptAssetLoader);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    hkRefPtr<hkbScriptAssetLoader> m_scriptLoader;
};

// src: PC_PDB_2019 0x141991f40
void hkbProjectAssetManager::setScriptAssetLoader(hkbScriptAssetLoader* scriptAssetLoader)
{
    m_scriptLoader = scriptAssetLoader;
}
}   // namespace ns_hkbProjectAssetManager_setScriptAssetLoader

// @f4 0x141991fd0
namespace ns_hkbProjectAssetManager_loadAnimations_hkbProjectAssetManager {
class hkbProjectData;
class hkbCharacter;
class hkbAnimationBindingSet;
class hkbRagdollInterface;
class hkbCharacterSetup {
public:
  char m_pad[0x38];
  hkbAnimationBindingSet *m_animationBindingSet;
};

struct StringMap {
  char m_pad[0x18];
};

extern "C" unsigned __int64 hkCachedHashMap_getWithDefault_hkStringMap(const StringMap *self, unsigned __int64 key, unsigned __int64 def);
extern "C" void hkbProjectAssetManager_loadOrUnloadAnimationsInternal(void *self, hkBool loadAssets, const hkbProjectData *projectData,
                              const hkbCharacterSetup *characterSetup,
                              hkbAnimationBindingSet *animationBindingSet,
                              const hkArrayBase<const char *> *animationAssetsToLoadOrUnload,
                              const void *annotationToEventIdMap,
                              const hkArrayBase<hkbCharacter *> *charactersToReactivate);

class hkbProjectAssetManager {
public:
  struct CharacterInfo {
    hkbCharacterSetup *m_characterSetup;
    hkbRagdollInterface *m_ragdollInterface;
    hkUlong m_projectName;
  };
  struct AnimationBindingSetInfo {
    hkArray<hkbCharacter *> m_characters;
    CharacterInfo *m_characterInfo;
  };

  void loadAnimations(const char *characterName,
                        const hkArrayBase<const char *> *animationAssetsToLoad,
                        const void *annotationToEventIdMap,
                        const hkArrayBase<hkbCharacter *> *charactersToReactivate);

  char m_pad[0x10];
  StringMap m_projectDatas;
  StringMap m_behaviorGraphs;
  StringMap m_characterInfos;
  hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *> m_animationBindingSetInfos;
};

// src: PC_PDB_2019 0x141991fd0
void hkbProjectAssetManager::loadAnimations(
    const char *characterName, const hkArrayBase<const char *> *animationAssetsToLoad,
    const void *annotationToEventIdMap,
    const hkArrayBase<hkbCharacter *> *charactersToReactivate) {
  if (characterName) {
    CharacterInfo *info =
        (CharacterInfo *)hkCachedHashMap_getWithDefault_hkStringMap(&m_characterInfos, (unsigned __int64)characterName, 0);
    hkUlong projectName = info->m_projectName;
    hkbCharacterSetup *setup = info->m_characterSetup;
    hkbAnimationBindingSet *bindingSet = setup->m_animationBindingSet;
    hkbProjectData *projectData =
        (hkbProjectData *)hkCachedHashMap_getWithDefault_hkStringMap(&m_projectDatas, projectName & ~(hkUlong)1, 0);
    hkbProjectAssetManager_loadOrUnloadAnimationsInternal(this, hkBool(true), projectData, setup, bindingSet,
                  animationAssetsToLoad, annotationToEventIdMap, charactersToReactivate);
  } else {
    for (hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *>::Iterator it =
             m_animationBindingSetInfos.getIterator();
         m_animationBindingSetInfos.isValid(it); it = m_animationBindingSetInfos.getNext(it)) {
      hkbAnimationBindingSet *bindingSet =
          const_cast<hkbAnimationBindingSet *>(m_animationBindingSetInfos.getKey(it));
      CharacterInfo *info = m_animationBindingSetInfos.getValue(it)->m_characterInfo;
      hkUlong projectName = info->m_projectName;
      hkbCharacterSetup *setup = info->m_characterSetup;
      hkbProjectData *projectData =
          (hkbProjectData *)hkCachedHashMap_getWithDefault_hkStringMap(&m_projectDatas, projectName & ~(hkUlong)1, 0);
      hkbProjectAssetManager_loadOrUnloadAnimationsInternal(this, hkBool(true), projectData, setup, bindingSet,
                    animationAssetsToLoad, annotationToEventIdMap, charactersToReactivate);
    }
  }
}
}   // namespace ns_hkbProjectAssetManager_loadAnimations_hkbProjectAssetManager

// @f4 0x141992160
namespace ns_hkbProjectAssetManager_loadAnimations_hkbProjectAssetManager_2 {
// Havok's one-byte boolean.
class hkBool {
public:
    hkBool(bool b) : m_bool((char)b) {}

    char m_bool;
};

template <class T>
class hkRefPtr {
public:
    operator T*() const { return m_pntr; }

    T* m_pntr;
};

template <class T>
class hkArrayBase;

struct hkContainerHeapAllocator;

template <class V, class A>
class hkStringMap;

class hkbProjectData;
class hkbCharacterSetup;
class hkbAnimationBindingSet;
class hkbProjectAssetManager;

class hkbCharacter {
public:
    hkbAnimationBindingSet* accessAnimationBindingSet();

    uint8_t pad00[0x78];
    hkRefPtr<hkbCharacterSetup> m_setup;               // 78
    hkRefPtr<void> m_behaviorGraph;                     // 80
    hkRefPtr<hkbProjectData> m_projectData;            // 88
};

class hkbProjectAssetManager {
public:
    void loadAnimations(hkbCharacter& character, const hkArrayBase<const char*>* animationAssetsToLoad,
                        const hkStringMap<int, hkContainerHeapAllocator>* annotationToEventIdMap,
                        const hkArrayBase<hkbCharacter*>* charactersToReactivate);

private:
    void loadOrUnloadAnimationsInternal(hkBool load, const hkbProjectData* projectData, const hkbCharacterSetup* setup,
                                        hkbAnimationBindingSet* bindingSet, const hkArrayBase<const char*>* animationAssetsToLoad,
                                        const hkStringMap<int, hkContainerHeapAllocator>* annotationToEventIdMap,
                                        const hkArrayBase<hkbCharacter*>* charactersToReactivate);
};

// Loads the given animations for a character.  src: PC_PDB_2019 0x141992160
void hkbProjectAssetManager::loadAnimations(hkbCharacter& character, const hkArrayBase<const char*>* animationAssetsToLoad,
                                            const hkStringMap<int, hkContainerHeapAllocator>* annotationToEventIdMap,
                                            const hkArrayBase<hkbCharacter*>* charactersToReactivate)
{
    loadOrUnloadAnimationsInternal(true, character.m_projectData, character.m_setup, character.accessAnimationBindingSet(),
                                   animationAssetsToLoad, annotationToEventIdMap, charactersToReactivate);
}
}   // namespace ns_hkbProjectAssetManager_loadAnimations_hkbProjectAssetManager_2

// @f4 0x1419921e0
namespace ns_hkbProjectAssetManager_unloadAnimations_char_hkArrayBase_char_hkArrayBase_hkbCharacter {
class hkbProjectData;
class hkbCharacter;
class hkbAnimationBindingSet;
class hkbRagdollInterface;
class hkbCharacterSetup {
public:
  char m_pad[0x38];
  hkbAnimationBindingSet *m_animationBindingSet;
};

struct StringMap {
  char m_pad[0x18];
};

extern "C" unsigned __int64 hkCachedHashMap_getWithDefault_hkStringMap(const StringMap *self, unsigned __int64 key, unsigned __int64 def);
extern "C" void hkbProjectAssetManager_loadOrUnloadAnimationsInternal(void *self, hkBool loadAssets, const hkbProjectData *projectData,
                              const hkbCharacterSetup *characterSetup,
                              hkbAnimationBindingSet *animationBindingSet,
                              const hkArrayBase<const char *> *animationAssetsToLoadOrUnload,
                              const void *annotationToEventIdMap,
                              const hkArrayBase<hkbCharacter *> *charactersToReactivate);

class hkbProjectAssetManager {
public:
  struct CharacterInfo {
    hkbCharacterSetup *m_characterSetup;
    hkbRagdollInterface *m_ragdollInterface;
    hkUlong m_projectName;
  };
  struct AnimationBindingSetInfo {
    hkArray<hkbCharacter *> m_characters;
    CharacterInfo *m_characterInfo;
  };

  void unloadAnimations(const char *characterName,
                        const hkArrayBase<const char *> *animationAssetsToUnload,
                        const hkArrayBase<hkbCharacter *> *charactersToReactivate);

  char m_pad[0x10];
  StringMap m_projectDatas;
  StringMap m_behaviorGraphs;
  StringMap m_characterInfos;
  hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *> m_animationBindingSetInfos;
};

// src: PC_PDB_2019 0x1419921e0
void hkbProjectAssetManager::unloadAnimations(
    const char *characterName, const hkArrayBase<const char *> *animationAssetsToUnload,
    const hkArrayBase<hkbCharacter *> *charactersToReactivate) {
  if (characterName) {
    CharacterInfo *info =
        (CharacterInfo *)hkCachedHashMap_getWithDefault_hkStringMap(&m_characterInfos, (unsigned __int64)characterName, 0);
    hkUlong projectName = info->m_projectName;
    hkbCharacterSetup *setup = info->m_characterSetup;
    hkbAnimationBindingSet *bindingSet = setup->m_animationBindingSet;
    hkbProjectData *projectData =
        (hkbProjectData *)hkCachedHashMap_getWithDefault_hkStringMap(&m_projectDatas, projectName & ~(hkUlong)1, 0);
    hkbProjectAssetManager_loadOrUnloadAnimationsInternal(this, hkBool(false), projectData, setup, bindingSet,
                  animationAssetsToUnload, 0, charactersToReactivate);
  } else {
    for (hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *>::Iterator it =
             m_animationBindingSetInfos.getIterator();
         m_animationBindingSetInfos.isValid(it); it = m_animationBindingSetInfos.getNext(it)) {
      hkbAnimationBindingSet *bindingSet =
          const_cast<hkbAnimationBindingSet *>(m_animationBindingSetInfos.getKey(it));
      CharacterInfo *info = m_animationBindingSetInfos.getValue(it)->m_characterInfo;
      hkUlong projectName = info->m_projectName;
      hkbCharacterSetup *setup = info->m_characterSetup;
      hkbProjectData *projectData =
          (hkbProjectData *)hkCachedHashMap_getWithDefault_hkStringMap(&m_projectDatas, projectName & ~(hkUlong)1, 0);
      hkbProjectAssetManager_loadOrUnloadAnimationsInternal(this, hkBool(false), projectData, setup, bindingSet,
                    animationAssetsToUnload, 0, charactersToReactivate);
    }
  }
}
}   // namespace ns_hkbProjectAssetManager_unloadAnimations_char_hkArrayBase_char_hkArrayBase_hkbCharacter

// @f4 0x141992360
namespace ns_hkbProjectAssetManager_unloadAnimations_hkbCharacter_hkArrayBase_char_hkArrayBase_hkbCharacter {
extern uint64_t hkbCharacter_accessAnimationBindingSet(uint64_t);
extern void hkbProjectAssetManager_loadOrUnloadAnimationsInternal(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbProjectAssetManager_unloadAnimations(uint64_t argument1,int64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;

  value1 = *(uint64_t *)(argument2 + 0x78);
  value2 = *(uint64_t *)(argument2 + 0x88);
  value3 = hkbCharacter_accessAnimationBindingSet((uint64_t)(argument2));
  hkbProjectAssetManager_loadOrUnloadAnimationsInternal((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(value2), (uint64_t)(value1), (uint64_t)(value3), (uint64_t)(argument3), (uint64_t)(0), (uint64_t)(argument4));
  return;
}
}   // namespace ns_hkbProjectAssetManager_unloadAnimations_hkbCharacter_hkArrayBase_char_hkArrayBase_hkbCharacter

// @f4 0x1419923e0
namespace ns_hkbProjectAssetManager_clearAssets {
class Dummy;
struct hkStringMapOperations {};
class hkbSymbolIdMap;
class hkbSymbolLinker;
class hkbCharacterSetup;
class hkbBehaviorGraph;

template <class Ops, class A> class hkCachedHashMap {
public:
  Dummy *getIterator() const;
  hkBool isValid(Dummy *it) const;
  hkUlong getValue(Dummy *it) const;
  Dummy *getNext(Dummy *it) const;
  bool valid(Dummy *it) const {
    hkBool result = isValid(it);
    return result;
  }
  hkUlong m_mapState[3];
};

class hkbScriptAssetLoader : public hkReferencedObject {
public:
  virtual void loadScripts();
  virtual void clear();
};
class hkbCharacter;
class hkbProjectAssetManager : public hkReferencedObject {
public:
  struct CharacterInfo {
    hkbCharacterSetup *m_characterSetup;
    void *m_ragdollInterface;
    hkStringPtr m_projectName;
    ~CharacterInfo();
    void operator delete(void *p, hk_size_t n) {
      hkMemoryRouter::getInstance().heap().blockFree(p, int(n));
    }
  };
  struct AnimationBindingSetInfo {
    hkArray<hkbCharacter *> m_characters;
    CharacterInfo *m_characterInfo;
    void operator delete(void *p, hk_size_t n) {
      hkMemoryRouter::getInstance().heap().blockFree(p, int(n));
    }
  };
  struct ProjectDependencies {
    hkArray<hkStringPtr> m_dependentFiles;
    void operator delete(void *p, hk_size_t n) {
      hkMemoryRouter::getInstance().heap().blockFree(p, int(n));
    }
  };
  void unloadAnimations(const char *, const hkArrayBase<const char *> *,
                        const hkArrayBase<hkbCharacter *> *);
  void clearAssets();
  typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> Map;
  Map m_projectDatas, m_behaviorGraphs, m_characterInfos;
  hkPointerMap<const void *, AnimationBindingSetInfo *>
      m_animationBindingSetInfos;
  void *m_behaviorAssetLoader, *m_physicsInterface;
  hkPointerMap<void *, int> m_animationAssetsToLoadCountMap;
  char m_managementMode;
  Map m_projectDependencies;
  hkbScriptAssetLoader *m_scriptLoader;
};
// src: PC_PDB_2019 0x1419923e0
void hkbProjectAssetManager::clearAssets() {
  if (!m_managementMode)
    unloadAnimations(0, 0, 0);
  for (Dummy *it = m_characterInfos.getIterator(); m_characterInfos.valid(it);
       it = m_characterInfos.getNext(it))
    delete reinterpret_cast<CharacterInfo *>(m_characterInfos.getValue(it));
  for (auto it = m_animationBindingSetInfos.getIterator();
       m_animationBindingSetInfos.isValid(it);
       it = m_animationBindingSetInfos.getNext(it))
    delete m_animationBindingSetInfos.getValue(it);
  for (Dummy *it = m_behaviorGraphs.getIterator(); m_behaviorGraphs.valid(it);
       it = m_behaviorGraphs.getNext(it))
    reinterpret_cast<hkReferencedObject *>(m_behaviorGraphs.getValue(it))
        ->removeReference();
  for (Dummy *it = m_projectDatas.getIterator(); m_projectDatas.valid(it);
       it = m_projectDatas.getNext(it))
    reinterpret_cast<hkReferencedObject *>(m_projectDatas.getValue(it))
        ->removeReference();
  for (Dummy *it = m_projectDependencies.getIterator();
       m_projectDependencies.valid(it); it = m_projectDependencies.getNext(it))
    delete reinterpret_cast<ProjectDependencies *>(
        m_projectDependencies.getValue(it));
  m_scriptLoader->clear();
}
}   // namespace ns_hkbProjectAssetManager_clearAssets

// @f4 0x141992970
namespace ns_hkbProjectAssetManager_setPhysicsInterface {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbPhysicsInterface : public hkReferencedObject
{
};

class hkbProjectAssetManager : public hkReferencedObject
{
public:
    void setPhysicsInterface(hkbPhysicsInterface* physicsInterface);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
};

// src: PC_PDB_2019 0x141992970
void hkbProjectAssetManager::setPhysicsInterface(hkbPhysicsInterface* physicsInterface)
{
    m_physicsInterface = physicsInterface;
}
}   // namespace ns_hkbProjectAssetManager_setPhysicsInterface

// @f4 0x141992a00
namespace ns_hkbProjectAssetManager_CharacterInfo_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

void hkStringPtr_ctor_char(void*, int);

void* hkbProjectAssetManager_CharacterInfo_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    return apArg1;
}
}   // namespace ns_hkbProjectAssetManager_CharacterInfo_ctor

// @f4 0x141992a30
namespace ns_hkbProjectAssetManager_init {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hkbProjectAssetManager;
struct Object2;
struct Object3;

struct hkbProjectAssetManager
{
    void init(void* assetLoader, void* physicsInterface, unsigned char assetManagementMode);
    uint8_t pad0[0x68];
    void* m68; // +0x68
    uint8_t pad70[0x18];
    unsigned char m88; // +0x88
    uint8_t pad89[0x1f];
    void* ma8; // +0xa8
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};


extern int hkMemoryRouter_s_memoryRouter;
void* hkbProjectAssetManager_setPhysicsInterface(void*, void*);
void* hkbScriptAssetLoader_ctor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x141992a30
void hkbProjectAssetManager::init(void* assetLoader, void* physicsInterface, unsigned char assetManagementMode)
{
    this->m88 = assetManagementMode;
    if (assetLoader != 0)
    {
        HkAddReference(assetLoader);
    }
    if (this->m68 != 0)
    {
        HkRemoveReference(this->m68);
    }
    this->m68 = assetLoader;
    hkbProjectAssetManager_setPhysicsInterface(this, physicsInterface);
    Object2* result2 = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result3 = result2->m58->vf1(0x30);
    void* value6;
    if (result3 != 0)
    {
        void* result4 = hkbScriptAssetLoader_ctor(result3);
        value6 = result4;
    }
    else
    {
        value6 = 0;
    }
    if (this->ma8 != 0 && (void*)this->ma8 != (void*)value6)
    {
        HkRemoveReference(this->ma8);
    }
    this->ma8 = value6;
}
}   // namespace ns_hkbProjectAssetManager_init

// @f4 0x141992ee0
#pragma push_macro("s_alloc")
namespace ns_hkbProjectAssetManager_unloadCharacterInstanceInternal {
#define s_alloc hkContainerHeapAllocator_s_alloc

extern hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() { return hkContainerTempAllocator_s_alloc; }
class PathBuf;
extern void hkStringBuf_ctor_char(PathBuf *self, const char *s) throw();
extern void hkStringBuf_append(PathBuf *self, const char *s, int len) throw();
class PathBuf {
public:
  PathBuf(const char *s) throw() { hkStringBuf_ctor_char(this, s); }
  ~PathBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
  }
  void append(const char *s) throw() { hkStringBuf_append(this, s, -1); }
  const char *cString() const { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

class hkbAnimationBindingSet;
class hkbAssetLoader;
class hkbCharacterStringData;
class hkbCharacter;

extern "C" unsigned __int64 hkCachedHashMap_getWithDefault_hkStringMap(const void *self, unsigned __int64 key, unsigned __int64 def);

struct hkbProjectStringData {
  char m_pad[0x50];
  hkStringPtr m_animationPath;
  char m_pad2[0x78 - 0x58];
  hkStringPtr m_rootPath;
};

struct hkbProjectData {
  char m_pad[0x20];
  hkbProjectStringData *m_stringData;
};

struct hkbCharacterData {
  char m_pad[0xb0];
  hkbCharacterStringData *m_stringData;
};

struct hkbCharacterSetup {
  char m_pad[0x38];
  hkbAnimationBindingSet *m_animationBindingSet;
  hkbCharacterData *m_data;
};

class hkbCharacter {
public:
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
  char m_pad2[0x90 - 0x80];
  hkbAnimationBindingSet *m_animationBindingSet;
};

class hkbBehaviorLoadingUtils {
public:
  static hkBool unloadAnimations(const hkbCharacterStringData *stringData, hkbAnimationBindingSet *abs,
                                 hkbAssetLoader &assetLoader, const char *animationPath,
                                 const hkArrayBase<const char *> *assetsToUnload,
                                 hkPointerMap<void *, int, hkContainerHeapAllocator> *animationAssetsToLoadCountMap,
                                 hkArray<hkBool, hkContainerHeapAllocator> *bindingIndicesUpdated) throw();
};

class hkbProjectAssetManager {
public:
  struct CharacterInfo {
    void *m_characterSetup;
    void *m_ragdollInterface;
    hkStringPtr m_projectName;
  };

  struct AnimationBindingSetInfo {
    hkArray<hkbCharacter *> m_characters;
    CharacterInfo *m_characterInfo;
    __forceinline void operator delete(void *p, hk_size_t) {
      hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(AnimationBindingSetInfo));
    }
  };

  void unloadCharacterInstanceInternal(hkbCharacter *characterInstance);

private:
  AnimationBindingSetInfo *getAnimationBindingSetInfo(hkbAnimationBindingSet *animationBindingSet) throw();

  char m_pad[0x10];
  char m_projectDatas[0x18];
  char m_behaviorGraphs[0x18];
  char m_characterInfos[0x18];
  hkPointerMap<const hkbAnimationBindingSet *, AnimationBindingSetInfo *> m_animationBindingSetInfos;
  hkbAssetLoader *m_behaviorAssetLoader;
  void *m_physicsInterface;
  hkPointerMap<void *, int, hkContainerHeapAllocator> m_animationAssetsToLoadCountMap;
  hkInt8 m_managementMode;
};

// src: PC_PDB_2019 0x141992ee0
void hkbProjectAssetManager::unloadCharacterInstanceInternal(hkbCharacter *characterInstance)
{
  hkbAnimationBindingSet *abs = characterInstance->m_animationBindingSet;
  if (!abs) {
    hkbCharacterSetup *s = characterInstance->m_setup;
    abs = s ? s->m_animationBindingSet : 0;
  }
  AnimationBindingSetInfo *info = getAnimationBindingSetInfo(abs);
  if (info && info->m_characters.getSize()) {
    const int n = info->m_characters.getSize();
    int i = 0;
    if (n > 0) {
      hkbCharacter *const *p = info->m_characters.begin();
      do {
        if (*p == characterInstance) {
          info->m_characters.removeAt(i);
          break;
        }
        i++;
        p++;
      } while (i < n);
    }
    if (info->m_characters.getSize() == 0) {
      hkbCharacterSetup *setup = characterInstance->m_setup;
      if (m_managementMode == 0) {
        hkbProjectData *projectData =
            (hkbProjectData *)hkCachedHashMap_getWithDefault_hkStringMap(m_projectDatas, (hkUlong)info->m_characterInfo->m_projectName.cString(), 0);
        hkbProjectStringData *stringData = projectData->m_stringData;
        PathBuf path(stringData->m_rootPath.cString());
        path.append(stringData->m_animationPath.cString());
        hkbBehaviorLoadingUtils::unloadAnimations(setup->m_data->m_stringData, abs, *m_behaviorAssetLoader,
                                                  path.cString(), 0, &m_animationAssetsToLoadCountMap, 0);
      }
      if (abs != setup->m_animationBindingSet) {
        m_animationBindingSetInfos.remove(abs);
        info->m_characters.clearAndDeallocate();
        AnimationBindingSetInfo::operator delete(info, sizeof(AnimationBindingSetInfo));
      }
    }
  }
}
}   // namespace ns_hkbProjectAssetManager_unloadCharacterInstanceInternal
#pragma pop_macro("s_alloc")
