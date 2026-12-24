// Functions of gamebryo/corelibs/nianimation/NiSequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiObject.h"

// @f4 0x141c44fb0
namespace ns_NiSequence_dtor {
void NiFree_NiMemoryDefines(void* pvMemory);

extern volatile long NiRefObject_ms_uiObjects;

class NiRefObject
{
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject() {}
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    static void IncRef(T*& rpObject)
    {
        if (rpObject)
            rpObject->IncRefCount();
    }

    NiPointer(const NiPointer& kPtr)
    {
        T* pObject = kPtr.m_pObject;
        IncRef(pObject);
        m_pObject = pObject;
    }

    static void DecRef(T*& rpObject)
    {
        if (rpObject)
            rpObject->DecRefCount();
    }

    ~NiPointer()
    {
        T* pObject = m_pObject;
        DecRef(pObject);
    }

    operator T*() const { return m_pObject; }

    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
class NiTMallocInterface
{
public:
    static void Deallocate(T* pArray) { NiFree_NiMemoryDefines(pArray); }
};

template <class T>
class NiTNewInterface
{
public:
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTArray
{
public:
    virtual ~NiTArray() { TAlloc::Deallocate(m_pBase); }

    unsigned short GetSize() const { return m_usSize; }

    __forceinline T RemoveAt(unsigned int uiIndex)
    {
        if (uiIndex >= m_usSize)
            return T(0);

        T element = m_pBase[uiIndex];
        m_pBase[uiIndex] = T(0);

        if (element != T(0))
            m_usESize--;

        if (uiIndex == (unsigned short)(m_usSize - 1))
            m_usSize--;

        return element;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiTransformController : public NiObject
{
};

class NiTextKeyExtraData : public NiObject
{
};

class NiSequence : public NiObject
{
public:
    virtual ~NiSequence();

    char* m_pcName;
    NiTPrimitiveArray<char*> m_kObjectName;
    NiTObjectArray<NiPointer<NiTransformController> > m_kCtrl;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    unsigned int m_uiTextKeyReference;
};

// src: PC_PDB_2019 0x141c44fb0
NiSequence::~NiSequence()
{
    NiFree_NiMemoryDefines(m_pcName);

    for (unsigned int ui = 0; ui < m_kCtrl.GetSize(); ui++)
    {
        m_kCtrl.RemoveAt(ui);
        char* pcName = m_kObjectName.RemoveAt(ui);
        NiFree_NiMemoryDefines(pcName);
    }
}
}   // namespace ns_NiSequence_dtor

// @f4 0x141c451f0
namespace ns_NiSequence_CreateFromKFFile_NiStream {
// src: PC_PDB_2019 NiRTTI
class NiRTTI {
public:
    const char* m_pcName;   // 0x0
    const NiRTTI* m_pkBaseRTTI;   // 0x8
};

// src: PC_PDB_2019 NiObject
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;   // src: PC_PDB_2019 0x141ba4a90 (vftable slot 2)
    bool IsKindOf(const NiRTTI* pkRTTI) const   // src: reasoned (walk the RTTI chain to the base)
    {
        const NiRTTI* pkCheck = GetRTTI();   // src: reasoned
        while (pkCheck) {
            if (pkCheck == pkRTTI)
                return true;
            pkCheck = pkCheck->m_pkBaseRTTI;
        }
        return false;
    }
    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)   // src: reasoned (null check, then the chain walk)
    {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
};

// src: PC_PDB_2019 NiPointer<NiSequence>
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)   // src: reasoned
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()   // src: reasoned
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)   // src: reasoned (add the new reference, store, drop the old one)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;   // src: reasoned
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& spObject) { return *this = spObject.m_pObject; }   // src: reasoned
    operator T*() const { return m_pObject; }   // src: reasoned
    T* operator->() const { return m_pObject; }   // src: reasoned
    T* m_pObject;   // 0x0
};

template <class T> class NiTNewInterface;   // src: PC_PDB_2019 (template argument of NiTLargeArray)
template <class T> class NiTMallocInterface;   // src: PC_PDB_2019 (template argument of NiTLargeArray)

// src: PC_PDB_2019 NiTLargeArray<NiPointer<NiObject>,NiTNewInterface<NiPointer<NiObject> > >
template <class T, class TAlloc>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray();   // src: reasoned (the PDB class layout has a vftable pointer at 0x0)
    unsigned int GetSize() const { return m_uiSize; }   // src: reasoned
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }   // src: reasoned
    T* m_pBase;   // 0x8
    unsigned int m_uiMaxSize;   // 0x10
    unsigned int m_uiSize;   // 0x14
    unsigned int m_uiESize;   // 0x18
    unsigned int m_uiGrowBy;   // 0x1c
};

// src: PC_PDB_2019 NiTLargeObjectArray<NiPointer<NiObject> >
template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> > {
};

