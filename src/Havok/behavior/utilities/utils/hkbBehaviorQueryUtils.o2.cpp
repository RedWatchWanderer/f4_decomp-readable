// Functions of Havok/behavior/utilities/utils/hkbBehaviorQueryUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141a7f5f0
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

// @f4 0x141a7f6e0
namespace ns_hkbBehaviorQueryUtils_getLoadedBundles {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
    int m28;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserve(void*, void*, Object*, int, int);
void* hkArrayUtil_reserveMore(void*, void*, int);

int hkbBehaviorQueryUtils_getLoadedBundles(Object2* apArg1, Object* apArg2)
{
    __int64 tmp;
    int result = 0;
    apArg2->m8 = 0;
    if (apArg1 != 0)
    {
        if (((int)(apArg2->mc & 0x3fffffff)) < apArg1->m28)
        {
            hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg2, apArg1->m28, 8);
        }
        if (apArg1->m28 > 0)
        {
            int cur = 0;
            __int64 cur2 = 0;
            do
            {
                void* value = (*(void**)((uint8_t*)apArg1->m20 + cur2));
                if (value != 0)
                {
                    if (apArg2->m8 == (apArg2->mc & 0x3fffffff))
                    {
                        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg2, 8);
                    }
                    ((void**)apArg2->m0)[(__int64)apArg2->m8] = value;
                    ++apArg2->m8;
                }
                cur = cur + 1;
                cur2 = cur2 + 8;
            } while ((cur) < apArg1->m28);
            result = apArg2->m8;
        }
        else
        {
            result = apArg2->m8;
        }
    }
    else
    {
        result = 0;
    }
    return result;
}
}   // namespace ns_hkbBehaviorQueryUtils_getLoadedBundles

// @f4 0x141a7f7c0
namespace ns_hkbBehaviorQueryUtils_getReferencedAssetsToLoad {
struct NodeBehaviorPair {
    void* volatile m_node;
    void* m_behavior;
    NodeBehaviorPair(const NodeBehaviorPair& rhs_) : m_behavior(rhs_.m_behavior) {  }
    NodeBehaviorPair() {}
};

struct NodeInfoArray {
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

struct BehaviorGraph {
    uint8_t pad0[0xc0];
    void* m_c0;
};

struct OutArray {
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
__declspec(noalias) void hkArrayUtil_reserveMore(void*, OutArray*, int);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, void*, void*);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);

int hkbBehaviorQueryUtils_getReferencedAssetsToLoad(BehaviorGraph* behavior, OutArray* out)
{
    int ret_p2;
    out->m_size = 0;
    if (behavior) {
      NodeInfoArray nodeInfos;
      nodeInfos.m_data = 0;
      nodeInfos.m_size = 0;
      (&nodeInfos.m_capacityAndFlags)[0] = 0x80000000;
      hkbUtils_collectNodesLeafFirst(behavior->m_c0, behavior, 0, &nodeInfos);

    CachedHashMap assetLoadedMap;

    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&assetLoadedMap, StringMapOperations());

        int i = 0;
        if (i < nodeInfos.m_size)
        {
            do
            {
                Node* node = (Node*)nodeInfos.m_data[i].m_node;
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
        void** vtable = *(void***)hkContainerTempAllocator_s_alloc;
        auto t4 = nodeInfos.m_capacityAndFlags;
        ((void (*)(void*, void*, int))vtable[4])(hkContainerTempAllocator_s_alloc, nodeInfos.m_data, (t4 & 0x3fffffff) * 16);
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

// @f4 0x141a7f9e0
namespace ns_hkbBehaviorQueryUtils_getReferencedAnimations {
struct Object;
struct Object2;
struct Object3;
struct NodeBehaviorPair;
struct Object4;
struct StackObj20;
struct hkStringMapOperations {};

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    uint8_t pad0[0xc0];
    void* mc0;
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
    void* node;
    void* behavior;
};

struct StackObj20
{
    NodeBehaviorPair* m0;
    int m8;
    int mc;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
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

int hkbBehaviorQueryUtils_getReferencedAnimations(Object2* behavior, Object* referencedAnimationsOut)
{
    StackObj20 nodeInfos;
    unsigned char animationNameMap[32];
    unsigned char isValidResult;
    Object3* node;
    unsigned __int64 animationName;
    int i;
    int cap;

    referencedAnimationsOut->m8 = 0;
    if (behavior != 0)
    {
        nodeInfos.m0 = 0;
        nodeInfos.m8 = 0;
        nodeInfos.mc = (int)0x80000000;
        hkbUtils_collectNodesLeafFirst(behavior->mc0, behavior, 0, &nodeInfos);

        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(animationNameMap, hkStringMapOperations());

        for (i = 0; i < nodeInfos.m8; i++)
        {
            node = (Object3*)nodeInfos.m0[i].node;
            if (node->m43 == 4)
            {
                void* found = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(animationNameMap, ((unsigned __int64)node->m90) & 0xfffffffffffffffe);
                hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(animationNameMap, &isValidResult, found);
                if (isValidResult == 0)
                {
                    cap = referencedAnimationsOut->mc & 0x3fffffff;
                    animationName = ((unsigned __int64)node->m90) & 0xfffffffffffffffe;
                    if (referencedAnimationsOut->m8 == cap)
                    {
                        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, referencedAnimationsOut, 8);
                    }
                    ((void**)referencedAnimationsOut->m0)[referencedAnimationsOut->m8] = (void*)animationName;
                    referencedAnimationsOut->m8 = referencedAnimationsOut->m8 + 1;
                    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(animationNameMap, ((unsigned __int64)node->m90) & 0xfffffffffffffffe, (unsigned __int64)1);
                }
            }
        }

        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(animationNameMap);
        cap = nodeInfos.mc;
        nodeInfos.m8 = 0;
        if (cap >= 0)
        {
            ((Object4*)hkContainerTempAllocator_s_alloc)->vf4(nodeInfos.m0, (cap & 0x3fffffff) * 0x10);
        }
    }
    return referencedAnimationsOut->m8;
}
}   // namespace ns_hkbBehaviorQueryUtils_getReferencedAnimations

// @f4 0x141a7ffb0
namespace ns_hkbBehaviorQueryUtils_isNodeActive {
// hkbBehaviorQueryUtils::isNodeActive
// src: PC_PDB_2019 0x141a7ffb0

class hkbNode {
public:
    char pad00[0x38];    // 00
    hkStringPtr m_name;  // 38
};

struct hkbNodeInfo {
    void* m_unk00;    // 00
    hkbNode* m_node;  // 08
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
    static bool isNodeActive(const hkbBehaviorGraph* behavior, const char* nodeName);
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
}   // namespace ns_hkbBehaviorQueryUtils_isNodeActive
