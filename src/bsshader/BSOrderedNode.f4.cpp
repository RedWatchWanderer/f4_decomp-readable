// Functions of bsshader/BSOrderedNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x1428be5c0
namespace ns_BSOrderedNode_CreateClone {
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS_2){etMemContextS_2=v;}~Tag(){etMemContextS_2=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x1428be5c0
class NiCloningProcess;class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class __declspec(align(16)) BSNiNode:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void CopyMembers(BSNiNode*,NiCloningProcess&);};class NiPoint3{public:float x,y,z;};class NiBound{public:NiPoint3 center;float radius;NiBound&operator=(const NiBound&o){float copyRadius=o.radius;center=o.center;radius=copyRadius;return*this;}};class BSOrderedNode:public BSNiNode{public:NiBound StaticBound;bool bHasStaticBound;BSOrderedNode();virtual NiObject*CreateClone(NiCloningProcess&);};
NiObject* BSOrderedNode::CreateClone(NiCloningProcess&kCloning){Tag tag(0x3b);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(BSOrderedNode),0x10,true);BSOrderedNode*result=memory?new(memory)BSOrderedNode:0;CopyMembers(result,kCloning);result->StaticBound=StaticBound;result->bHasStaticBound=bHasStaticBound;return result;}
}   // namespace ns_BSOrderedNode_CreateClone

// @f4 0x1428be910
namespace ns_BSOrderedNode_CreateObject {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class BSOrderedNode : public NiObject {
public:
    // BSOrderedNode::BSOrderedNode  // src: modding community (Buffout 4 PDB)
    BSOrderedNode* BSOrderedNode_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* BSOrderedNode::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x160, 0x10, true);  // sizeof(BSOrderedNode)
    if (memory) {
        return static_cast<BSOrderedNode*>(memory)->BSOrderedNode_ctor();
    }
    return 0;
}
}   // namespace ns_BSOrderedNode_CreateObject

// @f4 0x1428be9a0
namespace ns_BSOrderedNode_ctor_void {
struct NiPoint3 {
    __forceinline void Assign(const float& newX, const float& newY, const float& newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    float x;
    float y;
    float z;
};
extern const float NiPoint3_ZERO_2;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

struct NiBound {
    __forceinline NiBound() {
        center.Assign(NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
        radius = 0.0f;
    }

    NiPoint3 center;
    float radius;
};

class NiNode;
void BSNiNode_ctor_void(NiNode* node);

class __declspec(novtable) NiNode {
public:
    __forceinline NiNode() { BSNiNode_ctor_void(this); }
    virtual ~NiNode();

    uint8_t unk08[0x138];
};

class BSOrderedNode : public NiNode {
public:
    __forceinline BSOrderedNode() {
        bound.center.Assign(NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
        bound.radius = 0.0f;
        staticBound = false;
    }
    virtual ~BSOrderedNode();

    NiBound bound;
    bool staticBound;
};

// src: RTTI (BSOrderedNode ctor)
BSOrderedNode BSOrderedNode_ctor() {
    return BSOrderedNode();
}
}   // namespace ns_BSOrderedNode_ctor_void
