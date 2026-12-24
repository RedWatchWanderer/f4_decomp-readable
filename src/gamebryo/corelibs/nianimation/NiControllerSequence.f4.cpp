// Functions of gamebryo/corelibs/nianimation/NiControllerSequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <float.h>
#include "BSTArray_inst.h"
#include <stdlib.h>
#include <new>
#include "NiExtraData.h"
#include <stddef.h>
#include <string.h>

// @f4 0x141c11d00
namespace ns_NiControllerSequence_CreateClone {
// MemoryManager::UpdateInitState (protected static).
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS_2;

struct SavedContext {
    uint32_t value;
};

class NiCloningProcess;

class NiObject {
public:
    virtual ~NiObject();
};

class NiControllerSequence : public NiObject {
protected:
    NiControllerSequence();

public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiControllerSequence* pkDest, NiCloningProcess& kCloning);

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* memory);

    uint8_t unk08[0xb8 - 8];
};

// src: PC_PDB_2019 0x141c11d00
NiObject* NiControllerSequence::CreateClone(NiCloningProcess& kCloning)
{
    SavedContext saved = { etMemContextS_2 };
    etMemContextS_2 = 0x74;
    NiControllerSequence* pkClone = new NiControllerSequence;
    CopyMembers(pkClone, kCloning);
    etMemContextS_2 = saved.value;
    return pkClone;
}
}   // namespace ns_NiControllerSequence_CreateClone

// @f4 0x141c121f0
namespace ns_NiControllerSequence_LoadBinary {
class BSFixedString {
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();

    void* pData;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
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

    static void* operator new[](size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete[](void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

    T* m_pObject;
};

class NiObject;

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned int uiBytes);

    void BinaryRead(void* pvBuffer, unsigned int uiBytes) { m_uiAbsoluteCurrentPos += DoRead(pvBuffer, uiBytes); }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class BSStreamHeader {
public:
    unsigned int m_uiVersion;
    char m_acAuthor[64];
    char m_acProcessScript[64];
    char m_acExportScript[64];
    char m_acMaxFilePath[260];
};

class NiObjectGroup;
class NiSearchPath;

// stand-in for BSTSmallArray<NiObjectGroup*, 4>
class NiObjectGroupSmallArray {
public:
    unsigned int m_uiCapacityAndLocal;
    NiObjectGroup* m_apLocal[4];
    unsigned int m_uiSize;
};

template <class T>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray();

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

class NiStream {
public:
    virtual ~NiStream();

    void LoadFixedString(BSFixedString& kString);
    void ReadLinkID();
    NiBinaryStream& Istr() { return *m_pkIstr; }

    BSStreamHeader m_BSStreamHeader;
    NiObjectGroupSmallArray m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeArray<NiPointer<NiObject> > m_kObjects;
    NiTLargeArray<unsigned int> m_kObjectSizes;
    NiTLargeArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
};

template <class T>
inline void NiStreamLoadBinary(NiStream& kStream, T& kValue)
{
    kStream.Istr().BinaryRead(&kValue, sizeof(T));
}

class NiObject : public NiRefObject {
};
class NiInterpolator : public NiObject {
};
class NiBlendInterpolator : public NiInterpolator {
};
class NiInterpController : public NiObject {
};
class NiTextKeyExtraData : public NiObject {
};
class NiStringPalette : public NiObject {
};
class BSAnimNote : public NiRefObject {
};
class NiControllerManager;
class NiAVObject;

void NiObject_LoadBinary(NiObject* pkThis, NiStream& kStream);

// Q14: NiBlendInterpolator::INVALID_INDEX has no name in the symbol map
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;

class NiControllerSequence : public NiObject {
public:
    class InterpArrayItem {
    public:
        InterpArrayItem() : m_pkBlendInterp(0), m_ucBlendIdx(NiBlendInterpolator_INVALID_INDEX), m_ucPriority(0xff) {}
        void LoadBinary(NiStream& kStream);

