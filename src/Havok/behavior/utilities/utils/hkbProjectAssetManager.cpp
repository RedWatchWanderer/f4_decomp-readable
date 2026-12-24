// Functions of Havok/behavior/utilities/utils/hkbProjectAssetManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x14198e600
namespace ns_hkbProjectAssetManager_ctor {
extern unsigned char hkbProjectAssetManager_vftable[];

struct hkStringMapOperations
{
};

extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void*, hkStringMapOperations);
extern "C" void hkbProjectAssetManager_init(void*, void*, void*, int);

struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0x17];
    unsigned char m28;
    uint8_t pad29[0x17];
    unsigned char m40;
    uint8_t pad41[0x17];
    void* m58;
    int m60;
    unsigned int m64;
    void* m68;
    void* m70;
    void* m78;
    int m80;
    unsigned int m84;
    uint8_t pad88[0x8];
    unsigned char m90;
    uint8_t pad91[0x17];
    void* ma8;
};

void* hkbProjectAssetManager_ctor(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    apArg1->m0 = hkbProjectAssetManager_vftable;
    apArg1->m8 = 0xffff0001;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&apArg1->m10, hkStringMapOperations());
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&apArg1->m28, hkStringMapOperations());
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&apArg1->m40, hkStringMapOperations());
    apArg1->m64 = 0xffffffff;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->m68)[0] = 0;
    (&apArg1->m70)[0] = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    apArg1->m84 = 0xffffffff;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&apArg1->m90, hkStringMapOperations());
    apArg1->ma8 = 0;
    hkbProjectAssetManager_init(apArg1, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace ns_hkbProjectAssetManager_ctor

// @f4 0x141991450
namespace ns_hkbProjectAssetManager_linkCharacter {
extern uint64_t hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbCharacterSetup_getCharacterPropertyIdMap(uint64_t);
extern void hkbBehaviorLinkingUtils_linkCharacterProperties(uint64_t, uint64_t);

void hkbProjectAssetManager_linkCharacter(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  uint64_t value1;
  uint64_t *value2;
  int64_t value3;

  value2 = (uint64_t *)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator((uint64_t)(argument1 + 0x40), (uint64_t)(argument2), (uint64_t)(0));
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
namespace ns_hkbProjectAssetManager_linkAll_hkbSymbolLinker {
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
}   // namespace ns_hkbProjectAssetManager_linkAll_hkbSymbolLinker

// @f4 0x141991730
namespace ns_hkbProjectAssetManager_linkAll_hkbWorld {
extern void hkbProjectAssetManager_linkAll_hkbSymbolLinker(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbProjectAssetManager_linkAll_hkbWorld(uint64_t argument1,int64_t argument2)
{
  hkbProjectAssetManager_linkAll_hkbSymbolLinker((uint64_t)(argument1), (uint64_t)(argument2 + 0x40), (uint64_t)(argument2 + 0x68), (uint64_t)(argument2 + 0x90), (uint64_t)(argument2 + 0xb8));
  return;
}
}   // namespace ns_hkbProjectAssetManager_linkAll_hkbWorld

// @f4 0x141991c20
namespace ns_hkbProjectAssetManager_createCharacter_2 {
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
}   // namespace ns_hkbProjectAssetManager_createCharacter_2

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

void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, void*, int);

void hkbProjectAssetManager_findBehavior(Object* apArg1, void* apArg2)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&apArg1->m28, apArg2, 0);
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
hkStrArr* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void* map, const char* key, hkStrArr* def);
void hkStringPtr_ctor_2(hkStringPtr* dst, const hkStringPtr* src);
void hkArrayUtil_reserveMore(void* alloc, void* arr, int elemSize);
void hkbProjectAssetManager_getDependentResources(char* self, const char* projectPath, hkStrArr* out)
{
  hkStringBuf path;
  hkStringBuf_ctor_char(&path, projectPath);
  hkStringBuf_pathNormalize(&path);
  hkStrArr* deps = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(self + 0x90, path.data, 0);
  if (deps) {
    for (int i = 0; i < deps->size; i++) {
      hkStringPtr* src = &deps->data[i];
      if (out->size == (out->capAndFlags & 0x3fffffff)) hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, out, 8);
      hkStringPtr* dst = out->data + out->size;
      if (dst) hkStringPtr_ctor_2(dst, src);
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
namespace ns_hkbProjectAssetManager_loadAnimations {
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

extern "C" unsigned __int64 hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(const StringMap *self, unsigned __int64 key, unsigned __int64 def);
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
        (CharacterInfo *)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&m_characterInfos, (unsigned __int64)characterName, 0);
    hkUlong projectName = info->m_projectName;
    hkbCharacterSetup *setup = info->m_characterSetup;
    hkbAnimationBindingSet *bindingSet = setup->m_animationBindingSet;
    hkbProjectData *projectData =
        (hkbProjectData *)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&m_projectDatas, projectName & ~(hkUlong)1, 0);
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
          (hkbProjectData *)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&m_projectDatas, projectName & ~(hkUlong)1, 0);
      hkbProjectAssetManager_loadOrUnloadAnimationsInternal(this, hkBool(true), projectData, setup, bindingSet,
                    animationAssetsToLoad, annotationToEventIdMap, charactersToReactivate);
    }
  }
}
}   // namespace ns_hkbProjectAssetManager_loadAnimations

// @f4 0x141992160
namespace ns_hkbProjectAssetManager_loadAnimations_2 {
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
}   // namespace ns_hkbProjectAssetManager_loadAnimations_2

// @f4 0x1419921e0
namespace ns_hkbProjectAssetManager_unloadAnimations {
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

extern "C" unsigned __int64 hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(const StringMap *self, unsigned __int64 key, unsigned __int64 def);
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
        (CharacterInfo *)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&m_characterInfos, (unsigned __int64)characterName, 0);
    hkUlong projectName = info->m_projectName;
    hkbCharacterSetup *setup = info->m_characterSetup;
    hkbAnimationBindingSet *bindingSet = setup->m_animationBindingSet;
    hkbProjectData *projectData =
        (hkbProjectData *)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&m_projectDatas, projectName & ~(hkUlong)1, 0);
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
          (hkbProjectData *)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&m_projectDatas, projectName & ~(hkUlong)1, 0);
      hkbProjectAssetManager_loadOrUnloadAnimationsInternal(this, hkBool(false), projectData, setup, bindingSet,
                    animationAssetsToUnload, 0, charactersToReactivate);
    }
  }
}
}   // namespace ns_hkbProjectAssetManager_unloadAnimations

// @f4 0x141992360
namespace ns_hkbProjectAssetManager_unloadAnimations_2 {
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
}   // namespace ns_hkbProjectAssetManager_unloadAnimations_2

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

extern "C" unsigned __int64 hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(const void *self, unsigned __int64 key, unsigned __int64 def);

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
            (hkbProjectData *)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(m_projectDatas, (hkUlong)info->m_characterInfo->m_projectName.cString(), 0);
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

// @f4 0x1419930e0
namespace ns_hkbProjectAssetManager_getAnimationBindingSetInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkMapBase_getWithDefault_uint64(void*, void*, int);

void hkbProjectAssetManager_getAnimationBindingSetInfo(Object* apArg1, void* apArg2)
{
    hkMapBase_getWithDefault_uint64(&apArg1->m58, apArg2, 0);
}
}   // namespace ns_hkbProjectAssetManager_getAnimationBindingSetInfo

// @f4 0x141993210
namespace ns_hkbProjectAssetManager_unlinkBehavior {
extern void hkbBehaviorLinkingUtils_unlinkBehavior(uint64_t);

void hkbProjectAssetManager_unlinkBehavior(uint64_t argument1,int64_t argument2)
{
  if ((argument2 == 0) || (*(char *)(argument2 + 0x1ab) == '\0')) {
    return;
  }
  hkbBehaviorLinkingUtils_unlinkBehavior((uint64_t)(argument2));
  return;
}
}   // namespace ns_hkbProjectAssetManager_unlinkBehavior

// @f4 0x141993230
namespace ns_hkMath_max2_int_int_hkbProjectAssetManager {
int hkMath_max2_int_int_hkbProjectAssetManager(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_max2_int_int_hkbProjectAssetManager

// @f4 0x141993240
namespace ns_hkPointerMap_LoadCast_hkbProjectAssetManager {
// src: PC_PDB_2019 0x141993240  static unsigned __int64 hkPointerMap<hkbAnimationBindingSet const*,hkbProjectAssetManager::AnimationBindingSetInfo*,hkContainerHeapAllocator>::StoreCast<hkbProjectAssetManager::AnimationBindingSetInfo*>(hkbProjectAssetManager::AnimationBindingSetInfo* t)
struct hkPointerMap_LoadCast_hkbProjectAssetManager
{
    hkPointerMap_LoadCast_hkbProjectAssetManager();
};

hkPointerMap_LoadCast_hkbProjectAssetManager::hkPointerMap_LoadCast_hkbProjectAssetManager()
{
}
}   // namespace ns_hkPointerMap_LoadCast_hkbProjectAssetManager

// @f4 0x141993250
namespace ns_hkPointerMap_LoadCast_hkbProjectAssetManager_2 {
// src: PC_PDB_2019 0x141993250  static hkbAnimationBindingSet const* hkPointerMap<hkbAnimationBindingSet const*,hkbProjectAssetManager::AnimationBindingSetInfo*,hkContainerHeapAllocator>::LoadCast<hkbAnimationBindingSet const*>(unsigned __int64 s)
struct hkPointerMap_LoadCast_hkbProjectAssetManager_2
{
    hkPointerMap_LoadCast_hkbProjectAssetManager_2();
};

hkPointerMap_LoadCast_hkbProjectAssetManager_2::hkPointerMap_LoadCast_hkbProjectAssetManager_2()
{
}
}   // namespace ns_hkPointerMap_LoadCast_hkbProjectAssetManager_2

// @f4 0x141993260
namespace ns_hkPointerMap_StoreCast_hkbProjectAssetManager {
// src: PC_PDB_2019 0x141993260  hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>::hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>()
struct hkPointerMap_StoreCast_hkbProjectAssetManager
{
    hkPointerMap_StoreCast_hkbProjectAssetManager();
};

hkPointerMap_StoreCast_hkbProjectAssetManager::hkPointerMap_StoreCast_hkbProjectAssetManager()
{
}
}   // namespace ns_hkPointerMap_StoreCast_hkbProjectAssetManager

// @f4 0x141993270
namespace ns_hkPointerMap_StoreCast_hkbProjectAssetManager_2 {
// src: PC_PDB_2019 0x141993270  static unsigned __int64 hkPointerMap<hkbAnimationBindingSet const*,hkbProjectAssetManager::AnimationBindingSetInfo*,hkContainerHeapAllocator>::StoreCast<hkbAnimationBindingSet const*>(hkbAnimationBindingSet const* t)
struct hkPointerMap_StoreCast_hkbProjectAssetManager_2
{
    hkPointerMap_StoreCast_hkbProjectAssetManager_2();
};

hkPointerMap_StoreCast_hkbProjectAssetManager_2::hkPointerMap_StoreCast_hkbProjectAssetManager_2()
{
}
}   // namespace ns_hkPointerMap_StoreCast_hkbProjectAssetManager_2

// @f4 0x141993280
namespace ns_hkEnum_hkbProjectAssetManager_AssetManagementMode_signed_char_ctor {
// src: PC_PDB_2019 0x141993280  hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>::hkEnum<hkbProjectAssetManager::AssetManagementMode,signed char>()
struct hkEnum_hkbProjectAssetManager_AssetManagementMode_signed_char_ctor
{
    hkEnum_hkbProjectAssetManager_AssetManagementMode_signed_char_ctor();
};

hkEnum_hkbProjectAssetManager_AssetManagementMode_signed_char_ctor::hkEnum_hkbProjectAssetManager_AssetManagementMode_signed_char_ctor()
{
}
}   // namespace ns_hkEnum_hkbProjectAssetManager_AssetManagementMode_signed_char_ctor

// @f4 0x141993290
namespace ns_hkPointerMap_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkPointerMap_ctor(Object* apArg1)
{
    apArg1->mc = 0xffffffff;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkPointerMap_ctor

// @f4 0x1419932b0
namespace ns_hkRefPtr_hkbAssetLoader_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_hkbAssetLoader_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_hkRefPtr_hkbAssetLoader_ctor

// @f4 0x1419932c0
namespace ns_hkRefPtr_hkbCharacterSetup_ctor {
// A reference-counted object: the reference count in the low 16 bits, the memory size and flags in the high 16 bits.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	uint16_t getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		long oldValue;
		long newValue;
		do {
			oldValue = m_memSizeAndRefCount;
			newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
		} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
	}

	union {
		mutable volatile long m_memSizeAndRefCount;  // 08
		struct {
			uint16_t m_referenceCount;   // 08
			uint16_t m_memSizeAndFlags;  // 0A
		};
	};
};

class hkbCharacterSetup : public hkReferencedObject
{
};

// A smart pointer holding one reference to a Havok object.
template <class T>
class hkRefPtr
{
public:
	hkRefPtr(T* e);

	T* m_pntr;  // 00
};

template <class T>
hkRefPtr<T>::hkRefPtr(T* e)
{
	if (e && e->getMemorySizeAndFlags() != 0) {
		e->addReference();
		m_pntr = e;
	} else {
		m_pntr = e;
	}
}

// src: PC_PDB_2019 0x1419932c0
template hkRefPtr<hkbCharacterSetup>::hkRefPtr(hkbCharacterSetup* e);
}   // namespace ns_hkRefPtr_hkbCharacterSetup_ctor

// @f4 0x141993310
namespace ns_hkRefPtr_hkbRagdollInterface_ctor {
// A reference-counted object: the reference count in the low 16 bits, the memory size and flags in the high 16 bits.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();

	uint16_t getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		long oldValue;
		long newValue;
		do {
			oldValue = m_memSizeAndRefCount;
			newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
		} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
	}

	union {
		mutable volatile long m_memSizeAndRefCount;  // 08
		struct {
			uint16_t m_referenceCount;   // 08
			uint16_t m_memSizeAndFlags;  // 0A
		};
	};
};

class hkbRagdollInterface : public hkReferencedObject
{
};

// A smart pointer holding one reference to a Havok object.
template <class T>
class hkRefPtr
{
public:
	hkRefPtr(T* e);

	T* m_pntr;  // 00
};

template <class T>
hkRefPtr<T>::hkRefPtr(T* e)
{
	if (e && e->getMemorySizeAndFlags() != 0) {
		e->addReference();
		m_pntr = e;
	} else {
		m_pntr = e;
	}
}

// src: PC_PDB_2019 0x141993310
template hkRefPtr<hkbRagdollInterface>::hkRefPtr(hkbRagdollInterface* e);
}   // namespace ns_hkRefPtr_hkbRagdollInterface_ctor

// @f4 0x141993360
namespace ns_hkRefPtr_hkbScriptAssetLoader_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_hkbScriptAssetLoader_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_hkRefPtr_hkbScriptAssetLoader_ctor

// @f4 0x141993370
namespace ns_hkStorageStringMap_ctor_CharacterInfo {
// src: PC_PDB_2019 0x141993370

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectAssetManager
{
public:
    struct ProjectDependencies
    {
    };
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStorageStringMap();
};

template<class T, class Alloc>
hkStorageStringMap<T, Alloc>::hkStorageStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStorageStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>;
}   // namespace ns_hkStorageStringMap_ctor_CharacterInfo

// @f4 0x141993390
namespace ns_hkStorageStringMap_ctor_ProjectDependencies {
class hkStringMapOperations
{
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* pThis, hkStringMapOperations operations);

void* hkStorageStringMap_ctor(void* pThis)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(pThis, hkStringMapOperations());
    return pThis;
}
}   // namespace ns_hkStorageStringMap_ctor_ProjectDependencies

// @f4 0x1419933b0
namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1419933b0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectData
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStorageStringMap();
};

template<class T, class Alloc>
hkStorageStringMap<T, Alloc>::hkStorageStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStorageStringMap<hkbProjectData *, hkContainerHeapAllocator>;
}   // namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_ctor

// @f4 0x1419933d0
namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_ctor {
// src: REASONED - the pack's template-constructor name is already bound to a sibling instantiation
// (Q6), so this default constructor is submitted under a stand-in class name. Semantically it is
// hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator>::hkStorageStringMap().

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectData
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

class hkStorageStringMapProjectData : public hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
{
public:
    hkStorageStringMapProjectData();
};

hkStorageStringMapProjectData::hkStorageStringMapProjectData()
    : hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>(hkStringMapOperations())
{
}
}   // namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_ctor

// @f4 0x1419933f0
namespace ns_hkStringMap_ctor_CharacterInfo {
// src: PC_PDB_2019 0x1419933f0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectAssetManager
{
public:
    struct ProjectDependencies
    {
    };
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_ctor_CharacterInfo

// @f4 0x141993410
namespace ns_hkStringMap_ctor_ProjectDependencies {
// src: PC_PDB_2019 0x141993410

struct hkStringMapOperations {
};

struct hkContainerHeapAllocator {
};

extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* p, hkStringMapOperations ops);

void* hkStringMap_ctor_hkbProjectAssetManager(void* p) {
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(p, hkStringMapOperations());
    return p;
}
}   // namespace ns_hkStringMap_ctor_ProjectDependencies

// @f4 0x141993430
namespace ns_hkStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141993430

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbProjectData
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkbProjectData *, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_ctor

// @f4 0x141993450
namespace ns_hkStringMap_hkbProjectData_hkContainerHeapAllocator_ctor {
class hkStringMapOperations
{
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* pThis, hkStringMapOperations operations);

void* hkStringMap_hkbProjectData_hkContainerHeapAllocator_ctor(void* pThis)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(pThis, hkStringMapOperations());
    return pThis;
}
}   // namespace ns_hkStringMap_hkbProjectData_hkContainerHeapAllocator_ctor

// @f4 0x1419934b0
namespace ns_hkPointerMap_dtor_hkbAnimationBindingSet {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkbAnimationBindingSet(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkbAnimationBindingSet

// @f4 0x1419934e0
namespace ns_hkRefPtr_hkbAssetLoader_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbAssetLoader_dtor

// @f4 0x141993540
namespace ns_hkRefPtr_hkbScriptAssetLoader_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbScriptAssetLoader_dtor

// @f4 0x1419935a0
namespace ns_hkStorageStringMap_dtor_CharacterInfo {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_clear_CharacterInfo(void*);

void hkStorageStringMap_dtor_CharacterInfo(void* apArg1)
{
    hkStorageStringMap_clear_CharacterInfo(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}
}   // namespace ns_hkStorageStringMap_dtor_CharacterInfo

// @f4 0x1419935c0
namespace ns_hkStorageStringMap_dtor_ProjectDependencies {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_clear_ProjectDependencies(void*);

void hkStorageStringMap_dtor_ProjectDependencies(void* apArg1)
{
    hkStorageStringMap_clear_ProjectDependencies(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}
}   // namespace ns_hkStorageStringMap_dtor_ProjectDependencies

// @f4 0x1419935e0
namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_dtor {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_clear(void*);

void hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_clear(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}
}   // namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_dtor

// @f4 0x141993600
namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_dtor {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_clear(void*);

void hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_clear(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}
}   // namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_dtor

// @f4 0x141993660
namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141993660)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_dtor

// @f4 0x141993770
namespace ns_hkbProjectAssetManager_ProjectDependencies_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }

class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkbProjectAssetManager
{
    struct ProjectDependencies
    {
        ~ProjectDependencies();

        hkStringPtr* m_data;
        int m_size;
        int m_capacityAndFlags;
    };
};

// src: PC_PDB_2019 0x141993770
hkbProjectAssetManager::ProjectDependencies::~ProjectDependencies()
{
    hkStringPtr* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkStringPtr();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(hkStringPtr));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkbProjectAssetManager_ProjectDependencies_dtor

// @f4 0x1419937f0
namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbProjectAssetManager_AnimationBindingSetInfo_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_operator_new

// @f4 0x141993820
namespace ns_hkbProjectAssetManager_CharacterInfo_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbProjectAssetManager_CharacterInfo_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace ns_hkbProjectAssetManager_CharacterInfo_operator_new

// @f4 0x141993850
namespace ns_hkbProjectAssetManager_ProjectDependencies_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkbProjectAssetManager_ProjectDependencies_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkbProjectAssetManager_ProjectDependencies_operator_new

// @f4 0x141993880
namespace ns_hkbCharacter_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbCharacter_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbCharacter_operator_new

// @f4 0x1419938b0
namespace ns_hkbScriptAssetLoader_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbScriptAssetLoader_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbScriptAssetLoader_operator_new

// @f4 0x1419938e0
namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkbProjectAssetManager_AnimationBindingSetInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_operator_delete

// @f4 0x141993920
namespace ns_hkbProjectAssetManager_CharacterInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkbProjectAssetManager_CharacterInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkbProjectAssetManager_CharacterInfo_operator_delete

// @f4 0x141993960
namespace ns_hkbProjectAssetManager_ProjectDependencies_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkbProjectAssetManager_ProjectDependencies_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkbProjectAssetManager_ProjectDependencies_operator_delete

// @f4 0x1419939a0
namespace ns_hkbProjectAssetManager_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbProjectAssetManager_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbProjectAssetManager_operator_delete

// @f4 0x141993a00
namespace ns_hkRefPtr_hkbAssetLoader_operator_assign {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141993a00
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbAssetLoader_operator_assign

// @f4 0x141993a90
namespace ns_hkRefPtr_hkbScriptAssetLoader_operator_assign {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141993a90
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbScriptAssetLoader_operator_assign

// @f4 0x141993b70
namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkbProjectAssetManager_AnimationBindingSetInfo_scalar_deleting_dtor

// @f4 0x141993bf0
namespace ns_hkbProjectAssetManager_CharacterInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbProjectAssetManager_CharacterInfo_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkbProjectAssetManager_CharacterInfo_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkbProjectAssetManager_CharacterInfo_scalar_deleting_dtor

// @f4 0x141993c40
namespace ns_hkbProjectAssetManager_ProjectDependencies_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbProjectAssetManager_ProjectDependencies_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkbProjectAssetManager_ProjectDependencies_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkbProjectAssetManager_ProjectDependencies_scalar_deleting_dtor

// @f4 0x141993c90
namespace ns_hkbProjectAssetManager_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbProjectAssetManager_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbProjectAssetManager_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbProjectAssetManager_scalar_deleting_dtor

// @f4 0x141993d70
namespace ns_hkStorageStringMap_clear_CharacterInfo {
// src: PC_PDB_2019 0x1417f0620
// hkStorageStringMap<int,hkContainerHeapAllocator>::clear
// Original source: Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp

class Dummy;
namespace hkbProjectAssetManager { class CharacterInfo; }

struct hkStringMapOperations
{
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
	Dummy* getIterator() const;
	hkBool isValid(Dummy* apDummy) const;
	hk_size_t getKey(Dummy* apDummy) const;
	Dummy* getNext(Dummy* apDummy) const;
	void clear();
};

template <class KEY, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
};

template <class KEY, class ALLOC>
class hkStorageStringMap : public hkStringMap<KEY, ALLOC>
{
public:
	void clear();
};

namespace hkString
{
	void strFree(char* apString, hkMemoryAllocator& arAllocator);
}

template <>
void hkStorageStringMap<hkbProjectAssetManager::CharacterInfo*,hkContainerHeapAllocator>::clear()
{
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& rThis = *this;
	Dummy* pKey = rThis.getIterator();

	for (;;)
	{
		hkBool bValid = rThis.isValid(pKey);
		if (!static_cast<bool>(bValid))
			break;

		hkString::strFree(reinterpret_cast<char*>(rThis.getKey(pKey)), hkContainerHeapAllocator::s_alloc);
		pKey = rThis.getNext(pKey);
	}

	rThis.clear();
}
}   // namespace ns_hkStorageStringMap_clear_CharacterInfo

// @f4 0x141993e00
namespace ns_hkStorageStringMap_clear_ProjectDependencies {
// src: PC_PDB_2019 0x141993e00

class hkBool {
public:
    bool m_value;
    hkBool(bool value) : m_value(value) {}
};

class Dummy {};
class hkMemoryAllocator {};
struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename OPS, typename ALLOC>
struct hkCachedHashMap {
    Dummy* getIterator() const;
    hkBool isValid(Dummy* it) const;
    unsigned __int64 getKey(Dummy* it) const;
    Dummy* getNext(Dummy* it) const;
    void clear();
};

namespace hkString {
    void strFree(char* str, hkMemoryAllocator& alloc);
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

extern "C" void hkStorageStringMap_clear_ProjectDependencies(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map)
{
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* const table = map;
    Dummy* it = table->getIterator();
    while (true) {
        hkBool valid = table->isValid(it);
        if (!valid.m_value)
            break;
        hkString::strFree((char*)table->getKey(it), hkContainerHeapAllocator_s_alloc);
        it = table->getNext(it);
    }
    table->clear();
}
}   // namespace ns_hkStorageStringMap_clear_ProjectDependencies

// @f4 0x141993e90
namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_clear {
// src: PC_PDB_2019 0x1417f0620
// hkStorageStringMap<int,hkContainerHeapAllocator>::clear
// Original source: Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp

class Dummy;
class hkbBehaviorGraph;

struct hkStringMapOperations
{
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
	Dummy* getIterator() const;
	hkBool isValid(Dummy* apDummy) const;
	hk_size_t getKey(Dummy* apDummy) const;
	Dummy* getNext(Dummy* apDummy) const;
	void clear();
};

template <class KEY, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
};

template <class KEY, class ALLOC>
class hkStorageStringMap : public hkStringMap<KEY, ALLOC>
{
public:
	void clear();
};

namespace hkString
{
	void strFree(char* apString, hkMemoryAllocator& arAllocator);
}

template <>
void hkStorageStringMap<hkbBehaviorGraph*,hkContainerHeapAllocator>::clear()
{
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& rThis = *this;
	Dummy* pKey = rThis.getIterator();

	for (;;)
	{
		hkBool bValid = rThis.isValid(pKey);
		if (!static_cast<bool>(bValid))
			break;

		hkString::strFree(reinterpret_cast<char*>(rThis.getKey(pKey)), hkContainerHeapAllocator::s_alloc);
		pKey = rThis.getNext(pKey);
	}

	rThis.clear();
}
}   // namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_clear

// @f4 0x141993f20
namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_clear {
struct hkbProjectData;
struct hkContainerHeapAllocator;
struct hkMemoryAllocator;
struct Dummy;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkBool
{
    uint8_t value;
};

struct hkCachedHashMapBase
{
};

struct hkStorageStringMapBase
{
    uint8_t pad0[0x10];
};

void hkString_strFree_hkMemoryAllocator(char* str, hkMemoryAllocator& allocator);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_clear(hkCachedHashMapBase* map);
Dummy* hkCachedHashMap_getIterator_hkContainerHeapAllocator(const hkCachedHashMapBase* map);
char* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(const hkCachedHashMapBase* map, Dummy* iter);
Dummy* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(const hkCachedHashMapBase* map, Dummy* iter);
hkBool hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(const hkCachedHashMapBase* map, hkBool* result, Dummy* iter);

template <typename T, typename Allocator>
struct hkStorageStringMap : hkStorageStringMapBase
{
    void clear();
};

// src: PC_PDB_2019 0x141993f20
void hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator>::clear()
{
    hkCachedHashMapBase* map = (hkCachedHashMapBase*)this;
    Dummy* iter = hkCachedHashMap_getIterator_hkContainerHeapAllocator(map);
    {
        hkBool valid;
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(map, &valid, iter);
        while (valid.value != 0)
        {
            char* key = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(map, iter);
            hkString_strFree_hkMemoryAllocator(key, hkContainerHeapAllocator_s_alloc);
            iter = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(map, iter);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(map, &valid, iter);
        }
    }
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_clear(map);
}
}   // namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_clear

// @f4 0x141994220
namespace ns_hkStorageStringMap_insert_CharacterInfo {
extern uint32_t hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x1417c8ad0
class Dummy;

// src: PC_PDB_2019 0x141654ea0
class hkMemoryAllocator;

// src: PC_PDB_2019 hkBool
class hkBool {
public:
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkStringMapOperations {
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkContainerHeapAllocator;

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    struct Elem;

    // src: PC_PDB_2019 0x1417c8ee0
    void insert(unsigned __int64 key, unsigned __int64 val);
    // src: PC_PDB_2019 0x1417c8ad0
    Dummy* findKey(unsigned __int64 key) const;
    // src: PC_PDB_2019 0x1417c8d60
    unsigned __int64 getKey(Dummy* it) const;
    // src: PC_PDB_2019 0x1417c90b0
    hkBool isValid(Dummy* it) const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> StringHashMap;

// src: PC_PDB_2019 0x141654ea0
namespace hkString {
char* strDup(const char* src, hkMemoryAllocator& alloc);
}

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(StringHashMap* map, Dummy* it, unsigned __int64 val);

struct Type;

// A string-keyed map: thin typed wrappers over the shared hash map.
struct StringMap {
    Dummy* findKey(const char* key) const { return map.findKey((unsigned __int64)key); }
    hkBool isValid(Dummy* it) const { return map.isValid(it); }
    const char* getKey(Dummy* it) const { return (const char*)map.getKey(it); }
    void setValue(Dummy* it, Type* val) { hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&map, it, (unsigned __int64)val); }
    void insert(const char* key, Type* val) { map.insert((unsigned __int64)key, (unsigned __int64)val); }

    StringHashMap map;
};

// A string map that owns copies of its keys.
struct StorageStringMap : StringMap {
};

// Sets the value stored under key, copying the key when it is new, and returns the stored key.
const char* hkStorageStringMap_insert_hkbProjectAssetManager(StorageStringMap* self, const char* key, Type* val)
{
    Dummy* it = self->findKey(key);
    if (!self->isValid(it))
    {
        key = hkString::strDup(key, *(hkMemoryAllocator*)reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc));
        self->insert(key, val);
    }
    else
    {
        key = self->getKey(it);
        self->setValue(it, val);
    }
    return key;
}
}   // namespace ns_hkStorageStringMap_insert_CharacterInfo

// @f4 0x1419942c0
namespace ns_hkStorageStringMap_insert_ProjectDependencies {
struct hkContainerHeapAllocator;
struct hkStringMapOperations;
struct hkBool { uint8_t value; };
struct Dummy;

struct hkbProjectAssetManager_9942c0
{
    struct ProjectDependencies;
};

struct hkbProjectAssetManager_9942c0::ProjectDependencies
{
    uint8_t pad0[0x10];
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator
{
    Dummy* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(const char* key) const;
    hkBool hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(Dummy* entry) const;
    const char* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(Dummy* entry) const;
    void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint64_t hash, hkbProjectAssetManager_9942c0::ProjectDependencies* value);
};

char* hkString_strDup_hkMemoryAllocator(const char* str, hkContainerHeapAllocator& allocator);

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map,
    Dummy* entry, hkbProjectAssetManager_9942c0::ProjectDependencies* value);

template <typename T, typename A>
struct hkStorageStringMap
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator m_map;

    const char* insert(const char* key, hkbProjectAssetManager_9942c0::ProjectDependencies* val);
};

// src: PC_PDB_2019 0x1419942c0
template <typename T, typename A>
const char* hkStorageStringMap<T, A>::insert(const char* key, hkbProjectAssetManager_9942c0::ProjectDependencies* val)
{
    Dummy* entry = m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(key);
    hkBool valid = m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(entry);
    const char* result;
    if (valid.value == 0)
    {
        result = hkString_strDup_hkMemoryAllocator(key, hkContainerHeapAllocator_s_alloc);
        m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((uint64_t)result, val);
    }
    else
    {
        result = m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(entry);
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&m_map, entry, val);
    }
    return result;
}

template const char* hkStorageStringMap<hkbProjectAssetManager_9942c0::ProjectDependencies*, hkContainerHeapAllocator>::insert(const char*, hkbProjectAssetManager_9942c0::ProjectDependencies*);
}   // namespace ns_hkStorageStringMap_insert_ProjectDependencies

// @f4 0x141994360
namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_insert {
typedef size_t hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

namespace hkString
{
    char* strDup(const char* src, hkMemoryAllocator& a);
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

struct hkStringMapOperations;

class Dummy;

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
    // hkCachedHashMap::setValue (not named in the symbol map)
    void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(Iterator it, hkUlong val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename V, typename Allocator>
class hkStorageStringMap
{
public:
    // Inserts or updates key; new keys are duplicated into the map. Returns the stored key.
    // src: PC_PDB_2019 0x141994360
    const char* insert(const char* key, V val)
    {
        typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator it = m_map.findKey(hkUlong(key));
        const hkBool valid = m_map.isValid(it);
        if (!valid)
        {
            char* k = hkString::strDup(key, hkContainerHeapAllocator::hkContainerHeapAllocator_s_alloc);
            m_map.insert(hkUlong(k), hkUlong(val));
            return k;
        }
        const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
        m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(it, hkUlong(val));
        return k;
    }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorGraph;
class hkbProjectData;

template const char* hkStorageStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator>::insert(const char* key, hkbBehaviorGraph* val);
}   // namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_insert

// @f4 0x141994400
namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_insert {
typedef size_t hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

namespace hkString
{
    char* strDup(const char* src, hkMemoryAllocator& a);
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

struct hkStringMapOperations;

class Dummy;

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
    // hkCachedHashMap::setValue (not named in the symbol map)
    void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(Iterator it, hkUlong val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename V, typename Allocator>
class hkStorageStringMap
{
public:
    // Inserts or updates key; new keys are duplicated into the map. Returns the stored key.
    // src: PC_PDB_2019 0x141994400
    const char* insert(const char* key, V val)
    {
        typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator it = m_map.findKey(hkUlong(key));
        const hkBool valid = m_map.isValid(it);
        if (!valid)
        {
            char* k = hkString::strDup(key, hkContainerHeapAllocator::hkContainerHeapAllocator_s_alloc);
            m_map.insert(hkUlong(k), hkUlong(val));
            return k;
        }
        const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
        m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(it, hkUlong(val));
        return k;
    }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorGraph;
class hkbProjectData;

template const char* hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator>::insert(const char* key, hkbProjectData* val);
}   // namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_insert

// @f4 0x1419944f0
namespace ns_hkStringMap_isValid_CharacterInfo {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_isValid_CharacterInfo(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_isValid_CharacterInfo

// @f4 0x141994510
namespace ns_hkStringMap_isValid_ProjectDependencies {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_isValid_ProjectDependencies(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_isValid_ProjectDependencies

// @f4 0x141994530
namespace ns_hkStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_isValid {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_isValid

// @f4 0x141994550
namespace ns_hkStringMap_hkbProjectData_hkContainerHeapAllocator_isValid {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkbProjectData_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_hkbProjectData_hkContainerHeapAllocator_isValid

// @f4 0x141994570
namespace ns_hkPointerMap_remove_hkbAnimationBindingSet {
void hkMapBase_remove_uint64_hkMapOperations(void*, void*);

void* hkPointerMap_remove_hkbAnimationBindingSet(void* apArg1, void* apArg2)
{
    hkMapBase_remove_uint64_hkMapOperations(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkPointerMap_remove_hkbAnimationBindingSet

// @f4 0x141994590
namespace ns_hkRefPtr_hkbCharacterSetup_setAndDontIncrementRefCount_hkbProjectAssetManager {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141994590
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbCharacterSetup_setAndDontIncrementRefCount_hkbProjectAssetManager

// @f4 0x141994600
namespace ns_hkRefPtr_hkbRagdollInterface_setAndDontIncrementRefCount {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141994600
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbRagdollInterface_setAndDontIncrementRefCount

// @f4 0x141994670
namespace ns_hkRefPtr_hkbScriptAssetLoader_setAndDontIncrementRefCount {
// src: PC_PDB_2019 0x141994670

class hkbScriptAssetLoader
{
public:
    virtual ~hkbScriptAssetLoader();
    virtual void addReference();
    virtual void removeReference();
    virtual void deleteThis();

    unsigned short m_referenceCount;    // 0x08: low half of the packed word
    unsigned short m_memSizeAndFlags;   // 0x0a: memory size and flags, beside the count
    char m_pad0[4];                     // 0x0c
    bool m_precompileScripts;           // 0x10
    char m_pad1[7];                     // 0x11
    void* m_scriptEntries;              // 0x18
};

template <typename T>
class hkRefPtr
{
public:
    void setAndDontIncrementRefCount(T* e);

private:
    T* m_pntr;
};

template <typename T>
void hkRefPtr<T>::setAndDontIncrementRefCount(T* e)
{
    T* owned = m_pntr;

    // Only heap objects (the ones that carry memory size and flags) give up a reference.
    if (owned != nullptr && owned != e && owned->m_memSizeAndFlags != 0)
    {
        unsigned int* packed = (unsigned int*)&owned->m_referenceCount;
        unsigned int old;
        unsigned int desired;
        do
        {
            old = *packed;
            desired = (old & 0xffff0000u) | ((old - 1) & 0xffffu);
        } while (_InterlockedCompareExchange((long*)packed, (long)desired, (long)old) != (long)old);

        if ((unsigned short)desired == 0)
            owned->deleteThis();
    }
    m_pntr = e;
}

template class hkRefPtr<hkbScriptAssetLoader>;
}   // namespace ns_hkRefPtr_hkbScriptAssetLoader_setAndDontIncrementRefCount
