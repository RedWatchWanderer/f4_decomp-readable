// Functions of gamebryo/corelibs/nimain/NiStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <memory>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"

// @f4 0x141bb8f90
namespace ns_NiStream_ctor {
class NiObject;
class BSFixedString;
template<class T> class NiPointer { T* ptr; };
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

void* NiMalloc_u_int64(size_t bytes);
template<class T> class NiTPointerAllocator {};
template<class Allocator, class Key, class Value> class NiTMapBase {
public:
    uint32_t bucketCount;
    void** buckets;
    uint32_t size;
    virtual ~NiTMapBase();
    explicit NiTMapBase(uint32_t count) : bucketCount(count), size(0) {
        buckets = static_cast<void**>(NiMalloc_u_int64(count * sizeof(void*)));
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
class NiBinaryStream;
extern uint32_t NiStream_ms_uiNifMaxVersion, NiStream_ms_uiNifMaxUserDefinedVersion;
extern bool NiStream_bUseDefaultPath;

class NiStream {
public:
    virtual ~NiStream();
    NiStream();
    BSStreamHeader header;
    ObjectGroups groups;
    uint32_t maxVersion, maxUserVersion;
    char inputFilePath[260];
    bool littleEndian, swapAllowed;
    void* loadData;
    NiTLargeObjectArray<NiPointer<NiObject> > objects;
    NiTLargePrimitiveArray<uint32_t> objectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > topObjects;
    NiTLargeObjectArray<BSFixedString> fixedStrings;
    NiBinaryStream *input, *output;
    uint32_t linkIndex, linkBlockIndex;
    NiTPointerMap<const NiObject*, uint32_t> registerMap;
    uint16_t avObjectFlags, timeControllerFlags, propertyFlags, streamFlags;
    uint32_t loadIndex, linkObjectIndex, postLinkIndex;
    char lastLoadedRTTI[260];
    uint32_t lastError;
    char lastErrorMessage[260], filePath[260];
};

// src: NiStream RTTI and member order, earlier SaveHeader reconstruction,
// CommonLibSSE-NG NiStream public member names.
NiStream::NiStream() : objects(1024), objectSizes(1), topObjects(1), fixedStrings(128),
    streamFlags(1), lastError(0)
{
    lastErrorMessage[0] = 0;
    input = 0;
    output = 0;
    maxVersion = NiStream_ms_uiNifMaxVersion;
    maxUserVersion = NiStream_ms_uiNifMaxUserDefinedVersion;
    littleEndian = true;
    swapAllowed = true;
    inputFilePath[0] = 0;
    linkIndex = linkBlockIndex = 0;
    NiStream_bUseDefaultPath = true;
    lastError = 0;
    lastErrorMessage[0] = 0;
    loadData = 0;
    avObjectFlags = 0;
    timeControllerFlags = 0;
    propertyFlags = 0;
    loadIndex = 0;
    linkObjectIndex = 0;
    postLinkIndex = 0;
    memset(lastLoadedRTTI, 0, sizeof(lastLoadedRTTI));
    memset(filePath, 0, sizeof(filePath));
}

}   // namespace ns_NiStream_ctor

// @f4 0x141bb91c0
namespace ns_NiStream_dtor {
class NiObject;
class BSFixedString;

void NiFree(void* ptr);
void ClearResourceBucketChains(void* map);
void BSTArrayBase_dtor(BSTArrayBase* arrayBase);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void NiTNewInterface_NiPointer_NiObject_Deallocate(void* array);
void NiTNewInterface_BSFixedString_Deallocate(void* array);

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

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
        return (capacity & 0x80000000) ? static_cast<void*>(localBuffer) : data;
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

    uint32_t m_uiSaveFlags;
    char m_acHeaderAuthor[64];
    char m_acHeaderProcessScript[64];
    char m_acHeaderExportScript[64];
    char m_acHeaderExtra[260];
    BSTArray<void*, BSTSmallArrayHeapAllocator<32> > m_kSmallArray;
    uint32_t m_uiLoadVersion;
    uint32_t m_uiLoadUserVersion;
    char m_acFileName[260];
    uint16_t unk30C;
    uint16_t unk30E;
    void* unk310;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<uint32_t> m_kTopObjects;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kLinkIDs;
    NiTLargeObjectArray<BSFixedString> m_kStrings;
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

// @f4 0x141bb92f0
namespace ns_NiStream_InsertObject {
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) DeleteThis();
    }
};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    bool operator==(const NiPointer& object) const { return m_pObject == object.m_pObject; }
    bool operator==(const T* object) const { return m_pObject == object; }
    bool operator!=(const NiPointer& object) const { return m_pObject != object.m_pObject; }
    bool operator!=(const T* object) const { return m_pObject != object; }
    NiPointer& operator=(const NiPointer& other) {
        T* object = other.m_pObject;
        if (m_pObject != object) {
            T* oldObject = m_pObject;
            if (object) object->IncRefCount();
            m_pObject = object;
            if (oldObject) oldObject->DecRefCount();
        }
        return *this;
    }
};
template<class T> inline bool NiTIsEmpty(const T& object) { return object == T(0); }
template<class T> class NiTNewInterface;
template<class T, class Allocator = NiTNewInterface<T> > class NiTLargeArray {
public:
    virtual ~NiTLargeArray();
    T* m_pBase;
    unsigned int m_uiMaxSize, m_uiSize, m_uiESize, m_uiGrowBy;
    void SetSize(unsigned int);
    void Add(const T& object) {
        unsigned int index = m_uiSize;
        if (index >= m_uiMaxSize) SetSize(index + m_uiGrowBy);
        if (index >= m_uiSize) {
            m_uiSize = index + 1;
            if (object != 0) ++m_uiESize;
        } else {
            if (object != 0) {
                if (NiTIsEmpty(m_pBase[index])) ++m_uiESize;
            } else {
                if (m_pBase[index] != T(0)) --m_uiESize;
            }
        }
        m_pBase[index] = object;
    }
};
class NiStream {
public:
    void InsertObject(NiObject* pkObject);
    NiTLargeArray<NiPointer<NiObject> >& TopObjects() {
        return *reinterpret_cast<NiTLargeArray<NiPointer<NiObject> >*>(reinterpret_cast<char*>(this) + 0x358);
    }
};
// src: PC_PDB_2019 0x141bb92f0
void NiStream::InsertObject(NiObject* pkObject) {
    TopObjects().Add(pkObject);
}
}   // namespace ns_NiStream_InsertObject

// @f4 0x141bb93c0
namespace ns_NiStream_RemoveObject {
// src: PDB 1.10.155 (class, member, method and parameter names, bases, layouts and virtual slots of the stand-in types)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
};

