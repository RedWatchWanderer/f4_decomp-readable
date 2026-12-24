// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"

// @f4 0x1402be0a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSDismembermentExtraData_AnySeveredLimbObjectsForBodyPart {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BGSBodyPartDefs {
    // src: PC_PDB_2019 (name); values not needed here
    enum LIMB_ENUM { LIMB_NONE = -1 };
}

extern BSFixedString BSDismembermentLimbExtraData_sTag;   // the limb extra data's name

// src: PC_PDB_2019 (class key); only what this function needs
class NiObjectNET : public NiRefObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;   // 0x141b97a10
};

class NiAVObject : public NiObjectNET {
};

// src: RTTI (name); layout reasoned from its constructor's GEOMETRY_TYPE argument
class BSDismembermentLimbExtraData : public NiExtraData {
public:
    enum GEOMETRY_TYPE { kSevered = 6 };   // reasoned: the one type that does not count

    unsigned int uiPad18;
    GEOMETRY_TYPE eGeometryType;           // 0x1c
};

// Gamebryo's intrusive smart pointer.  src: PC_PDB_2019 (layout)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& ptr) : m_pObject(ptr.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

typedef BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> LimbObjectArray;

// The array's element iterator (BSTArray's own is not in the shared header).
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class A>
BSTArrayIterator<T> ArrayBegin(BSTArray<T, A>& arArray)
{
    T* pEntry = 0;
    if (arArray.size)
        pEntry = static_cast<T*>(arArray.QBuffer());
    return BSTArrayIterator<T>(pEntry);
}

template <class T, class A>
BSTArrayIterator<T> ArrayEnd(BSTArray<T, A>& arArray)
{
    T* pEntry = 0;
    if (arArray.size)
        pEntry = static_cast<T*>(arArray.QBuffer()) + arArray.size;
    return BSTArrayIterator<T>(pEntry);
}

// src: PC_PDB_2019 (class key, layout); only what this function needs
class BSDismembermentExtraData : public NiExtraData {
public:
    bool AnySeveredLimbObjectsForBodyPart(BGSBodyPartDefs::LIMB_ENUM aeBodyPart);

    LimbObjectArray LimbObjectsA[16];      // 0x18
};

// Whether any object kept for the body part is a severed limb piece.  src: PC_PDB_2019 0x1402be0a0
bool BSDismembermentExtraData::AnySeveredLimbObjectsForBodyPart(BGSBodyPartDefs::LIMB_ENUM aeBodyPart)
{
    bool bAny = false;
    LimbObjectArray& rObjects = LimbObjectsA[aeBodyPart];
    BSTArrayIterator<NiPointer<NiAVObject> > kIter = ArrayBegin(rObjects);
    BSTArrayIterator<NiPointer<NiAVObject> >& rIter = kIter;   // Q14: the loop runs through a reference, which keeps the iterator in its stack slot as the original does
    for (BSTArrayIterator<NiPointer<NiAVObject> > kEnd = ArrayEnd(rObjects); rIter != kEnd; ++rIter) {
        NiPointer<NiAVObject> spObject = *rIter;
        if (spObject) {
            BSDismembermentLimbExtraData* pData = static_cast<BSDismembermentLimbExtraData*>(spObject->GetExtraData(BSDismembermentLimbExtraData_sTag));
            if (pData) {
                BSDismembermentLimbExtraData::GEOMETRY_TYPE eType = pData->eGeometryType;
                if ((eType & ~6) == 0 && eType != BSDismembermentLimbExtraData::kSevered)
                    bAny = true;
            }
        }
    }
    return bAny;
}
}   // namespace ns_BSDismembermentExtraData_AnySeveredLimbObjectsForBodyPart
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
