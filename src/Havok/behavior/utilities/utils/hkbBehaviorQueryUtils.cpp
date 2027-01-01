// Functions of Havok/behavior/utilities/utils/hkbBehaviorQueryUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include <windows.h>
#include <stdint.h>
#include <cstdint>
#include "shared/HashSlot.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkCachedHashMap.h"
#include "types/hkbBehaviorQueryUtils.h"
#include "types/hkbAnimationBindingWithTriggers.h"
#include "enums/hkbNodeType.h"

// @f4 0x141a7f5f0  Havok/behavior/utilities/utils/hkbBehaviorQueryUtils.cpp:56
namespace ns_hkbBehaviorQueryUtils_getLoadedAnimations {
class hkaAnimationBinding;
class hkbAnimationBindingWithTriggers:public hkReferencedObject {public:hkRefPtr<hkaAnimationBinding> m_binding;};
class hkbAssetBundle;
class hkbAnimationBindingSet:public hkReferencedObject {public:
 hkArray<hkbAnimationBindingWithTriggers*,hkContainerHeapAllocator> m_bindings;
 hkArray<hkRefPtr<hkbAssetBundle>,hkContainerHeapAllocator> m_assetBundles;
};
class hkbBehaviorQueryUtils {public:static int getLoadedAnimations(hkbAnimationBindingSet const*,hkArray<hkbAnimationBindingWithTriggers const*,hkContainerHeapAllocator>&);};
// src: PC_PDB_2019 0x141a7f5f0
int hkbBehaviorQueryUtils::getLoadedAnimations(hkbAnimationBindingSet const* abs,hkArray<hkbAnimationBindingWithTriggers const*,hkContainerHeapAllocator>& loadedAnimationsOut){
 int i=0;
 loadedAnimationsOut.clear();
 if(abs){
  loadedAnimationsOut.reserveExactly(abs->m_bindings.getSize());
  for(;i<abs->m_bindings.getSize();++i){
   hkbAnimationBindingWithTriggers const* const* bindings=abs->m_bindings.begin();
   if(bindings[i]->m_binding)loadedAnimationsOut.pushBack(bindings[i]);
  }

 }
 return loadedAnimationsOut.getSize();
}
}   // namespace ns_hkbBehaviorQueryUtils_getLoadedAnimations

// @f4 0x141a7f6e0  Havok/behavior/utilities/utils/hkbBehaviorQueryUtils.cpp:77
namespace ns_hkbBehaviorQueryUtils_getLoadedBundles {
struct hkArray_hkbAssetBundle_ptr;
struct hkbAnimationBindingSet;

struct hkArray_hkbAssetBundle_ptr
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbAnimationBindingSet
{
    uint8_t pad0[0x20];
    void* m_assetBundles_m_data;
    int m_assetBundles_m_size;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserve(void*, void*, hkArray_hkbAssetBundle_ptr*, int, int);
void* hkArrayUtil_reserveMore(void*, void*, int);

int hkbBehaviorQueryUtils_getLoadedBundles(const hkbAnimationBindingSet* apArg1, hkArray_hkbAssetBundle_ptr* loadedBundlesOut)
{
    __int64 tmp;
    int result = 0;
    loadedBundlesOut->m_size = 0;
    if (apArg1 != 0)
    {
        if (((int)(loadedBundlesOut->m_capacityAndFlags & 0x3fffffff)) < apArg1->m_assetBundles_m_size)
        {
            hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, loadedBundlesOut, apArg1->m_assetBundles_m_size, 8);
        }
        if (apArg1->m_assetBundles_m_size > 0)
        {
            int cur = 0;
            __int64 cur2 = 0;
            do
            {
                void* value = (*(void**)((uint8_t*)apArg1->m_assetBundles_m_data + cur2));
                if (value != 0)
                {
                    if (loadedBundlesOut->m_size == (loadedBundlesOut->m_capacityAndFlags & 0x3fffffff))
                    {
                        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, loadedBundlesOut, 8);
                    }
                    ((void**)loadedBundlesOut->m_data)[(__int64)loadedBundlesOut->m_size] = value;
                    ++loadedBundlesOut->m_size;
                }
                cur = cur + 1;
                cur2 = cur2 + 8;
            } while ((cur) < apArg1->m_assetBundles_m_size);
            result = loadedBundlesOut->m_size;
        }
        else
        {
            result = loadedBundlesOut->m_size;
        }
    }
    else
    {
        result = 0;
    }
    return result;
}
}   // namespace ns_hkbBehaviorQueryUtils_getLoadedBundles

