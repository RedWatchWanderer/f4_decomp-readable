// Functions of shared/facegen/BSFaceGenUtils in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFaceGenAnimationData.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x14068afc0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSFaceGenUtils_CreateHeadForNPC {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t etMemContextS_2;

enum MEM_CONTEXT { };

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }
    void Reserve(uint32_t auiCount)
    {
        if (auiCount > capacity)
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            SetAllocSize(functor, capacity, auiCount, sizeof(T));
        }
    }

    class iterator : public BSTIteratorBase
    {
    public:
        iterator(T* p) : pItem(p) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& r) const { return pItem != r.pItem; }

        T* pItem;
    };
    iterator begin() { return iterator(!size ? 0 : (T*)data); }
    iterator end() { return iterator(!size ? 0 : (T*)data + size); }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRefCount();
    }
    // Q14: the initializer's store is repeated after the count, as in the game's copies (verified form of 0x14075fae0)
    NiPointer(const NiPointer& arPointer) : pObject(arPointer.pObject)
    {
        T* pCopy = arPointer.pObject;
        if (pCopy)
            pCopy->IncRefCount();
        pObject = pCopy;
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};


extern BSFixedString HeadNodeNameC;

namespace BSSkin { class Instance; }

class NiAVObject : public NiRefObject {
public:
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual NiAVObject* IsGeometry();
};

class BSGeometry : public NiAVObject {
public:
    uint8_t pad010[0x140 - 0x10];
    BSSkin::Instance* spSkinInstance;
};

class BSFaceGenNiNode : public NiAVObject {
public:
    BSFaceGenNiNode();
    void NiObjectNET_SetName_NiObjectNET(const BSFixedString& arName);
    void SetName(const BSFixedString& arName) { NiObjectNET_SetName_NiObjectNET(arName); }
    void SetAnimationData(BSFaceGenAnimationData* apData);
    void SetFlag(bool abSet, uint16_t auiMask)
    {
        if (abSet)
            usFlags |= auiMask;
        else
            usFlags &= ~auiMask;
    }
    uint32_t GetArrayCount() const { return usSize; }
    NiAVObject* GetAt(uint32_t i) const { return pChildren[i]; }

    uint8_t pad010[0x128 - 0x10];
    NiAVObject** pChildren;
    uint16_t usMaxSize;
    uint16_t usSize;
    uint8_t pad134[0x17c - 0x134];
    uint16_t usFlags;
};

class BGSHeadPart;

class TESRace {
public:
    bool HasFaceGenHead() const { return (uiFlags >> 1) & 1; }

    uint8_t pad000[0x1a0];
    uint32_t uiFlags;
};

enum SEX { SEX_MALE, SEX_FEMALE };

namespace BSFaceGenUtils { namespace { struct CopyOutHeadParts; } }

class TESNPC {
public:
    SEX GetSex();
    void ScaleFaceBones(BSSkin::Instance* apSkin) const;
    void TESNPC_ApplyWeightFaceMorph_BSFaceGenNiNode(BSFaceGenNiNode* apNode) const;
    void ApplyWeightFaceMorph(BSFaceGenNiNode* apNode) const { TESNPC_ApplyWeightFaceMorph_BSFaceGenNiNode(apNode); }
    void ApplyAllCustomizationMorphs(const BSScrapArray<BGSHeadPart*>& arHeadParts, BSFaceGenNiNode* apNode) const;
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& arHeadParts) const;
    // TESNPC::ForEachHeadPart<BSFaceGenUtils::`anonymous namespace'::CopyOutHeadParts> (template instance, bound by address)
    void TESNPC_ForEachHeadPart_BSFaceGenUtils_CopyOutHeadParts(const BSFaceGenUtils::CopyOutHeadParts& arFunctor) const;

    uint8_t pad000[0x10];
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint8_t pad018[0x1b8 - 0x18];
    TESRace* pFormRace;
    uint8_t pad1c0[0x2e8 - 0x1c0];
    uint8_t uiNumHeadParts;
};

class BSFaceGenPendingHeadData;

extern bool BSFaceGenManager_bUseRaceMorph_uValue_str;
extern bool BSFaceGenManager_bUseCustomizationMorphs_uValue_str;

namespace BSVisit {
    enum BSVisitControl { kContinue, kStop };
    template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, F& arFunctor);
}

