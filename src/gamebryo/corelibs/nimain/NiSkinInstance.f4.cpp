// Functions of gamebryo/corelibs/nimain/NiSkinInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141bcdf40
namespace ns_NiSkinInstance_CreateObject {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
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
class NiSkinInstance : public NiObject {
public:
    // NiSkinInstance::NiSkinInstance  // src: modding community (Buffout 4 PDB)
    NiSkinInstance* NiSkinInstance_ctor_void();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiSkinInstance::CreateObject()
{
    MemoryContextScope context(61);
    void* memory = GetMemoryManager().Allocate(0x98, 0x10, true);  // sizeof(NiSkinInstance)
    if (memory) {
        return static_cast<NiSkinInstance*>(memory)->NiSkinInstance_ctor_void();
    }
    return 0;
}
}   // namespace ns_NiSkinInstance_CreateObject

// @f4 0x141bce090
namespace ns_NiSkinInstance_GetFlattenedBoneReference {
class NiExtraData;
class NiTimeController;
class NiNode;
class NiSkinData;
class NiSkinPartition;
class NiTransform;

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& rkPtr) { return operator=(rkPtr.m_pObject); }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
};

class NiNode : public NiAVObject
{
};

class BSFlattenedBoneRef
{
public:
    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: PC_PDB_2019 (anonymous namespace) FindFlattenedBoneReferenceFromWorldPointer
struct FindFlattenedBoneReferenceFromWorldPointer
{
    const NiTransform* pkWorldTrans;
    NiAVObject* pkSkipNode;
    BSFlattenedBoneRef* pkOutBoneRef;
};

// BSVisit::TraverseScenegraphAVObjects<(anonymous namespace)::FindFlattenedBoneReferenceFromWorldPointer>
int BSVisit_TraverseScenegraphAVObjects_NiAVObject_FindFlattenedBoneReferenceFromWorldPointer(NiAVObject* apObject, FindFlattenedBoneReferenceFromWorldPointer& arVisitor);

class NiSkinInstance : public NiObject
{
public:
    bool GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef& arOutBoneRef) const;

    NiPointer<NiSkinData> m_spSkinData;
    NiPointer<NiSkinPartition> m_spSkinPartition;
    NiAVObject* m_pkRootParent;
    NiAVObject** m_ppkBones;
    const NiTransform** m_ppkBoneWorldTransforms;
};

// src: PC_PDB_2019 0x141bce090
bool NiSkinInstance::GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef& arOutBoneRef) const
{
    bool bFound = false;
    NiAVObject* pkBone = m_ppkBones[auiBone];
    if (pkBone) {
        NiPointer<NiAVObject> spBone = pkBone;
        bFound = true;
        arOutBoneRef.spBaseObj = spBone;
        arOutBoneRef.iBone = -1;
    } else {
        const NiTransform* pkWorldTrans = m_ppkBoneWorldTransforms[auiBone];
        if (pkWorldTrans) {
            NiAVObject* pkPrev = 0;
            NiAVObject* pkCur = m_pkRootParent;
            while (pkCur && !bFound) {
                FindFlattenedBoneReferenceFromWorldPointer visitor = { pkWorldTrans, pkPrev, &arOutBoneRef };
                if (BSVisit_TraverseScenegraphAVObjects_NiAVObject_FindFlattenedBoneReferenceFromWorldPointer(pkCur, visitor) == 1) {
                    bFound = true;
                } else {
                    pkPrev = pkCur;
                    pkCur = pkCur->m_pkParent;
                }
            }
        }
        if (!bFound) {
            arOutBoneRef.spBaseObj = 0;
            arOutBoneRef.iBone = -1;
        }
    }
    return bFound;
}
}   // namespace ns_NiSkinInstance_GetFlattenedBoneReference