// src: PDB 1.10.155 (the class template and its members; template parameter name ours)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr)
    {
        T* pObject = arPtr.m_pObject; // Q14: local pointer
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject; // Q14: stored after the reference is taken
    }
    ~NiPointer()
    {
        T* pObject = m_pObject; // Q14: local pointer
        if (pObject)
            pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject);
    NiPointer& operator=(const NiPointer& arPtr)
    {
        T* pNewObject = arPtr.m_pObject;
        T* pOldObject = m_pObject;
        if (pOldObject != pNewObject)
        {
            if (pNewObject)
                pNewObject->IncRefCount();
            m_pObject = pNewObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& ptr) const { return m_pObject == ptr.m_pObject; }
    bool operator==(T* apObject) const { return m_pObject == apObject; }
    bool operator!=(const NiPointer& ptr) const { return m_pObject != ptr.m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTNewInterface
{
};

// src: PDB 1.10.155 (the class template, its members and method parameter names; template parameter names ours)
template <class T0, class T1>
class NiTLargeArray
{
public:
    NiTLargeArray(const NiTLargeArray<T0, T1>&);
    NiTLargeArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
    NiTLargeArray<T0, T1>& operator=(const NiTLargeArray<T0, T1>&);

    virtual ~NiTLargeArray();

    unsigned int GetSize() const { return m_uiSize; }
    const T0& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T0 RemoveAt(unsigned int uiIndex);

    T0* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

// src: PDB 1.10.155 (the class template, its base and constructor parameter names; template parameter name ours)
template <class T0>
class NiTLargeObjectArray : public NiTLargeArray<T0, NiTNewInterface<T0> >
{
public:
    NiTLargeObjectArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
};

// src: PC_PDB_2019 0x141bbed70
template <class T0, class T1>
T0 NiTLargeArray<T0, T1>::RemoveAt(unsigned int uiIndex)
{
    if (uiIndex >= m_uiSize)
        return T0(0);

    T0 kElement = GetAt(uiIndex);
    m_pBase[uiIndex] = T0(0);
    if (kElement != T0(0))
        m_uiESize--;
    if (uiIndex == m_uiSize - 1)
        m_uiSize--;
    return kElement;
}

class NiBinaryStream;

// src: PDB 1.10.155 (class, member, method and parameter names, layouts and virtual slots of the stand-in type)
class NiStream
{
public:
    NiStream();

    virtual ~NiStream();
    virtual bool Load(const char* pcFileName);
    virtual bool Load(char* apcBuffer, unsigned __int64 auiBufferSize);
    virtual bool Load(NiBinaryStream* pkIstr);
    virtual bool Save(const char* pcFileName);
    virtual bool Save(char*& apcBuffer, unsigned __int64& auiBufferSize);
    virtual bool Save(NiBinaryStream* pkOstr);
    virtual bool RegisterFixedString(const class BSFixedString& kString);
    virtual bool RegisterSaveObject(NiObject* pkObject);
    virtual void ChangeObject(NiObject* pkNewObject);
    virtual unsigned int GetLinkIDFromObject(const NiObject* pkObject) const;
    virtual void SaveLinkID(const NiObject* pkObject);
    virtual bool LoadHeader();
    virtual void SaveHeader();
protected:
    virtual bool LoadStream();
    virtual bool SaveStream();
public:
    virtual void RegisterObjects();
protected:
    virtual void LoadTopLevelObjects();
public:
    virtual void SaveTopLevelObjects();
protected:
    virtual bool LoadObject();
public:
    virtual unsigned __int64 PreSaveObjectSizeTable();
    virtual bool SaveObjectSizeTable(unsigned __int64 auiStartOffset);
    virtual bool LoadObjectSizeTable();

    void RemoveObject(NiObject* pkObject);

    unsigned char unknown008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    unsigned char unknown378[0x20];
    NiBinaryStream* m_pkIstr;
    unsigned char unknown3a0[0x358];
};

// src: PC_PDB_2019 0x141bb93c0
void NiStream::RemoveObject(NiObject* pkObject)
{
    unsigned int uiSize = m_kTopObjects.GetSize();
    for (unsigned int uiIndex = 0; uiIndex < uiSize; ++uiIndex)
    {
        if (pkObject == m_kTopObjects.GetAt(uiIndex).m_pObject) // Q14: operand order
        {
            m_kTopObjects.RemoveAt(uiIndex);
            break;
        }
    }
}
}   // namespace ns_NiStream_RemoveObject

// @f4 0x141bb9540
namespace ns_NiStream_Load_char {
// src: PC_PDB_2019 0x141b3e530
class NiPath {
public:
    static bool Standardize(char* pcPath);
};

// src: modding community (Gamebryo binary stream interface)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const;
};

// src: modding community (Gamebryo file stream interface)
class NiFile : public NiBinaryStream {
public:
    enum OpenMode { READ_ONLY };

    virtual ~NiFile();
    virtual operator bool() const;
};
class NiObject;
class NiObjectGroup;
class NiSearchPath;

// NiFile factory used to open a binary stream.
// src: reasoned signature (path, mode, and buffer size)
NiFile* NiFile_GetFile(const char* pcFileName, NiFile::OpenMode eMode, size_t stBufferSize);

// src: modding community (Bethesda NIF export metadata)
struct BSStreamHeader {
    unsigned int version;
    char author[64];
    char processScript[64];
    char exportScript[64];
    char maxFilePath[260];
};

// src: modding community (Bethesda small array layout)
template <class T, unsigned int LocalCount>
class BSTSmallArray {
    unsigned int capacityAndLocalFlag;
    union {
        T* heap;
        T local[LocalCount];
    };
    unsigned int size;
};

// src: modding community (Gamebryo large array layout)
template <class T>
class NiTLargeArray {
    virtual ~NiTLargeArray();

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

// src: modding community (Gamebryo pointer map layout)
template <class Key, class Value>
class NiTPointerMap {
    struct Item {
        Item* next;
        Key key;
        Value value;
    };

    virtual ~NiTPointerMap();

    unsigned int m_uiHashSize;
    Item** m_ppkHashTable;
    unsigned int m_uiCount;
};

// src: PC_PDB_2019 0x141bb9540
class NiStream {
public:
    virtual ~NiStream();
    virtual bool Load(const char* pcFileName);
    virtual bool Load(char* pcBuffer, size_t stBufferSize);
    virtual bool Load(NiBinaryStream* pkStream);

private:
    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeArray<NiObject*> m_kObjects;
    NiTLargeArray<unsigned int> m_kObjectSizes;
    NiTLargeArray<NiObject*> m_kTopObjects;
    NiTLargeArray<const char*> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned int m_uiLinkIndex;
    unsigned int m_uiLinkBlockIndex;
    NiTPointerMap<const NiObject*, unsigned int> m_kRegisterMap;
    unsigned short m_usNiAVObjectFlags;
    unsigned short m_usNiTimeControllerFlags;
    unsigned short m_usNiPropertyFlags;
    unsigned short StreamFlags;
    unsigned int m_uiLoad;
    unsigned int m_uiLink;
    unsigned int m_uiPostLink;
    char m_acLastLoadedRTTI[260];
    unsigned int m_uiLastError;
    char m_acLastErrorMessage[260];
    char m_acFilePath[260];
};

// src: PC_PDB_2019 0x141bb9540
bool NiStream::Load(const char* pcFileName)
{
    char* pcLocalName = m_acFileName;
    strcpy_s(pcLocalName, sizeof(m_acFileName), pcFileName);
    NiPath::Standardize(pcLocalName);

    if (pcLocalName && *pcLocalName) {
        strncpy_s(m_acFilePath, sizeof(m_acFilePath), pcLocalName, sizeof(m_acFilePath) - 1);
        NiPath::Standardize(m_acFilePath);
    } else {
        m_acFilePath[0] = '\0';
    }

    std::unique_ptr<NiFile> file(NiFile_GetFile(pcLocalName, NiFile::READ_ONLY, 32768));
    bool bLoaded = false;
    if (file && *file) {
        bLoaded = Load(file.get());
    } else {
        m_uiLastError = 1;
        strcpy_s(m_acLastErrorMessage, sizeof(m_acLastErrorMessage), "Cannot open file.");
    }

    return bLoaded;
}
}   // namespace ns_NiStream_Load_char

// @f4 0x141bb9770
namespace ns_NiStream_Save_char_u_int64 {
struct Query {
    char pad[0x20];
    uint64_t value;
    char pad2[0x18];
};

void NiMemStream_ctor_void(Query* q);
void* NiMemStream_Str(Query* q);
void NiMemStream_dtor(Query* q);

struct Guard {
    Query q;
    Guard() { NiMemStream_ctor_void(&q); }
    ~Guard() { NiMemStream_dtor(&q); }
};

struct Provider {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual bool Run(Query* query);
};

bool NiStream_Save_char_u_int64(Provider* provider, void** result, uint64_t* value) {
    Guard g;
    bool ok = provider->Run(&g.q);
    *value = g.q.value;
    *result = NiMemStream_Str(&g.q);
    return ok;
}
}   // namespace ns_NiStream_Save_char_u_int64

// @f4 0x141bb9a50
namespace ns_NiStream_LoadFixedString {
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(BSFixedString&& other);

private:
    const char* m_text;
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream() {}
    virtual void GetStatus() = 0;
    virtual void SetStatus() = 0;
    virtual void GetMode() = 0;
    virtual void SetMode() = 0;
    virtual size_t Read(void* buffer, uint32_t byteCount) = 0;

    uint64_t position;
};

class NiStream {
public:
    NiBinaryStream* GetStream() const { return *(NiBinaryStream**)((const char*)this + 0x398); }
    BSFixedString* GetStrings() const { return *(BSFixedString**)((const char*)this + 0x380); }
};

void NiStream_LoadFixedString(NiStream* self, BSFixedString& out)
{
    uint32_t index;
    NiBinaryStream* stream = self->GetStream();
    size_t bytesRead = stream->Read(&index, 4);
    stream->position += bytesRead;
    if (index == (uint32_t)-1) {
        out = BSFixedString(nullptr);
        return;
    }
    out = self->GetStrings()[index];
}
}   // namespace ns_NiStream_LoadFixedString

// @f4 0x141bb9b80
namespace ns_NiStream_LoadCStringAsFixedString {
// src: PC_PDB_2019 0x141bb9b80
// Gamebryo/CoreLibs/NiMain/NiStream.cpp

void* NiMalloc(unsigned __int64 stSize);
void NiFree(void* pvMem);

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned __int64 uiSize, unsigned __int64 uiAlignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};

class BSFixedString
{
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& kString);
    BSFixedString& operator=(BSFixedString&& kString);
    static const BSFixedString& QEmptyString();

    const char* QString() const;
    unsigned int QLength() const;

    const char* pString;
};

