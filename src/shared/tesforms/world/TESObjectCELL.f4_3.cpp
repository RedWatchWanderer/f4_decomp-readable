// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BGSLocalizedString.h"
#include "BSHandleRefObject.h"
#include "shared/SetForEachConstShimFunctor.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSLightingTemplate.h"
#include "types/INTERIOR_DATA.h"
#include "types/LOADED_CELL_DATA.h"

// @f4 0x1403add60  shared/tesforms/world/TESObjectCELL.cpp:1524
namespace ns_TESObjectCELL_InitItem {
class TESFile;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class BSExtraData;

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator*=(float afScalar)
    {
        x *= afScalar;
        y *= afScalar;
        z *= afScalar;
        return *this;
    }
};

struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];

    NiMatrix3() {}
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int i = 0; i < 3; ++i) {
            const NiPoint4& source = other.m_pEntry[i];
            m_pEntry[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 r;
        r.x = m_pEntry[0].x * pt.x + m_pEntry[1].x * pt.y + m_pEntry[2].x * pt.z;
        r.y = m_pEntry[0].y * pt.x + m_pEntry[1].y * pt.y + m_pEntry[2].y * pt.z;
        r.z = m_pEntry[0].z * pt.x + m_pEntry[1].z * pt.y + m_pEntry[2].z * pt.z;
        return r;
    }
};

extern const NiPoint3 NiPoint3_UNIT_Y;      // NiPoint3::UNIT_Y


extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self);

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }

    BSReadWriteLock* pLock;
};

class BaseExtraList {
public:
    BSExtraData* pHead;
    void* ppTail;
    void* pFlags;
};

extern BSExtraData* BaseExtraList_GetExtraData(const BaseExtraList* self, unsigned char acType);
extern void ExtraDataList_InitItem(class ExtraDataList* self, TESForm* apOwner);
extern void ExtraDataList_SetNorthRotation(class ExtraDataList* self, float afVal);
extern void ExtraDataList_SetWaterCurrentLinearVelocity(class ExtraDataList* self, const NiPoint3& arVelocity);

class ExtraDataList {
public:
    void* pRefCount;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;

    BSExtraData* GetExtraData(unsigned char acType) const
    {
        BSAutoReadLock kLocker(ExtraRWLock);
        return BaseExtraList_GetExtraData(&ExtraData, acType);
    }
};


extern void BGSLocalizedString_SetString(BGSLocalizedString* self, const char* apData);

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }
};

extern void TESForm_SetInitialized(TESForm* self, bool abInit);
extern TESFile* TESForm_GetFile(const TESForm* self, int aiIndex);
extern void TESForm_AddCompileIndex(unsigned int& aiID, TESFile* apFile);
extern TESForm* TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern void TESForm_InitItem(TESForm* self);
extern bool TESFile_GetMaster(const TESFile* self);


class TESFullName {
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual uint32_t GetFullNameLength() const;
    virtual const char* GetFullName() const;

    BGSLocalizedString cFullName;
};


class TESBoundObject;

class TESObjectREFR : public TESForm {
public:
    BSHandleRefObject handleRef;                               // 20
    char pad30[0x90];
    NiPoint3 angle;                                            // c0
    float padCC;
    NiPoint3 location;                                         // d0
    float padDC;
    TESBoundObject* pObjectReference;                          // e0

    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }
};

class Actor : public TESObjectREFR {};

extern NiMatrix3& TESObjectREFR_GetOrientation(const TESObjectREFR* self, NiMatrix3& arRot);
extern float TESObjectREFR_GetScale(const TESObjectREFR* self);

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (apObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class NavMesh : public TESForm {
public:
    void* pChildCell;
    void* pNavmeshVtbl;
    volatile long uiRefCount;                                  // 30
};

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }
    operator T*() const { return pPtr; }
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class NavMeshArray {
public:
    NavMesh** NavMeshes_pBuffer;
    uint32_t NavMeshes_iAllocSize;
    uint32_t pad0C;
    uint32_t NavMeshes_iSize;

    uint32_t GetSize() const { return NavMeshes_iSize; }
    __forceinline BSTSmartPointer<NavMesh> GetAt(uint32_t auiIndex) const
    {
        BSAutoReadLock kLocker(NavMeshArray_ArrayAccessLock);
        NavMesh* pMesh;
        if (auiIndex >= NavMeshes_iSize)
            pMesh = 0;
        else
            pMesh = NavMeshes_pBuffer[auiIndex];
        return BSTSmartPointer<NavMesh>(pMesh);
    }
};

