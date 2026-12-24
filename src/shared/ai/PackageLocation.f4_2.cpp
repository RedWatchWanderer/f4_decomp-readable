// Functions of shared/ai/PackageLocation in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Actor.h"

// @f4 0x140727110
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PackageLocation_AllocateLocation {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct AITargetContext;
class BGSKeyword;
class BGSLocation;
class BGSPackageDataList;
class BGSPrimitive;
class IPackageData;
class TESObjectCELL;
class TESWorldSpace;

// The editor query follows three additional reference slots after the form methods.
class EditorReference : public TESObjectREFR {
public:
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual bool GetEditorLocation(NiPoint3* point, NiPoint3* angle, TESForm*& pform, void* pPrefCell);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class IAIWorldLocation { public: virtual ~IAIWorldLocation(); };
class BGSAIWorldLocationPrimitive : public IAIWorldLocation {};
class BGSAIWorldLocationRefRadius : public IAIWorldLocation {};
class BGSAIWorldLocationPointRadius : public IAIWorldLocation {};
class BGSAIWorldLocationInteriorCell : public IAIWorldLocation {};

class TESQuest {
public:
    BGSLocation* GetAliasedLoc(unsigned aiAliasID) const;
    Handle GetAliasedRef(unsigned aiAliasID) const;
    Handle GetAliasCollectionRef(unsigned auiAliasID, int aiIndex) const;
};

class BGSLocation {
public:
    char locationData[0x70];
    Handle worldMarkerHandle;
};

class IPackageData { public: virtual ~IPackageData(); };
class PackageDataHolder {
public:
    virtual ~PackageDataHolder();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual Handle GetRefHandle(AITargetContext* targContext) = 0;
};
class BGSPackageDataLocation : public PackageDataHolder, public IPackageData {};

struct AITargetContext {
    TESObjectREFR* ref;
    TESQuest* quest;
};

struct AIWorldLocationContext {
    // Location queries need the extended virtual interface of the context reference.
    EditorReference* ref;
    BGSPackageDataList* packageData;
    TESQuest* quest;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *ref) : m_pObject(ref) { if (ref) ref->IncRefCount(); }
  operator T*() const { return m_pObject; }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);
extern BGSPrimitive* ExtraDataList_GetPrimitive(ExtraDataList const* self);
extern BGSAIWorldLocationPrimitive* BGSAIWorldLocationPrimitive_Allocate(const NiPointer<TESObjectREFR>& aspRef);
extern BGSAIWorldLocationRefRadius* BGSAIWorldLocationRefRadius_Allocate_NiPointer_TESObjectREFR_float(const NiPointer<TESObjectREFR>& aspRef, float afRadius);
extern TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR const* self, BGSKeyword* apKeyword);
extern void Actor_RememberPackageStartLocation(Actor* self);
// The first location query supplies the world-space argument, the next supplies the cell.
extern TESWorldSpace* TESObjectREFR_GetPackageStartLocationWorld(TESObjectREFR* self);
extern TESObjectCELL* TESObjectREFR_GetPackageStartLocationInteriorCell(TESObjectREFR* self);
extern const NiPoint3& TESObjectREFR_GetPackageStartLocationCoord(TESObjectREFR* self);
extern BGSAIWorldLocationPointRadius* BGSAIWorldLocationPointRadius_Allocate_NiPoint3_TESObjectCELL_TESWorldSpace_float(const NiPoint3& arPoint, TESObjectCELL* apParentCell, TESWorldSpace* apWorldSpace, float afRadius);
extern BGSAIWorldLocationInteriorCell* BGSAIWorldLocationInteriorCell_Allocate(TESObjectCELL* apCell);
extern IPackageData* BGSPackageDataList_GetByUID(BGSPackageDataList const* self, unsigned char aiUid);
extern BGSAIWorldLocationPointRadius* BGSAIWorldLocationPointRadius_Allocate_NiPoint3_TESObjectCELL_TESWorldSpace_float_float(const NiPoint3& arPoint, TESObjectCELL* apParentCell, TESWorldSpace* apWorldSpace, float afRadius, float afOrientation);

extern __declspec(thread) unsigned etMemContextS_2;
extern NiPoint3 NiPoint3_ZERO_2;
extern float fAIDistanceRadiusMinLocation_uValue_str;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned next) : previous(etMemContextS_2) { etMemContextS_2 = next; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const = 0;
};

class PackageLocation : public IAIWorldLocationHandle {
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
    unsigned GetRadius() const {
        switch (eLocType) {
        case -1:
        case 1:
        case 13:
            return 0;
        default:
            return iRad;
        }
    }
    static ExtraDataList *GetExtraList(TESObjectREFR *ref) {
        return ref->spExtraList.pPtr;
    }
    const IAIWorldLocation* AllocateRef(const NiPointer<TESObjectREFR>& spref) const {
        if (ExtraDataList_GetPrimitive(GetExtraList(spref)))
            return BGSAIWorldLocationPrimitive_Allocate(spref);
        return BGSAIWorldLocationRefRadius_Allocate_NiPointer_TESObjectREFR_float(spref, (float)GetRadius());
    }
    __forceinline void AllocateFromHandle(const IAIWorldLocation*& result, const Handle& handle) const {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spref);
        if (spref)
            result = AllocateRef(spref);
    }
    __forceinline void AllocateFromHandleNoPrimitive(const IAIWorldLocation*& result, const Handle& handle) const {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spref);
        if (spref)
            result = BGSAIWorldLocationRefRadius_Allocate_NiPointer_TESObjectREFR_float(spref, (float)GetRadius());
    }
    char eLocType;
    unsigned iRad;
    unsigned uiRefCollectionIndex;
    union {
        TESForm* pObject;
        unsigned iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        unsigned uiAliasID;
        unsigned char uiPackDataUID;
    };
};