        static void* operator new[](size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
        static void operator delete[](void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };

    class IDTag {
    public:
        IDTag(const BSFixedString& kAVObjectName = 0, const BSFixedString& kPropertyType = 0, const BSFixedString& kCtlrType = 0,
            const BSFixedString& kCtlrID = 0, const BSFixedString& kInterpolatorID = 0);
        void LoadBinary(NiStream& kStream)
        {
            kStream.LoadFixedString(m_kAVObjectName);
            kStream.LoadFixedString(m_kPropertyType);
            kStream.LoadFixedString(m_kCtlrType);
            kStream.LoadFixedString(m_kCtlrID);
            kStream.LoadFixedString(m_kInterpolatorID);
        }

        static void* operator new[](size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
        static void operator delete[](void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    virtual void LoadBinary(NiStream& kStream);

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// src: PC_PDB_2019 0x141c121f0
void NiControllerSequence::LoadBinary(NiStream& kStream)
{
    NiObject_LoadBinary(this, kStream);
    kStream.LoadFixedString(m_kName);
    NiStreamLoadBinary(kStream, m_uiArraySize);
    NiStreamLoadBinary(kStream, m_uiArrayGrowBy);
    m_pkInterpArray = new InterpArrayItem[m_uiArraySize];
    m_pkIDTagArray = new IDTag[m_uiArraySize];
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        m_pkInterpArray[ui].LoadBinary(kStream);
        m_pkIDTagArray[ui].LoadBinary(kStream);
    }
    NiStreamLoadBinary(kStream, m_fSeqWeight);
    kStream.ReadLinkID();
    NiStreamLoadBinary(kStream, m_eCycleType);
    NiStreamLoadBinary(kStream, m_fFrequency);
    NiStreamLoadBinary(kStream, m_fBeginKeyTime);
    NiStreamLoadBinary(kStream, m_fEndKeyTime);
    kStream.ReadLinkID();
    kStream.LoadFixedString(m_kAccumRootName);
    m_spDeprecatedStringPalette = 0;
    if (kStream.m_BSStreamHeader.m_uiVersion >= 22 && kStream.m_BSStreamHeader.m_uiVersion <= 28)
        kStream.ReadLinkID();
    if (kStream.m_BSStreamHeader.m_uiVersion > 28) {
        NiStreamLoadBinary(kStream, usNumNotes);
        if (usNumNotes)
            spAnimNotesA = new NiPointer<BSAnimNote>[usNumNotes];
        for (unsigned short us = 0; us < usNumNotes; us++)
            kStream.ReadLinkID();
    }
}
}   // namespace ns_NiControllerSequence_LoadBinary

// @f4 0x141c12d00
namespace ns_NiControllerSequence_ctor_BSFixedString_u_int_u_int {
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
  void Deallocate(void *, bool);
  void UpdateInitState(unsigned *);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
struct NiMemObject {
  static MemoryManager &manager() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
  }
  static void *operator new[](size_t bytes) {
    return manager().Allocate(bytes, 0, false);
  }
  static void operator delete[](void *p) { manager().Deallocate(p, false); }
};
class BSFixedString {
public:
  const char *data;
  void BSFixedString_ctor_void();
  BSFixedString() { BSFixedString_ctor_void(); }
  ~BSFixedString();
  BSFixedString &BSFixedString_operator_assign_BSFixedString(const BSFixedString &);
  BSFixedString &operator=(const BSFixedString &s) { return BSFixedString_operator_assign_BSFixedString(s); }
};
class NiObject;
void NiObject_ctor(NiObject *);
class __declspec(novtable) NiObject {
public:
  NiObject() { NiObject_ctor(this); }
  virtual ~NiObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    unsigned long newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;
class NiControllerSequence : public NiObject {
public:
  struct InterpArrayItem : NiMemObject {
    NiPointer<NiObject> m_spInterpolator, m_spInterpCtlr;
    void *m_pkBlendInterp;
    unsigned char m_ucBlendIdx, m_ucPriority;
    InterpArrayItem()
        : m_pkBlendInterp(0), m_ucBlendIdx(NiBlendInterpolator_INVALID_INDEX), m_ucPriority(0xff) {}
  };
  struct IDTag : NiMemObject {
    const char *m_kAVObjectName, *m_kPropertyType, *m_kCtlrType, *m_kCtlrID,
        *m_kInterpolatorID;
    ~IDTag();
    void NiControllerSequence_IDTag_default_ctor_closure();
    IDTag() { NiControllerSequence_IDTag_default_ctor_closure(); }
  };
  BSFixedString m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  InterpArrayItem *m_pkInterpArray;
  IDTag *m_pkIDTagArray;

  float m_fSeqWeight;
  NiPointer<NiObject> m_spTextKeys;
  unsigned m_eCycleType;
  float m_fFrequency, m_fBeginKeyTime, m_fEndKeyTime, m_fLastTime,
      m_fWeightedLastTime, m_fLastScaledTime;
  class NiControllerManager *m_pkOwner;
  unsigned m_eState;
  float m_fOffset, m_fStartTime, m_fEndTime, m_fDestFrame;
  NiControllerSequence *m_pkPartnerSequence;
  BSFixedString m_kAccumRootName;
  class NiAVObject *m_pkAccumRoot;
  NiPointer<NiObject> m_spDeprecatedStringPalette;
  short ssCurAnimNIdx;
  NiPointer<NiObject> *spAnimNotesA;
  unsigned short usNumNotes;
  bool bRemovableObjects;
  virtual ~NiControllerSequence();
  NiControllerSequence(const BSFixedString &, unsigned, unsigned);
};
// src: PC_PDB_2019 0x141c12d00
NiControllerSequence::NiControllerSequence(const BSFixedString &kName,
                                           unsigned uiArraySize,
                                           unsigned uiArrayGrowBy)
    : m_uiArraySize(uiArraySize), m_uiArrayGrowBy(uiArrayGrowBy),
      m_pkInterpArray(0), m_pkIDTagArray(0), m_fSeqWeight(1.0f),
      m_eCycleType(0), m_fFrequency(1.0f), m_fBeginKeyTime(FLT_MAX),
      m_fEndKeyTime(-FLT_MAX), m_fLastTime(-FLT_MAX),
      m_fWeightedLastTime(-FLT_MAX), m_fLastScaledTime(-FLT_MAX), m_pkOwner(0),
      m_eState(0), m_fOffset(-FLT_MAX), m_fStartTime(-FLT_MAX),
      m_fEndTime(-FLT_MAX), m_fDestFrame(-FLT_MAX), m_pkPartnerSequence(0),
      m_pkAccumRoot(0), ssCurAnimNIdx(-1), spAnimNotesA(0), usNumNotes(0),
      bRemovableObjects(false) {
  m_kName = kName;
  if (m_uiArraySize) {
    m_pkInterpArray = new InterpArrayItem[m_uiArraySize];
    m_pkIDTagArray = new IDTag[m_uiArraySize];
  }
}
}   // namespace ns_NiControllerSequence_ctor_BSFixedString_u_int_u_int

// @f4 0x141c132b0
namespace ns_NiControllerSequence_CreateSequenceFromFile_NiStream_u_int_NiPointer_NiControllerSequence {
class NiRTTI
{
public:
    const char* m_pcName;
    NiRTTI* m_pkParent;
    unsigned int m_uiVersion;
    unsigned int m_uiPad;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkThisRTTI = GetRTTI();
        while (pkThisRTTI)
        {
            if (pkThisRTTI == pkRTTI)
                return true;
            pkThisRTTI = pkThisRTTI->m_pkParent;
        }
        return false;
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer(T* pObject) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        T* pOld = m_pObject;
        T* pNew = rhs.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiControllerSequence;

template<class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

class NiStream
{
public:
    const NiTLargeObjectArray<NiPointer<NiObject> >& GetTopObjects() const
    {
        // m_kTopObjects is at 0x358 in the PC layout; NiStream has no shared header yet.
        return *reinterpret_cast<const NiTLargeObjectArray<NiPointer<NiObject> >*>(
            reinterpret_cast<const char*>(this) + 0x358);
    }
};
extern NiRTTI NiControllerSequence_ms_RTTI;

class NiControllerSequence : public NiObject
{
public:
    static void CreateSequenceFromFile(const NiStream& kStream, unsigned int uiIndex,
        NiPointer<NiControllerSequence>& aspControllerSequence);
};

// src: PC_PDB_2019 0x141c132b0
void NiControllerSequence::CreateSequenceFromFile(const NiStream& kStream,
    unsigned int uiIndex, NiPointer<NiControllerSequence>& aspControllerSequence)
{
    if (uiIndex >= kStream.GetTopObjects().m_uiSize)
    {
        aspControllerSequence = 0;
        return;
    }

    NiObject* pkObject = kStream.GetTopObjects().m_pBase[uiIndex].m_pObject;
    NiControllerSequence* pkSequence;
    if (!pkObject)
        pkSequence = 0;
    else
    {
        bool bIsSequence = pkObject->IsKindOf(&NiControllerSequence_ms_RTTI);
        pkSequence = bIsSequence ? static_cast<NiControllerSequence*>(pkObject) : 0;
    }
    aspControllerSequence = NiPointer<NiControllerSequence>(pkSequence);
}
}   // namespace ns_NiControllerSequence_CreateSequenceFromFile_NiStream_u_int_NiPointer_NiControllerSequence

// @f4 0x141c13420
namespace ns_NiControllerSequence_CreateAllSequencesFromFile_NiStream_NiTObjectArray_NiPointer_NiControllerSequence {
class BSFixedString;
class NiObjectGroup;
class NiSearchPath;
class NiBinaryStream;

class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocator<32> (size 40, ExtendedBuffer)
template<> class BSTSmallArrayHeapAllocator<32>
{
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[0x28];
};

// src: PC_PDB_2019 BSTSmallArray<NiObjectGroup *,4> (size 48)
template<class T0, int V1> class BSTSmallArray;
template<> class BSTSmallArray<NiObjectGroup *,4> : public BSTArray<NiObjectGroup *,BSTSmallArrayHeapAllocator<32> >
{
};

// src: PC_PDB_2019 NiObject (base NiRefObject)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: PC_PDB_2019 NiPointer<T> (size 8, m_pObject)
template<class T> class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer<T>& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pObject)
                pObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer<T>& operator=(const NiPointer<T>& ptr)
    {
        if (m_pObject != ptr.m_pObject)
        {
            if (ptr.m_pObject)
                ptr.m_pObject->IncRefCount();
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = ptr.m_pObject;
        }
        return *this;
    }
    bool operator==(const NiPointer<T>& ptr) const { return m_pObject == ptr.m_pObject; }
    bool operator!=(const NiPointer<T>& ptr) const { return m_pObject != ptr.m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template<class T> class NiTNewInterface;
template<class T> class NiTMallocInterface;

// src: PC_PDB_2019 NiTArray<T,TAlloc> (size 24, vtable)
template<class T, class TAlloc> class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiMaxSize);
    void SetAt(unsigned int uiIndex, const T& element);

    void RemoveAll()
    {
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = 0;
        m_usSize = 0;
        m_usESize = 0;
    }

    unsigned int Add(const T& element)
    {
        unsigned int uiIndex = m_usSize;
        if (uiIndex >= m_usMaxSize)
            SetSize(uiIndex + m_usGrowBy);
        SetAt(uiIndex, element);
        return uiIndex;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template<class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PC_PDB_2019 NiTLargeArray<T,TAlloc> (size 32, vtable)
template<class T, class TAlloc> class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template<class T> class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

template<class T> class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> >
{
};

// src: PC_PDB_2019 BSStreamHeader (size 456)
class BSStreamHeader
{
public:
    unsigned int uiVersion;
    char pAuthor[64];
    char pProcessScript[64];
    char pExportScript[64];
    char pMaxFilePath[260];
};

// src: PC_PDB_2019 NiStream (size up to m_pkOstr, vtable)
class NiStream
{
public:
    virtual ~NiStream();

    unsigned int GetObjectCount() const { return m_kTopObjects.m_uiSize; }
    NiObject* GetObjectAt(unsigned int uiIndex) const;

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup *,4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

// src: PC_PDB_2019 NiControllerSequence (base NiObject)
class NiControllerSequence : public NiObject
{
public:
    static const NiRTTI ms_RTTI;

    static void CreateSequenceFromFile(const NiStream& kStream, unsigned int uiIndex,
        NiPointer<NiControllerSequence>& spSequence);
    static bool CreateAllSequencesFromFile(const NiStream& kStream,
        NiTObjectArray<NiPointer<NiControllerSequence> >& kSequences);
};

template<class T, class TAlloc>
void NiTArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
    static const T kNull(0);
    if (uiIndex >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != kNull)
            m_usESize++;
    }
    else
    {
        if (element != kNull)
        {
            if (m_pBase[uiIndex] == kNull)
                m_usESize++;
        }
        else if (m_pBase[uiIndex] != kNull)
        {
            m_usESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

// Companion static member in NiControllerSequence.cpp (0x141c132b0)
void NiControllerSequence::CreateSequenceFromFile(const NiStream& kStream, unsigned int uiIndex,
    NiPointer<NiControllerSequence>& spSequence)
{
    static const NiPointer<NiControllerSequence> kNull(0);
    if (uiIndex >= kStream.GetObjectCount())
    {
        spSequence = kNull;
        return;
    }
    NiObject* pkObject = kStream.GetObjectAt(uiIndex);
    if (!pkObject)
    {
        spSequence = kNull;
        return;
    }
    for (const NiRTTI* pkRTTI = pkObject->GetRTTI(); pkRTTI; pkRTTI = pkRTTI->m_pkBaseRTTI)
    {
        if (pkRTTI == &NiControllerSequence::ms_RTTI)
        {
            spSequence = static_cast<NiControllerSequence*>(pkObject);
            return;
        }
    }
    spSequence = kNull;
}

// src: PC_PDB_2019 0x141c13420
bool NiControllerSequence::CreateAllSequencesFromFile(const NiStream& kStream,
    NiTObjectArray<NiPointer<NiControllerSequence> >& kSequences)
{
    kSequences.RemoveAll();
    for (unsigned int ui = 0; ui < kStream.GetObjectCount(); ui++)
    {
        NiPointer<NiControllerSequence> spSequence;
        CreateSequenceFromFile(kStream, ui, spSequence);
        if (spSequence)
            kSequences.Add(spSequence);
    }
    return true;
}
}   // namespace ns_NiControllerSequence_CreateAllSequencesFromFile_NiStream_NiTObjectArray_NiPointer_NiControllerSequence

// @f4 0x141c13520
namespace ns_NiControllerSequence_ConvertOldSequence {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    static const BSFixedString& QEmptyString();

    void* pData;
};

// The function-local static of QEmptyString ("empty", its guard and its atexit destructor) at the game's addresses.
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];
void atexit_BSFixedString_QEmptyString_empty();

inline const BSFixedString& BSFixedString::QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

template <class T>
class NiPointer {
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
    NiPointer& operator=(const NiPointer& kPtr)
    {
        T* pObject = kPtr.m_pObject;
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, false); }
};

class NiTextKeyExtraData : public NiObject {
};

class NiObjectNET;

class NiTimeController : public NiObject {
public:
    enum CycleType { LOOP, REVERSE, CLAMP, MAX_CYCLE_TYPES };
    CycleType GetCycleType() const { return static_cast<CycleType>((m_uFlags >> 1) & 3); }
    float GetFrequency() const { return m_fFrequency; }
    float GetBeginKeyTime() const { return m_fLoKeyTime; }
    float GetEndKeyTime() const { return m_fHiKeyTime; }

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    void* m_spNext;
};

class NiTransformController : public NiTimeController {
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiSequence : public NiObject {
public:
    const char* GetName() const { return m_pcName; }
    unsigned int GetNumControllers() const { return m_kObjectName.GetSize(); }
    const char* GetObjectName(unsigned int uiIndex) const { return m_kObjectName.GetAt(uiIndex); }
    NiTimeController* GetController(unsigned int uiIndex) const { return m_kCtrl.GetAt(uiIndex); }
    NiTextKeyExtraData* GetTextKeys() const { return m_spTextKeys; }

    char* m_pcName;
    NiTArray<char*> m_kObjectName;
    NiTArray<NiPointer<NiTransformController> > m_kCtrl;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    unsigned int m_uiTextKeyReference;
};

class NiControllerManager;
class NiAVObject;

class NiControllerSequence : public NiObject {
public:
    NiControllerSequence(const BSFixedString& kName, unsigned int uiArraySize, unsigned int uiArrayGrowBy);
    bool AddNameControllerPair(const char* pcName, NiTimeController* pkCtlr);
    void SetTextKeys(NiTextKeyExtraData* pkKeys) { m_spTextKeys = pkKeys; }
    bool SetCycleType(NiTimeController::CycleType eCycleType)
    {
        if (eCycleType == NiTimeController::CLAMP || eCycleType == NiTimeController::LOOP) {
            m_eCycleType = eCycleType;
            return true;
        }
        return false;
    }
    void SetAccumRootName(const BSFixedString& kAccumRootName) { m_kAccumRootName = kAccumRootName; }
    static void ConvertOldSequence(NiSequence* pkOldSequence, NiPointer<NiControllerSequence>& aspControllerSequence);

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    NiTimeController::CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    void* m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    void* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// src: PC_PDB_2019 0x141c13520
void NiControllerSequence::ConvertOldSequence(NiSequence* pkOldSequence, NiPointer<NiControllerSequence>& aspControllerSequence)
{
    NiPointer<NiControllerSequence> spNewSequence = new NiControllerSequence(BSFixedString(pkOldSequence->GetName()),
        pkOldSequence->GetNumControllers(), pkOldSequence->GetNumControllers());
    bool bFirstController = true;
    for (unsigned int ui = 0; ui < pkOldSequence->GetNumControllers(); ui++) {
        const char* pcName = pkOldSequence->GetObjectName(ui);
        NiTimeController* pkCtlr = pkOldSequence->GetController(ui);
        if (pcName && pkCtlr) {
            if (bFirstController) {
                NiTimeController::CycleType eCycleType = pkCtlr->GetCycleType();
                if (eCycleType != NiTimeController::CLAMP && eCycleType != NiTimeController::LOOP)
                    eCycleType = NiTimeController::LOOP;
                spNewSequence->SetCycleType(eCycleType);
                spNewSequence->m_fFrequency = pkCtlr->GetFrequency();
                spNewSequence->m_fBeginKeyTime = pkCtlr->GetBeginKeyTime();
                spNewSequence->m_fEndKeyTime = pkCtlr->GetEndKeyTime();
                bFirstController = false;
            }
            spNewSequence->AddNameControllerPair(pcName, pkCtlr);
        }
    }
    spNewSequence->SetTextKeys(pkOldSequence->GetTextKeys());
    spNewSequence->SetAccumRootName(BSFixedString::QEmptyString());
    aspControllerSequence = spNewSequence;
}
}   // namespace ns_NiControllerSequence_ConvertOldSequence

// @f4 0x141c137e0
namespace ns_NiControllerSequence_AddInterpolator_NiControllerSequence {
// src: PC_PDB_2019 0x141c137e0
// NiControllerSequence::AddInterpolator: fills an IDTag from the five name
// strings and forwards to the IDTag overload of AddInterpolator.

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);

private:
    const char* m_data;
};

class NiInterpolator;

class NiControllerSequence
{
public:
    class IDTag
    {
    public:
        void ClearValues();

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    unsigned int AddInterpolator(NiInterpolator* pkInterpolator,
        const BSFixedString& kAVObjectName,
        const BSFixedString& kPropertyType,
        const BSFixedString& kCtlrType,
        const BSFixedString& kCtlrID,
        const BSFixedString& kInterpolatorID);

    unsigned int AddInterpolator(NiInterpolator* pkInterpolator,
        const IDTag& kIDTag,
        unsigned char ucFlags);
};

unsigned int NiControllerSequence::AddInterpolator(NiInterpolator* pkInterpolator,
    const BSFixedString& kAVObjectName,
    const BSFixedString& kPropertyType,
    const BSFixedString& kCtlrType,
    const BSFixedString& kCtlrID,
    const BSFixedString& kInterpolatorID)
{
    IDTag kIDTag;
    kIDTag.ClearValues();
    kIDTag.m_kAVObjectName = kAVObjectName;
    kIDTag.m_kPropertyType = kPropertyType;
    kIDTag.m_kCtlrType = kCtlrType;
    kIDTag.m_kCtlrID = kCtlrID;
    kIDTag.m_kInterpolatorID = kInterpolatorID;
    return AddInterpolator(pkInterpolator, kIDTag, 0xFF);
}
}   // namespace ns_NiControllerSequence_AddInterpolator_NiControllerSequence

// @f4 0x141c13f50
namespace ns_NiControllerSequence_SetArraySize {
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
  void Deallocate(void *, bool);
  void UpdateInitState(unsigned *);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
struct NiMemObject {
  static MemoryManager &manager() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
  }
  static void *operator new[](size_t bytes) {
    return manager().Allocate(bytes, 0, false);
  }
  static void operator delete[](void *p) { manager().Deallocate(p, false); }
};
class BSFixedString {
public:
  const char *data;
  BSFixedString() {}
  ~BSFixedString();
  BSFixedString &BSFixedString_operator_assign_BSFixedString(const BSFixedString &);
  BSFixedString &operator=(const BSFixedString &s) { return BSFixedString_operator_assign_BSFixedString(s); }
};
class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  void DecRefCount() {
    unsigned long newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;
class NiControllerSequence : public NiObject {
public:
  struct InterpArrayItem : NiMemObject {
    NiPointer<NiObject> m_spInterpolator, m_spInterpCtlr;
    void *m_pkBlendInterp;
    unsigned char m_ucBlendIdx, m_ucPriority;
    InterpArrayItem()
        : m_pkBlendInterp(0), m_ucBlendIdx(NiBlendInterpolator_INVALID_INDEX), m_ucPriority(0xff) {}
    InterpArrayItem &NiControllerSequence_InterpArrayItem_operator_assign(const InterpArrayItem &);
  };
  struct IDTag : NiMemObject {
    BSFixedString m_kAVObjectName, m_kPropertyType, m_kCtlrType, m_kCtlrID,
        m_kInterpolatorID;
    void NiControllerSequence_IDTag_default_ctor_closure();
    IDTag() { NiControllerSequence_IDTag_default_ctor_closure(); }
  };
  BSFixedString m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  InterpArrayItem *m_pkInterpArray;
  IDTag *m_pkIDTagArray;
  void SetArraySize(unsigned uiNewArraySize);
};
// src: PC_PDB_2019 0x141c13f50
void NiControllerSequence::SetArraySize(unsigned uiNewArraySize) {
  InterpArrayItem *items = new InterpArrayItem[uiNewArraySize];
  IDTag *tags = new IDTag[uiNewArraySize];
  for (unsigned i = 0; i < uiNewArraySize; ++i) {
    if (i < m_uiArraySize) {
      items[i].NiControllerSequence_InterpArrayItem_operator_assign(m_pkInterpArray[i]);
      tags[i] = m_pkIDTagArray[i];
    }
  }
  delete[] m_pkInterpArray;
  delete[] m_pkIDTagArray;
  m_uiArraySize = uiNewArraySize;
  m_pkInterpArray = items;
  m_pkIDTagArray = tags;
}
}   // namespace ns_NiControllerSequence_SetArraySize

// @f4 0x141c14240
namespace ns_NiControllerSequence_GetTimeAt_BSFixedString_float {
// src: PC_PDB_2019 0x141c14240 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)

// NiRefObject::ms_uiObjects (src: PDB 1.10.155), the count of live reference-counted objects; a static member the
// shared map does not name
extern unsigned int NiRefObject_ms_uiObjects;

// src: PDB 1.10.155 (members, the constructor, the virtual destructor, DeleteThis); the constructor and destructor keep
// the count of live objects
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject() { _InterlockedDecrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual void DeleteThis();

protected:
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member, the constructors, assignment and the destructor); a private stand-in until include/ has it
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

private:
    void* pData;
};

// src: PDB 1.10.155 (base, members, the constructor, the virtual destructor, IsKeyMatch and their parameters)
class NiTextKeyMatch : public NiRefObject
{
public:
    NiTextKeyMatch(const BSFixedString& kMatchKey) { m_kMatchKey = kMatchKey; }
    virtual ~NiTextKeyMatch() {}
    virtual bool IsKeyMatch(const BSFixedString& kTextKey);

private:
    BSFixedString m_kLastKeyMatched;
    BSFixedString m_kMatchKey;
};

// src: PDB 1.10.155 (both GetTimeAt overloads and their parameters)
class NiControllerSequence
{
public:
    float GetTimeAt(const BSFixedString& kTextKey, float fCurrentTime);
    float GetTimeAt(NiTextKeyMatch* pkMatchObject, float fCurrentTime);
};

// The time of the text key kTextKey in this sequence, as seen from fCurrentTime.
float NiControllerSequence::GetTimeAt(const BSFixedString& kTextKey, float fCurrentTime)
{
    NiTextKeyMatch kMatchObject(kTextKey);
    return GetTimeAt(&kMatchObject, fCurrentTime);
}
}   // namespace ns_NiControllerSequence_GetTimeAt_BSFixedString_float

// @f4 0x141c15ba0
namespace ns_NiControllerSequence_PopulatePoseSequence {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char string_2[];
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();

// Q14: the function-local static "empty" of the engine's empty-string accessor written out by hand, because the
// shared symbol map has no name for its guard yet
inline const BSFixedString& EmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* pObject) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& ptr)
    {
        T* pObject = ptr.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    NiPointer& operator=(const NiPointer& ptr)
    {
        T* pOld = m_pObject;
        T* pObject = ptr.m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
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

    T* m_pObject;
};

class NiObject : public NiRefObject {
};

class NiInterpolator : public NiObject {
};

class NiBlendInterpolator;
class NiControllerManager;
class NiAVObject;
class NiTextKeyExtraData;
class NiStringPalette;
class BSAnimNote;
class NiInterpController;

namespace NiTimeController {
enum CycleType {
    LOOP,
    REVERSE,
    CLAMP
};
}

// the priority an interpolator slot is reset to
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;
// NiInterpController::INVALID_INDEX, which the shared symbol map does not name yet
extern const unsigned short NiInterpController_INVALID_INDEX;

class NiControllerSequence : public NiObject {
public:
    enum AnimState {
        INACTIVE
    };

    class InterpArrayItem {
    public:
        void ClearValues();

        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucPriority;
        unsigned char m_ucBlendIdx;
    };

    class IDTag {
    public:
        IDTag(const BSFixedString& kAVObjectName = EmptyString(), const BSFixedString& kPropertyType = EmptyString(),
              const BSFixedString& kCtlrType = EmptyString(), const BSFixedString& kCtlrID = EmptyString(),
              const BSFixedString& kInterpolatorID = EmptyString())
        {
            ClearValues();
            m_kAVObjectName = kAVObjectName;
            m_kPropertyType = kPropertyType;
            m_kCtlrType = kCtlrType;
            m_kCtlrID = kCtlrID;
            m_kInterpolatorID = kInterpolatorID;
        }

        void ClearValues();

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    void PopulatePoseSequence(NiControllerSequence* pkPoseSequence, unsigned int uiArraySize,
                              NiControllerSequence* pkSequenceToSynchronize, bool abRemInterps);
    unsigned int AddInterpolator(NiInterpolator* pkInterpolator, const IDTag& kIDTag, unsigned char ucPriority);

    // Empties one slot and hands back its interpolator; inline in this function, and its result is a copy of the
    // local, not the local itself
    __forceinline NiPointer<NiInterpolator> RemoveInterpolator(unsigned int uiIndex)
    {
        NiPointer<NiInterpolator> spInterp = m_pkInterpArray[uiIndex].m_spInterpolator;
        m_pkInterpArray[uiIndex].ClearValues();
        m_pkIDTagArray[uiIndex].ClearValues();
        return NiPointer<NiInterpolator>(spInterp);
    }
    bool SetCycleType(NiTimeController::CycleType eCycleType)
    {
        if (eCycleType == NiTimeController::LOOP || eCycleType == NiTimeController::CLAMP) {
            m_eCycleType = eCycleType;
            return true;
        }
        return false;
    }

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    NiTimeController::CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

class NiInterpController : public NiObject {
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual unsigned short GetInterpolatorIndexByIDTag(const NiControllerSequence::IDTag* pkIDTag) const;
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex);
};

inline void NiControllerSequence::InterpArrayItem::ClearValues()
{
    m_spInterpolator = 0;
    m_spInterpCtlr = 0;
    m_pkBlendInterp = 0;
    m_ucPriority = NiBlendInterpolator_INVALID_INDEX;
    m_ucBlendIdx = 0xff;
}

// src: PC_PDB_2019 0x141c15ba0
void NiControllerSequence::PopulatePoseSequence(NiControllerSequence* pkPoseSequence, unsigned int uiArraySize,
                                                NiControllerSequence* pkSequenceToSynchronize, bool abRemInterps)
{
    if (abRemInterps) {
        for (unsigned int ui = 0; ui < pkPoseSequence->m_uiArraySize; ui++)
            pkPoseSequence->RemoveInterpolator(ui);
    }
    pkPoseSequence->SetCycleType(m_eCycleType);
    pkPoseSequence->m_fFrequency = m_fFrequency;
    pkPoseSequence->m_fBeginKeyTime = m_fBeginKeyTime;
    pkPoseSequence->m_fEndKeyTime = m_fEndKeyTime;
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        InterpArrayItem& kItem = m_pkInterpArray[ui];
        NiInterpolator* pkInterp = kItem.m_spInterpolator;
        NiInterpController* pkInterpCtlr = kItem.m_spInterpCtlr;
        if (pkInterp && pkInterpCtlr) {
            IDTag* pkIDTag = &m_pkIDTagArray[ui];
            unsigned short usIndex = pkInterpCtlr->GetInterpolatorIndexByIDTag(pkIDTag);
            if (usIndex != NiInterpController_INVALID_INDEX) {
                NiInterpolator* pkPoseInterp = pkInterpCtlr->CreatePoseInterpolator(usIndex);
                unsigned int uiNewIndex = pkPoseSequence->AddInterpolator(pkPoseInterp, IDTag(), 0xff);
                InterpArrayItem& kNewItem = pkPoseSequence->m_pkInterpArray[uiNewIndex];
                kNewItem.m_pkBlendInterp = kItem.m_pkBlendInterp;
                kNewItem.m_spInterpCtlr = kItem.m_spInterpCtlr;
                kNewItem.m_ucBlendIdx = kItem.m_ucBlendIdx;
            }
        }
    }
}
}   // namespace ns_NiControllerSequence_PopulatePoseSequence

// @f4 0x141c16ab0
namespace ns_NiControllerSequence_CopySequenceMembers {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
class NiMemObject {
public:
  static void operator delete[](void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
  }
};
class BSFixedString {
public:
  const char *data;
  ~BSFixedString();
};
class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    unsigned int uRefs = _InterlockedDecrement(&m_uiRefCount);
    if (!uRefs)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p) : ptr(p) {
    if (p)
      p->IncRefCount();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void assign(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
class NiInterpolator : public NiObject {};
class NiInterpController : public NiObject {};
class NiCloningProcess;
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;
class NiControllerSequence : public NiObject {
public:
  struct IDTag : NiMemObject {
    BSFixedString m_kAVObjectName, m_kPropertyType, m_kCtlrType, m_kCtlrID,
        m_kInterpolatorID;
    void ClearValues();
  };
  struct InterpArrayItem : NiMemObject {
    NiPointer<NiInterpolator> m_spInterpolator;
    NiPointer<NiInterpController> m_spInterpCtlr;
    void *m_pkBlendInterp;
    unsigned char m_ucBlendIdx, m_ucPriority;
    void Clear() {
      m_spInterpolator.assign(0);
      m_spInterpCtlr.assign(0);
      m_pkBlendInterp = 0;
      m_ucBlendIdx = NiBlendInterpolator_INVALID_INDEX;
      m_ucPriority = 0xff;
    }
  };
  BSFixedString m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  InterpArrayItem *m_pkInterpArray;
  IDTag *m_pkIDTagArray;
  NiPointer<NiInterpolator> remove(unsigned i) {
    NiPointer<NiInterpolator> old = m_pkInterpArray[i].m_spInterpolator.ptr;
    m_pkInterpArray[i].Clear();
    m_pkIDTagArray[i].ClearValues();
    return old.ptr;
  }
  void CopyMembers(NiControllerSequence *pDest, NiCloningProcess &kCloning);
  void CopySequenceMembers(NiControllerSequence *pDest,
                           NiCloningProcess &kCloning);
};
// src: PC_PDB_2019 0x141c16ab0
void NiControllerSequence::CopySequenceMembers(NiControllerSequence *pDest,
                                               NiCloningProcess &kCloning) {
  for (unsigned i = 0; i < pDest->m_uiArraySize; ++i)
    pDest->remove(i);
  delete[] pDest->m_pkInterpArray;
  delete[] pDest->m_pkIDTagArray;
  CopyMembers(pDest, kCloning);
}
}   // namespace ns_NiControllerSequence_CopySequenceMembers

// @f4 0x141c16cd0
namespace ns_NiControllerSequence_SetPriority {
// src: PC_PDB_2019 0x141c16cd0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

// src: PDB 1.10.155 (member, the constructor from text, the destructor, QString); a private stand-in until include/
// has it
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* QString() const;

private:
    void* pData;
};

// src: PDB 1.10.155 (members, GetBaseRTTI): a class's run-time type: its name and its base class's type
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// BSGeometry::ms_RTTI (src: PDB 1.10.155), a static member the shared map does not name
extern const NiRTTI BSGeometry_ms_RTTI;

// src: PDB 1.10.155 (the destructor in slot 0, virtual slot 2, both IsKindOf forms and their parameter types); the other
// slots this function does not call are named by their vtable offsets
class NiObject
{
public:
    virtual ~NiObject();
    virtual void unknown008();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkWanted) const
    {
        const NiRTTI* pkType = GetRTTI();
        while (pkType)
        {
            if (pkType == pkWanted)
                return true;
            pkType = pkType->GetBaseRTTI();
        }
        return false;
    }

    static bool IsKindOf(const NiRTTI* pkWanted, const NiObject* pkCandidate)
    {
        if (!pkCandidate)
            return false;
        return pkCandidate->IsKindOf(pkWanted);
    }
};


// src: PDB 1.10.155 (base, GetExtraData)
class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kName) const;
};

// src: PDB 1.10.155 (base)
// src: PDB 1.10.155 (base, member, GetValue)
class NiStringExtraData : public NiExtraData
{
public:
    const BSFixedString& GetValue() const { return m_kString; }

private:
    BSFixedString m_kString;
};

class NiNode;

// src: PDB 1.10.155 (base, member, virtual slot 46, GetParent); the slots this function does not call are named by
// their vtable offsets
class NiAVObject : public NiObjectNET
{
public:
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual NiAVObject* GetObjectByName(const BSFixedString& kObjectName);

    NiNode* GetParent() const { return m_pkParent; }

private:
    uint8_t unknown008[0x20];
    NiNode* m_pkParent;
};

// src: PDB 1.10.155 (base)
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (members, the nested InterpArrayItem and IDTag with GetAVObjectName, SetPriority and its
// parameters)
class NiControllerSequence
{
public:
    class InterpArrayItem
    {
    public:
        uint8_t unknown000[0x19];
        unsigned char m_ucPriority;
        uint8_t unknown01a[0x6];
    };

    class IDTag
    {
    public:
        const BSFixedString& GetAVObjectName() const { return m_kAVObjectName; }

    private:
        BSFixedString m_kAVObjectName;
        uint8_t unknown008[0x20];
    };

    void SetPriority(unsigned int aiIndex, NiAVObject* apRoot);

private:
    uint8_t unknown000[0x18];
    unsigned int m_uiArraySize;
    uint8_t unknown01c[0x4];
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    uint8_t unknown030[0x60];
    NiAVObject* m_pkAccumRoot;
};

// The priority of the interpolator at aiIndex, when it has none yet: read from its target object's user properties
// ("BSPriority#<n>" in the "UPB" string extra data), found by name under apRoot (the accumulation root when none is
// given). A geometry object or a "NonAccum" bone without them takes its parent's. No properties give priority 0.
void NiControllerSequence::SetPriority(unsigned int aiIndex, NiAVObject* apRoot)
{
    if (aiIndex >= m_uiArraySize)
        return;

    int priority = 0;
    if (!apRoot)
        apRoot = m_pkAccumRoot;
    if (apRoot)
    {
        const char* pcName = m_pkIDTagArray[aiIndex].GetAVObjectName().QString();
        if (pcName)
        {
            NiAVObject* pkObject = apRoot->GetObjectByName(BSFixedString(pcName));
            if (pkObject)
            {
                NiStringExtraData* pkUserProps = static_cast<NiStringExtraData*>(pkObject->GetExtraData(BSFixedString("UPB")));
                if (!pkUserProps && (NiObject::IsKindOf(&BSGeometry_ms_RTTI, pkObject) || !_stricmp(pcName + 6, "NonAccum")))
                {
                    NiNode* pkParent = pkObject->GetParent();
                    if (pkParent)
                        pkUserProps = static_cast<NiStringExtraData*>(pkParent->GetExtraData(BSFixedString("UPB")));
                }
                if (pkUserProps)
                {
                    const char* pcText = pkUserProps->GetValue().QString();
                    if (pcText)
                    {
                        const char* pcPriority = strstr(pcText, "BSPriority#");
                        if (pcPriority)
                            priority = strtol(pcPriority + 11, NULL, 10);
                    }
                }
            }
        }
    }

    if (m_pkInterpArray[aiIndex].m_ucPriority == 0xff)
        m_pkInterpArray[aiIndex].m_ucPriority = (unsigned char)priority;
}
}   // namespace ns_NiControllerSequence_SetPriority

// @f4 0x141c17040
namespace ns_NiControllerSequence_SortByBlendInterpolator {
// src: PC_PDB_2019 0x141c17040 (function name, local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
class NiCloningProcess;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PDB 1.10.155 (Instance, Allocate, UpdateInitState and their parameters); the main heap's instance buffer and
// init fence are the placeholders of Instance's statics
class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the game's global array new over the memory manager, and its parameter)
inline void* operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (constructors, destructor, assignment, QEmptyString and its static); a private stand-in until
// include/ has it
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arOther);