class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& kInfo);

    unsigned __int64 Read(void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    unsigned __int64 Write(const void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesWritten = DoWrite(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesWritten;
        return uiBytesWritten;
    }

protected:
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes) = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

template <class T>
inline void NiStreamLoadBinary(NiBinaryStream& kStream, T& kValue)
{
    kStream.Read(&kValue, sizeof(T));
}

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& kValue)
{
    kStream.Write(&kValue, sizeof(T));
}

template <class T>
class NiTNewInterface
{
};

template <class T>
class NiTMallocInterface
{
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    unsigned int GetSize() const { return m_uiSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T* GetBase() const { return m_pBase; }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> >
{
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    unsigned int uiCapacityAndLocalFlag;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kData;
    unsigned int uiSize;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject;
class NiObjectGroup;
class NiSearchPath;

// Export information written after the NIF header (NiStream::SaveHeader writes the four strings).
struct BSStreamHeader
{
    unsigned int uiVersion;
    char acAuthor[64];
    char acProcessScript[64];
    char acExportScript[64];
    char acMaxFilePath[64];
    char acExtraInfo[196];  // not identified yet
};

class NiStream
{
public:
    virtual ~NiStream();

protected:
    void LoadCStringAsFixedString(BSFixedString& kString);

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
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

void NiStream::LoadCStringAsFixedString(BSFixedString& kString)
{
    int iLength;
    NiStreamLoadBinary(*m_pkIstr, iLength);

    if (iLength >= 1024)
    {
        char* pcString = (char*)NiMalloc(iLength + 1);
        m_pkIstr->Read(pcString, iLength);
        pcString[iLength] = 0;
        kString = BSFixedString(pcString);
        NiFree(pcString);
    }
    else if (iLength > 0)
    {
        char acString[1024];
        m_pkIstr->Read(acString, iLength);
        acString[iLength] = 0;
        kString = BSFixedString(acString);
    }
    else
    {
        kString = BSFixedString::QEmptyString();
    }
}
}   // namespace ns_NiStream_LoadCStringAsFixedString

// @f4 0x141bb9d40
namespace ns_NiStream_RegisterSaveObject {
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) DeleteThis();
    }
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p) : m_pObject(p) { if (p) p->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    bool operator==(const NiPointer& other) const { return m_pObject == other.m_pObject; }
    bool operator!=(const NiPointer& other) const { return m_pObject != other.m_pObject; }
    NiPointer& operator=(const NiPointer& other) {
        T* old = m_pObject;
        if (old != other.m_pObject) {
            if (other.m_pObject) other.m_pObject->IncRefCount();
            m_pObject = other.m_pObject;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};

extern void NiTLargeArray_SetSize(void *self, unsigned int uiMaxSize);

template<class T> class NiTLargeObjectArray {
public:
    virtual ~NiTLargeObjectArray();
    T* m_pBase;
    unsigned m_uiMaxSize, m_uiSize, m_uiESize, m_uiGrowBy;
    void Add(const T& element) {
        unsigned index = m_uiSize;
        if (index >= m_uiMaxSize)
            NiTLargeArray_SetSize(this, index + m_uiGrowBy);
        SetAt(index, element);
    }
    void SetAt(unsigned i, const T& element) {
        if (i >= m_uiSize) {
            m_uiSize = i + 1;
            if (element != T(0)) ++m_uiESize;
        } else if (element != T(0)) {
            if (m_pBase[i] == T(0)) ++m_uiESize;
        } else if (m_pBase[i] != T(0)) {
            --m_uiESize;
        }
        m_pBase[i] = element;
    }
};

class RegisterMap {
public:
    struct Entry {
        Entry* next;
        const NiObject* key;
        unsigned value;
    };
    virtual ~RegisterMap();
    virtual unsigned Hash(const NiObject*) const;
    virtual bool Equal(const NiObject*, const NiObject*) const;
    unsigned bucketCount;
    Entry** buckets;
    unsigned count;
    bool GetAt(const NiObject* key, unsigned& value) const {
        for (Entry* p = buckets[Hash(key)]; p; p = p->next) {
            if (Equal(key, p->key)) {
                value = p->value;
                return true;
            }
        }
        return false;
    }
};
extern void NiTMapBase_SetAt_NiObject_u_int(void *self, NiObject const* key, unsigned int val);
class NiStream {
    char headerAndSearchPath[784];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    char objectSizesAndStreams[120];
    RegisterMap m_kRegisterMap;
public:
    virtual bool RegisterSaveObject(NiObject*);
};

// src: PC_PDB_2019 0x141bb9d40
bool NiStream::RegisterSaveObject(NiObject* pkObject)
{
    unsigned uiLinkID;
    if (m_kRegisterMap.GetAt(pkObject, uiLinkID)) return false;
    NiTMapBase_SetAt_NiObject_u_int(&m_kRegisterMap, pkObject, m_kObjects.m_uiSize);
    m_kObjects.Add(pkObject);
    return true;
}
}   // namespace ns_NiStream_RegisterSaveObject

// @f4 0x141bb9e80
namespace ns_NiStream_ChangeObject {
// NiStream::ChangeObject
// src: PC_PDB_2019 0x141bb9e80
// src: New Vegas twin NiStream::ChangeObject (fnv_decomp gamebryo2.2/corelibs/nimain/nistream.cpp), CC0

class NiObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount() { unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount); if (!uiCount) DeleteThis(); }
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(const NiPointer& arPtr)
	{
		T* pNew = arPtr.m_pObject;
		T* pOld = m_pObject;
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
	bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
	bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }
	T* m_pObject;
};

template <class T>
class NiTNewInterface
{
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
	virtual ~NiTLargeArray();
	void SetAt(unsigned int uiIndex, const T& element);


