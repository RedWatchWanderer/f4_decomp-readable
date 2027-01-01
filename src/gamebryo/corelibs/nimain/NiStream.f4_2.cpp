// Functions of gamebryo/corelibs/nimain/NiStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <memory>
#include "NiObject.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "shared/NiBinaryStream.h"
#include "types/NiSearchPath.h"

// @f4 0x141bb8f90  gamebryo/corelibs/nimain/NiStream.cpp:305
namespace ns_NiStream_ctor {
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union { void* heap; uint8_t local[Bytes]; };
    BSTSmallArrayHeapAllocator() : capacity(0x80000000u) {}
};
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);
struct ObjectGroups : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
    ObjectGroups() {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > allocator(this);
        BSTArrayBase_InitialReserve(this, allocator, 0, 8);
    }
};

template<class T> class LargeArray {
public:
    T* items;
    uint32_t capacity, end, size, growBy;
    LargeArray(uint32_t grow) {
        capacity = 0;
        end = 0;
        growBy = grow;
        size = 0;
        items = 0;
    }
    virtual ~LargeArray();
};
template<class T> class NiTLargeObjectArray : public LargeArray<T> {
public:
    explicit NiTLargeObjectArray(uint32_t grow) : LargeArray<T>(grow) {}
    virtual ~NiTLargeObjectArray();
};
template<class T> class NiTLargePrimitiveArray : public LargeArray<T> {
public:
    explicit NiTLargePrimitiveArray(uint32_t grow) : LargeArray<T>(grow) {}
    virtual ~NiTLargePrimitiveArray();
};

void* NiMalloc_uint64(size_t bytes);
template<class T> class NiTPointerAllocator {};
template<class Allocator, class Key, class Value> class NiTMapBase {
public:
    uint32_t bucketCount;
    void** buckets;
    uint32_t size;
    virtual ~NiTMapBase();
    explicit NiTMapBase(uint32_t count) : bucketCount(count), size(0) {
        buckets = static_cast<void**>(NiMalloc_uint64(count * sizeof(void*)));
        memset(buckets, 0, bucketCount * sizeof(void*));
    }
};
template<class Key, class Value> class NiTPointerMap :
    public NiTMapBase<NiTPointerAllocator<size_t>, Key, Value> {
public:
    NiTPointerMap() : NiTMapBase<NiTPointerAllocator<size_t>, Key, Value>(37) {}
    virtual ~NiTPointerMap();
};

struct BSStreamHeader {
    uint32_t version;
    char author[64], processScript[64], exportScript[64], maxFilePath[260];
    BSStreamHeader() : version(130) {
        author[0] = 0;
        processScript[0] = 0;
        exportScript[0] = 0;
    }
};
extern uint32_t NiStream_ms_uiNifMaxVersion, NiStream_ms_uiNifMaxUserDefinedVersion;
extern bool NiStream_bUseDefaultPath;

class NiStream {
public:
    virtual ~NiStream();
    NiStream();
    BSStreamHeader m_BSStreamHeader;
    ObjectGroups m_kGroups;
    uint32_t m_uiNifFileVersion, m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian, m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<uint32_t> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream *m_pkIstr, *m_pkOstr;
    uint32_t m_uiLinkIndex, m_uiLinkBlockIndex;
    NiTPointerMap<const NiObject*, uint32_t> m_kRegisterMap;
    uint16_t m_usNiAVObjectFlags, m_usNiTimeControllerFlags, m_usNiPropertyFlags, StreamFlags;
    uint32_t m_uiLoad, m_uiLink, m_uiPostLink;
    char m_acLastLoadedRTTI[260];
    uint32_t m_uiLastError;
    char m_acLastErrorMessage[260], m_acFilePath[260];
};