// @f4 0x141a7f7c0  Havok/behavior/utilities/utils/hkbBehaviorQueryUtils.cpp:98
namespace ns_hkbBehaviorQueryUtils_getReferencedAssetsToLoad {
struct NodeBehaviorPair {
    void* volatile m_nodeTemplate;
    void* m_behavior;
    NodeBehaviorPair(const NodeBehaviorPair& rhs_) : m_behavior(rhs_.m_behavior) {  }
    NodeBehaviorPair() {}
};

struct hkArray_hkbUtils_NodeBehaviorPair_hkContainerTempAllocator {
    NodeBehaviorPair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Node {
    uint8_t pad0[0x43];
    uint8_t m43;
    uint8_t pad44[0x43];
    uint64_t m88;
    uint64_t m90;
};

struct hkbBehaviorGraph {
    uint8_t pad0[0xc0];
    void* m_rootGenerator;
};

struct hkArray_char_ptr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct StringMapOperations {};

struct CachedHashMap {
    uint8_t m_data[0x20];
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern unsigned char hkContainerTempAllocator_s_alloc[];

void hkbUtils_collectNodesLeafFirst(void*, void*, int, void*);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void*, StringMapOperations);
void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(void*, void*);
__declspec(noalias) void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*, void*);
__declspec(noalias) void hkArrayUtil_reserveMore(void*, hkArray_char_ptr*, int);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, void*, void*);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);

int hkbBehaviorQueryUtils_getReferencedAssetsToLoad(hkbBehaviorGraph* behavior, hkArray_char_ptr* out)
{
    int ret_p2;
    out->m_size = 0;
    if (behavior) {
      hkArray_hkbUtils_NodeBehaviorPair_hkContainerTempAllocator nodeInfos;
      nodeInfos.m_data = 0;
      nodeInfos.m_size = 0;
      (&nodeInfos.m_capacityAndFlags)[0] = 0x80000000;
      hkbUtils_collectNodesLeafFirst(behavior->m_rootGenerator, behavior, 0, &nodeInfos);

    CachedHashMap assetLoadedMap;

    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&assetLoadedMap, StringMapOperations());

        int i = 0;
        if (i < nodeInfos.m_size)
        {
            do
            {
                Node* node = (Node*)nodeInfos.m_data[i].m_nodeTemplate;
                if ((*(decltype(node->m43)*)((char*)node + 0x43)) == 4) {
                    uint64_t name = node->m88 & 0xfffffffffffffffe;
                    if (name != 0) {
                          unsigned char valid;
                          void* d = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(&assetLoadedMap, (void *)(name));

                          hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(&assetLoadedMap, &valid, d);
                          if (valid == 0) {
                              int64_t name2 = (&node->m88)[0] & 0xfffffffffffffffe;
                              if ((&out->m_size)[0] == (out->m_capacityAndFlags & 0x3fffffff)) {
                                  hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, out, 8);
                              }
                              ((uint64_t*)out->m_data)[(&out->m_size)[0]] = name2;
                              out->m_size++;
                              hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&assetLoadedMap, (void *)((&node->m88)[0] & 0xfffffffffffffffe), (void*)1);
                          }
                      } else {
                          uint64_t name = node->m90 & 0xfffffffffffffffe;
                        void* d = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(&assetLoadedMap, (void *)(name));
                        unsigned char valid;
                        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(&assetLoadedMap, &valid, d);
                        if (valid == 0) {
                            {
                                uint64_t name2 = node->m90 & 0xfffffffffffffffe;
                            if (out->m_size == (out->m_capacityAndFlags & 0x3fffffff)) {
                                hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, out, 8);
                            }
                            ((uint64_t*)out->m_data)[(&out->m_size)[0]] = name2;
                        }
                    (&out->m_size)[0]++;
                            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&assetLoadedMap, (void *)(node->m90 & 0xfffffffffffffffe), (void*)1);
                        }
                    }
                }
                i++;
            } while (i < (&nodeInfos.m_size)[0]);
    }
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&assetLoadedMap);
    nodeInfos.m_size = 0;
    if (nodeInfos.m_capacityAndFlags >= 0) {
        auto t4 = nodeInfos.m_capacityAndFlags;
        reinterpret_cast<hkMemoryAllocator*>(hkContainerTempAllocator_s_alloc)->bufFree(nodeInfos.m_data, (t4 & 0x3fffffff) * 16);
    }
    auto t1 = out->m_size;
      { ret_p2 = (uint32_t)(t1); goto exit_p2;
}
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_hkbBehaviorQueryUtils_getReferencedAssetsToLoad