	T* m_pBase;
	unsigned int m_uiMaxSize;
	unsigned int m_uiSize;
	unsigned int m_uiESize;
	unsigned int m_uiGrowBy;
};

template <class T, class TAlloc>
void NiTLargeArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
	if (uiIndex >= m_uiSize)
	{
		m_uiSize = uiIndex + 1;
		if (element != T(0))
			m_uiESize++;
	}
	else
	{
		if (element != T(0))
		{
			if (m_pBase[uiIndex] == T(0))
				m_uiESize++;
		}
		else
		{
			if (m_pBase[uiIndex] != T(0))
				m_uiESize--;
		}
	}
	m_pBase[uiIndex] = element;
}

class NiStream
{
public:
	virtual ~NiStream();
	virtual void ChangeObject(NiObject* pkNewObject);

	unsigned char pad_0008[0x318 - 0x8];
	NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > > m_kObjects;   // 318
	unsigned char pad_0338[0x3d8 - 0x338];
	unsigned int m_uiLoad;   // 3d8
};

void NiStream::ChangeObject(NiObject* pkNewObject)
{
	m_kObjects.SetAt(m_uiLoad, pkNewObject);
}
}   // namespace ns_NiStream_ChangeObject

// @f4 0x141bba480
namespace ns_NiStream_SDMInit {
// src: PC_PDB_2019 0x141bba480

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern void* NiStream_ms_pkLoaders;
    extern void* NiStream_ms_pkPostProcessFunctions;
    extern unsigned char NiStream_bUseDefaultPath;
}

void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
void* NiMalloc(size_t size);

class NiObject {
};

class NiStream;

typedef NiObject* (*CreateFn)();
typedef void (__cdecl *LoadFn)(NiStream&, NiObject*);

class NiMemObject {
public:
    static void* operator new(size_t uiSize) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(uiSize, 0, false);
    }
};

template <class T>
class NiTPointerAllocator {
};

template <class TKey, class TVAL>
class NiTMapItem {
public:
    NiTMapItem* m_pkNext;
    TKey m_key;
    TVAL m_val;
};

template <class TheAllocator, class TKey, class TVAL>
class NiTMapBase : public NiMemObject {
public:
    NiTMapBase(unsigned int uiHashSize) {
        m_uiHashSize = uiHashSize;
        m_uiCount = 0;
        m_ppkHashTable = (void**)NiMalloc(uiHashSize * sizeof(void*));
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(void*));
    }
    virtual ~NiTMapBase() throw() {}

    unsigned int m_uiHashSize;   // +0x08
    char m_pad0[4];              // +0x0c
    void** m_ppkHashTable;       // +0x10
    unsigned int m_uiCount;      // +0x18
    char m_pad1[4];              // +0x1c
};

template <class T>
class NiTStringPointerMap : public NiTMapBase<NiTPointerAllocator<size_t>, char const*, T> {
public:
    NiTStringPointerMap(unsigned int uiHashSize)
        : NiTMapBase<NiTPointerAllocator<size_t>, char const*, T>(uiHashSize) {
        m_bAutoGrow = false;
    }

    bool m_bAutoGrow;   // +0x20
    char m_pad2[7];     // +0x21
};

template <class T, class Alloc>
class NiTArray : public NiMemObject {
public:
    NiTArray() {
        m_usMaxSize = 0;
        m_usSize = 0;
        m_usESize = 0;
        m_usGrowBy = 3;
        m_pBase = 0;
    }
    virtual ~NiTArray() throw() {}

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTMallocInterface {
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray() throw() {
    }
};

class NiStream {
public:
    static void _SDMInit() throw();
};

void NiStream::_SDMInit() throw()
{
    NiStream_ms_pkLoaders = new NiTStringPointerMap<CreateFn>(59);
    NiStream_ms_pkPostProcessFunctions = new NiTPrimitiveArray<LoadFn>();
    NiStream_bUseDefaultPath = 1;
}
}   // namespace ns_NiStream_SDMInit

// @f4 0x141bbb300
namespace ns_NiStream_LoadTopLevelObjects {
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) DeleteThis();
    }
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p) : m_pObject(p) { if (p) p->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    bool operator==(const NiPointer& other) const { return m_pObject == other.m_pObject; }
    bool operator!=(const NiPointer& other) const { return m_pObject != other.m_pObject; }
    NiPointer& operator=(const NiPointer& other) {
        T* old = m_pObject;
        if (old != other.m_pObject) {
            if (other.m_pObject) other.m_pObject->IncRefCount();
            m_pObject = other.m_pObject;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};

template<class T> class NiTLargeObjectArray {
public:
    virtual ~NiTLargeObjectArray();
    T* m_pBase;
    unsigned m_uiMaxSize, m_uiSize, m_uiESize, m_uiGrowBy;
    void SetAt(unsigned i, const T& element) {
        if (i >= m_uiSize) {
            m_uiSize = i + 1;
            if (element != T(0)) ++m_uiESize;
        } else if (element != T(0)) {
            if (m_pBase[i] == T(0)) ++m_uiESize;
        } else if (m_pBase[i] != T(0)) {
            --m_uiESize;
        }
        m_pBase[i] = element;
    }
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(int);
    virtual unsigned long long GetPosition() const;
    virtual void CopyFromStream(NiBinaryStream&);
    virtual size_t DoRead(void*, size_t);
    size_t m_uiAbsoluteCurrentPos;
    void Read(unsigned& value) { m_uiAbsoluteCurrentPos += DoRead(&value, sizeof(value)); }
};

extern void NiTLargeArray_SetSize(void *self, unsigned int uiMaxSize);
class NiStream {
    unsigned char headerAndSearchPath[784];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    unsigned char m_kObjectSizes[32];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    unsigned char m_kFixedStrings[32];
    NiBinaryStream* m_pkIstr;
protected:
    virtual void LoadTopLevelObjects();
};

// src: PC_PDB_2019 0x141bbb300
void NiStream::LoadTopLevelObjects()
{
    unsigned uiTopObjects;
    m_pkIstr->Read(uiTopObjects);
    NiTLargeArray_SetSize(&m_kTopObjects, uiTopObjects);
    for (unsigned i = 0; i < uiTopObjects; ++i) {
        unsigned uiLinkID;
        m_pkIstr->Read(uiLinkID);
        m_kTopObjects.SetAt(i, uiLinkID == ~0u ? 0 : m_kObjects.m_pBase[uiLinkID].m_pObject);
    }
}
}   // namespace ns_NiStream_LoadTopLevelObjects

// @f4 0x141bbb4a0
namespace ns_NiStream_LoadObject {
class NiStream;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            if (arPointer.m_pObject)
                arPointer.m_pObject->IncRefCount();
            m_pObject = arPointer.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& arPointer) const { return m_pObject == arPointer.m_pObject; }
    bool operator!=(const NiPointer& arPointer) const { return m_pObject != arPointer.m_pObject; }

    T* m_pObject;
};