class TESWorldSpace {
public:
    char pad00[0x88];
    uint8_t cFlags;                                            // 88
    char pad89[0x2b8 - 0x89];
    float fNorthRotation;                                      // 2b8

    void SetNorthRotation(float afRotation) { fNorthRotation = afRotation; }
};

class BGSSaveLoadGame {
public:
    char pad00[0x360];
    uint32_t iGlobalFlags;                                          // 360

    bool TestFlag(uint32_t auiBit) const { return (iGlobalFlags >> auiBit) & 1; }
};

extern void BGSSaveLoadGame_LoadCell(BGSSaveLoadGame* self, TESObjectCELL* apCell, BGSLoadFormBuffer& arBuffer);
extern bool BGSSaveLoadGame_LoadForm_BGSLoadFormBuffer(BGSSaveLoadGame* self, TESForm* apForm, BGSLoadFormBuffer& arBuffer);

extern BGSSaveLoadGame* pSaveLoadGame;
extern bool bUseCombinedObjects_uValue_str;
extern TESBoundObject* pNorthMarker;     // north marker
extern TESBoundObject* pCellWaterCurrentMarker;     // water current marker

extern __declspec(thread) unsigned etMemContextS;
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;

class MemoryContext {
public:
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }

    unsigned previous;
};

static inline bool SetThreadAllowChanges(bool abValue)
{
    bool bOld = !(BGSSaveLoadGame_iThreadSpecificFlags & 1);
    if (!abValue)
        BGSSaveLoadGame_iThreadSpecificFlags |= 1;
    else
        BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    return bOld;
}

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);

extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];       // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];       // BSTArrayBase::IAllocatorFunctor vtable

struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSScrapArray {
public:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    BSScrapArray()
    {
        allocator.pScrapHeap = 0;
        allocator.pBuffer = 0;
        allocator.uiAllocSize = 0;
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray()
    {
        if (allocator.pBuffer) {
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
    uint32_t size() const { return base.size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(allocator.pBuffer)[auiIndex]; }
    void Add(const T& arItem)
    {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t uiIndex = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                 allocator.uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (uiIndex != 0xffffffff) {
            T* pItem = &static_cast<T*>(allocator.pBuffer)[uiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
};

struct RefVisitor {
    void operator()(TESObjectREFR* apRef) const;
};


extern void BSTScatterTableBase_ForEachImpl_lambda_e6907606(const class RefSet* self, const void* aFunctor);

class RefSet {
public:
    char pad00[8];

    template <class F>
    void ForEach(const F& aFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim(aFunctor);
        BSTScatterTableBase_ForEachImpl_lambda_e6907606(this, &kShim);
    }
};

class BSExtraData {
public:
    char pad00[0x68];
    RefSet kRefs;                                              // 68
};

class TESObjectLAND;
class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;                                // 30
    BSSpinLock GrassTaskLock;                                  // 38
    uint16_t sCellFlags;                                       // 40
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;                                // 48
    INTERIOR_DATA* pCellData;                                           // 50
    TESObjectLAND* pCellLand;                                           // 58
    float fWaterHeight;                                        // 60
    NavMeshArray* pNavMeshes;                                  // 68
    NiPointer<TESObjectREFR>* ReferencesA_pBuffer;                               // 70
    uint32_t ReferencesA_iAllocSize;
    uint32_t pad7C;
    uint32_t ReferencesA_iSize;                                 // 80
    uint32_t pad84;
    void* spAutoWater;                                         // 88
    char WaterSet[0x30];                                       // 90
    BSSpinLock kSpinLock;                                      // c0
    TESWorldSpace* pWorldSpace;                                // c8
    LOADED_CELL_DATA* pLoadedData;                                         // d0
    BGSLightingTemplate* pLightingTemplate;                    // d8

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    void CellRefLockExit() { kSpinLock.Unlock(); }

    void InitItem(BGSLoadFormBuffer& arBuffer);
};

extern void TESObjectCELL_ReAddCombinedObjectRefs(TESObjectCELL* self);
extern void TESObjectCELL_CellRefLockEnter(TESObjectCELL* self);
extern TESWorldSpace* TESObjectCELL_GetWorldSpace(const TESObjectCELL* self);

// src: PC_PDB_2019 0x1403add60
void TESObjectCELL::InitItem(BGSLoadFormBuffer& arBuffer)
{
    MemoryContext kContext(0x67);

    if (!IsInitialized()) {
        ExtraDataList_InitItem(spExtraList, this);
        if (!IsInterior()) {
            MemoryContext kNameContext(0x62);
            BGSLocalizedString_SetString(&cFullName, 0);
        }
        TESForm_SetInitialized(this, true);
        if (GetFullName())
            GetFullName();

        unsigned int uitempint = static_cast<unsigned int>(reinterpret_cast<size_t>(pLightingTemplate));
        if (uitempint) {
            TESForm_AddCompileIndex(uitempint, TESForm_GetFile(this, -1));
            pLightingTemplate = dynamic_cast<BGSLightingTemplate*>(TESForm_GetFormByNumericID(uitempint));
        }
    }

    bool bAllowChanges = SetThreadAllowChanges(false);
    if (!pSaveLoadGame->TestFlag(1)) {
        bool bAllow = SetThreadAllowChanges(false);
        BGSSaveLoadGame_LoadCell(pSaveLoadGame, this, arBuffer);
        SetThreadAllowChanges(bAllow);
    }

    if (bUseCombinedObjects_uValue_str) {
        if (TESForm_GetFile(this, -1) && !TESFile_GetMaster(TESForm_GetFile(this, -1))) {
            TESObjectCELL_ReAddCombinedObjectRefs(this);
        } else {
            BSExtraData* pExtra = spExtraList->GetExtraData(0xc5);
            if (pExtra) {
                pExtra->kRefs.ForEach(RefVisitor());
            }
        }
    }

    TESObjectCELL_CellRefLockEnter(this);
    BSScrapArray<Actor*> initactorsA;
    for (int i = ReferencesA_iSize - 1; i >= 0; --i) {
        NiPointer<TESObjectREFR> spRef(ReferencesA_pBuffer[i].m_pObject);
        if (spRef) {
            if (!spRef->IsInitialized()) {
                Actor* pActor = spRef->cFormType == ACHR_ID ? static_cast<Actor*>(spRef.m_pObject) : 0;
                if (pActor) {
                    initactorsA.Add(pActor);
                } else {
                    TESForm_InitItem(spRef);
                    if (!BGSSaveLoadGame_LoadForm_BGSLoadFormBuffer(pSaveLoadGame, spRef, arBuffer))
                        spRef->iFormFlags &= ~0x200000u;
                }
            }

            if (spRef->pObjectReference == pNorthMarker) {
                if (IsInterior()) {
                    ExtraDataList_SetNorthRotation(spExtraList, spRef->angle.z * -1.0f);
                } else if (TESObjectCELL_GetWorldSpace(this) && (TESObjectCELL_GetWorldSpace(this)->cFlags & 0x40)) {
                    TESObjectCELL_GetWorldSpace(this)->SetNorthRotation(spRef->angle.z * -1.0f);
                }
            }

            if (spRef->pObjectReference == pCellWaterCurrentMarker) {
                NiMatrix3 orient;
                orient = TESObjectREFR_GetOrientation(spRef, orient);
                NiPoint3 vec;
                vec = orient * NiPoint3_UNIT_Y;
                vec *= TESObjectREFR_GetScale(spRef);
                ExtraDataList_SetWaterCurrentLinearVelocity(spExtraList, vec);
            }
        }
    }
    CellRefLockExit();

    for (uint32_t i = 0; i < initactorsA.size(); ++i) {
        NiPointer<TESObjectREFR> spActor(initactorsA[i]);
        if (spActor) {
            TESForm_InitItem(spActor);
            if (!BGSSaveLoadGame_LoadForm_BGSLoadFormBuffer(pSaveLoadGame, spActor, arBuffer))
                spActor->iFormFlags &= ~0x200000u;
        }
    }

    if (pNavMeshes) {
        for (uint32_t i = 0;; ++i) {
            NavMeshArray* pArray = pNavMeshes;
            if (i >= pArray->GetSize())
                break;
            BSTSmartPointer<NavMesh> spNavMesh(pArray->GetAt(i));
            TESForm_InitItem(spNavMesh);
            BGSSaveLoadGame_LoadForm_BGSLoadFormBuffer(pSaveLoadGame, spNavMesh, arBuffer);
        }
    }

    SetThreadAllowChanges(bAllowChanges);
}
}   // namespace ns_TESObjectCELL_InitItem