// @f4 0x141a7f9e0  Havok/behavior/utilities/utils/hkbBehaviorQueryUtils.cpp:140
namespace ns_hkbBehaviorQueryUtils_getReferencedAnimations {
struct hkArray_char_ptr;
struct hkbBehaviorGraph;
struct Object3;
struct NodeBehaviorPair;
struct hkMemoryAllocator;
struct hkArray_hkbUtils_NodeBehaviorPair_hkContainerTempAllocator;

struct hkArray_char_ptr
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbBehaviorGraph
{
    uint8_t pad0[0xc0];
    void* m_rootGenerator;
};

struct Object3
{
    uint8_t pad0[0x43];
    unsigned char m43;
    uint8_t pad44[0x4c];
    void* m90;
};

struct NodeBehaviorPair
{
    void* m_nodeTemplate;
    void* m_behavior;
};

struct hkArray_hkbUtils_NodeBehaviorPair_hkContainerTempAllocator
{
    NodeBehaviorPair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void*, hkStringMapOperations);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(void*, unsigned __int64);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, unsigned __int64, unsigned __int64);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, unsigned char*, void*);
void hkbUtils_collectNodesLeafFirst(void*, void*, int, void*);

int hkbBehaviorQueryUtils_getReferencedAnimations(hkbBehaviorGraph* behavior, hkArray_char_ptr* referencedAnimationsOut)
{
    hkArray_hkbUtils_NodeBehaviorPair_hkContainerTempAllocator nodeInfos;
    unsigned char animationNameMap[32];
    unsigned char isValidResult;
    Object3* node;
    unsigned __int64 animationName;
    int i;
    int cap;

    referencedAnimationsOut->m_size = 0;
    if (behavior != 0)
    {
        nodeInfos.m_data = 0;
        nodeInfos.m_size = 0;
        nodeInfos.m_capacityAndFlags = (int)0x80000000;
        hkbUtils_collectNodesLeafFirst(behavior->m_rootGenerator, behavior, 0, &nodeInfos);

        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(animationNameMap, hkStringMapOperations());

        for (i = 0; i < nodeInfos.m_size; i++)
        {
            node = (Object3*)nodeInfos.m_data[i].m_nodeTemplate;
            if (node->m43 == 4)
            {
                void* found = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(animationNameMap, ((unsigned __int64)node->m90) & 0xfffffffffffffffe);
                hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(animationNameMap, &isValidResult, found);
                if (isValidResult == 0)
                {
                    cap = referencedAnimationsOut->m_capacityAndFlags & 0x3fffffff;
                    animationName = ((unsigned __int64)node->m90) & 0xfffffffffffffffe;
                    if (referencedAnimationsOut->m_size == cap)
                    {
                        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, referencedAnimationsOut, 8);
                    }
                    ((void**)referencedAnimationsOut->m_data)[referencedAnimationsOut->m_size] = (void*)animationName;
                    referencedAnimationsOut->m_size = referencedAnimationsOut->m_size + 1;
                    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(animationNameMap, ((unsigned __int64)node->m90) & 0xfffffffffffffffe, (unsigned __int64)1);
                }
            }
        }

        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(animationNameMap);
        cap = nodeInfos.m_capacityAndFlags;
        nodeInfos.m_size = 0;
        if (cap >= 0)
        {
            ((hkMemoryAllocator*)hkContainerTempAllocator_s_alloc)->bufFree(nodeInfos.m_data, (cap & 0x3fffffff) * 0x10);
        }
    }
    return referencedAnimationsOut->m_size;
}
}   // namespace ns_hkbBehaviorQueryUtils_getReferencedAnimations