// The scene-graph object base: slot 27 is LoadBinary (the game's NiObject vftable 0x142e142c8; 40 slots).
class NiObject : public NiRefObject
{
public:
    virtual const void* GetRTTI() const;   // slot 2
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual void UnresolvedSlot5();
    virtual void UnresolvedSlot6();
    virtual void UnresolvedSlot7();
    virtual void UnresolvedSlot8();
    virtual void UnresolvedSlot9();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UnresolvedSlot20();
    virtual void UnresolvedSlot21();
    virtual void UnresolvedSlot22();
    virtual void UnresolvedSlot23();
    virtual void UnresolvedSlot24();
    virtual void UnresolvedSlot25();
    virtual void UnresolvedSlot26();
    virtual void LoadBinary(NiStream& arStream);   // slot 27
};

// src: PC_PDB_2019 (NiTNewInterface<T>)
template <class T>
class NiTNewInterface
{
};

// src: PC_PDB_2019 (gamebryo NiTLargeArray: vftable, m_pBase, m_uiMaxSize, m_uiSize, m_uiESize, m_uiGrowBy)
template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void SetSize(unsigned int uiMaxSize);                                     // 0x141b96230
    unsigned int Add(const T& element) { return SetAtGrow(m_uiSize, element); }
    unsigned int SetAtGrow(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_uiMaxSize)
            SetSize(uiIndex + m_uiGrowBy);
        SetAt(uiIndex, element);
        return uiIndex;
    }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_uiSize)
        {
            m_uiSize = uiIndex + 1;
            if (element != T(0))
                m_uiESize++;
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[uiIndex] == T(0))
                    m_uiESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != T(0))
                    m_uiESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }

    T* m_pBase;                // 0x08
    unsigned int m_uiMaxSize;  // 0x10
    unsigned int m_uiSize;     // 0x14
    unsigned int m_uiESize;    // 0x18
    unsigned int m_uiGrowBy;   // 0x1c
};

// src: PC_PDB_2019 (NiTLargeObjectArray<T>)
template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

// src: PC_PDB_2019 (NiBinaryStream: the read position at +8; slot 5 reads raw bytes)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void UnresolvedSlot1();
    virtual void UnresolvedSlot2();
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes);   // slot 5

    unsigned __int64 Read(void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    unsigned __int64 m_uiAbsoluteCurrentPos;   // 0x08
};

typedef NiObject* (*CreateFunction)();

// src: PC_PDB_2019 (gamebryo NiTMapItem / NiTStringPointerMap: the hash and key compare are virtual)
template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;   // 0x00
    TKEY m_key;             // 0x08
    TVAL m_val;             // 0x10
};

template <class TVAL>
class NiTStringPointerMap
{
public:
    virtual ~NiTStringPointerMap();
    virtual unsigned int KeyToHashIndex(const char* key) const;
    virtual bool IsKeysEqual(const char* key1, const char* key2) const;

    bool GetAt(const char* key, TVAL& val) const
    {
        unsigned int uiIndex = KeyToHashIndex(key);
        NiTMapItem<const char*, TVAL>* pkItem = m_pkHashTable[uiIndex];
        while (pkItem)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
            pkItem = pkItem->m_pkNext;
        }
        return false;
    }

    unsigned int m_uiHashSize;                       // 0x08
    NiTMapItem<const char*, TVAL>** m_pkHashTable;   // 0x10
};

// src: PC_PDB_2019 (NiStream, 1784 bytes; only the members used here)
class NiStream
{
public:
    // src: gamebryo NiStream error codes
    enum
    {
        NO_CREATE_FUNCTION = 5
    };

protected:
    virtual bool LoadObject();

    // Reads a class name stored as its length and its characters.
    // src: reasoned name (an inlined helper: the PDB lists aucRTTI as LoadObject's only local, so the length the game
    // reads into the stack belongs to a helper, not to LoadObject)
    void LoadRTTIString(char* acName)
    {
        unsigned int uiLength;
        m_pkIstr->Read(&uiLength, 4);
        m_pkIstr->Read(acName, uiLength);
        acName[uiLength] = 0;
    }

public:
    unsigned char unk008[0x310];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;   // 0x318
    unsigned char unk338[0x60];
    NiBinaryStream* m_pkIstr;                                // 0x398
    unsigned char unk3a0[0x148];
    unsigned int m_uiLastError;                              // 0x4e8
    char m_acLastErrorMessage[260];                          // 0x4ec
};

extern NiTStringPointerMap<CreateFunction>* NiStream_ms_pkLoaders;   // NiStream::ms_pkLoaders (src: reasoned name; no map binding)

// src: PC_PDB_2019 0x141bbb4a0
bool NiStream::LoadObject()
{
    char aucRTTI[256];
    LoadRTTIString(aucRTTI);

    CreateFunction pfnFunc;
    if (!NiStream_ms_pkLoaders->GetAt(aucRTTI, pfnFunc))
    {
        m_uiLastError = NO_CREATE_FUNCTION;
        strcpy_s(m_acLastErrorMessage, 260, aucRTTI);
        strcat_s(m_acLastErrorMessage, 260, ": cannot find create function.");
        return false;
    }

    NiObject* pkObject = pfnFunc();
    m_kObjects.Add(pkObject);
    pkObject->LoadBinary(*this);
    return true;
}
}   // namespace ns_NiStream_LoadObject

// @f4 0x141bbb9d0
namespace ns_NiStream_LoadRTTI {
class NiObject : public NiRefObject
{
public:
    using NiRefObject::DeleteThis;
};

// src: Gamebryo 2.6 source (NiSmartPointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0)
    {
        m_pObject = pObject;
        // Q14: the argument is tested and incremented, not m_pObject as Gamebryo 2.6 writes it; through the member the
        // compiler keeps the temporary pointer as a whole object and gives it rbx ahead of this (rbx/rdi swapped)
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    // Q14: the new pointer is stored before the old one is released (Gamebryo 2.6 releases first); the game stores first
    NiPointer& operator=(const NiPointer& ptr)
    {
        T* pOld = m_pObject;
        if (pOld != ptr.m_pObject)
        {
            if (ptr.m_pObject)
                ptr.m_pObject->IncRefCount();
            m_pObject = ptr.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& ptr) const { return (m_pObject == ptr.m_pObject); }
    bool operator!=(const NiPointer& ptr) const { return (m_pObject != ptr.m_pObject); }
    T* m_pObject;
};

// src: Gamebryo 2.6 source (NiTLargeArray.h, NiTLargeArray.inl)
template <class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();
    unsigned int GetAllocatedSize() const { return m_uiMaxSize; }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_uiSize)
        {
            m_uiSize = uiIndex + 1;
            if (element != T(0))
            {
                m_uiESize++;
            }
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[uiIndex] == T(0))
                {
                    m_uiESize++;
                }
            }
            else
            {
                if (m_pBase[uiIndex] != T(0))
                {
                    m_uiESize--;
                }
            }
        }

        m_pBase[uiIndex] = element;
    }

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