// src: NiStream RTTI and member order, earlier SaveHeader reconstruction,
// CommonLibSSE-NG NiStream public member names.
NiStream::NiStream() : m_kObjects(1024), m_kObjectSizes(1), m_kTopObjects(1), m_kFixedStrings(128),
    StreamFlags(1), m_uiLastError(0)
{
    m_acLastErrorMessage[0] = 0;
    m_pkIstr = 0;
    m_pkOstr = 0;
    m_uiNifFileVersion = NiStream_ms_uiNifMaxVersion;
    m_uiNifFileUserDefinedVersion = NiStream_ms_uiNifMaxUserDefinedVersion;
    m_bSaveLittleEndian = true;
    m_bSourceIsLittleEndian = true;
    m_acFileName[0] = 0;
    m_uiLinkIndex = m_uiLinkBlockIndex = 0;
    NiStream_bUseDefaultPath = true;
    m_uiLastError = 0;
    m_acLastErrorMessage[0] = 0;
    m_pkSearchPath = 0;
    m_usNiAVObjectFlags = 0;
    m_usNiTimeControllerFlags = 0;
    m_usNiPropertyFlags = 0;
    m_uiLoad = 0;
    m_uiLink = 0;
    m_uiPostLink = 0;
    memset(m_acLastLoadedRTTI, 0, sizeof(m_acLastLoadedRTTI));
    memset(m_acFilePath, 0, sizeof(m_acFilePath));
}

}   // namespace ns_NiStream_ctor

// @f4 0x141bb91c0  gamebryo/corelibs/nimain/NiStream.cpp:352
namespace ns_NiStream_dtor {

void NiFree(void* ptr);
void ClearResourceBucketChains(void* map);
void BSTArrayBase_dtor(BSTArrayBase* arrayBase);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void NiTNewInterface_NiPointer_NiObject_Deallocate(void* array);
void NiTNewInterface_BSFixedString_Deallocate(void* array);



template <class T>
class NiTNewInterface {
public:
    static void Deallocate(T* array);
};

template <>
inline void NiTNewInterface<BSFixedString>::Deallocate(BSFixedString* array) {
    NiTNewInterface_BSFixedString_Deallocate(array);
}

template <>
inline void NiTNewInterface<NiPointer<NiObject> >::Deallocate(NiPointer<NiObject>* array) {
    NiTNewInterface_NiPointer_NiObject_Deallocate(array);
}

template <class T>
class NiTMallocInterface {
public:
    static void Deallocate(T* array) {
        NiFree(array);
    }
};

template <class T, class TAlloc>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray() {
        TAlloc::Deallocate(m_pBase);
    }

    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiESize;
    uint32_t m_uiSize;
    uint32_t m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> > {
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> > {
};

template <class T>
class NiTPointerAllocator {
};

template <class TAllocator, class TKey, class TVal>
class NiTMapBase {
public:
    virtual ~NiTMapBase() {
        RemoveAll();
        NiFree(m_ppkHashTable);
    }

    void RemoveAll() {
        ClearResourceBucketChains(this);
    }

    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
    uint32_t m_uiCount;
};

template <class TKey, class TVal>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<size_t>, TKey, TVal> {
public:
    virtual ~NiTPointerMap() {
        this->RemoveAll();
    }
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        return (capacity & 0x80000000) ? localBuffer : data;
    }

    void Deallocate() {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
    }

    uint32_t capacity;
    union {
        void* data;
        uint8_t localBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray {
public:
    ~BSTArray() {
        if (allocator.GetData()) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

class NiStream {
public:
    virtual ~NiStream();
    void RemoveAllObjects();

    uint32_t m_BSStreamHeader_uiVersion;
    char m_BSStreamHeader_pAuthor[64];
    char m_BSStreamHeader_pProcessScript[64];
    char m_BSStreamHeader_pExportScript[64];
    char m_BSStreamHeader_pMaxFilePath[260];
    BSTArray<void*, BSTSmallArrayHeapAllocator<32> > m_kGroups;
    uint32_t m_uiNifFileVersion;
    uint32_t m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    uint16_t unk30C;
    uint16_t unk30E;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<uint32_t> m_kTopObjects;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kLinkIDs;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    void* unk3A8;
    NiTPointerMap<const NiObject*, uint32_t> m_kRegisterMap;
};

// src: RTTI
NiStream::~NiStream() {
    delete m_pkIstr;
    delete m_pkOstr;
    RemoveAllObjects();
}
}   // namespace ns_NiStream_dtor