// @f4 0x141a7ffb0  Havok/behavior/utilities/utils/hkbBehaviorQueryUtils.cpp:224
// hkbBehaviorQueryUtils::isNodeActive
// src: PC_PDB_2019 0x141a7ffb0

class hkbNode {
public:
    char pad00[0x38];    // 00
    hkStringPtr m_name;  // 38
};

struct hkbNodeInfo {
    hkbNode* m_unk00;    // 00
    hkbNode* m_node;  // 08
};

class hkbBehaviorGraph {
public:
    char pad000[0xE0];                    // 000
    hkArray<hkbNodeInfo*>* m_activeNodes; // 0E0
    char pad0E8[0xC2];                    // 0E8
    hkBool m_isActive;                    // 1AA
};


bool hkbBehaviorQueryUtils::isNodeActive(const hkbBehaviorGraph* behavior, const char* nodeName)
{
    if (behavior != 0 && behavior->m_isActive) {
        const hkArray<hkbNodeInfo*>& activeNodes = *behavior->m_activeNodes;
        for (int i = 0; i < activeNodes.getSize(); ++i) {
            hkbNode* node = activeNodes[i]->m_node;
            if (node->m_name == nodeName) {
                return true;
            }
        }
    }
    return false;
}

// @f4 0x141a80050  Havok/behavior/utilities/utils/hkbBehaviorQueryUtils.cpp:343
namespace ns_hkbBehaviorQueryUtils_isStateActive {
// hkbBehaviorQueryUtils::isStateActive
// src: PC_PDB_2019 0x141a80050

class hkbNode {
public:
    char pad00[0x38];    // 00
    hkStringPtr m_name;  // 38
    hkUint16 m_id;       // 40
    hkInt8 m_cloneState; // 42
    hkUint8 m_type;      // 43
};

struct hkbNodeInfo {
    hkbNode* m_unk00;    // 00
    hkbNode* m_node;  // 08
};

class hkbStateInfo {
public:
    char pad00[0x60];    // 00
    hkStringPtr m_name;  // 60
};

class hkbStateMachine : public hkbNode {
public:
    struct ActiveTransitionInfo {
        char pad00[0x1C];   // 00
        int m_fromStateId;  // 1C
        int m_toStateId;    // 20
        int m_pad24;        // 24
    };

    int getStateIndex(int stateId) const;