// src: PC_PDB_2019 (NiBinaryStream: absolute position at 0x8, the read through vtable slot 5)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void GetStatus();
    virtual void SetStatus();
    virtual void GetMode();
    virtual void SetMode();
    virtual uint64_t DoRead(void* pvBuffer, uint64_t uiBytes);

    void Read(void* pvBuffer, uint64_t uiBytes)
    {
        m_uiAbsoluteCurrentPos += DoRead(pvBuffer, uiBytes);
    }

    uint64_t m_uiAbsoluteCurrentPos;
};

// src: Gamebryo 2.6 source (NiTMapBase.h, NiTMapBase.inl GetAt); hashing and key compare are virtual here (vtable slots 1, 2)
template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

template <class TKEY, class TVAL>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    bool GetAt(TKEY key, TVAL& val) const
    {
        unsigned int uiIndex = KeyToHashIndex(key);
        NiTMapItem<TKEY, TVAL>* pkItem = m_ppkHashTable[uiIndex];
        while (pkItem)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
            pkItem = pkItem->m_pkNext;
        }
        return false;
    }

    unsigned int m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
};

// src: Gamebryo 2.6 source (NiSystem.inl)
inline char* NiStrcpy(char* pcDest, size_t stDestSize, const char* pcSrc)
{
    strcpy_s(pcDest, stDestSize, pcSrc);
    return pcDest;
}

inline char* NiStrcat(char* pcDest, size_t stDestSize, const char* pcSrc)
{
    strcat_s(pcDest, stDestSize, pcSrc);
    return pcDest;
}

typedef NiObject* (*CreateFunction)();

extern NiTMapBase<const char*, CreateFunction>* NiStream_ms_pkLoaders;   // NiStream::ms_pkLoaders

class NiStream
{
public:
    virtual ~NiStream();

    enum
    {
        STREAM_OKAY,
        FILE_NOT_LOADED,
        NOT_NIF_FILE,
        OLDER_VERSION,
        LATER_VERSION,
        NO_CREATE_FUNCTION,
        ENDIAN_MISMATCH
    };

protected:
    enum
    {
        MAX_RTTI_LEN = 256,
        SKIPPABLE_MASK = 0x8000,
        NI_MAX_PATH = 260
    };

    bool LoadRTTI();
    void LoadRTTIString(char* pcString)
    {
        unsigned int uiLength;
        m_pkIstr->Read(&uiLength, sizeof(uiLength));
        m_pkIstr->Read(pcString, uiLength);
        pcString[uiLength] = 0;
    }
    void RTTIError(const char* pcRTTI)
    {
        m_uiLastError = NO_CREATE_FUNCTION;
        NiStrcpy(m_acLastErrorMessage, NI_MAX_PATH, pcRTTI);
        NiStrcat(m_acLastErrorMessage, NI_MAX_PATH, ": cannot find create function.");
    }

    unsigned char pad_0008[0x310];                            // 0x008
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;     // 0x318
    unsigned char pad_0338[0x60];                             // 0x338
    NiBinaryStream* m_pkIstr;                                 // 0x398
    unsigned char pad_03a0[0x148];                            // 0x3a0
    unsigned int m_uiLastError;                               // 0x4e8
    char m_acLastErrorMessage[NI_MAX_PATH];                   // 0x4ec
};

// src: PC_PDB_2019 0x141bbb9d0
// src: Gamebryo 2.6 source (NiStream::LoadRTTI, NiStream::LoadRTTIString, NiStream::RTTIError)
bool NiStream::LoadRTTI()
{
    unsigned short usRTTICount;
    m_pkIstr->Read(&usRTTICount, sizeof(usRTTICount));

    MemoryManager::AutoScrapBuffer buffer(usRTTICount * sizeof(CreateFunction), 8);
    CreateFunction* ppfnCreate = static_cast<CreateFunction*>(buffer.pPtr);

    unsigned int i;
    for (i = 0; i < usRTTICount; i++)
    {
        char aucRTTI[MAX_RTTI_LEN];
        LoadRTTIString(aucRTTI);

        // Determine if a create function exists for the RTTI name
        if (!NiStream_ms_pkLoaders->GetAt(aucRTTI, ppfnCreate[i]))
        {
            RTTIError(aucRTTI);
            ppfnCreate[i] = 0;
        }
    }

    for (i = 0; i < m_kObjects.GetAllocatedSize(); i++)
    {
        unsigned short usRTTI;
        bool bSkippable = false;

        m_pkIstr->Read(&usRTTI, sizeof(usRTTI));
        if ((usRTTI & SKIPPABLE_MASK) != 0)
        {
            bSkippable = true;
            usRTTI &= ~SKIPPABLE_MASK;
        }

        bool bFound = ppfnCreate[usRTTI] != 0;
        if (!bFound && !bSkippable)
        {
            return false;
        }
        else if (!bFound)
        {
            m_kObjects.SetAt(i, 0);
        }
        else
        {
            NiObject* pkObject = ppfnCreate[usRTTI]();
            m_kObjects.SetAt(i, pkObject);
        }
    }

    return true;
}
}   // namespace ns_NiStream_LoadRTTI

// @f4 0x141bbbd20
namespace ns_NiStream_SaveRTTI {
// src: PC_PDB_2019 0x141bbbd20
void* _NiMalloc(size_t size);
void _NiFree(void* p);
void* NiMalloc(size_t size);
void NiFree(void* p);

struct BSPointerAllocator
{
    unsigned int m_uiCount;
    void* Allocate();
};

template <class A, class K, class V>
class NiTMapBase
{
public:
    struct NiTMapItem
    {
        NiTMapItem* m_pkNext;
        K m_key;
        V m_val;
    };

    NiTMapBase(unsigned int uiHashSize)
    {
        m_uiHashSize = uiHashSize;
        m_kAllocator.m_uiCount = 0;
        m_ppkHashTable = (NiTMapItem**)NiMalloc(sizeof(NiTMapItem*) * uiHashSize);
        memset(m_ppkHashTable, 0, sizeof(NiTMapItem*) * m_uiHashSize);
    }

    virtual ~NiTMapBase()
    {
        RemoveAll();
        NiFree(m_ppkHashTable);
    }

    virtual unsigned int KeyToHashIndex(K key) const = 0;
    virtual bool IsKeysEqual(K key1, K key2) const = 0;
    virtual void SetValue(NiTMapItem* pkItem, K key, V val) = 0;
    virtual void ClearValue(NiTMapItem* pkItem) = 0;
    virtual void Reserved() {}
    virtual void DeleteItem(NiTMapItem* pkItem) = 0;

