#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "shared/HandleManager.h"
#include "types/BGSSaveLoadGame.h"

class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject {};
class BGSProjectile : public TESBoundObject {
public:
    ENUM_FORM_ID GetProjectileRefFormType();
};
class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandleRef() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned handle;
};
template<class T, class Handle = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) { handle = rhs.handle; }
};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->ReleaseHandleRef(); }
    NiPointer& operator=(T* other) {
        if (m_pObject != other) {
            T* old = m_pObject;
            if (other) other->IncRefCount();
            m_pObject = other;
            if (old) old->ReleaseHandleRef();
        }
        return *this;
    }
};
class ExtraDataList {
public:
    TESActorBase* GetLevCreaOriginalBase() const;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceComponents[0x90];
    OBJ_REFR data;
    char loadedData[0x10];
    ExtraDataList* spExtraList;
    const TESObjectREFR* AsActor() const { return cFormType == ACHR_ID ? this : 0; }
    void SetRefPersists(bool);
    void SetObjectReference(TESBoundObject* object) {
        struct VTable {
            void* formAndReferenceMethods[170];
            void (*SetObjectReference)(TESObjectREFR*, TESBoundObject*);
        };
        (*reinterpret_cast<VTable**>(this))->SetObjectReference(this, object);
    }
    static void* operator new(size_t) throw();
    static BSPointerHandle<TESObjectREFR> CreateReference(unsigned char, bool);
};
class Explosion : public TESObjectREFR {
public:
    char explosionData[0x600-sizeof(TESObjectREFR)];
    Explosion();
};
template<class T,class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T*);
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x14000ab60
template<class T,class Manager>
bool BSPointerHandleManagerInterface<T,Manager>::GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    unsigned bits = aHandle.handle;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<T*>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
            aHandle.handle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;
extern TESForm* TESForm_GetFormByNumericID(unsigned);
extern void SaveGameWarning(const char*, ...);
extern BGSSaveLoadGame* pSaveLoadGame;
extern void TESForm_SetInGameFormFlags(TESForm*, unsigned short, bool);
struct ReferenceInitialData {
    unsigned iLocationID;
    unsigned iBoundID;
    char placement[0x24];
    unsigned char cCreatedReferenceFlags;
};
class BGSSaveLoadInitialData {
public:
    static TESForm* CreateReference(unsigned aiFormID, ReferenceInitialData* apReferenceInitialData, TESForm* apPreExistingForm) throw();
};

// src: PC_PDB_2019 0x140cebd20
TESForm* BGSSaveLoadInitialData::CreateReference(unsigned aiFormID, ReferenceInitialData* apReferenceInitialData, TESForm* apPreExistingForm) throw()
{
    TESForm* form = apPreExistingForm ? apPreExistingForm : TESForm_GetFormByNumericID(aiFormID);
    TESBoundObject* pbound = dynamic_cast<TESBoundObject*>(TESForm_GetFormByNumericID(apReferenceInitialData->iBoundID));
    if (!pbound) {
        SaveGameWarning("Bound object %08X no longer exists.  Reference %08X will not be created.", apReferenceInitialData->iBoundID, aiFormID);
        return 0;
    }
    if (form) {
        const TESObjectREFR* pref = form->IsReference();
        if (!pref || (pref->data.pObjectReference != pbound &&
            (!pref->AsActor() || pref->spExtraList->GetLevCreaOriginalBase() != pbound))) {
            pSaveLoadGame->ClearForm(form);
            form = 0;
        }
    }
    unsigned char ccreatedType = apReferenceInitialData->cCreatedReferenceFlags;
    if (!form) {
        NiPointer<TESObjectREFR> spref;
        unsigned erefType = 0x40;
        switch (pbound->cFormType) {
        case 0x2d: erefType = 0x41; break;
        case 0x33: erefType = static_cast<BGSProjectile*>(pbound)->GetProjectileRefFormType(); break;
        case 0x34: erefType = 0x49; break;
        case 0x5a:
            spref = new Explosion;
            ReferenceHandles::CreateHandle(spref.m_pObject);
            break;
        }
        if (ccreatedType & 4) erefType = 0x1c;
        if (ccreatedType & 3) {
            if (!spref.m_pObject) {
                BSPointerHandle<TESObjectREFR> href = TESObjectREFR::CreateReference(static_cast<unsigned char>(erefType), true);
                ReferenceHandles::GetSmartPointer(href, spref);
            }
            spref.m_pObject->SetObjectReference(pbound);
            spref.m_pObject->SetFormID(aiFormID, true);
            form = spref.m_pObject;
        } else {
            SaveGameWarning("Invalid created reference type %u for form %08X with bound object %08X in location %08X",
                            ccreatedType, aiFormID, apReferenceInitialData->iBoundID, apReferenceInitialData->iLocationID);
        }
    }
    if (form && (ccreatedType & 2)) {
        static_cast<TESObjectREFR*>(form)->SetRefPersists(true);
        TESForm_SetInGameFormFlags(form, 0x40, (ccreatedType & 8) != 0);
    }
    if (form) form->iFormFlags |= 0x200000;
    return form;
}