    char pad48[0x78];                                  // 48
    int m_currentStateId;                              // C0
    char padC4[0x0C];                                  // C4
    hkArray<hkbStateInfo*> m_states;                   // D0
    char padE0[0x10];                                  // E0
    hkArray<ActiveTransitionInfo> m_activeTransitions; // F0
};

class hkbBehaviorGraph {
public:
    char pad000[0xE0];                    // 000
    hkArray<hkbNodeInfo*>* m_activeNodes; // 0E0
    char pad0E8[0xC2];                    // 0E8
    hkBool m_isActive;                    // 1AA
};

class hkbBehaviorQueryUtils {
public:
    static bool isStateActive(const hkbBehaviorGraph* behavior, const char* stateName, bool checkTransitions);
};

bool hkbBehaviorQueryUtils::isStateActive(const hkbBehaviorGraph* behavior, const char* stateName, bool includeTransitioningStates)
{
    if (behavior != 0 && behavior->m_isActive) {
        const hkArray<hkbNodeInfo*>& activeNodes = *behavior->m_activeNodes;
        for (int i = 0; i < activeNodes.getSize(); ++i) {
            hkbNodeInfo* info = activeNodes[i];
            if (info->m_node->m_type == HKB_NODE_TYPE_STATE_MACHINE) {
                hkbStateMachine* sm = static_cast<hkbStateMachine*>(info->m_node);
                int currentStateId = sm->m_currentStateId;
                int index = sm->getStateIndex(currentStateId);
                if (index >= 0 && sm->m_states[index]->m_name == stateName) {
                    return true;
                }
                if (includeTransitioningStates) {
                    int numTransitions = sm->m_activeTransitions.getSize();
                    hkbStateMachine::ActiveTransitionInfo* t = 0;
                    if (numTransitions > 0) {
                        t = &sm->m_activeTransitions[numTransitions - 1];
                    }
                    if (t != 0) {
                        if (t->m_fromStateId != currentStateId) {
                            index = sm->getStateIndex(t->m_fromStateId);
                            if (index >= 0 && sm->m_states[index]->m_name == stateName) {
                                return true;
                            }
                        }
                        if (t->m_toStateId != currentStateId) {
                            index = sm->getStateIndex(t->m_toStateId);
                            if (index >= 0 && sm->m_states[index]->m_name == stateName) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}
}   // namespace ns_hkbBehaviorQueryUtils_isStateActive

// @f4 0x141a80c80  Havok/behavior/utilities/utils/hkbBehaviorQueryUtils.cpp:532
namespace ns_hkbBehaviorQueryUtils_getActiveEventsAndVariables {
class hkbSymbolIdMap;
class hkbBehaviorGraph;

class hkbNode {
public:
    virtual ~hkbNode();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual bool isValid(const void* character, hkStringPtr& errorString) const;
    virtual void precompute();
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents(hkPointerMap<int, bool>& activeEvents) const;

    void getActiveVariables(hkPointerMap<int, bool>& activeVariables) const;
};

struct ActiveNodeInfo {
    hkbNode* m_nodeTemplate;
    void* m_pad8;
    const hkbBehaviorGraph* m_behavior;
};

struct hkbBehaviorGraphData {
    hkUint8 m_pad0[0x28];
    int m_variableInfos_m_size;
};

struct hkbSymbolIdMap {
    hkUint8 m_pad0[0x18];
    int m_internalToExternalMap_m_size;
};

class hkbBehaviorGraph {
public:
    hkUint8 m_pad0[0xc8];
    const hkbBehaviorGraphData* m_variableValueSet;
    hkUint8 m_padD0[0x10];
    const hkArray<ActiveNodeInfo*>* m_activeNodes;
    hkUint8 m_padE8[8];
    const hkbSymbolIdMap* m_eventIdMap;
    hkUint8 m_padF8[8];
    const hkbSymbolIdMap* m_variableIdMap;
    hkUint8 m_pad108[0xa2];
    hkUint8 m_isActive;
    hkUint8 m_pad1AB[3];
    hkUint8 m_isLinked;

    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
};

class hkbUtils {
public:
    static void applyIdMap(const hkbSymbolIdMap* idMap, const hkPointerMap<int, bool>& inMap, hkPointerMap<int, bool>& outMap, bool invert);
    static void copyMapToArray(const hkPointerMap<int, bool>& inMap, hkArray<hkInt16>& outArr);
};

struct hkLocalPointerMap_int_bool : public hkPointerMap<int, bool> {
    void* m_data;
    int m_numData;

    __forceinline hkLocalPointerMap_int_bool(int numElems) : hkPointerMap<int, bool>(UNINITIALIZED) {
        int sz = hkMapBase<hkUlong, hkUlong>::getSizeInBytesFor(numElems);
        m_numData = sz;
        m_data = hkMemoryRouter::getInstance().stack().fastBlockAlloc((sz + 0x7f) & ~0x7f);
        init(m_data, m_numData);
    }
    __forceinline ~hkLocalPointerMap_int_bool() {
        m_map.clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
        void* p = m_data;
        int sz = (m_numData + 0x7f) & ~0x7f;
        hkMemoryRouter::getInstance().stack().fastBlockFree(p, sz);
    }
};

extern "C" void hkbBehaviorQueryUtils_getActiveEventsAndVariables(const hkbBehaviorGraph* behavior, hkArray<hkInt16>* activeEvents, hkArray<hkInt16>* activeVariables, bool returnGlobalVariableIds) {
    activeEvents->clear();
    activeVariables->clear();
    if (!behavior || !behavior->m_isActive) {
        return;
    }
    const hkArray<ActiveNodeInfo*>* activeNodes = behavior->m_activeNodes;
    if (activeNodes->getSize() == 0) {
        return;
    }

    int numEvents = behavior->m_eventIdMap->m_internalToExternalMap_m_size;
    int numVars = 0;
    if (behavior->m_variableValueSet) {
        numVars = behavior->m_variableValueSet->m_variableInfos_m_size;
    }

    hkPointerMap<int, bool> activeEventsMap;
    activeEventsMap.reserve(numEvents);
    activeEvents->reserve(numEvents);

    hkLocalPointerMap_int_bool activeVariablesMap(numVars);
    activeVariables->reserveExactly(numVars);

    hkPointerMap<int, bool> tempMap;
    tempMap.reserve(numEvents > numVars ? numEvents : numVars);

    int numActiveNodes = activeNodes->getSize();
    for (int i = 0; i < numActiveNodes; ++i) {
        ActiveNodeInfo* info = (*activeNodes)[i];
        const hkbBehaviorGraph* subBehavior = info->m_behavior;
        hkbNode* clone = behavior->getNodeClone(info->m_nodeTemplate);
        hkStringPtr err;
        if (!behavior->m_isLinked || clone->isValid(0, err)) {
            tempMap.clear();
            clone->getActiveEvents(tempMap);
            hkbUtils::applyIdMap(subBehavior->m_eventIdMap, tempMap, activeEventsMap, false);
            tempMap.clear();
            clone->getActiveVariables(tempMap);
            hkbUtils::applyIdMap(subBehavior->m_variableIdMap, tempMap, activeVariablesMap, false);
        }
    }

    hkbUtils::copyMapToArray(activeEventsMap, *activeEvents);
    if (!returnGlobalVariableIds) {
        tempMap.clear();
        hkbUtils::applyIdMap(behavior->m_variableIdMap, activeVariablesMap, tempMap, true);
        hkbUtils::copyMapToArray(tempMap, *activeVariables);
    } else {
        hkbUtils::copyMapToArray(activeVariablesMap, *activeVariables);
    }
}
}   // namespace ns_hkbBehaviorQueryUtils_getActiveEventsAndVariables

// @f4 0x141a813a0  Havok/common/base/container/pointermap/hklocalpointermap.h:21
namespace ns_hkLocalPointerMap_int_bool_hkContainerHeapAllocator_ctor {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap {
    char pad[0x10];
    void* m_storage;
    int m_numData;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap* hkLocalPointerMap_int_bool_hkContainerHeapAllocator_ctor(int numKeys);
};
int hkMapBase_getSizeInBytesFor(int numKeys);
void hkMapBase_init_uint64(void* self, void* buf, int bytes);

hkLocalPointerMap* hkLocalPointerMap::hkLocalPointerMap_int_bool_hkContainerHeapAllocator_ctor(int numKeys)
{
    int bytes = hkMapBase_getSizeInBytesFor(numKeys);
    m_numData = bytes;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_storage = stack->fastBlockAlloc(bytes);
    hkMapBase_init_uint64(this, m_storage, m_numData);
    return this;
}
}   // namespace ns_hkLocalPointerMap_int_bool_hkContainerHeapAllocator_ctor

// @f4 0x141a81470  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_bool_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141a81470
// hkStringMap<bool, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkClass;



template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<bool, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_bool_hkContainerHeapAllocator_ctor

// @f4 0x141a81490  Havok/behavior/utilities/utils/hkbAssetLoader.h:27
namespace ns_hkbAssetBundleStringData_ctor_hkbBehaviorQueryUtils {
struct hkbAssetBundleStringData;

class hkStringPtr;
struct hkbAssetBundleStringData
{
    uint8_t pad0[0x8];
    hkStringPtr* m_assetNames_m_data; // +0x8
    int m_assetNames_m_size; // +0x10
    unsigned int m_assetNames_m_capacityAndFlags; // +0x14
};

void hkStringPtr_ctor(void*);

void* hkbAssetBundleStringData_ctor_hkbBehaviorQueryUtils(hkbAssetBundleStringData* apArg1)
{
    hkStringPtr_ctor(apArg1);
    apArg1->m_assetNames_m_data = 0;
    apArg1->m_assetNames_m_size = 0;
    apArg1->m_assetNames_m_capacityAndFlags = 0x80000000;
    return apArg1;
}
}   // namespace ns_hkbAssetBundleStringData_ctor_hkbBehaviorQueryUtils

// @f4 0x141a81570  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_int_bool_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141a815a0  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkbNode_bool_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141a81600  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkbUtils_NodeBehaviorPair_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type


// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);


struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkbUtils_NodeBehaviorPair_expandOne(hkArrayBase* array, hkMemoryAllocator& alloc)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkbUtils_NodeBehaviorPair_expandOne

// @f4 0x141a816d0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkbFootIkTransforms_expandOne {
struct hkbFootIkTransforms
{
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
    uint64_t unk80;
    uint64_t unk88;
};
}   // namespace ns_hkArrayBase_hkbFootIkTransforms_expandOne
template ns_hkArrayBase_hkbFootIkTransforms_expandOne::hkbFootIkTransforms& hkArrayBase<ns_hkArrayBase_hkbFootIkTransforms_expandOne::hkbFootIkTransforms>::_expandOne(hkMemoryAllocator&);

// @f4 0x141a81720  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkbHandIkTransforms_expandOne {
struct hkbHandIkTransforms
{
    uint8_t data[0xf0];
};
}   // namespace ns_hkArrayBase_hkbHandIkTransforms_expandOne
template ns_hkArrayBase_hkbHandIkTransforms_expandOne::hkbHandIkTransforms& hkArrayBase<ns_hkArrayBase_hkbHandIkTransforms_expandOne::hkbHandIkTransforms>::_expandOne(hkMemoryAllocator&);

// @f4 0x141a81770  Havok/common/base/container/array/hkarray.inl:274
template void hkArrayBase<hkbAnimationBindingWithTriggers const*>::_pushBack(hkMemoryAllocator&, const hkbAnimationBindingWithTriggers* const&);

// @f4 0x141a817c0  Havok/common/base/container/array/hkarray.inl:274
class hkbAssetBundle;
template void hkArrayBase<hkbAssetBundle const*>::_pushBack(hkMemoryAllocator&, const hkbAssetBundle* const&);

// @f4 0x141a81810  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbAssetBundleStringData_reserve {
struct hkArrayBase_hkbAssetBundleStringData
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, hkArrayBase_hkbAssetBundleStringData* table, int capacity, int mode);

HashSlot* hkArrayBase_hkbAssetBundleStringData_reserve(hkArrayBase_hkbAssetBundleStringData* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbAssetBundleStringData_reserve

// @f4 0x141a81860  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbFootIkTransforms_reserve {
struct hkbFootIkTransforms {
    uint8_t unk00[144];
};
}   // namespace ns_hkArrayBase_hkbFootIkTransforms_reserve
template hkResult hkArrayBase<ns_hkArrayBase_hkbFootIkTransforms_reserve::hkbFootIkTransforms>::_reserve(hkMemoryAllocator&, int);

// @f4 0x141a818b0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbHandIkTransforms_reserve {
struct HashSlot;
struct HashTable;

struct hkResult
{
    uint32_t m_enum;
};

struct hkArrayBase_hkbHandIkTransforms
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

hkResult* hkArrayBase_hkbHandIkTransforms_reserve(hkArrayBase_hkbHandIkTransforms* table, hkResult* slot, void* alloc, int n)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0xF0);
    }
    else
    {
        slot->m_enum = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbHandIkTransforms_reserve

// @f4 0x141a81900  Havok/common/base/container/array/hkarray.inl:65
template hkResult hkArrayBase<hkbAnimationBindingWithTriggers const*>::_reserveExactly(hkMemoryAllocator&, int);

// @f4 0x141a81950  Havok/common/base/container/array/hkarray.inl:65
class hkbAssetBundle;
template hkResult hkArrayBase<hkbAssetBundle const*>::_reserveExactly(hkMemoryAllocator&, int);

// @f4 0x141a81b40  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_expandOne {
class hkbNode;
class hkbBehaviorGraph;
class hkbUtils
{
public:
    struct NodeBehaviorPair
    {
        hkbNode* m_nodeTemplate;
        hkbBehaviorGraph* m_behavior;
    };
};
}   // namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_expandOne
template ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_expandOne::hkbUtils::NodeBehaviorPair& hkArray<ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_expandOne::hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::expandOne();

// @f4 0x141a81c10  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkbFootIkTransforms_hkContainerHeapAllocator_expandOne {
// Havok container internals; the shared headers do not carry them yet.
class hkMemoryAllocator
{
public:
    virtual void* alloc(int size);
};

// Grows a container's storage.
class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int itemSize);
};