    void RemoveAll()
    {
        for (unsigned int i = 0; i < m_uiHashSize; i++)
        {
            while (m_ppkHashTable[i])
            {
                NiTMapItem* pkSave = m_ppkHashTable[i];
                m_ppkHashTable[i] = m_ppkHashTable[i]->m_pkNext;
                ClearValue(pkSave);
                DeleteItem(pkSave);
            }
        }
        m_kAllocator.m_uiCount = 0;
    }

    bool GetAt(K key, V& val) const
    {
        unsigned int i = KeyToHashIndex(key);
        for (NiTMapItem* pkItem = m_ppkHashTable[i]; pkItem; pkItem = pkItem->m_pkNext)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
        }
        return false;
    }

    NiTMapItem* GetFirstPos() const
    {
        for (unsigned int i = 0; i < m_uiHashSize; i++)
        {
            if (m_ppkHashTable[i])
                return m_ppkHashTable[i];
        }
        return 0;
    }

    void GetNext(NiTMapItem*& pos, K& key, V& val) const
    {
        NiTMapItem* pkItem = pos;
        key = pkItem->m_key;
        val = pkItem->m_val;
        if (pkItem->m_pkNext)
        {
            pos = pkItem->m_pkNext;
            return;
        }
        unsigned int i = KeyToHashIndex(pkItem->m_key);
        for (i++; i < m_uiHashSize; i++)
        {
            pkItem = m_ppkHashTable[i];
            if (pkItem)
            {
                pos = pkItem;
                return;
            }
        }
        pos = 0;
    }

    unsigned int GetCount() const { return m_kAllocator.m_uiCount; }

    unsigned int m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    BSPointerAllocator m_kAllocator;
};

template <class T> class NiTPointerAllocator {};
typedef NiTPointerAllocator<unsigned __int64> NiTPointerAllocator_u64;

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    typedef typename NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>::NiTMapItem NiTMapItem;
    NiTPointerMap(unsigned int uiHashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>(uiHashSize) {}
    virtual ~NiTPointerMap() { this->RemoveAll(); }
    virtual unsigned int KeyToHashIndex(K key) const { return (unsigned int)((size_t)key % this->m_uiHashSize); }
    virtual bool IsKeysEqual(K key1, K key2) const { return key1 == key2; }
    virtual void SetValue(NiTMapItem* pkItem, K key, V val) { pkItem->m_key = key; pkItem->m_val = val; }
    virtual void ClearValue(NiTMapItem*) {}
    NiTMapItem* NewItem() { return (NiTMapItem*)this->m_kAllocator.Allocate(); }
    virtual void DeleteItem(NiTMapItem*) {}
};

template <class Base, class V>
class NiTStringTemplateMap : public Base
{
public:
    typedef typename Base::NiTMapItem NiTMapItem;
    NiTStringTemplateMap(unsigned int uiHashSize, bool bCopy) : Base(uiHashSize) { m_bCopy = bCopy; }
    virtual ~NiTStringTemplateMap()
    {
        if (m_bCopy)
        {
            for (unsigned int i = 0; i < this->m_uiHashSize; i++)
            {
                NiTMapItem* pkItem = this->m_ppkHashTable[i];
                while (pkItem)
                {
                    const char* pcKey = pkItem->m_key;
                    pkItem = pkItem->m_pkNext;
                    NiFree((void*)pcKey);
                }
            }
        }
    }
    virtual unsigned int KeyToHashIndex(const char* pcKey) const
    {
        unsigned int uiHash = 0;
        while (*pcKey)
            uiHash = (uiHash << 5) + uiHash + *pcKey++;
        return uiHash % this->m_uiHashSize;
    }
    virtual bool IsKeysEqual(const char* pcKey1, const char* pcKey2) const { return strcmp(pcKey1, pcKey2) == 0; }
    virtual void SetValue(NiTMapItem* pkItem, const char* pcKey, V val)
    {
        if (!m_bCopy)
            pkItem->m_key = pcKey;
        pkItem->m_val = val;
    }
    virtual void ClearValue(NiTMapItem*) {}

    void SetAt(const char* pcKey, V val)
    {
        unsigned int i = this->KeyToHashIndex(pcKey);
        for (NiTMapItem* pkItem = this->m_ppkHashTable[i]; pkItem; pkItem = pkItem->m_pkNext)
        {
            if (this->IsKeysEqual(pcKey, pkItem->m_key))
            {
                if (!m_bCopy)
                    pkItem->m_key = pcKey;
                pkItem->m_val = val;
                return;
            }
        }
        NiTMapItem* pkItem = this->NewItem();
        this->SetValue(pkItem, pcKey, val);
        pkItem->m_pkNext = this->m_ppkHashTable[i];
        this->m_ppkHashTable[i] = pkItem;
        this->m_kAllocator.m_uiCount++;
    }

    bool m_bCopy;
};

template <class V>
class NiTStringPointerMap : public NiTStringTemplateMap<NiTPointerMap<const char*, V>, V>
{
public:
    NiTStringPointerMap(unsigned int uiHashSize = 37, bool bCopy = true)
        : NiTStringTemplateMap<NiTPointerMap<const char*, V>, V>(uiHashSize, bCopy) {}
};

class NiRTTI
{
public:
    const char* m_pcName;
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void P01(); virtual void P02(); virtual void P03(); virtual void P04();
    virtual void P05(); virtual void P06(); virtual void P07(); virtual void P08();
    virtual void P09(); virtual void P10(); virtual void P11(); virtual void P12();
    virtual void P13(); virtual void P14(); virtual void P15(); virtual void P16();
    virtual void P17(); virtual void P18(); virtual void P19(); virtual void P20();
    virtual void P21(); virtual void P22(); virtual void P23(); virtual void P24();
    virtual void P25(); virtual void P26(); virtual void P27(); virtual void P28();
    virtual void P29(); virtual void P30(); virtual void P31(); virtual void P32();
    virtual void P33();
    virtual bool IsStreamedAsPointer() const;
    virtual const NiRTTI* GetRTTI() const;
};

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void P1(); virtual void P2(); virtual void P3(); virtual void P4(); virtual void P5();
    virtual size_t Write(const void* pvBuffer, size_t uiBytes);
    size_t m_uiAbsoluteCurrentPos;
};

template <class T>
static inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& v)
{
    kStream.m_uiAbsoluteCurrentPos += kStream.Write(&v, sizeof(T));
}

static inline void NiStreamSaveBinary(NiBinaryStream& kStream, const char* pcBuffer, size_t uiCount)
{
    kStream.m_uiAbsoluteCurrentPos += kStream.Write(pcBuffer, uiCount);
}

class NiStream
{
public:
    unsigned char m_pad0[0x318];
    void* m_kObjectsVT;
    NiObject** m_pObjects;
    unsigned int m_uiObjectsMax;
    unsigned int m_uiObjectsSize;
    unsigned char m_pad1[0x70];
    NiBinaryStream* m_pkOstr;
protected:
    void SaveRTTI();
};

