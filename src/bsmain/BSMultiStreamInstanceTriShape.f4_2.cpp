// Functions of bsmain/BSMultiStreamInstanceTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <new>
#include <type_traits>

// @f4 0x141cc2e90
namespace ns_BSMultiStreamInstanceTriShape_CreateClone {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int etMemContextS_2;
class NiCloningProcess;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(etMemContextS_2) { etMemContextS_2 = current; }
    ~MemoryContext() { etMemContextS_2 = previous; }
private:
    unsigned int previous;
};

template <class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;
};

struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    void CopyMembers(BSTriShape* clone, NiCloningProcess& process);
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct InstanceGroup;
    BSMultiStreamInstanceTriShape();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 16, true); }
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

// src: PC_PDB_2019 0x141cc2e90
NiObject* BSMultiStreamInstanceTriShape::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(0x3B);
    BSMultiStreamInstanceTriShape* clone = new BSMultiStreamInstanceTriShape();
    CopyMembers(clone, kCloning);
    clone->uiNumTrianglesPerInstance = uiNumTrianglesPerInstance;
    clone->uiMaxInstancesPerGroup = uiMaxInstancesPerGroup;
    clone->fMaxFar = fMaxFar;
    return clone;
}
}   // namespace ns_BSMultiStreamInstanceTriShape_CreateClone

// @f4 0x141cc51d0
namespace ns_BSMultiStreamInstanceTriShape_InstanceGroup_ctor_NiPoint3_NiPoint3_bool_u_int_u_int_BSIStream_u_int {
class BSMultiBoundShape : public NiObject {
public:
    BSMultiBoundShape();
    virtual ~BSMultiBoundShape();
    unsigned int cullResult;
};

class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    BSMultiBoundAABB(const NiPoint3& c, const NiPoint3& h) : center(c), halfExtents(h) {}
    virtual ~BSMultiBoundAABB();
    __declspec(align(16)) NiPoint3 center;
    __declspec(align(16)) NiPoint3 halfExtents;
};

class BSIOStreamTraits {
public:
    unsigned int Read(void* dest, unsigned int size);
};
class BSIStream {
public:
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment);
    void Deallocate(void*);
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct InstanceRenderer;
struct InstanceRendererVTable {
    void* earlierMethods[40];
    void* (*createVertexStream)(InstanceRenderer*, unsigned int*, const void*, unsigned int, void*);
};
struct InstanceRenderer { InstanceRendererVTable* vtable; };
extern "C" InstanceRenderer* IRendererResourceManager_pInstance;

class BSMultiStreamInstanceTriShape {
public:
    struct InstanceGroup {
        InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible,
            unsigned int auiNumTriangles, unsigned int auiInstanceCount, BSIStream* apIStream,
            unsigned int auiFloatsPerInstance);
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;
    };
};

static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60, "InstanceGroup layout");

// src: PC_PDB_2019 0x141cc51d0
BSMultiStreamInstanceTriShape::InstanceGroup::InstanceGroup(
    const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible, unsigned int auiNumTriangles,
    unsigned int auiInstanceCount, BSIStream* apIStream, unsigned int auiFloatsPerInstance) :
    Bound(arCenter, arHalfExtends), uiNumTriangles(auiNumTriangles), uiInstanceCount(auiInstanceCount),
    bVisible(abVisible), bHidden(false)
{
    unsigned int uiSize = auiInstanceCount * auiFloatsPerInstance * sizeof(unsigned short);
    void* buffer = MemoryManager::GetSingleton()->GetThreadScrapHeap()->Allocate(0x40000, 8);
    apIStream->traits.Read(buffer, uiSize);
    pVertexStream = IRendererResourceManager_pInstance->vtable->createVertexStream(IRendererResourceManager_pInstance, &uiSize, buffer, 0, 0);
    MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(buffer);
}
}   // namespace ns_BSMultiStreamInstanceTriShape_InstanceGroup_ctor_NiPoint3_NiPoint3_bool_u_int_u_int_BSIStream_u_int
