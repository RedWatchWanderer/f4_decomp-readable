// Functions of gamebryo/corelibs/nimain/NiSkinInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiExtraData.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "types/NiTimeController.h"
#include "types/NiNode.h"
#include "types/NiSkinData.h"
#include "types/NiSkinPartition.h"
#include "NiAVObject.h"
#include "types/BSFlattenedBoneRef.h"
#include "types/NiSkinInstance.h"
#include "enums/BSVisit.h"
#include "MemoryManager.h"

// @f4 0x141bcdf40  gamebryo/corelibs/nimain/NiSkinInstance.cpp:173
namespace ns_NiSkinInstance_CreateObject {
// Its init state (2 when ready).  src: reasoned

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class NiSkinInstance : public NiObject {
public:
    // NiSkinInstance::NiSkinInstance  // src: modding community (Buffout 4 PDB)
    NiSkinInstance* NiSkinInstance_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiSkinInstance::CreateObject()
{
    MemoryContextScope context(61);
    void* memory = MemoryManager::Instance().Allocate(0x98, 0x10, true);  // sizeof(NiSkinInstance)
    if (memory) {
        return static_cast<NiSkinInstance*>(memory)->NiSkinInstance_ctor();
    }
    return 0;
}
}   // namespace ns_NiSkinInstance_CreateObject

// @f4 0x141bce090  gamebryo/corelibs/nimain/NiSkinInstance.cpp:483






// src: PC_PDB_2019 (anonymous namespace) FindFlattenedBoneReferenceFromWorldPointer
struct FindFlattenedBoneReferenceFromWorldPointer
{
    const NiTransform* pWorldTransform;
    NiAVObject* pFromChild;
    BSFlattenedBoneRef* rOutBoneRef;
};

// BSVisit::TraverseScenegraphAVObjects<(anonymous namespace)::FindFlattenedBoneReferenceFromWorldPointer>
int BSVisit_TraverseScenegraphAVObjects_FindFlattenedBoneReferenceFromWorldPointer(NiAVObject* apObject, FindFlattenedBoneReferenceFromWorldPointer& arVisitor);


// src: PC_PDB_2019 0x141bce090
bool NiSkinInstance::GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef& arOutBoneRef) const
{
    bool bfound = false;
    NiAVObject* pkBone = m_ppkBones[auiBone];
    if (pkBone) {
        NiPointer<NiAVObject> spBone = pkBone;
        bfound = true;
        arOutBoneRef.spBaseObj = spBone;
        arOutBoneRef.iBone = -1;
    } else {
        const NiTransform* pkWorldTrans = m_ppkBoneWorldTransforms[auiBone];
        if (pkWorldTrans) {
            NiAVObject* pkPrev = 0;
            NiAVObject* pObject = m_pkRootParent;
            while (pObject && !bfound) {
                FindFlattenedBoneReferenceFromWorldPointer visitor = { pkWorldTrans, pkPrev, &arOutBoneRef };
                if (BSVisit_TraverseScenegraphAVObjects_FindFlattenedBoneReferenceFromWorldPointer(pObject, visitor) == BSVisit::Stop) {
                    bfound = true;
                } else {
                    pkPrev = pObject;
                    pObject = pObject->m_pkParent;
                }
            }
        }
        if (!bfound) {
            arOutBoneRef.spBaseObj = 0;
            arOutBoneRef.iBone = -1;
        }
    }
    return bfound;
}