// src: PC_PDB_2019 NiTLargePrimitiveArray<unsigned int>
template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> > {
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocator<32> (size 0x28)
template <> class BSTSmallArrayHeapAllocator<32> {
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[0x28];   // 0x0: unnamed type in the PDB (no record); its bytes up to the next field
};

// src: PC_PDB_2019 BSTSmallArray<NiObjectGroup *,4>
template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

class NiObjectGroup;   // src: PC_PDB_2019 (NiStream::m_kGroups element)
class NiSearchPath;   // src: PC_PDB_2019 (NiStream::m_pkSearchPath)

// src: PC_PDB_2019 BSStreamHeader
struct BSStreamHeader {
    unsigned int uiVersion;   // 0x0
    char pAuthor[64];   // 0x4
    char pProcessScript[64];   // 0x44
    char pExportScript[64];   // 0x84
    char pMaxFilePath[260];   // 0xc4
};

// src: PC_PDB_2019 NiStream (fields up to m_kTopObjects)
class NiStream {
public:
    virtual ~NiStream();   // src: reasoned (the PDB class layout has a vftable pointer at 0x0)
    unsigned int GetObjectCount() const { return m_kTopObjects.GetSize(); }   // src: reasoned
    NiObject* GetObjectAt(unsigned int uiIndex) const { return m_kTopObjects.GetAt(uiIndex); }   // src: reasoned

    BSStreamHeader m_BSStreamHeader;   // 0x8
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;   // 0x1d0
    unsigned int m_uiNifFileVersion;   // 0x200
    unsigned int m_uiNifFileUserDefinedVersion;   // 0x204
    char m_acFileName[260];   // 0x208
    bool m_bSaveLittleEndian;   // 0x30c
    bool m_bSourceIsLittleEndian;   // 0x30d
    NiSearchPath* m_pkSearchPath;   // 0x310
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;   // 0x318
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;   // 0x338
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;   // 0x358
};

// src: PC_PDB_2019 NiSequence
class NiSequence : public NiObject {
public:
    static void CreateFromKFFile(const NiStream& kStream, unsigned int uiIndex, NiPointer<NiSequence>& aspSequence, const char* pcSequenceName);
protected:
    void SetName(const char* pcName);   // src: map (parameter name src: reasoned)
};

// NiSequence::ms_RTTI (the RTTI the cast walks against; no map name)
extern "C" const NiRTTI NiSequence_ms_RTTI;

// src: PC_PDB_2019 0x141c451f0
void NiSequence::CreateFromKFFile(const NiStream& kStream, unsigned int uiIndex, NiPointer<NiSequence>& aspSequence, const char* pcSequenceName)
{
    if (uiIndex >= kStream.GetObjectCount()) {
        aspSequence = 0;
        return;
    }
    NiObject* pkObject = kStream.GetObjectAt(uiIndex);   // src: reasoned
    NiPointer<NiSequence> spSequence;   // src: reasoned; Q14: declared empty then assigned (not initialised), which gives the game's registers
    spSequence = pkObject ? (NiObject::IsKindOf(&NiSequence_ms_RTTI, pkObject) ? static_cast<NiSequence*>(pkObject) : 0) : 0;   // Q14: a null test before the kind test sends a null object straight to the clear path, as the game's code does
    if (spSequence) {
        if (pcSequenceName)
            spSequence->SetName(pcSequenceName);
        aspSequence = spSequence;
    } else {
        aspSequence = 0;
    }
}
}   // namespace ns_NiSequence_CreateFromKFFile_NiStream

// @f4 0x141c460e0
namespace ns_NiTArray_SetSize_NiTransformController {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiTransformController : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Changes the capacity: items past the new size are released, the rest are moved to a new block.
// src: PC_PDB_2019 0x141c460e0
template <>
void NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController> > >::SetSize(unsigned int newSize)
{
    uint16_t newMax = static_cast<uint16_t>(newSize);
    if (newMax == maxSize) {
        return;
    }
    if (newMax < size) {
        for (uint16_t i = newMax; i < size; i++) {
            if (base[i] != NiPointer<NiTransformController>(0)) {
                base[i] = NiPointer<NiTransformController>(0);
                emptyCount--;
            }
        }
        size = newMax;
    }
    NiPointer<NiTransformController>* saved = base;
    maxSize = newMax;
    if (newMax) {
        base = NiTNewInterface<NiPointer<NiTransformController> >::Allocate(maxSize);
        for (uint16_t i = 0; i < size; i++) {
            base[i] = saved[i];
        }
        for (uint16_t i = size; i < maxSize; i++) {
            base[i] = NiPointer<NiTransformController>(0);
        }
    } else {
        base = 0;
    }
    NiTNewInterface<NiPointer<NiTransformController> >::Deallocate(saved);
}
}   // namespace ns_NiTArray_SetSize_NiTransformController