void NiStream::SaveRTTI()
{
    NiTStringPointerMap<unsigned short> kRTTIMap(37, false);
    unsigned int i;
    const char* pcKey;
    unsigned short usVal;
    for (i = 0; i < m_uiObjectsSize; i++)
    {
        const char* pcRTTI = m_pObjects[i]->GetRTTI()->m_pcName;
        unsigned short usRTTI;
        if (!kRTTIMap.GetAt(pcRTTI, usRTTI))
            kRTTIMap.SetAt(pcRTTI, (unsigned short)kRTTIMap.GetCount());
    }

    unsigned short usRTTICount = (unsigned short)kRTTIMap.GetCount();
    const char** ppcRTTIs = (const char**)NiMalloc(sizeof(const char*) * usRTTICount);
    NiTStringPointerMap<unsigned short>::NiTMapItem* pos = kRTTIMap.GetFirstPos();
    while (pos)
    {
        kRTTIMap.GetNext(pos, pcKey, usVal);
        ppcRTTIs[usVal] = pcKey;
    }

    NiStreamSaveBinary(*m_pkOstr, usRTTICount);
    for (unsigned int j = 0; j < usRTTICount; j++)
    {
        const char* pcName = ppcRTTIs[j];
        unsigned int uiLen = pcName ? (unsigned int)strlen(pcName) : 0;
        NiStreamSaveBinary(*m_pkOstr, uiLen);
        if (uiLen)
            NiStreamSaveBinary(*m_pkOstr, pcName, uiLen);
    }
    NiFree(ppcRTTIs);

    for (i = 0; i < m_uiObjectsSize; i++)
    {
        NiObject* pkObject = m_pObjects[i];
        unsigned short usRTTI;
        kRTTIMap.GetAt(pkObject->GetRTTI()->m_pcName, usRTTI);
        if (pkObject->IsStreamedAsPointer())
            usRTTI |= 0x8000;
        NiStreamSaveBinary(*m_pkOstr, usRTTI);
    }
}
}   // namespace ns_NiStream_SaveRTTI

// @f4 0x141bbc430
namespace ns_NiStream_LoadFixedStringTable {
// src: PC_PDB_2019 0x141bbc430
// Gamebryo/CoreLibs/NiMain/NiStream.cpp

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned __int64 uiSize, unsigned __int64 uiAlignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};

class BSFixedString
{
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();

    const char* QString() const;
    unsigned int QLength() const;

    const char* pString;
};

class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& kInfo);

    unsigned __int64 Read(void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    unsigned __int64 Write(const void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesWritten = DoWrite(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesWritten;
        return uiBytesWritten;
    }

protected:
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes) = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

template <class T>
inline void NiStreamLoadBinary(NiBinaryStream& kStream, T& kValue)
{
    kStream.Read(&kValue, sizeof(T));
}

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& kValue)
{
    kStream.Write(&kValue, sizeof(T));
}

template <class T>
class NiTNewInterface
{
};

template <class T>
class NiTMallocInterface
{
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    unsigned int GetSize() const { return m_uiSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T* GetBase() const { return m_pBase; }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> >
{
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    unsigned int uiCapacityAndLocalFlag;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kData;
    unsigned int uiSize;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject;
class NiObjectGroup;
class NiSearchPath;

// Export information written after the NIF header (NiStream::SaveHeader writes the four strings).
struct BSStreamHeader
{
    unsigned int uiVersion;
    char acAuthor[64];
    char acProcessScript[64];
    char acExportScript[64];
    char acMaxFilePath[64];
    char acExtraInfo[196];  // not identified yet
};

class NiStream
{
public:
    virtual ~NiStream();

protected:
    bool LoadFixedStringTable();

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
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

bool NiStream::LoadFixedStringTable()
{
    unsigned int uiStringCount;
    NiStreamLoadBinary(*m_pkIstr, uiStringCount);
    m_kFixedStrings.SetSize(uiStringCount);

    unsigned int uiMaxStringSize;
    NiStreamLoadBinary(*m_pkIstr, uiMaxStringSize);
    MemoryManager::AutoScrapBuffer buffer(uiMaxStringSize + 1, 8);
    char* pcBuffer = (char*)buffer.GetPtr();

    for (unsigned short us = 0; us < uiStringCount; us++)
    {
        unsigned int uiLength = 0;
        NiStreamLoadBinary(*m_pkIstr, uiLength);
        if (uiLength)
            m_pkIstr->Read(pcBuffer, uiLength);
        pcBuffer[uiLength] = 0;
        m_kFixedStrings.SetAt(us, BSFixedString(pcBuffer));
    }
    return true;
}
}   // namespace ns_NiStream_LoadFixedStringTable

// @f4 0x141bbe2b0
namespace ns_NiTNewInterface_BSFixedString_Allocate {
// Allocates an array of empty fixed strings on the engine heap.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // Returns the heap, setting it up on first use.  src: reasoned name
    static MemoryManager& Get();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Get()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// A pooled, reference-counted string.  src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    static void* operator new[](size_t size) { return MemoryManager::Get().Allocate(size, 0, false); }
    static void operator delete[](void* block);

    const char* data;
};

BSFixedString* NiTNewInterface_BSFixedString_Allocate(uint32_t count)
{
    return new BSFixedString[count];
}
}   // namespace ns_NiTNewInterface_BSFixedString_Allocate

// @f4 0x141bbea90
namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_RemoveAll {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arSource);

    void* pData;
};

template <class T>
class NiTNewInterface
{
};

template <class T, class Interface>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();
    void RemoveAll();

    T* m_pBase;                 // 0x08
    unsigned int m_uiMaxSize;   // 0x10
    unsigned int m_uiSize;      // 0x14
    unsigned int m_uiESize;     // 0x18
    unsigned int m_uiGrowBy;    // 0x1c
};

// src: PC_PDB_2019 0x141bbea90
template <class T, class Interface>
void NiTLargeArray<T, Interface>::RemoveAll()
{
    for (unsigned int i = 0; i < m_uiSize; i++)
        m_pBase[i] = BSFixedString((const char*)0);
    m_uiSize = 0;
    m_uiESize = 0;
}

template void NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >::RemoveAll();
}   // namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_RemoveAll

// @f4 0x141bbf6d0
namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetSize {
// src: PC_PDB_2019 0x141bbf6d0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp (template instantiated here)

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSFixedString
{
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& kString);
    BSFixedString& operator=(BSFixedString&& kString);
    bool operator!=(const BSFixedString& kString) const { return pString != kString.pString; }

    static void operator delete[](void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

    const char* pString;
};

template <class T>
class NiTNewInterface
{
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray) { delete[] pArray; }
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void SetSize(unsigned int uiMaxSize);

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T, class TAlloc>
void NiTLargeArray<T, TAlloc>::SetSize(unsigned int uiMaxSize)
{
    if (uiMaxSize == m_uiMaxSize)
        return;

    // Release the elements beyond the new end.
    if (uiMaxSize < m_uiSize)
    {
        for (unsigned int i = uiMaxSize; i < m_uiSize; i++)
        {
            if (m_pBase[i] != T(0))
            {
                m_pBase[i] = T(0);
                m_uiESize--;
            }
        }
        m_uiSize = uiMaxSize;
    }

    T* pSaveBase = m_pBase;
    m_uiMaxSize = uiMaxSize;
    if (uiMaxSize > 0)
    {
        m_pBase = TAlloc::Allocate(m_uiMaxSize);

        unsigned int i;
        for (i = 0; i < m_uiSize; i++)
            m_pBase[i] = pSaveBase[i];
        for (i = m_uiSize; i < m_uiMaxSize; i++)
            m_pBase[i] = T(0);
    }
    else
    {
        m_pBase = 0;
    }

    TAlloc::Deallocate(pSaveBase);
}

template void NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >::SetSize(unsigned int uiMaxSize);
}   // namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetSize
