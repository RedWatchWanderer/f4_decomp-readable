// Functions of shared/sky/Moon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1406473e0
namespace ns_Moon_Init {
class MemoryManager {
public:
    void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};
class NiNode;
struct NodeMethods {
    void *objectMethods[58];
    void (*AttachChild)(NiNode *, NiNode *, bool);
};
class __declspec(align(16)) NiNode {
public:
    NiNode(unsigned);
    virtual ~NiNode();
    virtual void DeleteThis();
    long refCount;
    char objectState[252];
    unsigned __int64 flags;
    char children[48];
    static void *operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 16, true);
    }
    static void operator delete(void *);
    void AttachChild(NiNode *child) {
        (*reinterpret_cast<NodeMethods **>(this))->AttachChild(this, child, true);
    }
};
class NiBillboardNode : public NiNode {
public:
    unsigned short mode;
    void SetMode(unsigned short value) { mode &= ~7; mode |= value; }
    NiBillboardNode() : NiNode(0), mode(1) {}
};
template<class T>
class NiPointer {
public:
    T *ptr;
    NiPointer &operator=(T *next) {
        T *old = ptr;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->refCount);
            ptr = next;
            if (old) {
                unsigned newRefCount = _InterlockedDecrement(&old->refCount);
                if (!newRefCount) old->DeleteThis();
            }
        }
        return *this;
    }
};
class Moon {
public:
    void *skyMethods;
    NiPointer<NiNode> spRoot;
    NiPointer<NiBillboardNode> spMoonBaseNode;
    NiPointer<NiNode> spMoonNode, spShadowNode;
    void Init(NiNode *apSkyRoot);
};
extern void SkyObject_InitSkyObj(Moon *, NiNode *);
extern void Moon_RecreateGeometry(Moon *);

// src: PC_PDB_2019 0x1406473e0
void Moon::Init(NiNode *apSkyRoot)
{
    MemoryContext context(90);
    SkyObject_InitSkyObj(this, apSkyRoot);
    spMoonNode = new NiNode(0);
    spShadowNode = new NiNode(0);
    spMoonNode.ptr->flags |= 2;
    spShadowNode.ptr->flags |= 2;
    spMoonBaseNode = new NiBillboardNode();
    spMoonBaseNode.ptr->flags |= 2;
    spMoonBaseNode.ptr->SetMode(4);
    spRoot.ptr->AttachChild(spMoonBaseNode.ptr);
    spMoonBaseNode.ptr->AttachChild(spShadowNode.ptr);
    spMoonBaseNode.ptr->AttachChild(spMoonNode.ptr);
    Moon_RecreateGeometry(this);
}
}   // namespace ns_Moon_Init