    static const BSFixedString& QEmptyString()
    {
        static BSFixedString empty("");
        return empty;
    }

private:
    void* pData;
};

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member, constructors, destructor, both assignments, Acquire, Release and their parameters); an
// assignment takes the new object through Acquire, stores it, then lets the old one go through Release, as the
// game does
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr)
    {
        T* object = arPtr.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(previous);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (base, slot 26 CreateClone, CopyMembers, CreateSharedClone and their parameters); the slots this
// function does not call are named by their vtable offsets
class NiObject : public NiRefObject
{
public:
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);
    NiObject* CreateSharedClone(NiCloningProcess& kCloning);
};

// src: PDB 1.10.155 (base)
class NiInterpolator : public NiObject
{
};

// src: PDB 1.10.155 (base)
class NiInterpController : public NiObject
{
};

// src: PDB 1.10.155 (base)
class NiTextKeyExtraData : public NiObject
{
};

// src: PDB 1.10.155 (base)
class BSAnimNote : public NiObject
{
};

class NiBlendInterpolator;
class NiControllerManager;

extern const unsigned char NiBlendInterpolator_INVALID_INDEX;   // NiBlendInterpolator::INVALID_INDEX (src: PDB 1.10.155)

// src: PDB 1.10.155 (the cycle types)
class NiTimeController
{
public:
    enum CycleType
    {
        LOOP = 0,
        REVERSE = 1,
        CLAMP = 2,
        MAX_CYCLE_TYPES = 3
    };
};

// src: PDB 1.10.155 (base, members, the nested InterpArrayItem and IDTag with their constructors and assignment,
// SortByBlendInterpolator)
class NiControllerSequence : public NiObject
{
public:
    class InterpArrayItem
    {
    public:
        InterpArrayItem() : m_pkBlendInterp(0), m_ucBlendIdx(NiBlendInterpolator_INVALID_INDEX), m_ucPriority(0xff) {}

        // no interpolator, controller or blend slot, the lowest priority
        void ClearValues()
        {
            m_spInterpolator = 0;
            m_spInterpCtlr = 0;
            m_pkBlendInterp = 0;
            m_ucBlendIdx = NiBlendInterpolator_INVALID_INDEX;
            m_ucPriority = 0xff;
        }


        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };

    class IDTag
    {
    public:
        IDTag(const BSFixedString& kAVObjectName = BSFixedString::QEmptyString(),
              const BSFixedString& kPropertyType = BSFixedString::QEmptyString(),
              const BSFixedString& kCtlrType = BSFixedString::QEmptyString(),
              const BSFixedString& kCtlrID = BSFixedString::QEmptyString(),
              const BSFixedString& kInterpolatorID = BSFixedString::QEmptyString());

        IDTag(const IDTag& kTag) { *this = kTag; }

