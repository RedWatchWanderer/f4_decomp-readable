#include <intrin.h>
#include <string.h>

class MemoryManager {
public:
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
};
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);  // MemoryManager::UpdateInitState
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void* NiMalloc_u_int64(unsigned __int64 stSizeInBytes);  // NiMalloc

static __forceinline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class NiMemObject {
public:
    static void* operator new(unsigned __int64 stSize) { return GetMemoryManager().Allocate(stSize, 0, false); }
};
inline void* operator new[](unsigned __int64 stSize) { return GetMemoryManager().Allocate(stSize, 0, false); }

class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
};

class BSBlendTreadTransfInterpolator : public NiRefObject {
public:
    BSBlendTreadTransfInterpolator();
    char pad10[0x50 - 0x10];
};

class NiAVObject;
struct NiQuatTransform;

class NiInterpController {
public:
    virtual ~NiInterpController();
    char pad08[0x48 - 8];
};

class BSMultiTargetTreadTransfController : public NiInterpController {
public:
    struct LinkAVObj : public NiMemObject {
        unsigned short usInterpIndex;
        NiAVObject* pTarget;
        NiQuatTransform* pTransforms;
        LinkAVObj() : usInterpIndex(0), pTarget(0), pTransforms(0) {}
    };

    BSBlendTreadTransfInterpolator* BlendInterpsA;
    unsigned short usNumInterps;
    LinkAVObj** pLinksA;
    unsigned short usNumLinks;

protected:
    void AllocateStorage(unsigned short usCount, unsigned short ausLinkCount);
};

// src: PC_PDB_2019 0x141c1b240
void BSMultiTargetTreadTransfController::AllocateStorage(unsigned short usCount, unsigned short ausLinkCount)
{
    usNumInterps = usCount;
    usNumLinks = ausLinkCount;
    if (usCount) {
        BlendInterpsA = new BSBlendTreadTransfInterpolator[usCount];
        for (unsigned short i = 0; i < usCount; ++i)
            BlendInterpsA[i].IncRefCount();
        pLinksA = static_cast<LinkAVObj**>(NiMalloc_u_int64(sizeof(LinkAVObj*) * ausLinkCount));
        memset(pLinksA, 0, sizeof(LinkAVObj*) * ausLinkCount);
        for (unsigned short i = 0; i < ausLinkCount; ++i)
            pLinksA[i] = new LinkAVObj;
    }
}
