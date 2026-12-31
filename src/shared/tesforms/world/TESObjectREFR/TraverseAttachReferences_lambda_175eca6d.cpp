#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "TESObjectREFR.h"
#include "NiAVObject.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/BSPointerHandleManagerInterface.h"


namespace BSVisit {
    enum BSVisitControl { Continue = 0, Stop = 1, SkipChildren = 2 };
}

typedef BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > AttachRefList;

// src: PC_PDB_2019 0x141ba3be0
void ProcessForwardableRequest(void* apNode, void* apRequest);

// src: PC_PDB_2019 0x141d81150
class bhkNPCollisionObject
{
public:
    static void ResetSim(NiAVObject* apObject, bool abFlag);
};

class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x14008c660
    AttachRefList* GetAttachRefChildren() const;
};

template <> class NiPointer<TESObjectREFR>
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator bool() const { return m_pObject != 0; }
    TESObjectREFR* m_pObject;   // 0x0
};

template <> class BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
{
public:
    // src: PC_PDB_2019 0x14000ac90
    // Q14: noalias states what the game's build knew from the resolver's header body: it writes only through its out
    // parameter and keeps no pointer to it, so the resolved child pointer stays in rbx across the recursive call.
    static bool __declspec(noalias) GetSmartPointer(
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<TESObjectREFR>& arPtr);
};

// The shared header does not model TESObjectREFR's vtable yet: Get3D is slot 140 (+0x460).
class TESObjectREFRSlots : public TESObjectREFR
{
public:
};

// Closure captured by TESObjectREFR::FinishLoadGame for TraverseAttachReferences (skip self, forward update request).
struct TraverseAttachLambda
{
    TESObjectREFR* pSkip;
    void* pRequest;
};

namespace {
    // src: PC_PDB_2019 0x140422ed0
    BSVisit::BSVisitControl TraverseAttachReferences(TESObjectREFR* apRefr, const TraverseAttachLambda& arFunc)
    {
        if (apRefr) {
            if (apRefr != arFunc.pSkip) {
                NiAVObject* pNode = static_cast<TESObjectREFRSlots*>(apRefr)->Get3D();
                if (pNode) {
                    bhkNPCollisionObject::ResetSim(pNode, true);
                    ProcessForwardableRequest(pNode, arFunc.pRequest);
                }
            }
            BSVisit::BSVisitControl etraversal = BSVisit::Continue;
            AttachRefList* pCur = apRefr->spExtraList.pPtr->GetAttachRefChildren();
            while (pCur && etraversal != BSVisit::Stop) {
                NiPointer<TESObjectREFR> spattachChild;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pCur->m_item, spattachChild);
                if (spattachChild) {
                    // Q14: pCur is guaranteed non-null here; splitting the assignment across identical arms folds to one
                    // call while preventing direct call-result anti-preference on result so DecRefCount uses eax instead of edx.
                    if (pCur)
                        etraversal = TraverseAttachReferences(spattachChild.m_pObject, arFunc);
                    else
                        etraversal = TraverseAttachReferences(spattachChild.m_pObject, arFunc);
                }
                pCur = pCur->m_pkNext;
            }
            return etraversal;
        }
        return BSVisit::Continue;
    }
}