        IDTag& operator=(const IDTag& kTag)
        {
            m_kAVObjectName = kTag.m_kAVObjectName;
            m_kPropertyType = kTag.m_kPropertyType;
            m_kCtlrType = kTag.m_kCtlrType;
            m_kCtlrID = kTag.m_kCtlrID;
            m_kInterpolatorID = kTag.m_kInterpolatorID;
            return *this;
        }


    private:
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    void SortByBlendInterpolator();

private:
    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    NiTimeController::CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    uint8_t unknown050[0x10];
    NiControllerManager* m_pkOwner;
    uint8_t unknown068[0x20];
    BSFixedString m_kAccumRootName;
    uint8_t unknown090[0x10];
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
};

// Sorts the items, with their ID tags, by the address of their blend interpolator, lowest first (an insertion sort).
void NiControllerSequence::SortByBlendInterpolator()
{
    for (unsigned int index = 0; index < m_uiArraySize; index++)
    {
        // the held item's sort key, kept apart from the held copy
        NiBlendInterpolator* blendInterp = m_pkInterpArray[index].m_pkBlendInterp;
        InterpArrayItem kTempItem = m_pkInterpArray[index];
        IDTag kTempIDTag = m_pkIDTagArray[index];
        for (unsigned int earlier = 0; earlier < index; earlier++)
        {
            if (m_pkInterpArray[earlier].m_pkBlendInterp > blendInterp)
            {
                // the earlier item moves up, the held one takes its place, and the moved one is held next
                m_pkInterpArray[index] = m_pkInterpArray[earlier];
                m_pkIDTagArray[index] = m_pkIDTagArray[earlier];
                m_pkInterpArray[earlier] = kTempItem;
                m_pkIDTagArray[earlier] = kTempIDTag;
                blendInterp = m_pkInterpArray[index].m_pkBlendInterp;
                kTempItem = m_pkInterpArray[index];
                kTempIDTag = m_pkIDTagArray[index];
            }
        }
    }
}
}   // namespace ns_NiControllerSequence_SortByBlendInterpolator

