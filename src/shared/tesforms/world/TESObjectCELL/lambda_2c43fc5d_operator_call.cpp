// lambda_2c43fc5d_operator_call
// Cell multibound / room attachment visitor lambda.

#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* m_pObject;
};

bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arOut);

template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* apObject) : m_pObject(apObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

static inline TESObjectREFR* ResolveHandleRef(const ObjectRefHandle& arHandle)
{
    SmartPtr_14000ac90 spTmp;
    spTmp.m_pObject = 0;
    ResolveHandle_14000ac90(&arHandle.iBits, spTmp);
    return spTmp.m_pObject;
}

struct BSTObjectArenaScrapAlloc;

template<class T>
class BSTScrapSet {
public:
    struct Entry;
};

template<class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy {
public:
    bool QContainsKeyImpl(const K& arKey) const;
};

typedef BSTBTreePolicy<
    ObjectRefHandle,
    ObjectRefHandle,
    BSTScrapSet<ObjectRefHandle>::Entry,
    BSTObjectArenaScrapAlloc,
    128,
    0
> ObjectRefHandleBTreePolicy;

class BSMultiBound;
class BSMultiBoundRoom;
class BSPortalGraph;
class NiAVObject;
class NiNode;

class BSMultiBoundNode {
public:
    virtual ~BSMultiBoundNode();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66();
    virtual BSMultiBoundRoom* IsMultiBoundRoom(); // +0x218 (slot 67)

    unsigned char pad_0008[0x138];
    BSMultiBound* pMultiBound; // +0x140
};

class TESObjectCELL {
public:
    BSPortalGraph* GetPortalGraph() const;
    bool AttachObjectToRoom(TESObjectREFR* apRef, NiAVObject* apObj, TESObjectREFR* apRoomRef, bool& arOut, bool abFlag);
};

extern "C" {
bool TESObjectREFR_QBoundInsideMultibound(const TESObjectREFR* apRef, const BSMultiBound* apMultiBound);
BSMultiBoundNode* TESObjectCELL_GetMultiBoundNode(TESObjectCELL* apCell, const ObjectRefHandle* apHandle);
void AttachTo_TESObjectCELL_TESObjectREFR_NiNode_NiAVObject_BSPortalGraph(TESObjectCELL* const apCell, TESObjectREFR* const apRef, NiNode* const apNode, NiAVObject* const apObj, BSPortalGraph* const apGraph);
void TESObjectREFR_SetMultiBoundRef(TESObjectREFR* apRef, TESObjectREFR* apMultiBoundRef);
}

struct AttachVisitorClosure {
    const ObjectRefHandleBTreePolicy* pVisited;   // +0x00
    const bool* pbRoomsOnly;                      // +0x08
    const bool* pbAllowNonRoom;                   // +0x10
    TESObjectREFR* const* ppRef;                  // +0x18
    NiAVObject* const* ppObj;                     // +0x20
    TESObjectCELL* pCell;                         // +0x28
    bool* pbAttached;                             // +0x30
    bool* pbOutFlag;                              // +0x38
    const bool* pbFlag;                           // +0x40
};

ForEachResult lambda_2c43fc5d_operator_call(AttachVisitorClosure* apClosure, const ObjectRefHandle& arHandle, BSMultiBoundNode* const* appNode)
{
    NiPointer<TESObjectREFR> spRef(ResolveHandleRef(arHandle));
    if (spRef) {
        BSMultiBoundNode* pNode = *appNode;
        if (pNode && !apClosure->pVisited->QContainsKeyImpl(arHandle)) {
            if (!*apClosure->pbRoomsOnly || *apClosure->pbAllowNonRoom || pNode->IsMultiBoundRoom()) {
                if (!*apClosure->pbRoomsOnly) {
                    TESObjectREFR* pRef = *apClosure->ppRef;
                    BSMultiBound* pMB = (*appNode)->pMultiBound;
                    if (pMB && TESObjectREFR_QBoundInsideMultibound(pRef, pMB)) {
                        ObjectRefHandle tmpHandle = arHandle;
                        BSMultiBoundNode* pMBNode = TESObjectCELL_GetMultiBoundNode((*apClosure->ppRef)->pParentCell, &tmpHandle);
                        if (pMBNode) {
                            TESObjectCELL* pParentCell = (*apClosure->ppRef)->pParentCell;
                            BSPortalGraph* pGraph = apClosure->pCell->GetPortalGraph();
                            AttachTo_TESObjectCELL_TESObjectREFR_NiNode_NiAVObject_BSPortalGraph(pParentCell, *apClosure->ppRef, reinterpret_cast<NiNode*>(pMBNode), *apClosure->ppObj, pGraph);
                            *apClosure->pbAttached = true;
                            TESObjectREFR_SetMultiBoundRef(*apClosure->ppRef, spRef);
                        }
                        goto done;
                    }
                }
                if ((*appNode)->IsMultiBoundRoom()) {
                    *apClosure->pbAttached = apClosure->pCell->AttachObjectToRoom(
                        *apClosure->ppRef, *apClosure->ppObj, spRef, *apClosure->pbOutFlag, *apClosure->pbFlag);
                }
            }
        }
    }
done:
    return *apClosure->pbAttached ? kStop : kContinue;
}