// src: PC_PDB_2019 0x140727110
const IAIWorldLocation* PackageLocation::AllocateLocation(AIWorldLocationContext& arContext) const {
    MemoryContext scope(0x70);
    const IAIWorldLocation* result = 0;
    switch (eLocType) {
    case 0: {
        Handle handle;
        handle.iBits = iRefHandle;
        AllocateFromHandle(result, handle);
        break;
    }
    case 6: {
        BGSKeyword* keyword = eLocType == 6 ? (BGSKeyword*)pLocForm : 0;
        NiPointer<TESObjectREFR> spref(TESObjectREFR_GetLinkedRef(arContext.ref, keyword));
        if (spref)
            result = AllocateRef(spref);
        break;
    }
    case 2: {
        TESObjectREFR* ref = arContext.ref;
        Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor)
            Actor_RememberPackageStartLocation(actor);
        float rad = (float)GetRadius();
        float radius = rad > fAIDistanceRadiusMinLocation_uValue_str ? rad : fAIDistanceRadiusMinLocation_uValue_str;
        TESWorldSpace* ws = TESObjectREFR_GetPackageStartLocationWorld(ref);
        TESObjectCELL* cell = TESObjectREFR_GetPackageStartLocationInteriorCell(ref);
        result = BGSAIWorldLocationPointRadius_Allocate_NiPoint3_TESObjectCELL_TESWorldSpace_float(TESObjectREFR_GetPackageStartLocationCoord(ref), cell, ws, radius);
        break;
    }
    case 3: {
        NiPoint3 point = NiPoint3_ZERO_2;
        NiPoint3 angle = NiPoint3_ZERO_2;
        TESForm* pform = 0;
        if (arContext.ref->GetEditorLocation(&point, &angle, pform, 0) && pform) {
            TESObjectCELL* cell = 0;
            TESWorldSpace* ws = 0;
            if (pform->cFormType == 0x3f)
                cell = (TESObjectCELL*)pform;
            else
                ws = (TESWorldSpace*)pform;
            float rad = (float)GetRadius();
            float radius = rad > fAIDistanceRadiusMinLocation_uValue_str ? rad : fAIDistanceRadiusMinLocation_uValue_str;
            result = BGSAIWorldLocationPointRadius_Allocate_NiPoint3_TESObjectCELL_TESWorldSpace_float_float(point, cell, ws, radius, angle.z);
        }
        break;
    }
    case 1:
        if (eLocType == 1 && pCell)
            result = BGSAIWorldLocationInteriorCell_Allocate(pCell);
        break;
    case 8:
    case 9:
    case 14: {
        TESQuest* quest = arContext.quest;
        if (quest) {
            if (eLocType == 9) {
                BGSLocation* loc = quest->GetAliasedLoc(uiAliasID);
                if (loc)
                    AllocateFromHandle(result, Handle(loc->worldMarkerHandle));
            } else if (eLocType == 8) {
                AllocateFromHandle(result, quest->GetAliasedRef(uiAliasID));
            } else if (eLocType == 14) {
                AllocateFromHandle(result, quest->GetAliasCollectionRef(uiAliasID, uiRefCollectionIndex));
            }
            if (result)
                break;
            NiPointer<TESObjectREFR> sprefSelf(arContext.ref);
            result = BGSAIWorldLocationRefRadius_Allocate_NiPointer_TESObjectREFR_float(sprefSelf, (float)GetRadius());
        } else {
            NiPointer<TESObjectREFR> sprefSelf(arContext.ref);
            result = BGSAIWorldLocationRefRadius_Allocate_NiPointer_TESObjectREFR_float(sprefSelf, (float)GetRadius());
        }
        break;
    }
    case 11: {
        // The package lookup returns the secondary interface, one pointer past the holder.
        IPackageData* pdata = BGSPackageDataList_GetByUID(arContext.packageData, uiPackDataUID);
        BGSPackageDataLocation* pform = pdata ? static_cast<BGSPackageDataLocation*>(pdata) : 0;
        AITargetContext targContext;
        targContext.ref = arContext.ref;
        targContext.quest = arContext.quest;
        AllocateFromHandleNoPrimitive(result, pform->GetRefHandle(&targContext));
        break;
    }
    case 12: {
        NiPointer<TESObjectREFR> sprefSelf(arContext.ref);
        result = BGSAIWorldLocationRefRadius_Allocate_NiPointer_TESObjectREFR_float(sprefSelf, (float)GetRadius());
        break;
    }
    case 13: {
        NiPoint3 point = NiPoint3_ZERO_2;
        NiPoint3 angle = NiPoint3_ZERO_2;
        TESForm* pform = 0;
        if (arContext.ref->GetEditorLocation(&point, &angle, pform, 0) && pform) {
            if (pform->cFormType == 0x3f) {
                result = BGSAIWorldLocationInteriorCell_Allocate((TESObjectCELL*)pform);
            } else {
                float rad = (float)GetRadius();
                float radius = rad > fAIDistanceRadiusMinLocation_uValue_str ? rad : fAIDistanceRadiusMinLocation_uValue_str;
                result = BGSAIWorldLocationPointRadius_Allocate_NiPoint3_TESObjectCELL_TESWorldSpace_float_float(point, 0, (TESWorldSpace*)pform, radius, angle.z);
            }
        }
        break;
    }
    }
    return result;
}
}   // namespace ns_PackageLocation_AllocateLocation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
