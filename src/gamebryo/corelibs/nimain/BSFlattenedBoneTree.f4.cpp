// Functions of gamebryo/corelibs/nimain/BSFlattenedBoneTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include <stdlib.h>
#include "Setting.h"

// @f4 0x141ba07b0
namespace ns_BSFlattenedBoneTree_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiNode : public NiObject
{
public:
    NiNode(unsigned int);

protected:
    char nodeData[304];
};

class NiCloningProcess;
extern char BSTScatterTableKernel_deadbeef_314[];

class BSFlattenedBoneTree : public NiNode
{
public:
    BSFlattenedBoneTree() : NiNode(0)
    {
        iBoneCount = 0;
        iExpandedBoneCount = 0;
        pBoneA = nullptr;
        f348a = 0;
        f348b = 0;
        f356 = 0;
        ((void**)this)[0x168 / 8] = BSTScatterTableKernel_deadbeef_314;
        f376 = nullptr;
    }

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSFlattenedBoneTree* clone, NiCloningProcess& kCloning);

private:
    int iBoneCount;
    int iExpandedBoneCount;
    void* pBoneA;
    char pad336[12];
    int f348a;
    int f348b;
    int f356;
    void* f360;
    char pad368[8];
    void* f376;
};

// src: PC_PDB_2019 0x141ba07b0
NiObject* BSFlattenedBoneTree::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSFlattenedBoneTree* clone = new BSFlattenedBoneTree;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_BSFlattenedBoneTree_CreateClone

// @f4 0x141ba2380
namespace ns_BSFlattenedBoneTree_FlattenedBone_Clear {
class NiNode : public NiRefObject {};
template<class T>
class NiPointer {
    T* object;
public:
    NiPointer& operator=(T* next) {
        if (next != object) {
            if (next) next->IncRefCount();
            T* old = object;
            object = next;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};
class NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};
class BSFixedString {
    const char* data;
public:
    BSFixedString(const char*);
    BSFixedString& operator=(const BSFixedString&);
};

class BSFlattenedBoneTree {
public:
    struct FlattenedBone {
        NiTransform Local, World;
        short iParent, iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
        void Clear();
    };
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();

// src: PC_PDB_2019 0x141ba2380
void BSFlattenedBoneTree::FlattenedBone::Clear()
{
    spGBNode = nullptr;
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    Name = BSFixedString_QEmptyString_empty;
    uiChildCount = 0;
    bDeferredAttach = false;
    iParent = -1;
    iFirstChild = -1;
}
}   // namespace ns_BSFlattenedBoneTree_FlattenedBone_Clear

// @f4 0x142aeebc0
namespace ns_init_bUseFlattenedBoneTree {
// src: PC_PDB_2019 0x142aeebc0: bUseFlattenedBoneTree. One definition, two functions: its dynamic initializer 0x142aeebc0 and its atexit
// destructor 0x142bfdff0.
SettingT<INISettingCollection> bUseFlattenedBoneTree("bUseFlattenedBoneTree:Debug", true);
}   // namespace ns_init_bUseFlattenedBoneTree

// @f4 0x142bfdff0
namespace ns_atexit_bUseFlattenedBoneTree {
// src: PC_PDB_2019 0x142aeebc0: bUseFlattenedBoneTree. One definition, two functions: its dynamic initializer 0x142aeebc0 and its atexit
// destructor 0x142bfdff0.
SettingT<INISettingCollection> bUseFlattenedBoneTree("bUseFlattenedBoneTree:Debug", true);
}   // namespace ns_atexit_bUseFlattenedBoneTree