// @f4 0x141c17790
namespace ns_NiControllerSequence_ConvertOldNameControllerPair {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    BSFixedString& operator=(BSFixedString&& arOther);
    static const BSFixedString& QEmptyString();

    void* pData;
};

// QEmptyString's function-local static: the object, its guard and its atexit thunk
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void __cdecl atexit_BSFixedString_QEmptyString_empty();

inline const BSFixedString& BSFixedString::QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        ::new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

inline int NiStrcpy(char* pcDest, size_t stDestSize, const char* pcSrc)
{
    return strcpy_s(pcDest, stDestSize, pcSrc);
}

class NiRTTI {
public:
    const char* GetName() const { return m_pcName; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
};

class NiInterpolator : public NiObject {
};
class NiBlendInterpolator : public NiInterpolator {
};

class NiTimeController : public NiObject {
public:
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
};

class NiInterpController : public NiTimeController {
public:
    virtual void v48();
    virtual void v49();
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char* GetInterpolatorID(unsigned short usIndex);
    virtual void v52();
    virtual void v53();
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex) const;
    virtual void v55();
    virtual void v56();
    virtual const char* GetCtlrID();
};

class NiControllerSequence : public NiObject {
public:
    class InterpArrayItem {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };

    class IDTag {
    public:
        IDTag(const BSFixedString& kAVObjectName = BSFixedString::QEmptyString(),
            const BSFixedString& kPropertyType = BSFixedString::QEmptyString(),
            const BSFixedString& kCtlrType = BSFixedString::QEmptyString(),
            const BSFixedString& kCtlrID = BSFixedString::QEmptyString(),
            const BSFixedString& kInterpolatorID = BSFixedString::QEmptyString())
        {
            ClearValues();
            SetAVObjectName(kAVObjectName);
            SetPropertyType(kPropertyType);
            SetCtlrType(kCtlrType);
            SetCtlrID(kCtlrID);
            SetInterpolatorID(kInterpolatorID);
        }
        void ClearValues()
        {
            m_kAVObjectName = BSFixedString(static_cast<const char*>(0));
            m_kPropertyType = BSFixedString(static_cast<const char*>(0));
            m_kCtlrType = BSFixedString(static_cast<const char*>(0));
            m_kCtlrID = BSFixedString(static_cast<const char*>(0));
            m_kInterpolatorID = BSFixedString(static_cast<const char*>(0));
        }
        void SetAVObjectName(const BSFixedString& kAVObjectName) { m_kAVObjectName = kAVObjectName; }
        void SetPropertyType(const BSFixedString& kPropertyType) { m_kPropertyType = kPropertyType; }
        void SetCtlrType(const BSFixedString& kCtlrType) { m_kCtlrType = kCtlrType; }
        void SetCtlrID(const BSFixedString& kCtlrID) { m_kCtlrID = kCtlrID; }
        void SetInterpolatorID(const BSFixedString& kInterpolatorID) { m_kInterpolatorID = kInterpolatorID; }

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    unsigned int AddInterpolator(NiInterpolator* pkInterpolator, const IDTag& kIDTag, unsigned char ucPriority);

protected:
    bool ConvertOldNameControllerPair(const char* pcObjectName, NiInterpController* pkController);

public:
    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
};

// src: PC_PDB_2019 0x141c17790
bool NiControllerSequence::ConvertOldNameControllerPair(const char* pcObjectName, NiInterpController* pkController)
{
    char acTargetType[260];
    char acTargetName[260];
    char acObjectName[260];
    NiStrcpy(acObjectName, 260, pcObjectName);
    acTargetType[0] = 0;
    acTargetName[0] = 0;
    char* pcPtr = strchr(acObjectName, '\n');
    if (pcPtr) {
        NiStrcpy(acTargetType, 260, pcPtr + 1);
        *pcPtr = 0;
        pcPtr = strchr(acTargetType, '\n');
        NiStrcpy(acTargetName, 260, pcPtr + 1);
        *pcPtr = 0;
    }
    for (unsigned short us = 0; us < pkController->GetInterpolatorCount(); us++) {
        IDTag kIDTag;
        kIDTag.SetAVObjectName(BSFixedString(acObjectName));
        if (strcmp(acTargetType, "PROP") == 0)
            kIDTag.SetPropertyType(BSFixedString(acTargetName));
        kIDTag.SetCtlrType(BSFixedString(pkController->GetRTTI()->GetName()));
        kIDTag.SetCtlrID(BSFixedString(pkController->GetCtlrID()));
        kIDTag.SetInterpolatorID(BSFixedString(pkController->GetInterpolatorID(us)));
        unsigned int uiIndex = AddInterpolator(pkController->GetInterpolator(us), kIDTag, 0xff);
        if (uiIndex == 0xffffffff)
            return false;
        m_pkInterpArray[uiIndex].m_spInterpCtlr = pkController;
    }
    return true;
}
}   // namespace ns_NiControllerSequence_ConvertOldNameControllerPair