namespace BSFaceGenUtils {

class CopyToBackBufferFunctor {
public:
    CopyToBackBufferFunctor(bool abCopy) : bCopy(abCopy) {}
    bool bCopy;
};

namespace {
struct CopyOutHeadParts {
    CopyOutHeadParts(BSScrapArray<BGSHeadPart*>& arArray, uint32_t auiCount) : pArray(&arArray)
    {
        arArray.Reserve(arArray.size + auiCount);
    }
    BSScrapArray<BGSHeadPart*>* pArray;
};
}

void PrepareHeadPart(BSFaceGenNiNode* apNode, BGSHeadPart* apPart, const TESNPC* apNPC, bool abChargen);
void PrepareHeadForShaders(const BSScrapArray<BGSHeadPart*>& arHeadParts, BSFaceGenNiNode* apNode, TESNPC* apNPC, BSFaceGenPendingHeadData* apPendingHeadData);


struct ScaleFaceBonesFunctor {
    ScaleFaceBonesFunctor(TESNPC*& arpNPC) : rpNPC(arpNPC) {}
    TESNPC*& rpNPC;
    BSVisit::BSVisitControl operator()(NiAVObject* apChild) const
    {
        if (apChild->IsGeometry() && static_cast<BSGeometry*>(apChild)->spSkinInstance)
            rpNPC->ScaleFaceBones(static_cast<BSGeometry*>(apChild)->spSkinInstance);
        return BSVisit::kContinue;
    }
};

template <class F> inline void ForEachChild(BSFaceGenNiNode* apNode, const F& aFunctor)
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    for (uint32_t i = 0; eResult == BSVisit::kContinue && i < apNode->GetArrayCount(); ++i)
    {
        NiAVObject* pChild = apNode->GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
    }
}

bool CreateHeadForNPC(TESNPC* apNPC, NiPointer<BSFaceGenNiNode>& arspOutNodeSkinned, bool abChargen, bool abPrepareForShaders, BSFaceGenPendingHeadData* apPendingHeadData);

}

// src: PC_PDB_2019 0x14068afc0
bool BSFaceGenUtils::CreateHeadForNPC(TESNPC* apNPC, NiPointer<BSFaceGenNiNode>& arspOutNodeSkinned, bool abChargen, bool abPrepareForShaders, BSFaceGenPendingHeadData* apPendingHeadData)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x4d), false, 0, 0);
    bool bResult = false;
    if (apNPC->pFormRace->HasFaceGenHead())
    {
        BSFaceGenAnimationData* pAnimData = new (MemoryManager::Instance().Allocate(sizeof(BSFaceGenAnimationData), 0, false)) BSFaceGenAnimationData;
        arspOutNodeSkinned = new (MemoryManager::Instance().Allocate(0x190, 0x10, true)) BSFaceGenNiNode;
        arspOutNodeSkinned->SetName(HeadNodeNameC);
        arspOutNodeSkinned->SetAnimationData(pAnimData);
        arspOutNodeSkinned->SetFlag(false, 4);
        arspOutNodeSkinned->SetFlag(false, 0x10);

        BSScrapArray<BGSHeadPart*> flattenedHeadPartsA;
        if (apNPC->uiNumHeadParts)
        {
            CopyOutHeadParts copier(flattenedHeadPartsA, apNPC->uiNumHeadParts);
            apNPC->TESNPC_ForEachHeadPart_BSFaceGenUtils_CopyOutHeadParts(copier);
        }
        else
            apNPC->GenerateFlattenedHeadPartArray(flattenedHeadPartsA);

        {
            NiPointer<BSFaceGenNiNode> spNode(arspOutNodeSkinned);
            for (BSScrapArray<BGSHeadPart*>::iterator it = flattenedHeadPartsA.begin(), e = flattenedHeadPartsA.end(); it != e; ++it)
                PrepareHeadPart(spNode, *it, apNPC, abChargen);
        }

        apNPC->ApplyWeightFaceMorph(arspOutNodeSkinned);
        if (abChargen)
        {
            ForEachChild(arspOutNodeSkinned, ScaleFaceBonesFunctor(apNPC));
        }
        if (BSFaceGenManager_bUseCustomizationMorphs_uValue_str)
            apNPC->ApplyAllCustomizationMorphs(flattenedHeadPartsA, arspOutNodeSkinned);
        if (BSFaceGenManager_bUseRaceMorph_uValue_str || BSFaceGenManager_bUseCustomizationMorphs_uValue_str)
        {
            CopyToBackBufferFunctor copyFunctor(true);
            BSVisit::TraverseScenegraphGeometries(arspOutNodeSkinned, copyFunctor);
        }
        if (abPrepareForShaders && (!abChargen || !static_cast<bool>((apNPC->iFormFlags >> 14) & 1)))   // form flag 0x4000
            PrepareHeadForShaders(flattenedHeadPartsA, arspOutNodeSkinned, apNPC, apPendingHeadData);
        arspOutNodeSkinned->SetFlag(apNPC->iFormID == 7, 0x20);
        arspOutNodeSkinned->SetFlag(apNPC->GetSex() == SEX_FEMALE, 0x2000);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSFaceGenUtils_CreateHeadForNPC
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