// One foot IK transform set.
struct hkbFootIkTransforms
{
    uint8_t m_data[0x90];   // 0x00
};

// The heap allocator an array starts with: the block it holds.
class hkContainerHeapAllocator
{
public:
    void* m_data;   // 0x00
};

class hkbFootIkTransformArray : public hkContainerHeapAllocator
{
public:
    hkbFootIkTransforms& expandOne();

    int32_t m_size;                // 0x08
    uint32_t m_capacityAndFlags;   // 0x0c
};

// The global allocator the container growth path uses.
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x141a81c10
hkbFootIkTransforms& hkbFootIkTransformArray::expandOne()
{
    if (m_size == static_cast<int32_t>(m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkbFootIkTransforms));

    hkbFootIkTransforms* const p = reinterpret_cast<hkbFootIkTransforms*>(m_data) + m_size;
    ++m_size;
    return *p;
}
}   // namespace ns_hkArray_hkbFootIkTransforms_hkContainerHeapAllocator_expandOne

// @f4 0x141a81c60  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkbHandIkTransforms_hkContainerHeapAllocator_expandOne {
struct hkbHandIkTransforms
{
    uint8_t data[0xf0];
};
}   // namespace ns_hkArray_hkbHandIkTransforms_hkContainerHeapAllocator_expandOne
template ns_hkArray_hkbHandIkTransforms_hkContainerHeapAllocator_expandOne::hkbHandIkTransforms& hkArray<ns_hkArray_hkbHandIkTransforms_hkContainerHeapAllocator_expandOne::hkbHandIkTransforms, hkContainerHeapAllocator>::expandOne();

// @f4 0x141a81d30  Havok/common/base/container/stringmap/hkstringmap.h:75
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(uint64_t, uint64_t);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(uint64_t, uint64_t, uint64_t);

uint64_t hkStringMap_bool_hkContainerHeapAllocator_hasKey(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t findKey;

  findKey = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey((uint64_t)(argument1), (uint64_t)(argument3));
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(findKey));
  return argument2;
}

// @f4 0x141a81d80  Havok/common/base/container/array/hkarray.h:345
template void hkArray<hkbAnimationBindingWithTriggers const*, hkContainerHeapAllocator>::pushBack(const hkbAnimationBindingWithTriggers* const&);

// @f4 0x141a81de0  Havok/common/base/container/array/hkarray.h:345
class hkbAssetBundle;
template void hkArray<hkbAssetBundle const*, hkContainerHeapAllocator>::pushBack(const hkbAssetBundle* const&);

// @f4 0x141a81f40  Havok/common/base/container/array/hkarray.h:346
template hkResult hkArray<short, hkContainerHeapAllocator>::reserve(int);

// @f4 0x141a81fa0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkbFootIkTransforms_hkContainerHeapAllocator_reserve {
struct hkbFootIkTransforms {
    uint8_t unk00[144];
};
}   // namespace ns_hkArray_hkbFootIkTransforms_hkContainerHeapAllocator_reserve
template hkResult hkArray<ns_hkArray_hkbFootIkTransforms_hkContainerHeapAllocator_reserve::hkbFootIkTransforms, hkContainerHeapAllocator>::reserve(int);

// @f4 0x141a82000  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkbHandIkTransforms_hkContainerHeapAllocator_reserve {
struct hkbHandIkTransforms {
    uint8_t unk00[240];
};
}   // namespace ns_hkArray_hkbHandIkTransforms_hkContainerHeapAllocator_reserve
template hkResult hkArray<ns_hkArray_hkbHandIkTransforms_hkContainerHeapAllocator_reserve::hkbHandIkTransforms, hkContainerHeapAllocator>::reserve(int);

// @f4 0x141a82070  Havok/common/base/container/array/hkarray.h:347
template hkResult hkArray<hkbAnimationBindingWithTriggers const*, hkContainerHeapAllocator>::reserveExactly(int);

// @f4 0x141a820c0  Havok/common/base/container/array/hkarray.h:347
class hkbAssetBundle;
template hkResult hkArray<hkbAssetBundle const*, hkContainerHeapAllocator>::reserveExactly(int);