// @f4 0x141c17f40
namespace ns_NiControllerSequence_ReallocateArrays {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
class NiMemObject {
public:
  static void *operator new[](size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
  static void operator delete[](void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
  }
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};
class BSFixedString {
  const char *data;

public:
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
};
extern void NiControllerSequence_IDTag_default_ctor_closure(void *self);
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;
class NiInterpolator : public NiRefObject {};
class NiInterpController : public NiRefObject {};
class NiBlendInterpolator;
class NiControllerSequence {
public:
  class InterpArrayItem : public NiMemObject {
    NiPointer<NiInterpolator> m_spInterpolator;
    NiPointer<NiInterpController> m_spInterpCtlr;
    NiBlendInterpolator *m_pkBlendInterp;
    unsigned char m_ucBlendIdx, m_ucPriority;

  public:
    InterpArrayItem()
        : m_pkBlendInterp(0), m_ucBlendIdx(NiBlendInterpolator_INVALID_INDEX), m_ucPriority(255) {}
    InterpArrayItem &operator=(const InterpArrayItem &);
  };
  class IDTag : public NiMemObject {
    BSFixedString m_kAVObjectName, m_kPropertyType, m_kCtlrType, m_kCtlrID,
        m_kInterpolatorID;

  public:
    IDTag() { NiControllerSequence_IDTag_default_ctor_closure(this); }
  };

protected:
  char objectState[16];
  BSFixedString m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  InterpArrayItem *m_pkInterpArray;
  IDTag *m_pkIDTagArray;
  bool ReallocateArrays();
};

// src: PC_PDB_2019 0x141c17f40
bool NiControllerSequence::ReallocateArrays() {
  if (!m_uiArrayGrowBy)
    return false;
  unsigned newSize = m_uiArraySize + m_uiArrayGrowBy;
  InterpArrayItem *items = new InterpArrayItem[newSize];
  IDTag *tags = new IDTag[newSize];
  for (unsigned i = 0; i < newSize; ++i) {
    if (i < m_uiArraySize) {
      items[i] = m_pkInterpArray[i];
      tags[i] = m_pkIDTagArray[i];
    }
  }
  delete[] m_pkInterpArray;
  delete[] m_pkIDTagArray;
  m_uiArraySize = newSize;
  m_pkInterpArray = items;
  m_pkIDTagArray = tags;
  return true;
}
}   // namespace ns_NiControllerSequence_ReallocateArrays
