// Functions of gamebryo/corelibs/nimain/NiStream in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <type_traits>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <Windows.h>
#include <intrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include <new>
#include <cstring>
#include "NiObject.h"
#include <xmmintrin.h>
#include "Setting.h"
#include "shared/BSFixedString_dtor_.h"
#include "shared/BSStreamHeader.h"
#include "shared/Member28_Object.h"
#include "shared/NiBinaryStream.h"
#include "shared/NiTLargeArray.h"
#include "shared/NiTLargeObjectArray.h"
#include "shared/NiTNewInterface.h"
#include "shared/NiTMallocInterface.h"
#include "NiPointer.h"
#include "shared/NiTMapItem.h"
#include "fields/NiStream.h"
#include "types/BSPointerAllocator.h"
#include "types/NiSearchPath.h"
#include "types/NiObjectGroup.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/NiCloningProcess.h"
#include "types/NiTriStrips.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiFile.h"
#include "layout/NiBinaryStream.h"
#include "layout/NiStream.h"
#include "layout/NiTLargeObjectArray_NiObject.h"

// @f4 0x141bb94c0  gamebryo/corelibs/nimain/NiStream.cpp:396
namespace ns_NiStream_RemoveAllObjects {
extern "C" {
__declspec(dllimport) void EnterCriticalSection(void* cs);
__declspec(dllimport) void LeaveCriticalSection(void* cs);
void NiTLargeArray_RemoveAll(void* obj);
void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_RemoveAll(void* obj);
}

extern char NiStream_ms_kCleanupCriticalSection;

struct NiStream {
    char pad0[0x340];
    uint32_t* m_kObjectSizes_m_pBase;      // 0x340
    uint32_t m_kObjectSizes_m_uiMaxSize;    // 0x348
    uint32_t m_kObjectSizes_m_uiSize;       // 0x34c
    uint32_t m_kObjectSizes_m_uiESize;   // 0x350
    char pad354[4];       // 0x354
    char m_kTopObjects[0x20];    // 0x358
    char obj378[0x40];    // 0x378
    void RemoveAllObjects();
};

void NiStream::RemoveAllObjects()
{
    EnterCriticalSection(&NiStream_ms_kCleanupCriticalSection);
    NiTLargeArray_RemoveAll(&m_kTopObjects);
    NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_RemoveAll(&obj378);

    for (uint32_t i = 0; i < m_kObjectSizes_m_uiSize; ++i) {
        m_kObjectSizes_m_pBase[i] = 0;
    }

    m_kObjectSizes_m_uiSize = 0;
    m_kObjectSizes_m_uiESize = 0;

    LeaveCriticalSection(&NiStream_ms_kCleanupCriticalSection);
}
}   // namespace ns_NiStream_RemoveAllObjects

// @f4 0x141bb9640  gamebryo/corelibs/nimain/NiStream.cpp:1434
namespace ns_NiStream_Save_char {
extern "C" __declspec(dllimport) int strcpy_s(char* dest, size_t size, const char* src);
extern "C" __declspec(dllimport) int strncpy_s(char* dest, size_t size, const char* src, size_t count);
extern "C" void NiPath_Standardize(void* self);
extern "C" void* NiFile_GetFile(void* self, int a, int b);

struct NiStream {
    uint8_t unk00[0x208];
    char m_acFileName[0x104];
    uint8_t unk30c[0x2e4];
    char m_acFilePath[0x104];
};

extern "C" bool NiStream_Save_char(NiStream* self, const char* pcFileName)
{
    char* rdi = self->m_acFileName;
    strcpy_s(rdi, 0x104, pcFileName);
    NiPath_Standardize(rdi);
    if (rdi != nullptr && rdi[0] != 0) {
        strncpy_s(self->m_acFilePath, 0x104, rdi, 0x103);
        NiPath_Standardize(self->m_acFilePath);
    } else {
        self->m_acFilePath[0] = 0;
    }
    void* pkOstr = NiFile_GetFile(rdi, NiFile::WRITE_ONLY, 0x8000);
    if (pkOstr != nullptr) {
        if (reinterpret_cast<NiFile*>(pkOstr)->operator bool()) {
            void** selfVtbl = *reinterpret_cast<void***>(self);
            bool bResult = reinterpret_cast<bool(*)(void*, void*)>(selfVtbl[4])(self, pkOstr);
            void** objVtbl = *reinterpret_cast<void***>(pkOstr);
            reinterpret_cast<void(*)(void*, int)>(objVtbl[0])(pkOstr, 1);
            return bResult;
        }
        void** objVtbl = *reinterpret_cast<void***>(pkOstr);
        reinterpret_cast<void(*)(void*, int)>(objVtbl[0])(pkOstr, 1);
    }
    return false;
}
}   // namespace ns_NiStream_Save_char

// @f4 0x141bb9730  gamebryo/corelibs/nimain/NiStream.cpp:1034
// The memory stream the target fills.  src: reasoned name
struct NiMemStream {
    char bytes[0x38];
};

// The object whose first virtual consumes the stream.  src: reasoned name
struct StreamConsumer {
    virtual void Unused00();
    virtual bool Load(NiMemStream* stream);  // slot 1
};

// Initialises a memory stream over the given block.  src: reasoned name
extern "C" void NiMemStream_ctor_uint64(NiMemStream* self, void* data, size_t size);

// Destroys the memory stream.  src: reasoned name
extern "C" void NiMemStream_dtor(NiMemStream* self);

// Builds a stream over the arguments and hands it to the consumer.
// src: reasoned name
bool NiStream_Load_uint64(StreamConsumer* self, void* data, size_t size)
{
    NiMemStream kIstr;
    NiMemStream_ctor_uint64(&kIstr, data, size);

    bool bResult = self->Load(&kIstr);

    NiMemStream_dtor(&kIstr);
    return bResult;
}

// @f4 0x141bb97e0  gamebryo/corelibs/nimain/NiStream.cpp:1044
namespace ns_NiStream_Load_NiBinaryStream {

// NiBinaryStream and NiStream are not in the shared headers yet; the layouts are the
// 2019 PDB's.
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;              // 0x08

    unsigned long long m_uiAbsoluteCurrentPos;      // 0x08
};

struct NiStreamGroupArray { char m_acOpaque[48]; };
struct NiStreamObjectArray { char m_acOpaque[32]; };
struct NiStreamSizeArray { char m_acOpaque[32]; };
struct NiStreamStringArray { char m_acOpaque[32]; };

class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(NiBinaryStream* pkIstr);      // 0x08
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void SaveLinkID();
    virtual void LoadHeader();
    virtual void SaveHeader();
    virtual bool LoadStream();                      // 0x70

    BSStreamHeader      m_BSStreamHeader;               // 0x008
    NiStreamGroupArray  m_kGroups;                      // 0x1d0
    unsigned int        m_uiNifFileVersion;             // 0x200
    unsigned int        m_uiNifFileUserDefinedVersion;  // 0x204
    char                m_acFileName[260];              // 0x208
    bool                m_bSaveLittleEndian;            // 0x30c
    bool                m_bSourceIsLittleEndian;        // 0x30d
    NiSearchPath*       m_pkSearchPath;                 // 0x310
    NiStreamObjectArray m_kObjects;                     // 0x318
    NiStreamSizeArray   m_kObjectSizes;                 // 0x338
    NiStreamObjectArray m_kTopObjects;                  // 0x358
    NiStreamStringArray m_kFixedStrings;                // 0x378
    NiBinaryStream*     m_pkIstr;                       // 0x398
    NiBinaryStream*     m_pkOstr;                       // 0x3a0
};

// src: PC_PDB_2019 0x141bb97e0
bool NiStream::Load(NiBinaryStream* pkIstr)
{
    // Q14: the result is set to false before the stream is tested, the bad-stream branch
    // comes first, and each branch clears m_pkIstr itself. With one clear after the if, or
    // with the good-stream test first, the result no longer holds its register across the
    // stream test and the first virtual call is made through a different register.
    bool bresult = false;
    if (!*pkIstr)
    {
        m_pkIstr = 0;
    }
    else
    {
        m_pkIstr = pkIstr;
        bresult = LoadStream();
        m_pkIstr = 0;
    }
    return bresult;
}
}   // namespace ns_NiStream_Load_NiBinaryStream

// @f4 0x141bb9830  gamebryo/corelibs/nimain/NiStream.cpp:1471
// Saves the stream's objects to an output stream: the output is set for the save and cleared after it; returns what the save returned.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// Gamebryo's object stream: virtual slots 00-0F and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* pkOstr);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);
    virtual bool LoadHeader();
    virtual void SaveHeader();
    virtual bool LoadStream();
    virtual bool SaveStream();

    unsigned char unknown008[0x398];
    NiBinaryStream* m_pkOstr;        // src: CommonLibF4 NiStream.h
};

// NiStream::Save(NiBinaryStream*): its address is slot 04 of the symbol map's NiStream vtable (src: CommonLibF4 NiStream.h).
bool NiStream::Save(NiBinaryStream* pkOstr)
{
    m_pkOstr = pkOstr;
    bool bResult = SaveStream();
    m_pkOstr = NULL;
    return bResult;
}

// @f4 0x141bb9890  gamebryo/corelibs/nimain/NiStream.cpp:1612
namespace crt {
extern "C" __declspec(dllimport) int strcpy_s(char* dest, size_t size, const char* src);
extern "C" __declspec(dllimport) char* strtok_s(char* str, const char* delim, char** context);
extern "C" __declspec(dllimport) int atoi(const char* str);
}


// Parses a dotted string such as "1.2.3.4" into one 32-bit value, first part in the top byte.
unsigned int NiStream_GetVersionFromString(const char* pcVersionString)
{
    char acVS[16];
    char* pcContext;
    crt::strcpy_s(acVS, 16, pcVersionString);
    int iShift = 0x18;
    unsigned int uiVersion = 0;
    char* pcD = crt::strtok_s(acVS, ".", &pcContext);
    while (pcD) {
        uiVersion |= crt::atoi(pcD) << iShift;
        iShift -= 8;
        pcD = crt::strtok_s(0, ".", &pcContext);
    }
    return uiVersion;
}

// @f4 0x141bb9910  gamebryo/corelibs/nimain/NiStream.cpp:361
struct Obj {
    char m_pad[0x4e8];
    int m_uiLastError;
};

void NiStream_SetLastError(Obj* self, int error) { self->m_uiLastError = error; }

// @f4 0x141bb9920  gamebryo/corelibs/nimain/NiStream.cpp:1498
namespace ns_NiStream_LoadCString {
extern "C" void* NiMalloc_uint64(int64_t size);

struct NiStream {
    uint8_t unk00[0x398];
    void* m_pkIstr;
};

struct Reader {
    uint8_t unk00[8];
    uint64_t unk08;
};

extern "C" void NiStream_LoadCString(NiStream* self, void** pcString)
{
    Reader* reader = static_cast<Reader*>(self->m_pkIstr);
    int32_t count;
    uint64_t read = reinterpret_cast<NiBinaryStream*>(reader)->DoRead(&count, 4);
    reader->unk08 += read;
    if (count > 0) {
        void* buf = NiMalloc_uint64(static_cast<int64_t>(count + 1));
        *pcString = buf;
        Reader* reader2 = static_cast<Reader*>(self->m_pkIstr);
        uint64_t read2 = reinterpret_cast<NiBinaryStream*>(reader2)->DoRead(buf, static_cast<int64_t>(count));
        reader2->unk08 += read2;
        reinterpret_cast<uint8_t*>(*pcString)[static_cast<int64_t>(count)] = 0;
        return;
    }
    *pcString = nullptr;
}
}   // namespace ns_NiStream_LoadCString

// @f4 0x141bb99c0  gamebryo/corelibs/nimain/NiStream.cpp:1530
namespace ns_NiStream_SaveCString {
// src: PC_PDB_2019 0x141bb99c0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp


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


class NiObjectGroup;
class NiSearchPath;

class NiStream
{
public:
    virtual ~NiStream();

protected:
    void SaveCString(const char* pcString);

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

void NiStream::SaveCString(const char* pcString)
{
    unsigned int uiLength = pcString ? (unsigned int)strlen(pcString) : 0;
    NiStreamSaveBinary(*m_pkOstr, uiLength);
    if (uiLength)
        m_pkOstr->Write(pcString, uiLength);
}
}   // namespace ns_NiStream_SaveCString

// @f4 0x141bb9af0  gamebryo/corelibs/nimain/NiStream.cpp:1588
namespace ns_NiStream_SaveFixedString {
// src: PC_PDB_2019 0x141bb9af0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp


class BSFixedString
{
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();

    const char* QString() const;
    unsigned int QLength() const;
    bool operator!() const;
    bool operator==(const BSFixedString& kString) const { return pData == kString.pData; }

    const char* pData;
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


class NiStream
{
public:
    virtual ~NiStream();

protected:
    void SaveFixedString(const BSFixedString& kString);

    unsigned int GetStringID(const BSFixedString& kString)
    {
        if (kString.QString() == 0)
            return (unsigned int)-1;
        for (unsigned int ui = 0; ui < m_kFixedStrings.GetSize(); ui++)
        {
            if (kString == m_kFixedStrings.GetAt(ui))
                return ui;
        }
        return (unsigned int)-1;
    }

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

// The link ID written for a null string.
extern const unsigned int NiStream_NULL_LINKID;

void NiStream::SaveFixedString(const BSFixedString& kString)
{
    if (!kString)
    {
        NiStreamSaveBinary(*m_pkOstr, NiStream_NULL_LINKID);
    }
    else
    {
        unsigned int uiStringID = GetStringID(kString);
        NiStreamSaveBinary(*m_pkOstr, uiStringID);
    }
}
}   // namespace ns_NiStream_SaveFixedString

// @f4 0x141bb9cd0  gamebryo/corelibs/nimain/NiStream.cpp:423
namespace ns_NiStream_RegisterFixedString {
// Layout of the part of BSStream this function touches: the container at +0x378 receives items that are not
// already in the array at +0x380 (a data pointer, a capacity and a count).
struct BSStream {
    unsigned char prefix[0x378];
    void* insertContainer;
    void** m_kFixedStrings_m_pBase;
    uint32_t m_kFixedStrings_m_uiMaxSize;
    uint32_t m_kFixedStrings_m_uiSize;
};

// Out-of-line helpers this function calls.
void* BSFixedString_QString(void** item);
void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty(void* container, void** item);

// Returns true after either finding the item in the array or adding it to the insert container.
bool NiStream_RegisterFixedString(BSStream* self, void** kString) {
    if (BSFixedString_QString(kString) != NULL) {
        int index = -1;
        for (uint32_t i = 0; i < self->m_kFixedStrings_m_uiSize; ++i) {
            if (*kString == self->m_kFixedStrings_m_pBase[i]) {
                index = i;
                break;
            }
        }
        if (index != -1) {
            return true;
        }
    }
    NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty(&self->insertContainer, kString);
    return true;
}
}   // namespace ns_NiStream_RegisterFixedString

// @f4 0x141bb9f50  gamebryo/corelibs/nimain/NiStream.cpp:513
namespace ns_NiStream_GetLinkIDFromObject {
// The link ID registered for an object while saving, or 0xFFFFFFFF when it has none (or no object is given).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's hash map of pointers (layout and virtual slots after CommonLibF4 NiTMapBase.h).
template <class Key, class T>
class NiTPointerMap
{
public:
    struct Item
    {
        Item* m_pkNext;
        Key m_key;
        T m_val;
    };

    virtual ~NiTPointerMap();
    virtual uint32_t hash_function(Key key) const;
    virtual bool key_eq(Key left, Key right) const;

    // Finds the key; on success stores its value and returns true.
    bool Lookup(Key key, T& value) const
    {
        uint32_t bucket = hash_function(key);
        for (Item* item = m_ppkHashTable[bucket]; item; item = item->m_pkNext)
        {
            if (key_eq(key, item->m_key))
            {
                value = item->m_val;
                return true;
            }
        }
        return false;
    }

    uint32_t m_uiHashSize;
    Item** m_ppkHashTable;
};

// src: RTTI (NiStream); registerMap after CommonLibF4 NiStream.h.
class NiStream
{
public:
    virtual ~NiStream();
    uint32_t GetLinkIDFromObject(const NiObject* object) const;

    unsigned char unknown008[0x3A8];
    NiTPointerMap<const NiObject*, uint32_t> registerMap;
};

uint32_t NiStream::GetLinkIDFromObject(const NiObject* pkObject) const
{
    if (!pkObject)
        return 0xFFFFFFFF;
    uint32_t uiLinkID = 0xFFFFFFFF;
    registerMap.Lookup(pkObject, uiLinkID);
    return uiLinkID;
}
}   // namespace ns_NiStream_GetLinkIDFromObject

// @f4 0x141bb9fe0  gamebryo/corelibs/nimain/NiStream.cpp:458
namespace ns_NiStream_ReadLinkID {
struct NiStream;
class NiBinaryStream;
struct Local8;
struct Type;
struct Elem4_8;

struct NiStream
{
	char pad00[0x398];
	NiBinaryStream* m_pkIstr;
    void ReadLinkID();
};

class NiBinaryStream
{

public:
	virtual void V0();
	virtual void V1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual unsigned __int64 DoRead(void*, unsigned int);
	unsigned __int64 m_uiAbsoluteCurrentPos;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Type
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem4_8
{
	unsigned int u0;
};

extern __declspec(thread) Type* pLinkIDAS;

void NiStream::ReadLinkID()
{
	Local8 uiLinkID;
	NiBinaryStream* p3982 = m_pkIstr;
	unsigned __int64 r0 = p3982->DoRead(&uiLinkID, 4);
	p3982->m_uiAbsoluteCurrentPos = p3982->m_uiAbsoluteCurrentPos + r0;
	Type* v1 = pLinkIDAS;
	unsigned int capacity2 = v1->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&v1->k0);
	unsigned int r1 = v1->k18.AddUninitialized(kLocalm18, capacity2, 4);
	if ((unsigned int)r1 != 0xffffffff)
	{
	Elem4_8* v3 = (Elem4_8*)&((Elem4_8*)v1->k0.data)[(unsigned __int64)((unsigned int)r1)];
	if (v3)
	{
	unsigned int v4 = uiLinkID.u0;
	v3->u0 = v4;
	}
	}
}
}   // namespace ns_NiStream_ReadLinkID

// @f4 0x141bba070  gamebryo/corelibs/nimain/NiStream.cpp:489
namespace ns_NiStream_ReadMultipleLinkIDs {
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern __declspec(thread) unsigned char pLinkIDBlocksAS[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
void NiStream_ReadLinkID(__int64);

int NiStream_ReadMultipleLinkIDs(layout::NiStream* self)
{
    struct { __int64 q[2]; } lframe;
    layout::NiBinaryStream* v1003;
    layout::NiStream* v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    layout::NiBinaryStream* v1008;
    __int64 v1013;
    unsigned int v1023;
    unsigned int v1025;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    unsigned int v1030;
    __int64 v1031;
    unsigned int addUninitialized;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    unsigned int v1048;
    int uiNum;
    unsigned int v1049;
    unsigned int ui;
    layout::NiStream* v1051;
    __int64 t9;
    v1003 = reinterpret_cast<layout::NiBinaryStream*>(self->m_pkIstr);
    v1004 = self;
    v1005 = (__int64)((__int64)&uiNum);
    v1006 = (__int64)(*(__int64*)((char*)(v1003)));
    v1007 = (unsigned int)((int)4);
    v1008 = v1003;
    v1013 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1006) + 40)))((__int64)(v1008), (__int64)(v1005), (int)((int)(v1007)));
    v1023 = (unsigned int)((int)4);
    v1003->m_uiAbsoluteCurrentPos += v1013;
    v1025 = (unsigned int)((int)2816);
    v1027 = (__int64)((__int64)&lframe);
    v1028 = (__int64)((__int64)(*(__int64*)pLinkIDBlocksAS));
    v1029 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    v1030 = (unsigned int)(*(int*)((char*)(v1028) + 16));
    v1031 = (__int64)(v1028 + (__int64)24);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1029);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1028);
    addUninitialized = (int)BSTArrayBase_AddUninitialized((__int64)(v1031), (__int64)(v1027), (int)((int)(v1030)), (int)((int)(v1023)));
    if (addUninitialized != (unsigned int)(-1)) {
        v1045 = (unsigned int)(addUninitialized);
        v1046 = (__int64)(*(__int64*)((char*)(v1028) + 8));
        t9 = (__int64)(v1045 << (int)2);
        v1047 = (__int64)(v1046 + t9);
        if (v1047 != (__int64)0) {
            v1048 = (unsigned int)(uiNum);
            *(int*)((char*)(v1047)) = (int)(v1048);
        }
    }
    v1049 = (unsigned int)(uiNum);
    ui = (unsigned int)((unsigned int)0);
    if (v1049 != (unsigned int)0) {
        do {
            v1051 = v1004;
            NiStream_ReadLinkID((__int64)(v1051));
            v1049 = (unsigned int)(uiNum);
            ui = (unsigned int)(ui + (unsigned int)1);
        } while (ui < v1049);
    }
    return (int)((int)(v1049));
}
}   // namespace ns_NiStream_ReadMultipleLinkIDs

// @f4 0x141bba130  gamebryo/corelibs/nimain/NiStream.cpp:465
class DispatchInterface_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiStream_ResolveLinkID(layout::NiStream* self)
{
    uint32_t uiLinkID;
    layout::NiBinaryStream* value1 = reinterpret_cast<layout::NiBinaryStream*>(self->m_pkIstr);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_25*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&uiLinkID), 4);
    value1->m_uiAbsoluteCurrentPos = (value1->m_uiAbsoluteCurrentPos + callResult1);
    const uint32_t value5 = uiLinkID;
    if (!(value5 != 0xffffffffu)) {
        return static_cast<uint64_t>(0);
    }
    layout::NiPointer_NiObject* value6 = self->m_kObjects.m_pBase;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uint64_t>(value6) + (static_cast<uint64_t>(value5) * 8));
    return value7;
}

// @f4 0x141bba1a0  gamebryo/corelibs/nimain/NiStream.cpp:476
namespace ns_NiStream_GetObjectFromLinkID {
// TLS index for the game's thread-local block  // src: PDB 1.10.155
extern "C" unsigned tls_index;

// Thread-local NiStream link ID table at .tls offset 0xb08
// The pointer at this offset points to a struct whose offset+8 holds the uint32_t array
struct NiStreamLinkTable
{
    char pad0[8];
    uint32_t* pLinkIDs;  // 0x8
};

extern __declspec(thread) NiStreamLinkTable* pLinkIDAS;

// NiStream class (partial, fields used by this function)  // src: PDB 1.10.155
struct NiStream
{
    char pad0[0x320];
    void** m_kObjects;      // 0x320 (NiTLargeObjectArray of NiPointer<NiObject>)
    char pad328[0x80];
    unsigned int m_uiLinkIndex;  // 0x3a8
    void* GetObjectFromLinkID();
};

// NiPointer<NiObject> wrapper  // src: PDB 1.10.155
struct NiPointer_NiObject
{
    void* m_pObject;
};

// NiStream::GetObjectFromLinkID  // src: PDB 1.10.155
void* NiStream::GetObjectFromLinkID()
{
    unsigned int linkIndex = m_uiLinkIndex;
    m_uiLinkIndex = linkIndex + 1;

    NiStreamLinkTable* pLinkTable = pLinkIDAS;
    uint32_t* pLinkIDs = pLinkTable->pLinkIDs;
    unsigned int uiLinkID = pLinkIDs[linkIndex];

    if (uiLinkID == 0xffffffff)
        return nullptr;

    NiPointer_NiObject* pObject = &((NiPointer_NiObject*)m_kObjects)[uiLinkID];
    return pObject->m_pObject;
}
}   // namespace ns_NiStream_GetObjectFromLinkID

// @f4 0x141bba200  gamebryo/corelibs/nimain/NiStream.cpp:501
namespace ns_NiStream_GetNumberOfLinkIDs {
class NiStream;
extern __declspec(thread) void *pLinkIDBlocksAS;

uint32_t NiStream_GetNumberOfLinkIDs(layout::NiStream* object) {
  layout::NiStream* bytes = object;
  uint32_t index = bytes->m_uiLinkBlockIndex;
  bytes->m_uiLinkBlockIndex = index + 1;
  void *entry = pLinkIDBlocksAS;
  uint32_t *values =
      *reinterpret_cast<uint32_t **>(static_cast<char *>(entry) + 8);
  return values[index];
}
}   // namespace ns_NiStream_GetNumberOfLinkIDs

// @f4 0x141bba240  gamebryo/corelibs/nimain/NiStream.cpp:508
namespace ns_NiStream_SetNumberOfLinkIDs {
// The allocator behind BSScrapArray: the per-thread scratch array. The block
// lives at +0x08, the count in the shared BSTArrayBase tail.
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;        // +0x00
    void* data;         // +0x08
    uint32_t capacity;  // +0x10
    uint32_t unk14;     // +0x14
    BSTArrayBase base;  // +0x18

    // Appends one 32-bit value to the current thread's scratch array.
    void Add(uint32_t value);
};

// The current thread's scratch array.  src: reasoned name (thread-local at SECREL 0xb00)
extern __declspec(thread) BSScrapArrayAllocator* pLinkIDBlocksAS;

void BSScrapArrayAllocator::Add(uint32_t uiLinks)
{
    BSScrapArrayAllocator* array = pLinkIDBlocksAS;

    uint32_t index = array->base.AddUninitialized(
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(array), array->capacity, sizeof(uint32_t));
    if (index != 0xffffffffu) {
        uint32_t* slot = (uint32_t*)((char*)array->data + index * sizeof(uint32_t));
        if (slot)
            *slot = uiLinks;
    }
}
}   // namespace ns_NiStream_SetNumberOfLinkIDs

// @f4 0x141bba2c0  gamebryo/corelibs/nimain/NiStream.cpp:865
struct Holder {
    uint8_t data[0x1d0];
    uint32_t flags;
    uint32_t unused;
    void* inlineData[1];

    void* Get(uint32_t index);
};

void* Holder::Get(uint32_t index)
{
    void** base;
    if (flags & 0x80000000) {
        base = (void**)((uint8_t*)this + 0x1d8);
    } else {
        base = *(void***)((uint8_t*)this + 0x1d8);
    }
    return base[index];
}

void* NiStream_GetGroupFromID(Holder* obj, uint32_t index)
{
    return obj->Get(index);
}

// @f4 0x141bba2f0  gamebryo/corelibs/nimain/NiStream.cpp:870
namespace ns_NiStream_GetIDFromGroup {

// The stream's small group table: up to four descriptors are kept inline, while a larger
// table is held in a separate allocation. The upper bit of m_uiFlags selects inline storage.
class GroupTable {
public:
    unsigned int m_uiFlags;
    unsigned int m_uiReserved;
    union {
        NiObjectGroup* m_apInline[4];
        NiObjectGroup** m_ppHeap;
    };
    unsigned int m_uiSize;
    unsigned int m_uiReserved2;

    unsigned int Count() const { return m_uiSize; }

    NiObjectGroup* At(unsigned int uiIndex) const
    {
        NiObjectGroup** pp = (m_uiFlags >> 31) ? const_cast<NiObjectGroup**>(m_apInline) : m_ppHeap;
        return pp[uiIndex];
    }
};

// The subset of NiStream needed here; the group table begins at offset 0x1d0.
class NiStream {
public:
    char m_acBeforeGroups[0x1d0];
    GroupTable m_kGroups;
    char m_acAfterGroups[0x4f8];

    unsigned int GetIDFromGroup(NiObjectGroup* pkGroup) const;
};

// src: PC_PDB_2019 0x141bba2f0
unsigned int NiStream::GetIDFromGroup(NiObjectGroup* pkGroup) const
{
    for (unsigned int uiGroup = 0; uiGroup < m_kGroups.Count(); ++uiGroup)
    {
        if (pkGroup == m_kGroups.At(uiGroup))
            return uiGroup;
    }
    return 0;
}
}   // namespace ns_NiStream_GetIDFromGroup

// @f4 0x141bba340  gamebryo/corelibs/nimain/NiStream.cpp:1650
namespace ns_NiStream_SetTexture {
class ITextureDB;

class ITextureDB
{

public:
	virtual void V0();
	virtual void SetTexture();
};

extern ITextureDB* ITextureDB_pHandler;

void NiStream_SetTexture()
{
	ITextureDB_pHandler->SetTexture();
}
}   // namespace ns_NiStream_SetTexture

// @f4 0x141bba360  gamebryo/corelibs/nimain/NiStream.cpp:1655
namespace ns_NiStream_GetTexture {
class ITextureDB;

class ITextureDB
{

public:
	virtual void V0();
	virtual void SetTexture();
	virtual void GetTexture();
};

extern ITextureDB* ITextureDB_pHandler;

void NiStream_GetTexture()
{
	ITextureDB_pHandler->GetTexture();
}
}   // namespace ns_NiStream_GetTexture

// @f4 0x141bba380  gamebryo/corelibs/nimain/NiStream.cpp:1660
// Does nothing (an empty override or callback).
void NiStream_SetSearchPath()
{
}

// @f4 0x141bba390  gamebryo/corelibs/nimain/NiStream.cpp:1063
namespace ns_NiStream_RegisterLoader {
extern void* NiStream_ms_pkLoaders;
void NiTStringTemplateMap_SetAt_NiObject(void*, void*, void*);

int NiStream_RegisterLoader(void* pcName, void* pfnFunc)
{
    NiTStringTemplateMap_SetAt_NiObject(NiStream_ms_pkLoaders, pcName, pfnFunc);
    return 0;
}
}   // namespace ns_NiStream_RegisterLoader

// @f4 0x141bba3c0  gamebryo/corelibs/nimain/NiStream.cpp:1076
namespace ns_NiStream_UnregisterLoader {
extern void* NiStream_ms_pkLoaders;
void NiTMapBase_RemoveAt_char(void*, void*);

void NiStream_UnregisterLoader(void* pcClassName)
{
    NiTMapBase_RemoveAt_char(NiStream_ms_pkLoaders, pcClassName);
}
}   // namespace ns_NiStream_UnregisterLoader

// @f4 0x141bba3e0  gamebryo/corelibs/nimain/NiStream.cpp:1081
namespace ns_NiStream_RegisterPostProcessFunction {
extern void* NiStream_ms_pkPostProcessFunctions;
void NiTArray_AddFirstEmpty_NiStream(void* manager, void* const* item);

void NiStream_RegisterPostProcessFunction(void* pfnFunc)
{
    NiTArray_AddFirstEmpty_NiStream(NiStream_ms_pkPostProcessFunctions, &pfnFunc);
}
}   // namespace ns_NiStream_RegisterPostProcessFunction

// @f4 0x141bba410  gamebryo/corelibs/nimain/NiStream.cpp:1096
namespace ns_NiStream_UnregisterPostProcessFunction {
struct StreamArr {
    uint8_t unk00[8];
    void** data8;
    uint16_t unk10;
    uint16_t count12;
    uint16_t active14;
};

extern "C" StreamArr* NiStream_ms_pkPostProcessFunctions;

// src: PC_PDB_2019 0x141bba410
void target(void* pfnFunc) {
    StreamArr* arr = NiStream_ms_pkPostProcessFunctions;
    uint16_t n = arr->count12;
    for (uint32_t ui = 0; ui < n; ++ui) {
        if (arr->data8[ui] == pfnFunc) {
            if (ui < n) {
                void* p = arr->data8[ui];
                arr->data8[ui] = nullptr;
                if (p) {
                    --arr->active14;
                }
                if (ui == static_cast<uint16_t>(arr->count12 - 1)) {
                    arr->count12 = static_cast<uint16_t>(arr->count12 - 1);
                }
            }
            return;
        }
    }
}
}   // namespace ns_NiStream_UnregisterPostProcessFunction

// @f4 0x141bba5b0  gamebryo/corelibs/nimain/NiStream.cpp:270
namespace ns_NiStream_SDMShutdown {
class DispatchInterface_32 {
public:

    virtual ~DispatchInterface_32();
};
class DispatchInterface_18 {
public:

    virtual ~DispatchInterface_18();
};

extern uint64_t NiStream_ms_pkLoaders;
extern uint64_t NiStream_ms_pkPostProcessFunctions;

void NiStream_SDMShutdown()
{
    const uint64_t value1 = NiStream_ms_pkLoaders;
    if (value1 == 0) {
        const uint64_t value2 = NiStream_ms_pkPostProcessFunctions;
        if (value2 == 0) {
            return;
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        delete reinterpret_cast<DispatchInterface_32*>(value2);
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    delete reinterpret_cast<DispatchInterface_18*>(value1);
    const uint64_t value4 = NiStream_ms_pkPostProcessFunctions;
    if (value4 == 0) {
        return;
    }
    delete reinterpret_cast<DispatchInterface_32*>(value4);
    return;
}
}   // namespace ns_NiStream_SDMShutdown

// @f4 0x141bba5f0  gamebryo/corelibs/nimain/NiStream.cpp:722
namespace ns_NiStream_CreateObjectByRTTI {
typedef void* (*Callback)();

struct Node
{
    Node* next;       // 0x00
    void* key;                  // 0x08
    Callback value;   // 0x10
};

class Table
{
public:
    virtual void v0();
    virtual uint32_t KeyToHashIndex(void* key);
    virtual bool IsKeysEqual(void* key, void* other);

    void* pad08;
    Node** buckets;   // 0x10
};

extern Table* NiStream_ms_pkLoaders;

void* NiStream_CreateObjectByRTTI(void* pcRTTI)
{
    Table* table = NiStream_ms_pkLoaders;
    uint32_t index = table->KeyToHashIndex(pcRTTI);
    for (Node* node = table->buckets[index]; node; node = node->next)
    {
        if (table->IsKeysEqual(pcRTTI, node->key))
            return node->value();
    }
    return 0;
}
}   // namespace ns_NiStream_CreateObjectByRTTI

// @f4 0x141bba680  gamebryo/corelibs/nimain/NiStream.cpp:1681
namespace ns_NiStream_SetFilePath {
struct NiStream
{
    std::aligned_storage<0x5f0, 8>::type fileState;
    char m_acFilePath[260];

    void NiStream_SetFilePath(const char* sourcePath);
};

void NiPath_Standardize(char* path);

void NiStream::NiStream_SetFilePath(const char* pcFilePath)
{
    if (pcFilePath && *pcFilePath)
    {
        strncpy_s(m_acFilePath, sizeof(m_acFilePath), pcFilePath, sizeof(m_acFilePath) - 1);
        NiPath_Standardize(m_acFilePath);
    }
    else
    {
        m_acFilePath[0] = '\0';
    }
}
}   // namespace ns_NiStream_SetFilePath

// @f4 0x141bba6e0  gamebryo/corelibs/nimain/NiStream.cpp:1664
extern uint8_t NiStream_bUseDefaultPath;

uint8_t NiStream_GetNextSearchPath(uint64_t self, uint64_t pcPath, unsigned int)
{
    const uint8_t value1 = NiStream_bUseDefaultPath;
    if (!(value1 == 0)) {
        static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>(pcPath), static_cast<size_t>(0x104), reinterpret_cast<const char*>(self + 0x5f0), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x104) - 0x1))));
        NiStream_bUseDefaultPath = 0;
        return 1;
    }
    return 0;
}

// @f4 0x141bba730  gamebryo/corelibs/nimain/NiStream.cpp:527
namespace ns_NiStream_LoadHeader {
struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual void seekRelative();
    virtual void seekAbsolute();
    virtual void position();
    virtual void size();
    virtual size_t readBytes(void* destination, size_t count);
    size_t m_uiAbsoluteCurrentPos;

    void read(void* destination, unsigned count) {
        m_uiAbsoluteCurrentPos += readBytes(destination, count);
    }
};

struct NiStream {
    void* dispatch;
    unsigned m_BSStreamHeader_uiVersion;
    char m_BSStreamHeader_pAuthor[64];
    char m_BSStreamHeader_pProcessScript[64];
    char m_BSStreamHeader_pExportScript[64];
    char maxFilePath[308];
    unsigned m_uiNifFileVersion;
    unsigned m_uiNifFileUserDefinedVersion;
    char streamTables[0x110];
    char objects[0x80];
    NiBinaryStream* m_pkIstr;
    char streamState[0x148];
    unsigned m_uiLastError;
    char m_acLastErrorMessage[260];

    bool fail(unsigned code, const char* reason) {
        m_uiLastError = code;
        strcpy_s(m_acLastErrorMessage, sizeof(m_acLastErrorMessage), reason);
        return false;
    }
};

extern unsigned NiStream_ms_uiNifMinVersion, NiStream_ms_uiNifMaxVersion, NiStream_ms_uiNifMinUserDefinedVersion, NiStream_ms_uiNifMaxUserDefinedVersion;
extern void NiBinaryStream_GetLine(NiBinaryStream*, char*, unsigned);
extern void NiTLargeArray_SetSize(void*, unsigned);

bool NiStream_LoadHeader(NiStream* state) {
    char acLine[128];
    NiBinaryStream_GetLine(state->m_pkIstr, acLine, sizeof(acLine));
    if (!strstr(acLine, "File Format"))
        return state->fail(2, "Not a NIF file");

    state->m_pkIstr->read(&state->m_uiNifFileVersion, 4);
    if (state->m_uiNifFileVersion < NiStream_ms_uiNifMinVersion)
        return state->fail(3, "NIF version is too old.");
    if (state->m_uiNifFileVersion > NiStream_ms_uiNifMaxVersion)
        return state->fail(4, "Unknown NIF version.");

    unsigned char m_bSourceIsLittleEndian = 1;
    if (state->m_uiNifFileVersion >= 0x14000003) {
        state->m_pkIstr->read(&m_bSourceIsLittleEndian, 1);
        if (m_bSourceIsLittleEndian != 1)
            return state->fail(6, "Endian mismatch.");
    }
    if (state->m_uiNifFileVersion >= 0x0a000108) {
        state->m_pkIstr->read(&state->m_uiNifFileUserDefinedVersion, 4);
        if (state->m_uiNifFileVersion == 0x0a000165)
            state->m_uiNifFileUserDefinedVersion = 1;
    }
    if (state->m_uiNifFileUserDefinedVersion < NiStream_ms_uiNifMinUserDefinedVersion)
        return state->fail(3, "NIF user defined version is too old.");
    if (state->m_uiNifFileUserDefinedVersion > NiStream_ms_uiNifMaxUserDefinedVersion)
        return state->fail(4, "Unknown NIF user defined version.");

    unsigned uiObjects;
    state->m_pkIstr->read(&uiObjects, 4);
    NiTLargeArray_SetSize(state->objects, uiObjects);
    state->m_BSStreamHeader_uiVersion = 0;
    if (state->m_uiNifFileVersion > 0x0a000100 && (state->m_uiNifFileVersion <= 0x0a000108 || state->m_uiNifFileUserDefinedVersion)) {
        if (state->m_uiNifFileVersion > 0x0a000101) {
            state->m_pkIstr->read(&state->m_BSStreamHeader_uiVersion, 4);
            if (state->m_uiNifFileVersion == 0x0a000102)
                state->m_uiNifFileVersion = 0x0a000101;
        }
        unsigned char length;
        state->m_pkIstr->read(&length, 1);
        state->m_pkIstr->read(state->m_BSStreamHeader_pAuthor, length);
        state->m_pkIstr->read(&length, 1);
        state->m_pkIstr->read(state->m_BSStreamHeader_pProcessScript, length);
        state->m_pkIstr->read(&length, 1);
        state->m_pkIstr->read(state->m_BSStreamHeader_pExportScript, length);
        if (state->m_BSStreamHeader_uiVersion >= 103) {
            state->m_pkIstr->read(&length, 1);
            state->m_pkIstr->read(state->maxFilePath, length);
        }
        if (state->m_BSStreamHeader_uiVersion < 72)
            return state->fail(3, "NIF BSversion is too old");
        if (state->m_BSStreamHeader_uiVersion > 130)
            return state->fail(4, "NIF BSversion is newer than is currently supported!");
    }
    return true;
}
}   // namespace ns_NiStream_LoadHeader

// @f4 0x141bbab10  gamebryo/corelibs/nimain/NiStream.cpp:1140
namespace ns_NiStream_SaveHeader {
struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(ptrdiff_t offset) = 0;
    virtual size_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* data, size_t size) = 0;
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t m_uiAbsoluteCurrentPos;

    bool WriteBytes(const void* data, unsigned int size) {
        size_t written = DoWrite(data, size);
        m_uiAbsoluteCurrentPos += written;
        return written == size;
    }

    template<class T>
    void Write(const T& value) {
        WriteBytes(&value, sizeof(value));
    }
};

void NiBinaryStream_PutS(NiBinaryStream* output, const char* text);
extern uint32_t NiStream_ms_uiNifMaxVersion;
extern uint32_t NiStream_ms_uiNifMaxUserDefinedVersion;
extern const uint32_t BSStreamHeader_uiCurrVersion;

struct BSStreamHeader {
    uint32_t uiVersion;
    char pAuthor[64];
    char pProcessScript[64];
    char pExportScript[64];
    char pMaxFilePath[260];
};

class NiStream {
public:
    void* vtable;
    BSStreamHeader m_BSStreamHeader;
    uint8_t streamState[0x32c - 0x1d0];
    uint32_t m_kObjects_m_uiSize;
    uint8_t objectState[0x3a0 - 0x330];
    NiBinaryStream* m_pkOstr;

    void SaveHeader();
};

// src: CommonLibF4 NiStream slot 0x0D and BSStreamHeader fields, Gamebryo header string.
void NiStream::SaveHeader()
{
    uint8_t m_bSaveLittleEndian = 1;
    NiBinaryStream_PutS(m_pkOstr, "Gamebryo File Format, Version 20.2.0.7\n");
    m_pkOstr->Write(NiStream_ms_uiNifMaxVersion);
    m_pkOstr->Write(m_bSaveLittleEndian);
    m_pkOstr->Write(NiStream_ms_uiNifMaxUserDefinedVersion);
    {
        uint32_t count = m_kObjects_m_uiSize;
        m_pkOstr->Write(count);
    }
    if (NiStream_ms_uiNifMaxUserDefinedVersion) {
        m_pkOstr->Write(BSStreamHeader_uiCurrVersion);
        uint8_t ucsize = static_cast<uint8_t>(strlen(m_BSStreamHeader.pAuthor) + 1);
        m_pkOstr->Write(ucsize);
        m_pkOstr->WriteBytes(m_BSStreamHeader.pAuthor, ucsize);

        ucsize = static_cast<uint8_t>(strlen(m_BSStreamHeader.pProcessScript) + 1);
        m_pkOstr->Write(ucsize);
        m_pkOstr->WriteBytes(m_BSStreamHeader.pProcessScript, ucsize);

        ucsize = static_cast<uint8_t>(strlen(m_BSStreamHeader.pExportScript) + 1);
        m_pkOstr->Write(ucsize);
        m_pkOstr->WriteBytes(m_BSStreamHeader.pExportScript, ucsize);

        ucsize = static_cast<uint8_t>(strlen(m_BSStreamHeader.pMaxFilePath) + 1);
        m_pkOstr->Write(ucsize);
        m_pkOstr->WriteBytes(m_BSStreamHeader.pMaxFilePath, ucsize);
    }
}
}   // namespace ns_NiStream_SaveHeader

// @f4 0x141bbad70  gamebryo/corelibs/nimain/NiStream.cpp:882
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace ns_NiStream_LoadStream {
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiStream;
class NiCloningProcess;
class NiRTTI;
class NiSearchPath;
class NiObjectGroup;


// src: PDB 1.10.155
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void* IsNode();
    virtual void* IsNiNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeom();
    virtual void* IsNiTriShape();
    virtual void* IsParticlesGeom();
    virtual void* IsParticleSystem();
    virtual void* IsLinesGeom();
    virtual void* IsLight();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& process);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& process);
    virtual void PostLinkObject(NiStream& stream);
};


// src: PDB 1.10.155
template <class T, class Size>
class NiArrayStorage
{
public:
    virtual ~NiArrayStorage();

    void RemoveAll()
    {
        for (Size index = 0; index < m_size; ++index)
            m_pBase[index] = nullptr;
        m_size = m_effectiveSize = 0;
    }

    T* m_pBase;
    Size m_maxSize;
    Size m_size;
    Size m_effectiveSize;
    Size m_growBy;
};


// src: reasoned name from the inline group storage
struct StreamObjectGroups
{
    uint32_t capacity;
    union
    {
        NiObjectGroup** heapGroups;
        NiObjectGroup* localGroups[4];
    };
    uint32_t size;
};

// src: reasoned name from the stream's object-to-link-ID map
class RegisteredObjectMap
{
    struct Entry
    {
        Entry* next;
        const NiObject* object;
        uint32_t linkID;
    };

    virtual ~RegisteredObjectMap();
    uint32_t bucketCount;
    Entry** buckets;
    uint32_t size;
};

typedef void (*PostProcessFunction)(NiStream&, NiObject*); // src: PC_PDB_2019
extern "C" NiArrayStorage<PostProcessFunction, uint16_t>* NiStream_ms_pkPostProcessFunctions;
extern "C" CRITICAL_SECTION NiStream_ms_kCleanupCriticalSection;

// src: PC_PDB_2019 layout for the stream's scrap arrays
struct LinkIDArray : BSScrapArrayAllocator, BSTArrayBase
{
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

extern "C" __declspec(thread) LinkIDArray* pLinkIDAS;
extern "C" __declspec(thread) LinkIDArray* pLinkIDBlocksAS;

// src: PC_PDB_2019
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(NiBinaryStream* stream);
    virtual bool Load(char* data, uint64_t size);
    virtual bool Load(const char* filename);
    virtual bool Save(NiBinaryStream* stream);
    virtual bool Save(char*& data, uint64_t& size);
    virtual bool Save(const char* filename);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* object);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object);
    virtual void SaveLinkID(const NiObject* object);
    virtual bool LoadHeader();
    virtual void SaveHeader();

    void RemoveAllObjects();

protected:
    virtual bool LoadStream();
    virtual bool SaveStream();
    virtual void RegisterObjects();
    virtual void LoadTopLevelObjects();
    virtual void SaveTopLevelObjects();
    virtual bool LoadObject();
    virtual uint64_t PreSaveObjectSizeTable();
    virtual bool SaveObjectSizeTable(uint64_t position);
    virtual bool LoadObjectSizeTable();

    bool LoadRTTI();
    bool LoadFixedStringTable();
    void LoadObjectGroups();

    BSStreamHeader m_BSStreamHeader;
    StreamObjectGroups m_kGroups;
    uint32_t m_uiNifFileVersion;
    uint32_t m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiArrayStorage<NiPointer<NiObject>, uint32_t> m_kObjects;
    NiArrayStorage<uint32_t, uint32_t> m_kObjectSizes;
    NiArrayStorage<NiPointer<NiObject>, uint32_t> m_kTopObjects;
    NiArrayStorage<BSFixedString, uint32_t> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    uint32_t m_uiLinkIndex;
    uint32_t m_uiLinkBlockIndex;
    RegisteredObjectMap m_kRegisterMap;
    uint16_t m_usNiAVObjectFlags;
    uint16_t m_usNiTimeControllerFlags;
    uint16_t m_usNiPropertyFlags;
    uint16_t StreamFlags;
    uint32_t m_uiLoad;
    uint32_t m_uiLink;
    uint32_t m_uiPostLink;
    char m_acLastLoadedRTTI[260];
    uint32_t m_uiLastError;
    char m_acLastErrorMessage[260];
    char m_acFilePath[260];
};

// src: PC_PDB_2019 0x141bbad70
bool NiStream::LoadStream()
{
    LinkIDArray linkIDA;
    BSTArrayBase_ctor(&linkIDA);
    const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> linkIDAllocator(&linkIDA);
    linkIDA.InitialReserve(linkIDAllocator, 64, sizeof(uint32_t));

    LinkIDArray linkIDBlocksA;
    BSTArrayBase_ctor(&linkIDBlocksA);
    const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> linkIDBlocksAllocator(&linkIDBlocksA);
    linkIDBlocksA.InitialReserve(linkIDBlocksAllocator, 64, sizeof(uint32_t));
    pLinkIDAS = &linkIDA;
    pLinkIDBlocksAS = &linkIDBlocksA;

    bool loaded;
    if (LoadHeader())
    {
        m_uiLink = 0;
        m_uiPostLink = 0;
        m_uiLoad = 0;
        RemoveAllObjects();

        if (LoadRTTI() && LoadObjectSizeTable() && LoadFixedStringTable())
        {
            LoadObjectGroups();

            const uint32_t uiObjects = m_kObjects.m_maxSize;
            for (; m_uiLoad < uiObjects; ++m_uiLoad)
            {
                NiObject* pkObject = m_kObjects.m_pBase[m_uiLoad];
                if (pkObject)
                {
                    pkObject->LoadBinary(*this);
                }
                else
                {
                    m_pkIstr->GetPosition();
                    m_pkIstr->Seek(m_kObjectSizes.m_pBase[m_uiLoad]);
                }
            }

            LoadTopLevelObjects();

            for (; m_uiLink < uiObjects; ++m_uiLink)
            {
                NiObject* pkObject = m_kObjects.m_pBase[m_uiLink];
                if (pkObject)
                    pkObject->LinkObject(*this);
            }

            for (; m_uiPostLink < uiObjects; ++m_uiPostLink)
            {
                NiObject* pkObject = m_kObjects.m_pBase[m_uiPostLink];
                if (pkObject)
                    pkObject->PostLinkObject(*this);
            }

            if (NiStream_ms_pkPostProcessFunctions->m_effectiveSize > 0)
            {
                for (uint32_t topIndex = 0; topIndex < m_kTopObjects.m_size; ++topIndex)
                {
                    NiObject* pkTopObject = m_kTopObjects.m_pBase[topIndex];
                    if (pkTopObject)
                    {
                        for (uint32_t uj = 0; uj < NiStream_ms_pkPostProcessFunctions->m_size; ++uj)
                        {
                            PostProcessFunction pfnFunc = NiStream_ms_pkPostProcessFunctions->m_pBase[uj];
                            if (pfnFunc)
                                pfnFunc(*this, pkTopObject);
                        }
                    }
                }
            }

            EnterCriticalSection(&NiStream_ms_kCleanupCriticalSection);
            m_kObjects.RemoveAll();
            m_uiLinkIndex = m_uiLinkBlockIndex = 0;
            LeaveCriticalSection(&NiStream_ms_kCleanupCriticalSection);

            loaded = true;
        }
        else
        {
            loaded = false;
        }
    }
    else
    {
        loaded = false;
    }

    if (linkIDBlocksA.QBuffer())
    {
        linkIDBlocksA.Deallocate();
        linkIDBlocksA.size = 0;
    }
    BSTArrayBase_dtor(&linkIDBlocksA);

    if (linkIDA.QBuffer())
    {
        linkIDA.Deallocate();
        linkIDA.size = 0;
    }
    BSTArrayBase_dtor(&linkIDA);
    return loaded;
}
}   // namespace ns_NiStream_LoadStream
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")

// @f4 0x141bbb0e0  gamebryo/corelibs/nimain/NiStream.cpp:1387
namespace ns_NiStream_SaveStream {
struct NiStream;

struct NiObject {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary(NiStream* stream);

    long m_uiRefCount;
};

struct NiBinaryStream {
    virtual void unk00();
    virtual void unk08();
    virtual void Seek();
    virtual uint64_t GetPosition();
};

struct ObjectSizes {
    uint64_t unk00;
    uint32_t* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
};

struct NiStream {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void SaveLinkID();
    virtual void LoadHeader();
    virtual void SaveHeader();
    virtual void LoadStream();
    virtual void SaveStream();
    virtual void RegisterObjects();
    virtual void LoadTopLevelObjects();
    virtual void SaveTopLevelObjects();
    virtual void LoadObject();
    virtual uint64_t PreSaveObjectSizeTable();
    virtual void SaveObjectSizeTable(uint64_t value);

    uint8_t unk08Data[0x318];
    NiObject** m_kObjects_m_pBase;
    uint32_t m_kObjects_m_uiMaxSize;
    uint32_t m_kObjects_m_uiSize;
    uint32_t m_kObjects_m_uiESize;
    uint32_t m_kObjects_m_uiGrowBy;
    ObjectSizes m_kObjectSizes;
    uint8_t unk354[0x44];
    NiBinaryStream* m_pkOstr;
    void* inputStream;
    void* resourceBuckets;
};

void NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(ObjectSizes* sizes, uint32_t count);
void NiStream_SaveRTTI(NiStream* stream);
void NiStream_SaveFixedStringTable(NiStream* stream);
void NiStream_UpdateObjectGroups(NiStream* stream);
void NiStream_SaveObjectGroups(NiStream* stream);
void NiTMapBase_RemoveAll_NiObject_uint(void* chains);

// src: PC_PDB_2019 0x141bbb0e0
bool NiStream_SaveStream(NiStream* stream)
{
    stream->RegisterObjects();

    ObjectSizes* sizes = &stream->m_kObjectSizes;
    NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(sizes, stream->m_kObjects_m_uiSize);

    stream->SaveHeader();
    NiStream_SaveRTTI(stream);

    uint64_t link = stream->PreSaveObjectSizeTable();
    NiStream_SaveFixedStringTable(stream);
    NiStream_UpdateObjectGroups(stream);
    NiStream_SaveObjectGroups(stream);

    uint32_t i = 0;
    while (i < stream->m_kObjects_m_uiSize)
    {
        NiObject* object = stream->m_kObjects_m_pBase[i];
        uint64_t before = stream->m_pkOstr->GetPosition();
        object->SaveBinary(stream);
        uint64_t after = stream->m_pkOstr->GetPosition();
        uint32_t delta = (uint32_t)(after - before);

        if (i >= sizes->m_uiSize)
        {
            sizes->m_uiSize = i + 1;
            if (delta != 0)
                ++sizes->m_uiESize;
        }
        else
        {
            uint32_t* values = sizes->m_pBase;
            if (delta != 0)
            {
                if (values[i] == 0)
                    ++sizes->m_uiESize;
            }
            else
            {
                if (values[i] != 0)
                    --sizes->m_uiESize;
            }
        }
        sizes->m_pBase[i] = delta;
        ++i;
    }

    stream->SaveTopLevelObjects();
    stream->SaveObjectSizeTable(link);

    uint32_t j = 0;
    while (j < stream->m_kObjects_m_uiSize)
    {
        NiObject* object = stream->m_kObjects_m_pBase[j];
        if (object)
        {
            stream->m_kObjects_m_pBase[j] = 0;
            long count0 = _InterlockedDecrement(&object->m_uiRefCount);
            if (count0 == 0)
                object->DeleteThis();
        }
        ++j;
    }

    stream->m_kObjects_m_uiSize = 0;
    stream->m_kObjects_m_uiESize = 0;
    NiTMapBase_RemoveAll_NiObject_uint(&stream->resourceBuckets);
    return true;
}
}   // namespace ns_NiStream_SaveStream

// @f4 0x141bbb2a0  gamebryo/corelibs/nimain/NiStream.cpp:1377
namespace ns_NiStream_RegisterObjects {
// Registers each top-level object of the stream.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};


template <class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();

    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    uint32_t m_uiGrowBy;
};


// src: RTTI (NiStream). Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    void RegisterObjects();

    unsigned char unknown008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;   // src: CommonLibF4 NiStream.h
    unsigned char unknown378[0x28];
    NiBinaryStream* m_pkOstr;        // src: CommonLibF4 NiStream.h
};

void NiStream::RegisterObjects()
{
    for (uint32_t i = 0; i < m_kTopObjects.m_uiSize; ++i)
        m_kTopObjects.m_pBase[i]->RegisterStreamables(*this);
}
}   // namespace ns_NiStream_RegisterObjects

// @f4 0x141bbb430  gamebryo/corelibs/nimain/NiStream.cpp:1194
namespace ns_NiStream_SaveTopLevelObjects {
// Writes the number of top-level objects, then a link to each of them.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiStream;


template <class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();

    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    uint32_t m_uiGrowBy;
};


// src: RTTI (NiStream). Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    void SaveTopLevelObjects();

    unsigned char unknown008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;   // src: CommonLibF4 NiStream.h
    unsigned char unknown378[0x28];
    NiBinaryStream* m_pkOstr;        // src: CommonLibF4 NiStream.h
};

void NiStream::SaveTopLevelObjects()
{
    uint32_t uiTopObjects = m_kTopObjects.m_uiSize;
    m_pkOstr->Write(&uiTopObjects, sizeof(uiTopObjects));
    for (uint32_t i = 0; i < uiTopObjects; ++i)
        SaveLinkID(m_kTopObjects.m_pBase[i]);
}
}   // namespace ns_NiStream_SaveTopLevelObjects

// @f4 0x141bbb670  gamebryo/corelibs/nimain/NiStream.cpp:1263
namespace ns_NiStream_PreSaveObjectSizeTable {
// Binary stream the object stream reads from and writes to.
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t offset);
    virtual uint64_t GetPosition();
    virtual void GetBufferInfo(void* info);
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// Object stream; only the fields used here.
struct NiStream {
    uint8_t unk000[0x32c];
    uint32_t m_kObjects_m_uiSize;  // 32C
    uint8_t unk330[0x70];
    NiBinaryStream* m_pkOstr;  // 3A0

    uint64_t PreSaveObjectSizeTable();
};

// Writes a zero size for every object and returns where the table starts.
uint64_t NiStream::PreSaveObjectSizeTable()
{
    uint64_t uiOffset = m_pkOstr->GetPosition();
    uint32_t uiStandInValue = 0;
    for (uint32_t ui = 0; ui < m_kObjects_m_uiSize; ++ui) {
        NiBinaryStream* output = m_pkOstr;
        output->m_uiAbsoluteCurrentPos += output->DoWrite(&uiStandInValue, 4);
    }
    return uiOffset;
}
}   // namespace ns_NiStream_PreSaveObjectSizeTable

// @f4 0x141bbb700  gamebryo/corelibs/nimain/NiStream.cpp:1276
struct OutStream3 {
    virtual void v0(); virtual void v1();
    virtual void Seek(uint64_t delta);
    virtual uint64_t GetPosition();
    virtual void v4(); virtual void v5();
    virtual uint64_t v30(const uint32_t* val, uint32_t sz);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct WriterObj {
    uint8_t unk00[0x340];
    uint32_t* m_kObjectSizes_m_pBase;
    uint32_t m_kObjectSizes_m_uiMaxSize;
    uint32_t m_kObjectSizes_m_uiSize;
    uint8_t unk350[0x3a0 - 0x350];
    OutStream3* m_pkOstr;
};

bool write_u32_arr(WriterObj* self, uint64_t auiStartOffset) {
    int64_t iOffsetFromCurrentPosition = (int64_t)(self->m_pkOstr->GetPosition() - auiStartOffset);
    self->m_pkOstr->Seek((uint64_t)(-iOffsetFromCurrentPosition));
    for (uint32_t ui = 0; ui < self->m_kObjectSizes_m_uiSize; ++ui) {
        uint32_t val = self->m_kObjectSizes_m_pBase[ui];
        OutStream3* s = self->m_pkOstr;
        s->m_uiAbsoluteCurrentPos += s->v30(&val, 4);
    }
    return true;
}

// @f4 0x141bbb7a0  gamebryo/corelibs/nimain/NiStream.cpp:788
namespace ns_NiStream_LoadObjectSizeTable {
// BSStream slot 22: reads one 32-bit value per entry into a counted array.

struct NiBinaryStream
{
    virtual void v00();
    virtual void v01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t DoRead(void* buffer, size_t bytes);
    size_t m_uiAbsoluteCurrentPos;
};

struct CountedArray
{
    void* first;
    uint32_t* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    inline void SetAt(uint32_t index, uint32_t value)
    {
        if (index >= m_uiSize)
        {
            m_uiSize = index + 1;
            if (value != 0)
                ++m_uiESize;
        }
        else if (value != 0)
        {
            if (m_pBase[index] == 0)
                ++m_uiESize;
        }
        else if (m_pBase[index] != 0)
            --m_uiESize;
        m_pBase[index] = value;
    }
};

struct BSStream
{
    uint32_t header[0xcb];
    uint32_t m_kObjects_m_uiSize;
    uint32_t m_kObjects_m_uiESize;
    uint32_t m_kObjects_m_uiGrowBy;
    CountedArray values;
    uint32_t tailWords[0x10];
    NiBinaryStream* m_pkIstr;
};

void NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(CountedArray* array, uint32_t count);

bool NiStream_LoadObjectSizeTable(BSStream* self)
{
    CountedArray* values = &self->values;
    NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(values, self->m_kObjects_m_uiSize);
    uint32_t ui = 0;
    for (; ui < self->m_kObjects_m_uiSize; ++ui)
    {
        NiBinaryStream* s = self->m_pkIstr;
        uint32_t v = 0;
        s->m_uiAbsoluteCurrentPos += s->DoRead(&v, 4);
        values->SetAt(ui, v);
    }
    return true;
}
}   // namespace ns_NiStream_LoadObjectSizeTable

// @f4 0x141bbb870  gamebryo/corelibs/nimain/NiStream.cpp:1484
namespace ns_NiStream_FreeLoadData {
// The global lock.  src: reasoned name
extern "C" char NiStream_ms_kCleanupCriticalSection[];

// Resets the sub-object.  src: reasoned name
extern "C" void NiTLargeArray_RemoveAll(void* aSub);

// The Windows lock functions.  src: CRT
extern "C" __declspec(dllimport) void EnterCriticalSection(void* aLock);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* aLock);

// The owner.  src: reasoned name
struct NiStream
{
    char pad000[0x318];
    char m_sub318[0x90];  // 0x318
    void* m_p3a8;         // 0x3a8
    void FreeLoadData();
};

// Resets the sub-object under the global lock.
// src: reasoned name
void NiStream::FreeLoadData()
{
    EnterCriticalSection(NiStream_ms_kCleanupCriticalSection);
    NiTLargeArray_RemoveAll((char*)this + 0x318);
    memset(&m_p3a8, 0, sizeof(m_p3a8));
    LeaveCriticalSection(NiStream_ms_kCleanupCriticalSection);
}
}   // namespace ns_NiStream_FreeLoadData

// @f4 0x141bbb8c0  gamebryo/corelibs/nimain/NiStream.cpp:1132
// Does nothing (an empty override or callback).
void NiStream_SetSelectiveUpdateFlagsForOldVersions()
{
}

// @f4 0x141bbb8d0  gamebryo/corelibs/nimain/NiStream.cpp:1110
namespace ns_NiStream_SetSelectiveUpdateFlagsTTTFRecursive {
// src: PC_PDB_2019 0x141bbb8d0
// NiStream::SetSelectiveUpdateFlagsTTTFRecursive — clear 0x10, set 0xe, walk child array.

struct NiNode;
struct NiAVObject;

// src: PC_PDB_2019 0x141bbb8d0: recursive entry thunk
extern "C" void DAT_189bbb929(void* stream, NiAVObject* object);
struct NiAVObject
{
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual NiNode* IsNode();
    char pad[0x108 - 8];
    volatile unsigned __int64 m_uFlags;
};

struct NiNode
{
    char pad[0x128];
    NiAVObject** m_kChildren_m_pBase;
    char pad2[2];
    unsigned short m_kChildren_m_usSize;
};

class NiStream
{
public:
    void SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject* pkAVObject);
};

void NiStream::SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject* pkAVObject)
{
    unsigned __int64 flags = pkAVObject->m_uFlags;
    flags &= ~0x10ull;
    flags |= 0xeull;
    pkAVObject->m_uFlags = flags;
    NiNode* pkNode = pkAVObject->IsNode();
    if (!pkNode)
        return;
    for (unsigned int ui = 0; ui < pkNode->m_kChildren_m_usSize; ++ui)
    {
        NiAVObject* pkChild = pkNode->m_kChildren_m_pBase[ui];
        if (pkChild)
            SetSelectiveUpdateFlagsTTTFRecursive(pkChild);
    }
}
}   // namespace ns_NiStream_SetSelectiveUpdateFlagsTTTFRecursive

// @f4 0x141bbb960  gamebryo/corelibs/nimain/NiStream.cpp:1517
class DispatchInterface_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint32_t NiStream_LoadRTTIString(layout::NiStream* self, uint64_t pcString)
{
    uint32_t uiLength;
    layout::NiBinaryStream* value1 = reinterpret_cast<layout::NiBinaryStream*>(self->m_pkIstr);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_2d*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&uiLength), 4);
    value1->m_uiAbsoluteCurrentPos = (value1->m_uiAbsoluteCurrentPos + callResult1);
    layout::NiBinaryStream* value5 = reinterpret_cast<layout::NiBinaryStream*>(self->m_pkIstr);
    const uint32_t value6 = uiLength;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_49*>(value5)->Invoke(pcString, value6);
    value5->m_uiAbsoluteCurrentPos = (value5->m_uiAbsoluteCurrentPos + callResult2);
    const uint32_t value10 = uiLength;
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>(value10) + pcString) = 0;
    return value10;
}

// @f4 0x141bbc240  gamebryo/corelibs/nimain/NiStream.cpp:707
struct ErrorReporter {
    uint8_t unk000[0x4e8];
    uint32_t m_uiLastError;
    char m_acLastErrorMessage[0x104];
};

void NiStream_RTTIError(ErrorReporter* reporter, const char* name)
{
    reporter->m_uiLastError = 5;
    strcpy_s(reporter->m_acLastErrorMessage, 0x104, name);
    strcat_s(reporter->m_acLastErrorMessage, 0x104, ": cannot find create function.");
}

// @f4 0x141bbc290  gamebryo/corelibs/nimain/NiStream.cpp:434
namespace ns_NiStream_GetStringID {
extern uint64_t BSFixedString_QString(uint64_t);

uint32_t NiStream_GetStringID(int64_t self,int64_t *kString)
{
  uint32_t index;
  int64_t string;
  int64_t *value3;
  uint32_t stringCount;
  int64_t stringHandle;

  string = BSFixedString_QString((uint64_t)(kString));
  if (string != 0) {
    stringCount = ((fields::NiStream *)self)->m_kFixedStrings_m_uiSize;
    index = 0;
    if (stringCount != 0) {
      stringHandle = *kString;
      value3 = *(int64_t * *)&((fields::NiStream *)self)->m_kFixedStrings_m_pBase;
      do {
        if (stringHandle == *value3) {
          return index;
        }
        index = index + 1;
        value3 = value3 + 1;
      } while (index < stringCount);
    }
  }
  return 0xffffffff;
}
}   // namespace ns_NiStream_GetStringID

// @f4 0x141bbc2f0  gamebryo/corelibs/nimain/NiStream.cpp:1292
namespace ns_NiStream_SaveFixedStringTable {
// src: PC_PDB_2019 0x141bbc2f0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp


template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& kValue)
{
    kStream.Write(&kValue, sizeof(T));
}

template <class T>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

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
class NiTLargePrimitiveArray : public NiTLargeArray<T>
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


class NiStream
{
public:
    virtual ~NiStream();

protected:
    void SaveFixedStringTable();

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

void NiStream::SaveFixedStringTable()
{
    NiStreamSaveBinary(*m_pkOstr, m_kFixedStrings.GetSize());

    // Longest string in the table, so a loader can size one buffer for all of them.
    unsigned __int64 uiLongest = 0;
    for (unsigned short us = 0; us < m_kFixedStrings.GetSize(); us++)
    {
        unsigned __int64 uiLength = m_kFixedStrings.GetBase()[us].QLength();
        if (uiLength > uiLongest)
            uiLongest = uiLength;
    }
    unsigned int uiMaxLength = (unsigned int)uiLongest;
    NiStreamSaveBinary(*m_pkOstr, uiMaxLength);

    for (unsigned short us = 0; us < m_kFixedStrings.GetSize(); us++)
    {
        const BSFixedString& kString = m_kFixedStrings.GetAt(us);
        unsigned int uiLength = kString.QLength();
        const char* pcString = kString.QString();
        NiStreamSaveBinary(*m_pkOstr, uiLength);
        if (uiLength)
            m_pkOstr->Write(pcString, uiLength);
    }
}
}   // namespace ns_NiStream_SaveFixedStringTable

// @f4 0x141bbc580  gamebryo/corelibs/nimain/NiStream.cpp:846
namespace ns_NiStream_LoadObjectGroups {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* Unknown_Allocate(MemoryManager& manager, size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    return manager.Allocate(size, 0, false);
}

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The block of a BSTSmallArray: up to 32 bytes kept in place, more on the heap.  src: RTTI (BSTSmallArrayHeapAllocator<32>)
class Unknown_Allocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[32];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A block of objects loaded together.  src: f4decomp_symbols.json (NiObjectGroup)
class NiObjectGroup {
public:
    NiObjectGroup(uint32_t size) throw();
};

static const size_t kNiObjectGroupSize = 0x20;

// A BSTSmallArray of object groups.  src: PC_PDB_2019 (BSTSmallArray<NiObjectGroup *,4>)
class BSTSmallArray_NiObjectGroup_ptr_4 {
public:
    uint32_t GetCapacity() const { return ExtendedBuffer.capacity & 0x7fffffff; }
    NiObjectGroup** GetData() { return static_cast<NiObjectGroup**>((ExtendedBuffer.capacity & 0x80000000) ? static_cast<void*>(&ExtendedBuffer.heap) : ExtendedBuffer.heap); }

    void SetCapacity(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
        functor.allocator = &ExtendedBuffer;
        BSTArrayBase_SetAllocSize(&base, functor, GetCapacity(), count, sizeof(NiObjectGroup*));
    }

    uint32_t AddUninitialized()
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
        functor.allocator = &ExtendedBuffer;
        return base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(NiObjectGroup*));
    }

    void Add(NiObjectGroup* item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
        functor.allocator = &ExtendedBuffer;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(NiObjectGroup*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            NiObjectGroup** slot = GetData() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    Unknown_Allocator ExtendedBuffer;
    BSTArrayBase base;
};


// A reader or writer of NIF files.  src: PC_PDB_2019 NiStream
class NiStream {
protected:
    void LoadObjectGroups();

public:
    char unk00[0x1d0];
    BSTSmallArray_NiObjectGroup_ptr_4 m_kGroups;
    char unk200[0x398 - 0x200];
    NiBinaryStream* m_pkIstr;
};

// Reads the sizes of the object groups and makes a group for each; group 0 stays empty.
// src: PC_PDB_2019 0x141bbc580
void NiStream::LoadObjectGroups()
{
    uint32_t uiNumGroups;
    m_pkIstr->Read(&uiNumGroups, 4);
    ++uiNumGroups;
    m_kGroups.SetCapacity(uiNumGroups);
    uint32_t index = m_kGroups.AddUninitialized();
    NiObjectGroup** slot = m_kGroups.GetData() + index;
    if (slot) {
        *slot = nullptr;
    }
    for (uint32_t uiGroup = 1; uiGroup < uiNumGroups; ++uiGroup) {
        uint32_t uiSize;
        m_pkIstr->Read(&uiSize, 4);
        m_kGroups.Add(new (Unknown_Allocate(MemoryManager_Instance_cbuffer, kNiObjectGroupSize)) NiObjectGroup(uiSize));
    }
}
}   // namespace ns_NiStream_LoadObjectGroups

// @f4 0x141bbc760  gamebryo/corelibs/nimain/NiStream.cpp:1364
namespace ns_NiStream_SaveObjectGroups {
struct NiStream {
    uint8_t unk00[0x1d0];
    uint32_t unk1d0;
    uint8_t unk1d4[4];
    void* m_kGroups_ExtendedBuffer_Core_Buffer;
    uint8_t unk1e0[0x18];
    uint32_t m_kGroups_iSize;
    uint8_t unk1fc[0x1a4];
    NiBinaryStream* m_pkOstr;
};

extern "C" void NiStream_SaveObjectGroups(NiStream* self)
{
    uint32_t eax = self->m_kGroups_iSize;
    void* rbx = self->m_pkOstr;
    void* rdi = self;
    uint32_t local = eax - 1;
    uint64_t rax = reinterpret_cast<NiBinaryStream*>(rbx)->DoWrite(&local, 4);
    uint32_t i = 1;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8) += rax;
    if (self->m_kGroups_iSize <= i) {
        return;
    }
    do {
        void* rax2;
        if (self->unk1d0 & 0x80000000U) {
            rax2 = &self->m_kGroups_ExtendedBuffer_Core_Buffer;
        } else {
            rax2 = self->m_kGroups_ExtendedBuffer_Core_Buffer;
        }
        void* rbx2 = self->m_pkOstr;
        uint32_t ecx = i;
        void* rdx = reinterpret_cast<void**>(rax2)[ecx];
        uint32_t eax3 = *reinterpret_cast<uint32_t*>(rdx);
        local = eax3;
        uint64_t rax4 = reinterpret_cast<NiBinaryStream*>(rbx2)->DoWrite(&local, 4);
        ++i;
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx2) + 8) += rax4;
    } while (i < self->m_kGroups_iSize);
}
}   // namespace ns_NiStream_SaveObjectGroups

// @f4 0x141bbca80  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 DoWrite(const void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamSave_bool(Stream* os, const void* pValue, unsigned int uiNumEls)
{
	os->m_uiAbsoluteCurrentPos += os->DoWrite(pValue, uiNumEls);
}

// @f4 0x141bbcaa0  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_bool {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.m_pkOstr, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.m_pkOstr, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, &value, 1);
}

// Writes one value to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<bool>(NiStream& kStream, bool& value)
{
    NiBinaryStreamSave(*kStream.m_pkOstr, &value, 1);
}
}   // namespace ns_NiStreamSaveBinary_bool

// @f4 0x141bbcae0  bscore/BSTArray.inl:56
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_ctor {
// The vtable of BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>.
// src: symbol (??_7?$BSTArrayAllocatorFunctor@V?$BSTSmallArrayHeapAllocator@$0CA@@@@@6B@)
extern "C" char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];

// Initialises the small-array allocator's size field.  src: reasoned name
extern "C" void BSTArrayBase_ctor(void* pField);

// Fills the array with uiCount default elements through the functor.
// src: reasoned name
extern "C" void BSTArrayBase_InitialReserve(void* pArray, void* pFunctor, uint32_t uiCount,
                              uint32_t uiItemSize);

// The array owner: the small-array size at +0 and the allocator at +0x28.
// src: reasoned name
struct BSTArray_NiObjectGroup_ptr_BSTSmallArrayHeapAllocator_32 {
    uint32_t m_uiSize;   // +0x00
    char pad04[0x24];    // +0x04
    uint32_t m_uiAlloc;  // +0x28
};

// The 16-byte allocator functor handed to the fill routine.  src: reasoned name
struct AllocFunctor {
    void* m_pVtable;  // +0x00
    void* m_pOwner;   // +0x08
};

// Builds the array with uiCount elements and returns it.  src: reasoned name
BSTArray_NiObjectGroup_ptr_BSTSmallArrayHeapAllocator_32* BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_ctor(BSTArray_NiObjectGroup_ptr_BSTSmallArrayHeapAllocator_32* pArray, uint32_t aiReserveSize)
{
    pArray->m_uiSize = 0x80000000;
    BSTArrayBase_ctor(&pArray->m_uiAlloc);

    AllocFunctor kFunctor;
    kFunctor.m_pVtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
    kFunctor.m_pOwner = pArray;

    BSTArrayBase_InitialReserve(&pArray->m_uiAlloc, &kFunctor, aiReserveSize, 8);
    return pArray;
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_ctor

// @f4 0x141bbcb40  bscore/BSTSmallArray.inl:141
namespace ns_BSTSmallArray_NiObjectGroup_4_ctor {
struct Object;
struct Localm18;

struct Object
{
	unsigned int u0;
	char pad04[0x24];
	Member28_Object k28;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, unsigned int, unsigned int);

Object* BSTSmallArray_NiObjectGroup_4_ctor(Object* apThis, unsigned int auiReserveSize)
{
	Localm18 kLocalm18;
	apThis->u0 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k28);
	kLocalm18.pVtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
	kLocalm18.p8 = apThis;
	BSTArrayBase_InitialReserve(&apThis->k28, &kLocalm18, (unsigned int)auiReserveSize, 8);
	return apThis;
}
}   // namespace ns_BSTSmallArray_NiObjectGroup_4_ctor

// @f4 0x141bbcbc0  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_ctor_NiStream {
uint64_t NiMalloc_uint64(uint64_t);

extern unsigned char NiTArray_vftable_NiStream[];

uint64_t NiTArray_ctor_NiStream(uint64_t self, uint64_t uiMaxSize, uint64_t uiGrowBy)
{
    *reinterpret_cast<uint16_t*>(self + 0x10) = static_cast<uint16_t>(uiMaxSize);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTArray_vftable_NiStream);
    *reinterpret_cast<uint16_t*>(self + 0x16) = static_cast<uint16_t>(uiGrowBy);
    *reinterpret_cast<uint32_t*>(self + 0x12) = 0;
    if (!(static_cast<uint16_t>(uiMaxSize) == 0)) {
        const uint64_t callResult1 = NiMalloc_uint64((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(uiMaxSize))) << 3));
        *reinterpret_cast<uint64_t*>(self + 0x8) = callResult1;
        return self;
    }
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    return self;
}
}   // namespace ns_NiTArray_ctor_NiStream

// @f4 0x141bbcc10  gamebryo/corelibs/nimain/NiTLargeArray.inl:20
namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_ctor {
uint64_t NiMalloc_uint64(uint64_t);

extern unsigned char NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable[];

uint64_t NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_ctor(uint64_t self, uint64_t uiMaxSize, uint64_t uiGrowBy)
{
    *reinterpret_cast<uint32_t*>(self + 0x10) = static_cast<uint32_t>(uiMaxSize);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable);
    *reinterpret_cast<uint32_t*>(self + 0x1c) = static_cast<uint32_t>(uiGrowBy);
    *reinterpret_cast<uint64_t*>(self + 0x14) = static_cast<uint64_t>(0);
    if (!(static_cast<uint32_t>(uiMaxSize) == 0)) {
        const uint64_t callResult1 = NiMalloc_uint64((static_cast<uint64_t>(static_cast<uint32_t>(uiMaxSize)) << 2));
        *reinterpret_cast<uint64_t*>(self + 0x8) = callResult1;
        return self;
    }
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    return self;
}
}   // namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_ctor

// @f4 0x141bbcc60  gamebryo/corelibs/nimain/NiTLargeArray.inl:20
namespace ns_NiTLargeArray_NiPointer_NiObject_NiTNewInterface_NiPointer_NiObject_ctor {
uint64_t NiTNewInterface_NiPointer_NiObject_Allocate(uint32_t);

extern unsigned char NiTLargeArray_vftable[];

uint64_t NiTLargeArray_NiPointer_NiObject_NiTNewInterface_NiPointer_NiObject_ctor(uint64_t self, uint64_t uiMaxSize, uint64_t uiGrowBy)
{
    *reinterpret_cast<uint32_t*>(self + 0x10) = static_cast<uint32_t>(uiMaxSize);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTLargeArray_vftable);
    *reinterpret_cast<uint32_t*>(self + 0x1c) = static_cast<uint32_t>(uiGrowBy);
    *reinterpret_cast<uint64_t*>(self + 0x14) = static_cast<uint64_t>(0);
    if (!(static_cast<uint32_t>(uiMaxSize) == 0)) {
        const uint64_t callResult1 = NiTNewInterface_NiPointer_NiObject_Allocate(static_cast<uint32_t>(uiMaxSize));
        *reinterpret_cast<uint64_t*>(self + 0x8) = callResult1;
        return self;
    }
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    return self;
}
}   // namespace ns_NiTLargeArray_NiPointer_NiObject_NiTNewInterface_NiPointer_NiObject_ctor

// @f4 0x141bbccb0  gamebryo/corelibs/nimain/NiTLargeArray.inl:20
namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_ctor {
void* NiTNewInterface_BSFixedString_Allocate(uint32_t count); // allocates count fixed strings


// src: RTTI
template <class T, class Alloc>
class NiTLargeArray
{
public:
    NiTLargeArray(uint32_t maxSize, uint32_t growBy);
    virtual ~NiTLargeArray();

    T*       m_pBase;    // 0x08
    uint32_t m_uiMaxSize; // 0x10
    uint32_t m_uiSize;    // 0x14
    uint32_t m_uiESize;   // 0x18
    uint32_t m_uiGrowBy;  // 0x1C
};

// Constructor.
template <class T, class Alloc>
NiTLargeArray<T, Alloc>::NiTLargeArray(uint32_t uiMaxSize, uint32_t uiGrowBy) : m_uiMaxSize(uiMaxSize), m_uiGrowBy(uiGrowBy)
{
    m_uiSize = m_uiESize = 0;
    if (m_uiMaxSize > 0)
        m_pBase = static_cast<T*>(NiTNewInterface_BSFixedString_Allocate(m_uiMaxSize));
    else
        m_pBase = NULL;
}

template NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >::NiTLargeArray(uint32_t, uint32_t);
}   // namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_ctor

// @f4 0x141bbcd00  gamebryo/corelibs/nimain/NiTLargeArray.inl:392
namespace ns_NiTLargeObjectArray_NiPointer_NiObject_ctor {
extern unsigned char NiTLargeArray_vftable[];
extern unsigned char NiTLargeObjectArray_NiPointer_NiObject_vftable[];

void* NiTNewInterface_NiPointer_NiObject_Allocate(uint32_t count);

struct NiTLargeObjectArray_NiPointer_NiObject
{
    uint8_t* vtbl;
    void* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    uint32_t m_uiGrowBy;
};

NiTLargeObjectArray_NiPointer_NiObject* NiTLargeObjectArray_NiPointer_NiObject_ctor(NiTLargeObjectArray_NiPointer_NiObject* object, uint32_t uiMaxSize, uint32_t uiGrowBy)
{
    object->vtbl = NiTLargeArray_vftable;
    object->m_uiMaxSize = uiMaxSize;
    object->m_uiGrowBy = uiGrowBy;
    object->m_uiSize = 0;
    object->m_uiESize = 0;
    if (uiMaxSize != 0)
        object->m_pBase = NiTNewInterface_NiPointer_NiObject_Allocate(uiMaxSize);
    else
        object->m_pBase = NULL;
    object->vtbl = NiTLargeObjectArray_NiPointer_NiObject_vftable;
    return object;
}
}   // namespace ns_NiTLargeObjectArray_NiPointer_NiObject_ctor

// @f4 0x141bbcd60  gamebryo/corelibs/nimain/NiTLargeArray.inl:392
namespace ns_NiTLargeObjectArray_BSFixedString_ctor {
extern unsigned char NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_vftable[];
extern unsigned char NiTLargeObjectArray_BSFixedString_vftable[];

void* NiTNewInterface_BSFixedString_Allocate(uint32_t count);

struct NiTLargeObjectArray_BSFixedString
{
    uint8_t* vtbl;
    void* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    uint32_t m_uiGrowBy;
};

NiTLargeObjectArray_BSFixedString* NiTLargeObjectArray_BSFixedString_ctor(NiTLargeObjectArray_BSFixedString* object, uint32_t uiMaxSize, uint32_t uiGrowBy)
{
    object->vtbl = NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_vftable;
    object->m_uiMaxSize = uiMaxSize;
    object->m_uiGrowBy = uiGrowBy;
    object->m_uiSize = 0;
    object->m_uiESize = 0;
    if (uiMaxSize != 0)
        object->m_pBase = NiTNewInterface_BSFixedString_Allocate(uiMaxSize);
    else
        object->m_pBase = NULL;
    object->vtbl = NiTLargeObjectArray_BSFixedString_vftable;
    return object;
}
}   // namespace ns_NiTLargeObjectArray_BSFixedString_ctor

// @f4 0x141bbcdc0  gamebryo/corelibs/nimain/NiTLargeArray.inl:399
namespace ns_NiTLargePrimitiveArray_unsigned_int_ctor {
uint64_t NiMalloc_uint64(uint64_t);

extern unsigned char NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable[];
extern unsigned char NiTLargePrimitiveArray_unsigned_int_vftable[];

uint64_t NiTLargePrimitiveArray_unsigned_int_ctor(uint64_t self, uint64_t uiMaxSize, uint64_t uiGrowBy)
{
    *reinterpret_cast<uint32_t*>(self + 0x10) = static_cast<uint32_t>(uiMaxSize);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable);
    *reinterpret_cast<uint32_t*>(self + 0x1c) = static_cast<uint32_t>(uiGrowBy);
    *reinterpret_cast<uint64_t*>(self + 0x14) = static_cast<uint64_t>(0);
    if (!(static_cast<uint32_t>(uiMaxSize) == 0)) {
        const uint64_t callResult421 = NiMalloc_uint64((static_cast<uint64_t>(static_cast<uint32_t>(uiMaxSize)) << 2));
        *reinterpret_cast<uint64_t*>(self + 0x8) = callResult421;
    } else {
        *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    }
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTLargePrimitiveArray_unsigned_int_vftable);
    return self;
}
}   // namespace ns_NiTLargePrimitiveArray_unsigned_int_ctor

// @f4 0x141bbce20  gamebryo/corelibs/nimain/nitmapbase.inl:21
namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_ctor {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_ushort;

struct NiTMapBase
{
    void *vtable;
    unsigned int m_uiHashSize;
    unsigned int pad0c;
    void *m_ppkHashTable;
    unsigned int m_kAllocator;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    NiTMapBase *NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_ctor(unsigned int buckets_);
};

NiTMapBase *NiTMapBase::NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_ctor(unsigned int uiHashSize)
{
    this->m_uiHashSize = uiHashSize;
    this->vtable = &NiTMapBase_vftable_ushort;
    this->m_kAllocator = 0;

    void *table = NiMalloc_uint64(uiHashSize * 8);
    this->m_ppkHashTable = table;
    memset(table, 0, (size_t)this->m_uiHashSize * 8);

    return this;
}
}   // namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_ctor

// @f4 0x141bbce70  gamebryo/corelibs/nimain/nitmapbase.inl:21
namespace ns_NiTMapBase_ctor_NiObject {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_char_NiObject;

struct NiTMapBase
{
    void *vtable;
    unsigned int m_uiHashSize;
    unsigned int pad0c;
    void *m_ppkHashTable;
    unsigned int m_kAllocator;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    NiTMapBase *NiTMapBase_ctor_NiObject(unsigned int buckets_);
};

NiTMapBase *NiTMapBase::NiTMapBase_ctor_NiObject(unsigned int uiHashSize)
{
    this->m_uiHashSize = uiHashSize;
    this->vtable = &NiTMapBase_vftable_char_NiObject;
    this->m_kAllocator = 0;

    void *table = NiMalloc_uint64(uiHashSize * 8);
    this->m_ppkHashTable = table;
    memset(table, 0, (size_t)this->m_uiHashSize * 8);

    return this;
}
}   // namespace ns_NiTMapBase_ctor_NiObject

// @f4 0x141bbcec0  gamebryo/corelibs/nimain/nitmapbase.inl:21
namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_NiObject_unsigned_int_ctor {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_NiObject_uint;

struct NiTMapBase
{
    void *vtable;
    unsigned int m_uiHashSize;
    unsigned int pad0c;
    void *m_ppkHashTable;
    unsigned int m_kAllocator;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    NiTMapBase *Construct(unsigned int buckets_);
};

NiTMapBase *NiTMapBase::Construct(unsigned int uiHashSize)
{
    this->m_uiHashSize = uiHashSize;
    this->vtable = &NiTMapBase_vftable_NiObject_uint;
    this->m_kAllocator = 0;

    void *table = NiMalloc_uint64(uiHashSize * 8);
    this->m_ppkHashTable = table;
    memset(table, 0, (size_t)this->m_uiHashSize * 8);

    return this;
}
}   // namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_NiObject_unsigned_int_ctor

// @f4 0x141bbcf10  gamebryo/corelibs/nimain/nitpointermap.h:29
namespace ns_NiTPointerMap_char_unsigned_short_ctor {
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@PEBDG@@6B@)
template <>
NiTPointerMap<const char*, unsigned short>::NiTPointerMap(unsigned int uiHashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, unsigned short>(uiHashSize)
{
}
}   // namespace ns_NiTPointerMap_char_unsigned_short_ctor

// @f4 0x141bbcf70  gamebryo/corelibs/nimain/nitpointermap.h:29
namespace ns_NiTPointerMap_char_NiObject_cdecl_void_ctor {
class NiObject;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@PEBDP6APEAVNiObject@@XZ@@6B@)
template <>
NiTPointerMap<const char*, NiObject* (*)()>::NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, NiObject* (*)()>(hashSize)
{
}
}   // namespace ns_NiTPointerMap_char_NiObject_cdecl_void_ctor

// @f4 0x141bbcfd0  gamebryo/corelibs/nimain/nitpointermap.h:29
namespace ns_NiTPointerMap_NiObject_unsigned_int_ctor {
class NiObject;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, K, V>
{
public:
    NiTPointerMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTPointerMap@PEBVNiObject@@I@@6B@)
template <>
NiTPointerMap<const NiObject*, unsigned int>::NiTPointerMap(unsigned int uiHashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, const NiObject*, unsigned int>(uiHashSize)
{
}
}   // namespace ns_NiTPointerMap_NiObject_unsigned_int_ctor

// @f4 0x141bbd030  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_void_cdecl_NiStream_NiObject_ctor {
class NiStream;

void* NiMalloc_uint64(size_t size);

template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int count) { return static_cast<T*>(NiMalloc_uint64(count * sizeof(T))); }
};

// src: RTTI
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(unsigned short maxSize, unsigned short growBy)
        : m_usMaxSize(maxSize), m_usSize(0), m_usESize(0), m_usGrowBy(growBy)
    {
        if (m_usMaxSize > 0)
            m_pBase = Allocator::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual void* DeleteThis(unsigned int flags);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: RTTI
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned short maxSize, unsigned short growBy);
};

typedef void (*NiStreamLoadFunction)(NiStream&, NiObject*);

template <>
NiTPrimitiveArray<NiStreamLoadFunction>::NiTPrimitiveArray(unsigned short uiMaxSize, unsigned short uiGrowBy)
    : NiTArray<NiStreamLoadFunction, NiTMallocInterface<NiStreamLoadFunction> >(uiMaxSize, uiGrowBy)
{
}
}   // namespace ns_NiTPrimitiveArray_void_cdecl_NiStream_NiObject_ctor

// @f4 0x141bbd090  gamebryo/corelibs/nimain/nitstringmap.inl:27
namespace ns_NiTStringPointerMap_unsigned_short_ctor {
void* NiMalloc_uint64(uint32_t size);

// The map's item allocator.  src: RTTI
template <class T0>
class NiTPointerAllocator {
};

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)NiMalloc_uint64(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// src: RTTI
template <class V>
class NiTStringPointerMap;

// src: RTTI
template <>
class NiTStringPointerMap<unsigned short > : public StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, unsigned short >, unsigned short > {
public:
    NiTStringPointerMap(uint32_t uiHashSize, bool bCopy);
    virtual ~NiTStringPointerMap();
};

NiTStringPointerMap<unsigned short >::NiTStringPointerMap(uint32_t uiHashSize, bool bCopy)
    : StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, unsigned short >, unsigned short >(uiHashSize, bCopy)
{
}
}   // namespace ns_NiTStringPointerMap_unsigned_short_ctor

// @f4 0x141bbd100  gamebryo/corelibs/nimain/nitstringmap.inl:27
namespace ns_NiTStringPointerMap_NiObject_cdecl_void_ctor {
void* NiMalloc_uint64(uint32_t size);

// src: RTTI
class NiObject;

// The map's item allocator.  src: RTTI
template <class T0>
class NiTPointerAllocator {
};

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)NiMalloc_uint64(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// src: RTTI
template <class V>
class NiTStringPointerMap;

// src: RTTI
template <>
class NiTStringPointerMap<NiObject* (*)() > : public StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, NiObject* (*)() >, NiObject* (*)() > {
public:
    NiTStringPointerMap(uint32_t hashSize, bool copy);
    virtual ~NiTStringPointerMap();
};

NiTStringPointerMap<NiObject* (*)() >::NiTStringPointerMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, NiObject* (*)() >, NiObject* (*)() >(hashSize, copy)
{
}
}   // namespace ns_NiTStringPointerMap_NiObject_cdecl_void_ctor

// @f4 0x141bbd170  gamebryo/corelibs/nimain/nitstringmap.inl:34
namespace ns_NiTStringTemplateMap_ctor_ushort {
void* NiMalloc_uint64(unsigned int size);

template <class TKEY>
class NiTPointerAllocator
{
};

template <class TALLOC, class TKEY, class TVAL>
class NiTMapBase
{
public:
    NiTMapBase(unsigned int hashSize)
    {
        m_hashSize = hashSize;
        m_count = 0;
        m_hashTable = static_cast<void**>(NiMalloc_uint64(sizeof(void*) * hashSize));
        memset(m_hashTable, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;   // 08
    void** m_hashTable;    // 10
    uint32_t m_count;      // 18
};

template <class TKEY, class TVAL>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, TKEY, TVAL>
{
public:
    NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, TKEY, TVAL>(hashSize) {}
};

template <class TPARENT, class TVAL>
class NiTStringTemplateMap : public TPARENT
{
public:
    NiTStringTemplateMap(unsigned int hashSize, bool copy);
    virtual ~NiTStringTemplateMap();

    bool m_bCopy;  // 20
};

// src: RTTI (vtables of NiTMapBase and NiTStringTemplateMap stored by this constructor)
template <class TPARENT, class TVAL>
NiTStringTemplateMap<TPARENT, TVAL>::NiTStringTemplateMap(unsigned int uiHashSize, bool bCopy) : TPARENT(uiHashSize)
{
    m_bCopy = bCopy;
}

template NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>::NiTStringTemplateMap(unsigned int hashSize, bool copy);
}   // namespace ns_NiTStringTemplateMap_ctor_ushort

// @f4 0x141bbd1e0  gamebryo/corelibs/nimain/nitstringmap.inl:34
namespace ns_NiTStringTemplateMap_ctor_NiObject {
extern const void* const NiTMapBase_vftable_char_NiObject[];
extern const void* const NiTStringTemplateMap_vftable_NiObject[];
void* NiMalloc_uint64(uint32_t bytes);

struct FactoryMap
{
    const void* const* dispatch;
    uint32_t bucketCount;
    void* buckets;
    uint32_t size;
};

struct NiTStringTemplateMap : FactoryMap
{
    bool m_bCopy;
};

NiTStringTemplateMap* NiTStringTemplateMap_ctor(NiTStringTemplateMap* map, uint32_t uiHashSize, bool bCopy)
{
    map->bucketCount = uiHashSize;
    map->size = 0;
    map->dispatch = NiTMapBase_vftable_char_NiObject;
    map->buckets = NiMalloc_uint64(uiHashSize * static_cast<uint32_t>(sizeof(void*)));
    std::memset(map->buckets, 0, static_cast<size_t>(map->bucketCount) * sizeof(void*));
    map->dispatch = NiTStringTemplateMap_vftable_NiObject;
    map->m_bCopy = bCopy;
    return map;
}
}   // namespace ns_NiTStringTemplateMap_ctor_NiObject

// @f4 0x141bbd250  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_dtor {
// BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct BSTArray_NiObjectGroup_ptr_BSTSmallArrayHeapAllocator_32 {
    void BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_dtor();

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 28
};

void BSTArray_NiObjectGroup_ptr_BSTSmallArrayHeapAllocator_32::BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_dtor()
{
    if (ExtendedBuffer.Data()) {
        ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_dtor

// @f4 0x141bbd290
namespace ns_BSTSmallArray_NiObjectGroup_4_dtor {
// BSTSmallArray_NiObjectGroup_4_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct BSTSmallArray_NiObjectGroup_ptr_4 {
    void BSTSmallArray_NiObjectGroup_4_dtor();

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 28
};

void BSTSmallArray_NiObjectGroup_ptr_4::BSTSmallArray_NiObjectGroup_4_dtor()
{
    if (ExtendedBuffer.Data()) {
        ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_NiObjectGroup_4_dtor

// @f4 0x141bbd3d0  gamebryo/corelibs/nimain/nitmapbase.inl:34
namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_dtor {
uint64_t NiTMapBase_RemoveAll_ushort();
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiTMapBase_vftable_ushort[];

uint64_t NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_ushort);
    NiTMapBase_RemoveAll_ushort();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    return NiFree_NiMemoryDefines(value3);
}
}   // namespace ns_NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_dtor

// @f4 0x141bbd400  gamebryo/corelibs/nimain/nitmapbase.inl:34
namespace ns_NiTMapBase_dtor_NiObject {
struct NiTMapBase { char pad00[0x10]; void** m_ppkHashTable; };   // the members used here

uint64_t NiTMapBase_RemoveAll_char_NiObject();
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiTMapBase_vftable_char_NiObject[];

uint64_t NiTMapBase_dtor_NiObject(NiTMapBase* self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_char_NiObject);
    NiTMapBase_RemoveAll_char_NiObject();
    const uint64_t value3 = reinterpret_cast<uint64_t>(self->m_ppkHashTable);
    return NiFree_NiMemoryDefines(value3);
}
}   // namespace ns_NiTMapBase_dtor_NiObject

// @f4 0x141bbd430  gamebryo/corelibs/nimain/nitmapbase.inl:34
uint64_t NiTMapBase_RemoveAll_NiObject_uint();
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiTMapBase_vftable_NiObject_uint[];

uint64_t NiTMapBase_NiTPointerAllocator_unsigned_int64_NiObject_unsigned_int_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiTMapBase_vftable_NiObject_uint);
    NiTMapBase_RemoveAll_NiObject_uint();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    return NiFree_NiMemoryDefines(value3);
}

// @f4 0x141bbd460  gamebryo/corelibs/nimain/nitpointermap.inl:18
namespace ns_NiTPointerMap_char_unsigned_short_dtor {
// NiTPointerMap<const char*, unsigned short> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_char_ptr_unsigned_short {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTPointerMap_char_unsigned_short_vftable[];
extern const void* const NiTMapBase_vftable_ushort[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_ushort(NiTPointerMap_char_ptr_unsigned_short* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTPointerMap<const char*, unsigned short> (NiTMapBase destructor inlined)
void DestroyNiTPointerMap_char_unsignedshort(NiTPointerMap_char_ptr_unsigned_short* map)
{
    map->vtable = NiTPointerMap_char_unsigned_short_vftable;
    NiTMapBase_RemoveAll_ushort(map);
    map->vtable = NiTMapBase_vftable_ushort;
    NiTMapBase_RemoveAll_ushort(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTPointerMap_char_unsigned_short_dtor

// @f4 0x141bbd4a0  gamebryo/corelibs/nimain/nitpointermap.inl:18
namespace ns_NiTPointerMap_char_NiObject_cdecl_void_dtor {
// ??_7?$NiTPointerMap@PEBDP6APEAVNiObject@@XZ@@6B@ (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_char_ptr_NiObject_void {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTPointerMap_char_NiObject_cdecl_void_vftable[];
extern const void* const NiTMapBase_vftable_char_NiObject[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_char_NiObject(NiTPointerMap_char_ptr_NiObject_void* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of ??_7?$NiTPointerMap@PEBDP6APEAVNiObject@@XZ@@6B@ (NiTMapBase destructor inlined)
void DestroyNiTPointerMap(NiTPointerMap_char_ptr_NiObject_void* map)
{
    map->vtable = NiTPointerMap_char_NiObject_cdecl_void_vftable;
    NiTMapBase_RemoveAll_char_NiObject(map);
    map->vtable = NiTMapBase_vftable_char_NiObject;
    NiTMapBase_RemoveAll_char_NiObject(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTPointerMap_char_NiObject_cdecl_void_dtor

// @f4 0x141bbd4e0  gamebryo/corelibs/nimain/nitpointermap.inl:18
namespace ns_NiTPointerMap_NiObject_unsigned_int_dtor {
// NiTPointerMap<const NiObject*, unsigned int> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_NiObject_ptr_unsigned_int {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTPointerMap_NiObject_unsigned_int_vftable[];
extern const void* const NiTMapBase_vftable_NiObject_uint[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_NiObject_uint(NiTPointerMap_NiObject_ptr_unsigned_int* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTPointerMap<const NiObject*, unsigned int> (NiTMapBase destructor inlined)
void DestroyNiTPointerMap_NiObject_unsignedint(NiTPointerMap_NiObject_ptr_unsigned_int* map)
{
    map->vtable = NiTPointerMap_NiObject_unsigned_int_vftable;
    NiTMapBase_RemoveAll_NiObject_uint(map);
    map->vtable = NiTMapBase_vftable_NiObject_uint;
    NiTMapBase_RemoveAll_NiObject_uint(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTPointerMap_NiObject_unsigned_int_dtor

// @f4 0x141bbd560  gamebryo/corelibs/nimain/nitstringmap.inl:40
namespace ns_NiTStringTemplateMap_dtor_ushort {
struct NiTMapItem_char_ptr_unsigned_short
{
    NiTMapItem_char_ptr_unsigned_short* m_pkNext;
    const char* m_key;
    uint16_t m_val;
};

struct StringMap
{
    const void* dispatch;
    uint32_t bucketCount;
    NiTMapItem_char_ptr_unsigned_short** buckets;
    uint32_t entryCount;
    uint32_t allocationState;
    bool ownsKeys;
};

extern const void* NiTStringTemplateMap_vftable_ushort[];
extern const void* NiTPointerMap_char_unsigned_short_vftable[];
extern const void* NiTMapBase_vftable_ushort[];

void NiFree_NiMemoryDefines(const void* storage);
void NiTMapBase_RemoveAll_ushort(StringMap* map);

void NiTStringTemplateMap_dtor_ushort(StringMap* map)
{
    map->dispatch = NiTStringTemplateMap_vftable_ushort;
    if (map->ownsKeys)
    {
        for (uint32_t i = 0; i < map->bucketCount; ++i)
        {
            NiTMapItem_char_ptr_unsigned_short* pkItem = map->buckets[i];
            while (pkItem)
            {
                const char* key = pkItem->m_key;
                pkItem = pkItem->m_pkNext;
                NiFree_NiMemoryDefines(key);
            }
        }
    }
    map->dispatch = NiTPointerMap_char_unsigned_short_vftable;
    NiTMapBase_RemoveAll_ushort(map);
    map->dispatch = NiTMapBase_vftable_ushort;
    NiTMapBase_RemoveAll_ushort(map);
    return NiFree_NiMemoryDefines(map->buckets);
}
}   // namespace ns_NiTStringTemplateMap_dtor_ushort

// @f4 0x141bbd600  gamebryo/corelibs/nimain/nitstringmap.inl:40
namespace ns_NiTStringTemplateMap_dtor_NiObject {
extern "C" void NiFree_NiMemoryDefines(void* p);
extern "C" void NiTMapBase_RemoveAll_char_NiObject(void* self);
extern "C" void* NiTStringTemplateMap_vftable_NiObject;
extern "C" void* NiTPointerMap_char_NiObject_cdecl_void_vftable;
extern "C" void* NiTMapBase_vftable_char_NiObject;

struct NiTMapItem_char_ptr_NiObject_void {
    NiTMapItem_char_ptr_NiObject_void* m_pkNext;
    void* m_key;
};

struct NiTStringTemplateMap {
    void* vtable;
    uint32_t m_uiHashSize;
    uint32_t unk0c;
    NiTMapItem_char_ptr_NiObject_void** m_ppkHashTable;
    uint8_t unk18[8];
    uint8_t m_bCopy;
};

extern "C" void NiTStringTemplateMap_dtor_NiObject(NiTStringTemplateMap* self)
{
    self->vtable = &NiTStringTemplateMap_vftable_NiObject;
    if (self->m_bCopy != 0) {
        uint32_t i = 0;
        if (self->m_uiHashSize > 0) {
            do {
                NiTMapItem_char_ptr_NiObject_void* pkItem = self->m_ppkHashTable[i];
                while (pkItem != nullptr) {
                    void* p = pkItem->m_key;
                    pkItem = pkItem->m_pkNext;
                    NiFree_NiMemoryDefines(p);
                }
                ++i;
            } while (i < self->m_uiHashSize);
        }
    }
    self->vtable = &NiTPointerMap_char_NiObject_cdecl_void_vftable;
    NiTMapBase_RemoveAll_char_NiObject(self);
    self->vtable = &NiTMapBase_vftable_char_NiObject;
    NiTMapBase_RemoveAll_char_NiObject(self);
    NiFree_NiMemoryDefines(self->m_ppkHashTable);
}
}   // namespace ns_NiTStringTemplateMap_dtor_NiObject

// @f4 0x141bbd710
namespace ns_NiTArray_scalar_deleting_dtor_NiStream {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_NiStream;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_dtor_NiStream(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_NiStream;
    NiFree_NiMemoryDefines(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiStream

// @f4 0x141bbd780
namespace ns_NiTLargeArray_scalar_deleting_dtor_NiTMallocInterface {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable;

struct NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int {
    void* vtable;
    void* m_pBase;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTLargeArray_scalar_deleting_dtor_NiTMallocInterface(NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int* self, uint32_t flags)
{
    self->vtable = &NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable;
    NiFree_NiMemoryDefines(self->m_pBase);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTLargeArray_scalar_deleting_dtor_NiTMallocInterface

// @f4 0x141bbd7f0
namespace ns_NiTLargeArray_scalar_deleting_dtor_NiPointer {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTLargeArray_vftable;

struct NiTLargeArray {
    void* vtable;
    void* m_pBase;
};

void NiTNewInterface_NiPointer_NiObject_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTLargeArray_scalar_deleting_dtor_NiPointer(NiTLargeArray* self, uint32_t flags)
{
    self->vtable = &NiTLargeArray_vftable;
    NiTNewInterface_NiPointer_NiObject_Deallocate(self->m_pBase);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTLargeArray_scalar_deleting_dtor_NiPointer

// @f4 0x141bbd860
namespace ns_NiTLargeArray_scalar_deleting_dtor_BSFixedString {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_vftable;

struct NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString {
    void* vtable;
    void* m_pBase;
};

void NiTNewInterface_BSFixedString_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTLargeArray_scalar_deleting_dtor_BSFixedString(NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString* self, uint32_t flags)
{
    self->vtable = &NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_vftable;
    NiTNewInterface_BSFixedString_Deallocate(self->m_pBase);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTLargeArray_scalar_deleting_dtor_BSFixedString

// @f4 0x141bbd8d0
namespace ns_NiTLargeObjectArray_NiPointer_NiObject_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTLargeArray_vftable;

struct NiTLargeObjectArray_NiPointer_NiObject {
    void* vtable;
    void* m_pBase;
};

void NiTNewInterface_NiPointer_NiObject_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTLargeObjectArray_NiPointer_NiObject_scalar_deleting_dtor(NiTLargeObjectArray_NiPointer_NiObject* self, uint32_t flags)
{
    self->vtable = &NiTLargeArray_vftable;
    NiTNewInterface_NiPointer_NiObject_Deallocate(self->m_pBase);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTLargeObjectArray_NiPointer_NiObject_scalar_deleting_dtor

// @f4 0x141bbd940
namespace ns_NiTLargeObjectArray_BSFixedString_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_vftable;

struct NiTLargeObjectArray_BSFixedString {
    void* vtable;
    void* m_pBase;
};

void NiTNewInterface_BSFixedString_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTLargeObjectArray_BSFixedString_scalar_deleting_dtor(NiTLargeObjectArray_BSFixedString* self, uint32_t flags)
{
    self->vtable = &NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_vftable;
    NiTNewInterface_BSFixedString_Deallocate(self->m_pBase);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTLargeObjectArray_BSFixedString_scalar_deleting_dtor

// @f4 0x141bbd9b0
namespace ns_NiTLargePrimitiveArray_unsigned_int_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable;

struct NiTLargePrimitiveArray_unsigned_int {
    void* vtable;
    void* m_pBase;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTLargePrimitiveArray_unsigned_int_scalar_deleting_dtor(NiTLargePrimitiveArray_unsigned_int* self, uint32_t flags)
{
    self->vtable = &NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_vftable;
    NiFree_NiMemoryDefines(self->m_pBase);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTLargePrimitiveArray_unsigned_int_scalar_deleting_dtor

// @f4 0x141bbda20
namespace ns_NiTMapBase_scalar_deleting_dtor_ushort {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern void* NiTMapBase_vftable_ushort[]; // ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBDG@@6B@

void NiFree_NiMemoryDefines(void* block) throw(); // NiFree

// src: RTTI (NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, unsigned short>)
struct NiTMapBase
{
    NiTMapBase* NiTMapBase_scalar_deleting_dtor_ushort(uint32_t flags);
    void                  NiTMapBase_RemoveAll_ushort() throw(); // RemoveAll

    void**   vtable;    // 0x00
    uint32_t m_uiHashSize;  // 0x08
    void**   m_ppkHashTable; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: empties the map, frees the table and the block when asked.
NiTMapBase* NiTMapBase::NiTMapBase_scalar_deleting_dtor_ushort(uint32_t flags)
{
    vtable = NiTMapBase_vftable_ushort;
    NiTMapBase_RemoveAll_ushort();
    NiFree_NiMemoryDefines(m_ppkHashTable);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_ushort

// @f4 0x141bbda90
namespace ns_NiTMapBase_scalar_deleting_dtor_char_NiObject {
struct NiTMapBase;

struct NiTMapBase
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m_ppkHashTable; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTMapBase_vftable_char_NiObject[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*);
void* NiTMapBase_RemoveAll_char_NiObject(NiTMapBase*, int);

void* NiTMapBase_scalar_deleting_dtor_char_NiObject(NiTMapBase* apArg1, int apArg2)
{
    apArg1->m0 = NiTMapBase_vftable_char_NiObject;
    NiTMapBase_RemoveAll_char_NiObject(apArg1, apArg2);
    NiFree_NiMemoryDefines(apArg1->m_ppkHashTable);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_char_NiObject

// @f4 0x141bbdb00
namespace ns_NiTMapBase_scalar_deleting_dtor_NiTPointerAllocator_NiObject {
struct NiTMapBase;

struct NiTMapBase
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m_ppkHashTable; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTMapBase_vftable_NiObject_uint[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*);
void* NiTMapBase_RemoveAll_NiObject_uint(NiTMapBase*, int);

void* NiTMapBase_scalar_deleting_dtor_NiTPointerAllocator_NiObject(NiTMapBase* apArg1, int apArg2)
{
    apArg1->m0 = NiTMapBase_vftable_NiObject_uint;
    NiTMapBase_RemoveAll_NiObject_uint(apArg1, apArg2);
    NiFree_NiMemoryDefines(apArg1->m_ppkHashTable);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_NiTPointerAllocator_NiObject

// @f4 0x141bbdb70
namespace ns_NiTPointerMap_char_unsigned_short_scalar_deleting_dtor {
struct NiTPointerMap_char_ptr_unsigned_short;

struct NiTPointerMap_char_ptr_unsigned_short
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m_ppkHashTable; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTMapBase_vftable_ushort[];
extern unsigned char NiTPointerMap_char_unsigned_short_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*);
void* NiTMapBase_RemoveAll_ushort(void*);

void* NiTPointerMap_char_unsigned_short_scalar_deleting_dtor(NiTPointerMap_char_ptr_unsigned_short* apArg1, int apArg2)
{
    apArg1->m0 = NiTPointerMap_char_unsigned_short_vftable;
    NiTMapBase_RemoveAll_ushort(apArg1);
    apArg1->m0 = NiTMapBase_vftable_ushort;
    NiTMapBase_RemoveAll_ushort(apArg1);
    NiFree_NiMemoryDefines(apArg1->m_ppkHashTable);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiTPointerMap_char_unsigned_short_scalar_deleting_dtor

// @f4 0x141bbdbf0
namespace ns_NiTPointerMap_char_NiObject_cdecl_void_scalar_deleting_dtor {
struct NiTPointerMap_char_ptr_NiObject_void;

struct NiTPointerMap_char_ptr_NiObject_void
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m_ppkHashTable; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTMapBase_vftable_char_NiObject[];
extern unsigned char NiTPointerMap_char_NiObject_cdecl_void_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*);
void* NiTMapBase_RemoveAll_char_NiObject(void*);

void* NiTPointerMap_char_NiObject_cdecl_void_scalar_deleting_dtor(NiTPointerMap_char_ptr_NiObject_void* apArg1, int apArg2)
{
    apArg1->m0 = NiTPointerMap_char_NiObject_cdecl_void_vftable;
    NiTMapBase_RemoveAll_char_NiObject(apArg1);
    apArg1->m0 = NiTMapBase_vftable_char_NiObject;
    NiTMapBase_RemoveAll_char_NiObject(apArg1);
    NiFree_NiMemoryDefines(apArg1->m_ppkHashTable);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiTPointerMap_char_NiObject_cdecl_void_scalar_deleting_dtor

// @f4 0x141bbdc70
namespace ns_NiTPointerMap_NiObject_unsigned_int_scalar_deleting_dtor {
// src: RTTI (??_7?$NiTPointerMap@PEBVNiObject@@I@@6B@) — deleting destructor of
// the NiTPointerMap<const NiObject*,unsigned int> template instance.

extern "C" char NiTPointerMap_NiObject_unsigned_int_vftable[];  // ??_7?$NiTPointerMap@PEBVNiObject@@I@@6B@
extern "C" char NiTMapBase_vftable_NiObject_uint[];  // ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@

extern "C" void NiTMapBase_RemoveAll_NiObject_uint(void* self);
extern "C" void MemoryManager_UpdateInitState(void* manager, int32_t* mode);
void NiFree(void* block);

extern "C" char MemoryManager_Instance_cbuffer[];   // the global memory manager
extern "C" int32_t MemoryManager_Instance_uiinitFence;  // memory mode

struct NiTMap
{
    void* m_pVtable;      // 0x00
    uint32_t m_uBuckets;  // 0x08
    uint32_t m_uPad0c;    // 0x0c
    void* m_pData;        // 0x10
};

void* NiTPointerMap_NiObject_unsigned_int_scalar_deleting_dtor(NiTMap* self, unsigned int flags)
{
    *(char**)self = NiTPointerMap_NiObject_unsigned_int_vftable;
    NiTMapBase_RemoveAll_NiObject_uint(self);
    *(char**)self = NiTMapBase_vftable_NiObject_uint;
    NiTMapBase_RemoveAll_NiObject_uint(self);
    NiFree(self->m_pData);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(self, false);
    }
    return self;
}
}   // namespace ns_NiTPointerMap_NiObject_unsigned_int_scalar_deleting_dtor

// @f4 0x141bbdcf0
namespace ns_NiTPrimitiveArray_void_cdecl_NiStream_NiObject_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_NiStream;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_NiMemoryDefines(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTPrimitiveArray_void_cdecl_NiStream_NiObject_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_NiStream;
    NiFree_NiMemoryDefines(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTPrimitiveArray_void_cdecl_NiStream_NiObject_scalar_deleting_dtor

// @f4 0x141bbdd60
namespace ns_NiTStringPointerMap_unsigned_short_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

template <class T> class NiTStringPointerMap;

void NiTStringTemplateMap_dtor_ushort(NiTStringPointerMap<unsigned short>* object);  // NiTStringPointerMap<unsigned short>'s destructor

// src: RTTI (slot 0 of NiTStringPointerMap<unsigned short>'s vtable, .?AV?$NiTStringPointerMap@G@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTStringPointerMap<unsigned short>* object, unsigned int flags)
{
    NiTStringTemplateMap_dtor_ushort(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiTStringPointerMap_unsigned_short_scalar_deleting_dtor

// @f4 0x141bbddc0
namespace ns_NiTStringPointerMap_NiObject_cdecl_void_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiObject;

template <class T> class NiTStringPointerMap;

void NiTStringTemplateMap_dtor_NiObject(NiTStringPointerMap<NiObject* (*)()>* object);  // NiTStringPointerMap<NiObject* (*)()>'s destructor

// src: RTTI (slot 0 of NiTStringPointerMap<NiObject* (*)()>'s vtable, .?AV?$NiTStringPointerMap@P6APEAVNiObject@@XZ@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTStringPointerMap<NiObject* (*)()>* object, unsigned int flags)
{
    NiTStringTemplateMap_dtor_NiObject(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiTStringPointerMap_NiObject_cdecl_void_scalar_deleting_dtor

// @f4 0x141bbde20
namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_ushort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

template <class T0, class T1> class NiTPointerMap;

template <class T0, class T1> class NiTStringTemplateMap;

void NiTStringTemplateMap_dtor_ushort(NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>* object);  // NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>'s destructor

// src: RTTI (slot 0 of NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>'s vtable, .?AV?$NiTStringTemplateMap@V?$NiTPointerMap@PEBDG@@G@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>* object, unsigned int flags)
{
    NiTStringTemplateMap_dtor_ushort(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_ushort

// @f4 0x141bbde80
namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_NiObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiObject;

template <class T0, class T1> class NiTPointerMap;

template <class T0, class T1> class NiTStringTemplateMap;

void NiTStringTemplateMap_dtor_NiObject(NiTStringTemplateMap<NiTPointerMap<const char*, NiObject* (*)()>, NiObject* (*)()>* object);  // NiTStringTemplateMap<NiTPointerMap<const char*, NiObject* (*)()>, NiObject* (*)()>'s destructor

// src: RTTI (slot 0 of NiTStringTemplateMap<NiTPointerMap<const char*, NiObject* (*)()>, NiObject* (*)()>'s vtable, .?AV?$NiTStringTemplateMap@V?$NiTPointerMap@PEBDP6APEAVNiObject@@XZ@@P6APEAVNiObject@@XZ@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTStringTemplateMap<NiTPointerMap<const char*, NiObject* (*)()>, NiObject* (*)()>* object, unsigned int flags)
{
    NiTStringTemplateMap_dtor_NiObject(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_NiObject

// @f4 0x141bbdee0
namespace ns_NiStream_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiStream;

void NiStream_dtor(NiStream* object);  // NiStream's destructor

// src: RTTI (slot 0 of NiStream's vtable, .?AVNiStream@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiStream* object, unsigned int flags)
{
    NiStream_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiStream_scalar_deleting_dtor

// @f4 0x141bbdf50  bscore/BSTArray.inl:602
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Add_NiStream {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t capacity, uint32_t elemSize);

struct Functor {
    void* vftable;
    void* allocator;
};

struct BSTArray_NiObjectGroup_ptr_BSTSmallArrayHeapAllocator_32 {
    uint32_t m_o0;
    uint32_t m_o4;
    union {
        uint64_t* m_o8;
        uint64_t m_inline[4];
    };
    uint32_t m_o28;
};

uint32_t BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Add_NiStream(BSTArray_NiObjectGroup_ptr_BSTSmallArrayHeapAllocator_32* self, const uint64_t* amValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
    functor.allocator = self;
    uint32_t iindex = BSTArrayBase_AddUninitialized(&self->m_o28, &functor, self->m_o0 & 0x7FFFFFFF, 8);
    uint64_t* data = (self->m_o0 & 0x80000000) ? self->m_inline : self->m_o8;
    uint64_t* elem = &data[iindex];
    if (elem) {
        *elem = *amValue;
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Add_NiStream

// @f4 0x141bbdfc0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Add_NiStream_2 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to four pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Add_NiStream_2(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t iindex = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (iindex != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + iindex) void*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Add_NiStream_2

// @f4 0x141bbe040  gamebryo/corelibs/nimain/NiTLargeArray.inl:197
namespace ns_NiTLargeArray_NiPointer_NiObject_NiTNewInterface_NiPointer_NiObject_Add {
struct NiTLargeArray;

struct NiTLargeArray
{
	char pad00[0x10];
	unsigned int m_uiMaxSize;
	unsigned int m_uiSize;
	char pad18[0x4];
	unsigned int m_uiGrowBy;
};

void NiTLargeArray_SetSize(NiTLargeArray*, unsigned int);
void NiTLargeArray_SetAt(NiTLargeArray*, unsigned int, unsigned __int64);

unsigned int NiTLargeArray_NiPointer_NiObject_NiTNewInterface_NiPointer_NiObject_Add(NiTLargeArray* apThis, unsigned __int64 element)
{
	unsigned int u142 = apThis->m_uiSize;
	if (u142 >= apThis->m_uiMaxSize)
	{
	NiTLargeArray_SetSize(apThis, apThis->m_uiGrowBy + u142);
	}
	NiTLargeArray_SetAt(apThis, u142, element);
	return u142;
}
}   // namespace ns_NiTLargeArray_NiPointer_NiObject_NiTNewInterface_NiPointer_NiObject_Add

// @f4 0x141bbe090  gamebryo/corelibs/nimain/NiTArray.inl:209
namespace ns_NiTArray_AddFirstEmpty_NiStream {
// NiTArray_AddFirstEmpty_NiStream: puts a non-null element into the first empty slot of a Gamebryo array and returns its index (or
// 0xFFFFFFFF for a null element). With no empty slot below the used end, it is stored at the end, after the block
// grows by the growth size when it is full; the count of non-null elements follows every store. The array is a
// private stand-in with CommonLibF4's names (NiTArray.h) until include/ has it.

// src: CommonLibF4 NiTArray.h
class NiTArray
{
public:
    virtual ~NiTArray();

    uint32_t NiTArray_AddFirstEmpty_NiStream(void* const& element);
    void NiTArray_SetSize_NiStream(uint32_t capacity);   // gives the block a new capacity

    void Store(uint32_t index, void* const& element)
    {
        if (index >= _freeIdx)
        {
            _freeIdx = static_cast<uint16_t>(index + 1);
            if (element)
                ++_size;
        }
        else if (element)
        {
            if (!_data[index])
                ++_size;
        }
        else if (_data[index])
        {
            --_size;
        }
        _data[index] = element;
    }

    uint32_t StoreGrowing(uint32_t index, void* const& element)
    {
        if (index >= _capacity)
            NiTArray_SetSize_NiStream(index + _growthSize);
        Store(index, element);
        return index;
    }

    void** _data;
    uint16_t _capacity;
    uint16_t _freeIdx;
    uint16_t _size;
    uint16_t _growthSize;
};

uint32_t NiTArray::NiTArray_AddFirstEmpty_NiStream(void* const& element)
{
    if (!element)
        return 0xFFFFFFFF;
    for (uint16_t i = 0; i < _freeIdx; ++i)
    {
        if (!_data[i])
        {
            _data[i] = element;
            ++_size;
            return i;
        }
    }
    return StoreGrowing(_freeIdx, element);
}
}   // namespace ns_NiTArray_AddFirstEmpty_NiStream

// @f4 0x141bbe180  gamebryo/corelibs/nimain/NiTLargeArray.inl:203
namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty {
// NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty: NiTArray<BSFixedString>::AddFirstEmpty: an empty string is rejected (-1);
// otherwise the string goes into the first empty slot, or is appended (growing by the grow-by
// amount when full). Returns the slot index.

struct BSFixedString
{
    ~BSFixedString() throw() { BSFixedString_dtor(); }

    BSFixedString* BSFixedString_ctor_char(const char* a_text) throw();
    void BSFixedString_dtor() throw();
    void BSFixedString_operator_assign(const BSFixedString& a_other) throw();

    void* pData;
};

inline bool IsEmptyName(const BSFixedString& a_name)
{
    BSFixedString empty;
    return a_name.pData == empty.BSFixedString_ctor_char(0)->pData;
}

class NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString
{
public:
    virtual void Unk_00();

    unsigned int NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty(const BSFixedString& a_name);
    void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetSize(unsigned int a_size) throw();
    void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt(unsigned int a_index, const BSFixedString& a_name) throw();

    BSFixedString* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

unsigned int NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString::NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty(const BSFixedString& a_name)
{
    if (IsEmptyName(a_name)) {
        return 0xffffffff;
    }
    unsigned int i;
    for (i = 0; i < m_uiSize; ++i) {
        bool isEmpty;
        {
            BSFixedString empty;
            BSFixedString* emptyName = empty.BSFixedString_ctor_char(0);
            isEmpty = m_pBase[i].pData == emptyName->pData;
        }
        if (isEmpty) {
            m_pBase[i].BSFixedString_operator_assign(a_name);
            ++m_uiESize;
            return i;
        }
    }
    i = m_uiSize;
    if (i >= m_uiMaxSize) {
        NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetSize(m_uiGrowBy + i);
    }
    NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt(i, a_name);
    return i;
}
}   // namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_AddFirstEmpty

// @f4 0x141bbe260  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_AddUninitialized {
// The same machine code as BSTArray<NiPointer<NiAVObject>,BSTSmallArrayHeapAllocator<32>>::AddUninitialized(void) (0x1401eccb0); the declarations below are named after that copy's types.

struct NiPointerNiAVObject;  // NiPointer<NiAVObject>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<NiPointer<NiAVObject>, BSTSmallArrayHeapAllocator<32>>
struct NiPointerNiAVObjectArraySmall32 : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
    uint32_t BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArraySmall32::BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_AddUninitialized

// @f4 0x141bbe350  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Clear {
struct BSTArray_NiObjectGroup_ptr_BSTSmallArrayHeapAllocator_32
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x18];
    uint32_t iSize;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTArray_NiObjectGroup_ptr_BSTSmallArrayHeapAllocator_32* object);

void BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Clear(BSTArray_NiObjectGroup_ptr_BSTSmallArrayHeapAllocator_32* object, bool abFreeMemory)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (abFreeMemory)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        }
        object->iSize = 0;
    }
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_Clear

// @f4 0x141bbe390  gamebryo/corelibs/nimain/nitmapbase.inl:197
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue_ushort()
{
}

// @f4 0x141bbe3a0  gamebryo/corelibs/nimain/nitmapbase.inl:197
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue_char_NiObject()
{
}

// @f4 0x141bbe3b0  gamebryo/corelibs/nimain/nitmapbase.inl:197
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue_NiObject_uint()
{
}

// @f4 0x141bbe3c0  gamebryo/corelibs/nimain/nitstringmap.inl:106
namespace ns_NiTStringTemplateMap_ClearValue_ushort {
struct NiTStringTemplateMap
{
    uint8_t unknown000[0x20];
    uint8_t m_bCopy;
};

struct NiTMapItem_char_ptr_unsigned_short
{
    uint8_t unknown000[8];
    void* m_key;
};

void NiFree(void* pointer);

void NiTStringTemplateMap_ClearValue_ushort(NiTStringTemplateMap* object, NiTMapItem_char_ptr_unsigned_short* pkItem)
{
    if (object->m_bCopy != 0)
        NiFree(pkItem->m_key);
}
}   // namespace ns_NiTStringTemplateMap_ClearValue_ushort

// @f4 0x141bbe3e0  gamebryo/corelibs/nimain/nitstringmap.inl:106
namespace ns_NiTStringTemplateMap_ClearValue_NiObject {
// NiStream keeps a registry that maps every NiObject class name to the factory that
// constructs instances of it. The map is a NiTStringTemplateMap: a string-keyed hash map
// that owns its keys, so ClearValue (vtable slot 4) releases an entry's key string.
// src: PDB 1.10.155 (NiStream.obj)

// The registered factory: creates one NiObject instance.  // src: reasoned
typedef NiObject* (*NiObjectCreator)();


template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

// The string-keyed hash map.  // src: PDB 1.10.155 (member and slot names)
template <class Allocator, class Key, class Value>
class NiTMapBase
{
public:
    // Carries the live-item count next to the allocator state.  // src: PDB 1.10.155
    struct AntiBloatAllocator : Allocator
    {
        unsigned int m_uiCount;
    };

    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(Key key) const;
    virtual bool IsKeysEqual(Key key1, Key key2) const;
    virtual void SetValue(NiTMapItem<Key, Value>* pkItem, Key key, Value val);
    virtual void ClearValue(NiTMapItem<Key, Value>* pkItem);
    virtual NiTMapItem<Key, Value>* NewItem();
    virtual void DeleteItem(NiTMapItem<Key, Value>* pkItem);

    unsigned int m_uiHashSize;
    NiTMapItem<Key, Value>** m_ppkHashTable;
    AntiBloatAllocator m_kAllocator;
};

template <class Key, class Value>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, Key, Value>
{
};

template <class Map, class Value>
class NiTStringTemplateMap : public Map
{
public:
    // Slot 4 of the vtable: ClearValue. The map owns its key copies, so releasing an
    // entry frees the key string.  // src: PDB 1.10.155
    void NiTStringTemplateMap_ClearValue_NiObject(NiTMapItem<const char*, Value>* pkItem);
    bool m_bCopy;
};

// Releases a block back to the NetImmerse allocator.  // src: PDB 1.10.155 (_NiFree)
void NiFree_NiMemoryDefines(void* pMem);

void NiTStringTemplateMap<NiTPointerMap<const char*, NiObjectCreator>, NiObjectCreator>::NiTStringTemplateMap_ClearValue_NiObject(
    NiTMapItem<const char*, NiObjectCreator>* pkItem)
{
    if (m_bCopy)
        NiFree_NiMemoryDefines((void*)pkItem->m_key);
}
}   // namespace ns_NiTStringTemplateMap_ClearValue_NiObject

// @f4 0x141bbe400  gamebryo/corelibs/nimain/NiTCollection.h:33
namespace ns_NiTMallocInterface_void_cdecl_NiStream_NiObject_Deallocate {
void NiFree_NiMemoryDefines();

void NiTMallocInterface_void_cdecl_NiStream_NiObject_Deallocate(void)
{
    NiFree_NiMemoryDefines();
    return;
}
}   // namespace ns_NiTMallocInterface_void_cdecl_NiStream_NiObject_Deallocate

// @f4 0x141bbe410  gamebryo/corelibs/nimain/NiTCollection.h:42
namespace ns_NiTNewInterface_BSFixedString_Deallocate {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

inline void Free_141bbe410(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

void NiTNewInterface_BSFixedString_Deallocate(BSFixedString_dtor_* pArray)
{
    if (pArray)
    {
        int* block = (int*)pArray - 2;
        int i = *block;
        BSFixedString_dtor_* p = pArray + i;
        for (--i; i >= 0; --i)
        {
            --p;
            p->~BSFixedString_dtor_();
        }
        Free_141bbe410(block);
    }
}
}   // namespace ns_NiTNewInterface_BSFixedString_Deallocate

// @f4 0x141bbe4a0  gamebryo/corelibs/nimain/nitpointermap.inl:34
namespace ns_NiTPointerMap_char_unsigned_short_DeleteItem {
struct NiTMapItem_char_ptr_unsigned_short;

struct NiTMapItem_char_ptr_unsigned_short
{
	char pad00[0x10];
	unsigned short m_val;
};

void BSPointerAllocator_Deallocate(unsigned __int64);

void NiTPointerMap_char_unsigned_short_DeleteItem(unsigned __int64 auiArg0, NiTMapItem_char_ptr_unsigned_short* pkItem)
{
	pkItem->m_val = 0;
	BSPointerAllocator_Deallocate(auiArg0 + 0x18);
}
}   // namespace ns_NiTPointerMap_char_unsigned_short_DeleteItem

// @f4 0x141bbe4b0  gamebryo/corelibs/nimain/nitpointermap.inl:34
namespace ns_NiTPointerMap_char_NiObject_cdecl_void_DeleteItem {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 m_val;
};

void BSPointerAllocator_Deallocate(unsigned __int64);

void NiTPointerMap_char_NiObject_cdecl_void_DeleteItem(unsigned __int64 auiArg0, Arg1* pkItem)
{
	pkItem->m_val = 0;
	BSPointerAllocator_Deallocate(auiArg0 + 0x18);
}
}   // namespace ns_NiTPointerMap_char_NiObject_cdecl_void_DeleteItem

// @f4 0x141bbe4d0  gamebryo/corelibs/nimain/nitpointermap.inl:34
namespace ns_NiTPointerMap_NiObject_unsigned_int_DeleteItem {
struct NiTMapItem_NiObject_ptr_unsigned_int;

struct NiTMapItem_NiObject_ptr_unsigned_int
{
	char pad00[0x10];
	unsigned int m_val;
};

void BSPointerAllocator_Deallocate(unsigned __int64);

void NiTPointerMap_NiObject_unsigned_int_DeleteItem(unsigned __int64 auiArg0, NiTMapItem_NiObject_ptr_unsigned_int* pkItem)
{
	pkItem->m_val = 0;
	BSPointerAllocator_Deallocate(auiArg0 + 0x18);
}
}   // namespace ns_NiTPointerMap_NiObject_unsigned_int_DeleteItem

// @f4 0x141bbe4e0  bscore/BSTArray.inl:1452
// Empty stub.
void BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_DestructItems()
{
}

// @f4 0x141bbe4f0  gamebryo/corelibs/nimain/NiTLargeArray.inl:63
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int m_uiMaxSize;
};
int NiTLargeArray_GetAllocatedSize(const UnknownRecord* record)
{
    return record->m_uiMaxSize;
}

// @f4 0x141bbe500  bscore/BSTArray.inl:481
// Reasoned: element i of the 32-bit array at 0x08.
struct BSTArray_unsigned_int_BSScrapArrayAllocator_GetAt_Array
{
    uint32_t* BSTArray_unsigned_int_BSScrapArrayAllocator_GetAt(uint32_t index);

    uint64_t  pScrapHeap;
    uint32_t* pBuffer; // 0x08
};

uint32_t* BSTArray_unsigned_int_BSScrapArrayAllocator_GetAt_Array::BSTArray_unsigned_int_BSScrapArrayAllocator_GetAt(uint32_t index)
{
    return &pBuffer[index];
}

// @f4 0x141bbe510  gamebryo/corelibs/nimain/NiTArray.inl:144
void** NiTArray_GetAt(void** apThis, unsigned int uiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + uiIndex;
}

// @f4 0x141bbe520  gamebryo/corelibs/nimain/NiTLargeArray.inl:140
// Reasoned: element i of the 32-bit array at 0x08.
struct NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_GetAt_Array
{
    uint32_t* NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_GetAt(uint32_t uiIndex);

    uint64_t  unk00;
    uint32_t* data; // 0x08
};

uint32_t* NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_GetAt_Array::NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_GetAt(uint32_t uiIndex)
{
    return &data[uiIndex];
}

// @f4 0x141bbe530  gamebryo/corelibs/nimain/NiTLargeArray.inl:140
void** NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_GetAt(void** apThis, unsigned int uiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + uiIndex;
}

// @f4 0x141bbe540  gamebryo/corelibs/nimain/nitmapbase.inl:148
struct Cls_141bbe540 {
    void** vtable;
    uint8_t unk08[8];
    void** m_ppkHashTable;
};

struct Node_141bbe540 {
    Node_141bbe540* m_pkNext;
    void* m_key;
    uint16_t m_val;
};

extern "C" bool NiTMapBase_NiTPointerAllocator_unsigned_int64_char_unsigned_short_GetAt(Cls_141bbe540* self, void* key, uint16_t* val)
{
    uint32_t uiIndex = reinterpret_cast<uint32_t(*)(Cls_141bbe540*)>(self->vtable[1])(self);
    Node_141bbe540* pkItem = static_cast<Node_141bbe540*>(self->m_ppkHashTable[uiIndex]);
    if (pkItem != nullptr) {
        do {
            bool match = reinterpret_cast<bool(*)(Cls_141bbe540*, void*, void*)>(self->vtable[2])(self, key, pkItem->m_key);
            if (match) {
                *val = pkItem->m_val;
                return true;
            }
            pkItem = pkItem->m_pkNext;
        } while (pkItem != nullptr);
    }
    return false;
}

// @f4 0x141bbe5c0  gamebryo/corelibs/nimain/nitmapbase.inl:148
namespace ns_NiTMapBase_GetAt_char_NiObject {
// Gamebryo NiTMapBase (src: Gamebryo SDK virtual order and layout).
template <class TKEY, class TVAL>
class NiTMapBase
{
public:
    struct NiTMapItem
    {
        NiTMapItem* m_pkNext;   // 0x00
        TKEY m_key;             // 0x08
        TVAL m_val;             // 0x10
    };

    virtual ~NiTMapBase();
    virtual uint32_t KeyToHashIndex(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    bool GetAt(TKEY key, TVAL& val) const;

    uint32_t m_uiHashSize;          // 0x08
    NiTMapItem** m_ppkHashTable;    // 0x10
};

// Key and value types are assumed (both pointer-sized here).
class NiObject;

template <>
bool NiTMapBase<const char*, NiObject*>::GetAt(const char* key, NiObject*& val) const
{
    uint32_t uiIndex = KeyToHashIndex(key);
    NiTMapItem* pkItem = m_ppkHashTable[uiIndex];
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
}   // namespace ns_NiTMapBase_GetAt_char_NiObject

// @f4 0x141bbe640  gamebryo/corelibs/nimain/nitmapbase.inl:148
// One node in a hash bucket's chain.  src: reasoned name
struct HashNode
{
    HashNode* m_pkNext;    // 0x00
    const void* m_key;   // 0x08
    uint32_t m_val;    // 0x10
};

// A chained hash table whose hash and key comparison are virtual.  src: reasoned name
struct HashTable
{
    virtual void Unknown00() = 0;
    virtual uint32_t GetBucket(const void* key) = 0;
    virtual bool CompareKeys(const void* lhs, const void* rhs) = 0;

    unsigned char unknown08[8];  // 0x08
    HashNode** m_ppkHashTable;          // 0x10
};

// Looks up a key and copies its value to the output, returning whether it was found.
// src: reasoned name
bool NiTMapBase_GetAt_NiObject(HashTable* self, const void* key, uint32_t* val)
{
    uint32_t uiIndex = self->GetBucket(key);
    HashNode* pkItem = self->m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (self->CompareKeys(key, pkItem->m_key))
        {
            *val = pkItem->m_val;
            return true;
        }
        pkItem = pkItem->m_pkNext;
    }
    return false;
}

// @f4 0x141bbe720  gamebryo/corelibs/nimain/nitmapbase.inl:214
namespace ns_NiTMapBase_GetNext_ushort {
template <class T>
class NiTPointerAllocator
{
};


template <class TAllocator, class TKey, class TVal>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int HashFunction(TKey key) const;

    void GetNext(void*& pos, TKey& key, TVal& val) const;

    unsigned int m_uiHashSize;
    NiTMapItem<TKey, TVal>** m_ppkHashTable;
};

// src: PC_PDB_2019 0x141bbe720
template <>
void NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, unsigned short>::GetNext(
    void*& pos, const char*& key, unsigned short& val) const
{
    NiTMapItem<const char*, unsigned short>* pkItem =
        static_cast<NiTMapItem<const char*, unsigned short>*>(pos);

    key = pkItem->m_key;
    val = pkItem->m_val;

    if (pkItem->m_pkNext)
    {
        pos = pkItem->m_pkNext;
        return;
    }

    unsigned int i = HashFunction(pkItem->m_key);
    for (++i; i < m_uiHashSize; ++i)
    {
        pkItem = m_ppkHashTable[i];
        if (pkItem)
        {
            pos = pkItem;
            return;
        }
    }

    pos = nullptr;
}
}   // namespace ns_NiTMapBase_GetNext_ushort

// @f4 0x141bbe850  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_InitialReserve {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTSmallArray of pointers: the allocator, then the element count.
struct ScrapPointerArray141bbe850 {
    BSTSmallArrayHeapAllocator<0x20> allocator;  // 00
    BSTArrayBase base;                // 28

    bool BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray141bbe850::BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_InitialReserve

// @f4 0x141bbe890  gamebryo/corelibs/nimain/nitmapbase.inl:181
bool NiTMapBase_IsKeysEqual_ushort(const void* context, const void* key1, const void* key2)
{
    return key1 == key2;
}

// @f4 0x141bbe8a0  gamebryo/corelibs/nimain/nitmapbase.inl:181
bool NiTMapBase_IsKeysEqual_char_NiObject(const void* context, const void* key1, const void* key2)
{
    return key1 == key2;
}

// @f4 0x141bbe8b0  gamebryo/corelibs/nimain/nitmapbase.inl:181
bool NiTMapBase_IsKeysEqual_NiObject_uint(const void* context, const void* key1, const void* key2)
{
    return key1 == key2;
}

// @f4 0x141bbe8c0  gamebryo/corelibs/nimain/nitstringmap.inl:79
bool NiTStringTemplateMap_IsKeysEqual_ushort(void*, const char* pcKey1, const char* pcKey2)
{
    return _stricmp(pcKey1, pcKey2) == 0;
}

// @f4 0x141bbe8e0  gamebryo/corelibs/nimain/nitstringmap.inl:79
bool NiTStringTemplateMap_IsKeysEqual_NiObject(void*, const char* pcKey1, const char* pcKey2)
{
    return _stricmp(pcKey1, pcKey2) == 0;
}

// @f4 0x141bbe900  gamebryo/corelibs/nimain/nitmapbase.inl:171
unsigned int NiTMapBase_KeyToHashIndex_ushort(char* apThis, unsigned __int64 key)
{
	return static_cast<unsigned int>(key % *reinterpret_cast<unsigned int*>(apThis + 8));
}

// @f4 0x141bbe910  gamebryo/corelibs/nimain/nitmapbase.inl:171
unsigned int NiTMapBase_KeyToHashIndex_char_NiObject(char* apThis, unsigned __int64 key)
{
	return static_cast<unsigned int>(key % *reinterpret_cast<unsigned int*>(apThis + 8));
}

// @f4 0x141bbe920  gamebryo/corelibs/nimain/nitmapbase.inl:171
unsigned int NiTMapBase_KeyToHashIndex_NiObject_uint(char* apThis, unsigned __int64 key)
{
	return static_cast<unsigned int>(key % *reinterpret_cast<unsigned int*>(apThis + 8));
}

// @f4 0x141bbe930  gamebryo/corelibs/nimain/nitstringmap.inl:59
unsigned int NiTStringTemplateMap_KeyToHashIndex_ushort(unsigned int* divisor, const char* pKey)
{
    unsigned int hash = 0;
    while (*pKey != '\0')
    {
        hash = hash * 0x21 + (int)(signed char)*pKey;
        ++pKey;
    }

    return hash % divisor[2];
}

// @f4 0x141bbe960  gamebryo/corelibs/nimain/nitstringmap.inl:59
unsigned int NiTStringTemplateMap_KeyToHashIndex_NiObject(unsigned int* divisor, const char* pKey)
{
    unsigned int hash = 0;
    while (*pKey != '\0')
    {
        hash = hash * 0x21 + (int)(signed char)*pKey;
        ++pKey;
    }

    return hash % divisor[2];
}

// @f4 0x141bbe990  gamebryo/corelibs/nimain/nitpointermap.inl:27
namespace ns_NiTPointerMap_char_unsigned_short_NewItem {
struct NiTPointerMap_char_ptr_unsigned_short;

struct NiTPointerMap_char_ptr_unsigned_short
{
    uint8_t pad0[0x18];
    unsigned char m_kAllocator[0x4]; // +0x18
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerMap_char_unsigned_short_NewItem(NiTPointerMap_char_ptr_unsigned_short* apArg1)
{
    BSPointerAllocator_Allocate(apArg1->m_kAllocator);
}
}   // namespace ns_NiTPointerMap_char_unsigned_short_NewItem

// @f4 0x141bbe9a0  gamebryo/corelibs/nimain/nitpointermap.inl:27
namespace ns_NiTPointerMap_char_NiObject_cdecl_void_NewItem {
struct NiTPointerMap_char_ptr_NiObject_void;

struct NiTPointerMap_char_ptr_NiObject_void
{
    uint8_t pad0[0x18];
    unsigned char m_kAllocator[0x4]; // +0x18
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerMap_char_NiObject_cdecl_void_NewItem(NiTPointerMap_char_ptr_NiObject_void* apArg1)
{
    BSPointerAllocator_Allocate(apArg1->m_kAllocator);
}
}   // namespace ns_NiTPointerMap_char_NiObject_cdecl_void_NewItem

// @f4 0x141bbe9b0  gamebryo/corelibs/nimain/nitpointermap.inl:27
namespace ns_NiTPointerMap_NiObject_unsigned_int_NewItem {
struct NiTPointerMap_NiObject_ptr_unsigned_int;

struct NiTPointerMap_NiObject_ptr_unsigned_int
{
    uint8_t pad0[0x18];
    unsigned char m_kAllocator[0x4]; // +0x18
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerMap_NiObject_unsigned_int_NewItem(NiTPointerMap_NiObject_ptr_unsigned_int* apArg1)
{
    BSPointerAllocator_Allocate(apArg1->m_kAllocator);
}
}   // namespace ns_NiTPointerMap_NiObject_unsigned_int_NewItem

// @f4 0x141bbe9c0  gamebryo/corelibs/nimain/NiTexture.h:71
class ITextureDB;
extern ITextureDB* ITextureDB_pHandler;

void* ITextureDB_QInstance()
{
    return ITextureDB_pHandler;
}

// @f4 0x141bbe9d0  bssystem/BSTSmartPointer.h:547
class BSTSmartPointerAutoPtr_NiBinaryStream_Release_Object
{
public:
    virtual void DeleteThis(int32_t flags); // 0x00
};

// Reasoned: deletes the object, if any.
void BSTSmartPointerAutoPtr_NiBinaryStream_Release(BSTSmartPointerAutoPtr_NiBinaryStream_Release_Object* apPtr)
{
    if (apPtr)
        apPtr->DeleteThis(1);
}

// @f4 0x141bbe9f0  gamebryo/corelibs/nimain/NiTLargeArray.inl:290
struct Container
{
    uint8_t unknown000[0x8];
    uint32_t* m_pBase;
    uint8_t unknown010[0x4];
    uint32_t m_uiSize;
    uint32_t m_uiESize;
};

void NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_RemoveAll(Container* object)
{
    for (uint32_t i = 0; i < object->m_uiSize; ++i)
        object->m_pBase[i] = 0;
    object->m_uiSize = 0;
    object->m_uiESize = 0;
}

// @f4 0x141bbea20  gamebryo/corelibs/nimain/NiTLargeArray.inl:290
namespace ns_NiTLargeArray_RemoveAll {
struct NiRefObject {
    virtual void unk00();
    virtual void release();
    long m_uiRefCount;
};

struct NiTLargeArray {
    uint64_t unk00;
    NiRefObject** m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
};

void NiTLargeArray_RemoveAll(NiTLargeArray* container)
{
    for (uint32_t i = 0; i < container->m_uiSize; ++i) {
        NiRefObject* object = container->m_pBase[i];
        if (object != 0) {
            container->m_pBase[i] = 0;
            long count0 = _InterlockedDecrement(&object->m_uiRefCount);
            if (count0 == 0)
                object->release();
        }
    }
    container->m_uiSize = 0;
    container->m_uiESize = 0;
}
}   // namespace ns_NiTLargeArray_RemoveAll

// @f4 0x141bbeb10  gamebryo/corelibs/nimain/nitmapbase.inl:130
namespace ns_NiTMapBase_RemoveAll_ushort {
// NiTMapBase_RemoveAll_ushort: empties a Gamebryo hash map: unlinks every item of every bucket, letting the map clear its value
// (clear_value) and free it (free_value), and sets the count to 0. The map is a private stand-in after CommonLibF4
// NiTMapBase.h (layout and virtual slots) until include/ has it.

// src: CommonLibF4 NiTMapBase.h (NiTMapItem)
struct NiTMapItem
{
    NiTMapItem* m_pkNext;
    void* m_key;
    void* second;
};

// src: CommonLibF4 NiTMapBase.h
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    void NiTMapBase_RemoveAll_ushort();

protected:
    virtual uint32_t hash_function(void* key) const;
    virtual bool key_eq(void* left, void* right) const;
    virtual void assign_value(NiTMapItem* value, void* key, void* mapped);
    virtual void clear_value(NiTMapItem* value);
    virtual NiTMapItem* malloc_value() = 0;
    virtual void free_value(NiTMapItem* value) = 0;

    uint32_t m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    uint32_t m_kAllocator;
};

void NiTMapBase::NiTMapBase_RemoveAll_ushort()
{
    for (uint32_t i = 0; i < m_uiHashSize; ++i)
    {
        while (m_ppkHashTable[i])
        {
            NiTMapItem* pkSave = m_ppkHashTable[i];
            m_ppkHashTable[i] = pkSave->m_pkNext;
            clear_value(pkSave);
            free_value(pkSave);
        }
    }
    m_kAllocator = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_ushort

// @f4 0x141bbebc0  gamebryo/corelibs/nimain/nitmapbase.inl:130
namespace ns_NiTMapBase_RemoveAll_char_NiObject {
struct NiTMapItem_char_ptr_NiObject_void { NiTMapItem_char_ptr_NiObject_void* m_pkNext; };
// src: reasoned name; unlinks, destroys and frees every node in a bucket table.
void ClearResourceHashChains(void* table)
{
    char* state = static_cast<char*>(table);
    for (unsigned int i = 0; i < *reinterpret_cast<unsigned int*>(state + 8); ++i) {
        while ((*reinterpret_cast<NiTMapItem_char_ptr_NiObject_void***>(state + 0x10))[i]) {
            NiTMapItem_char_ptr_NiObject_void** buckets = *reinterpret_cast<NiTMapItem_char_ptr_NiObject_void***>(state + 0x10);
            NiTMapItem_char_ptr_NiObject_void* pkSave = buckets[i];
            buckets[i] = pkSave->m_pkNext;
            typedef void (*DisposeNode)(void*, NiTMapItem_char_ptr_NiObject_void*);
            void** vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[4])(table, pkSave);
            vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[6])(table, pkSave);
        }
    }
    *reinterpret_cast<unsigned int*>(state + 0x18) = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_char_NiObject

// @f4 0x141bbec70  gamebryo/corelibs/nimain/nitmapbase.inl:130
namespace ns_NiTMapBase_RemoveAll_NiObject_uint {
struct NiTMapItem_NiObject_ptr_unsigned_int { NiTMapItem_NiObject_ptr_unsigned_int* m_pkNext; };
// src: reasoned name; unlinks, destroys and frees every node in a bucket table.
void ClearResourceBucketChains(void* table)
{
    char* state = static_cast<char*>(table);
    for (unsigned int i = 0; i < *reinterpret_cast<unsigned int*>(state + 8); ++i) {
        while ((*reinterpret_cast<NiTMapItem_NiObject_ptr_unsigned_int***>(state + 0x10))[i]) {
            NiTMapItem_NiObject_ptr_unsigned_int** buckets = *reinterpret_cast<NiTMapItem_NiObject_ptr_unsigned_int***>(state + 0x10);
            NiTMapItem_NiObject_ptr_unsigned_int* pkSave = buckets[i];
            buckets[i] = pkSave->m_pkNext;
            typedef void (*DisposeNode)(void*, NiTMapItem_NiObject_ptr_unsigned_int*);
            void** vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[4])(table, pkSave);
            vtable = *static_cast<void***>(table);
            ((DisposeNode)vtable[6])(table, pkSave);
        }
    }
    *reinterpret_cast<unsigned int*>(state + 0x18) = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_NiObject_uint

// @f4 0x141bbed70  gamebryo/corelibs/nimain/NiTLargeArray.inl:226
inline uint32_t decref_18(int64_t * v1, int64_t * v3, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *, int64_t *))(*v3 + 8))(v3,v4);
    }
    return count;
}

uint8_t * NiTLargeArray_RemoveAt(uint8_t *self, uint8_t *a1,uint32_t a2)
{
    int64_t *v1;
    int64_t *v2;
    int64_t *v3;
    int64_t *v4;

    if (a2 >= *(uint32_t *)(self + 0x14)) {
        *(uint64_t *)a1 = 0;
        return a1;
    }
    v2 = *(int64_t **)((uint64_t)a2 * 8 + *(int64_t *)(self + 8));
    if (v2 != (int64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v2 + 1));
    }
    v4 = (int64_t *)(*(int64_t *)(self + 8) + (uint64_t)a2 * 8);
    v3 = (int64_t *)*v4;
    if (v3 != (int64_t *)0x0) {
        *v4 = 0;
        v1 = v3 + 1;
        decref_18(v1, v3, v4);
    }
    if (v2 != (int64_t *)0x0) {
        *(int *)(self + 0x18) = *(int *)(self + 0x18) + -1;
    }
    if (a2 == *(int *)(self + 0x14) - 1U) {
        *(uint32_t *)(self + 0x14) = *(int *)(self + 0x14) - 1U;
    }
    *(int64_t **)a1 = v2;
    if (v2 != (int64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(v2 + 1));
    }
    *(int64_t **)a1 = v2;
    if (v2 != (int64_t *)0x0) {
        v3 = v2 + 1;
        if (_InterlockedDecrement((long *)&*v3) == 0) {
            (*(void (**)(int64_t *))(*v2 + 8))(v2);
        }
    }
    return a1;
}

// @f4 0x141bbee30  gamebryo/corelibs/nimain/nitmapbase.inl:82
namespace ns_NiTMapBase_RemoveAt_char {

// src: Gamebryo NiTMapBase::RemoveAt (hash map with virtual key policy)
template <class TKEY, class TVAL>
class NiTMapBase
{
public:
	typedef NiTMapItem<TKEY, TVAL> Item;

	virtual ~NiTMapBase();
	virtual uint32_t KeyToHashIndex(TKEY a_key);                 // 08
	virtual bool IsKeysEqual(TKEY a_key1, TKEY a_key2);          // 10
	virtual void SetValue(Item* a_item, TKEY a_key, TVAL a_val);  // 18
	virtual void ClearValue(Item* a_item);                       // 20
	virtual Item* NewItem();                                     // 28
	virtual void DeleteItem(Item* a_item);                       // 30

	bool NiTMapBase_RemoveAt_char(TKEY a_key);

	uint32_t m_uiHashSize;     // 08
	Item**   m_ppkHashTable;   // 10
	uint32_t m_uiCount;        // 18
};

template <>
bool NiTMapBase<uint64_t, uint64_t>::NiTMapBase_RemoveAt_char(uint64_t key)
{
	uint32_t uiIndex = KeyToHashIndex(key);
	Item* pkItem = m_ppkHashTable[uiIndex];
	if (pkItem) {
		if (IsKeysEqual(key, pkItem->m_key)) {
			m_ppkHashTable[uiIndex] = pkItem->m_pkNext;
			ClearValue(pkItem);
			DeleteItem(pkItem);
			m_uiCount--;
			return true;
		} else {
			Item* prev = pkItem;
			Item* pkCurr = prev->m_pkNext;
			while (pkCurr) {
				if (IsKeysEqual(key, pkCurr->m_key)) {
					prev->m_pkNext = pkCurr->m_pkNext;
					ClearValue(pkCurr);
					DeleteItem(pkCurr);
					m_uiCount--;
					return true;
				}
				prev = pkCurr;
				pkCurr = pkCurr->m_pkNext;
			}
		}
	}
	return false;
}
}   // namespace ns_NiTMapBase_RemoveAt_char

// @f4 0x141bbef40  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_SetAllocSize {
struct NiObjectGroup;  // NiObjectGroup

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32>>
struct NiObjectGroupPtrArraySmall32 : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiObjectGroupPtrArraySmall32::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, sizeof(NiObjectGroup*));
}
}   // namespace ns_BSTArray_NiObjectGroup_BSTSmallArrayHeapAllocator_32_SetAllocSize

// @f4 0x141bbef80  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_SetAt_NiStream {
// Stores a pointer into a slot of a sparse pointer array, growing the used size and keeping the occupied count.

struct SlotArray
{
    void*           owner;
    void**          slots;
    unsigned short  capacity;
    unsigned short  size;
    unsigned short  occupied;
};

void NiTArray_SetAt_NiStream(SlotArray* array, unsigned int uiIndex, void** element)
{
    if (uiIndex >= array->size) {
        array->size = (unsigned short)(uiIndex + 1);
        if (*element) {
            ++array->occupied;
        }
    } else if (*element) {
        if (!array->slots[uiIndex]) {
            ++array->occupied;
        }
    } else if (array->slots[uiIndex]) {
        --array->occupied;
    }
    array->slots[uiIndex] = *element;
}
}   // namespace ns_NiTArray_SetAt_NiStream

// @f4 0x141bbeff0  gamebryo/corelibs/nimain/NiTLargeArray.inl:150
// Gamebryo NiTArray-style array with 32-bit sizes.
class IndexArray_141bbeff0
{
public:
    virtual ~IndexArray_141bbeff0();

    void NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt(uint32_t uiIndex, const uint32_t& element);

    uint32_t* base;     // 0x08
    uint32_t m_uiMaxSize;   // 0x10
    uint32_t size;      // 0x14
    uint32_t usedSize;  // 0x18
    uint32_t m_uiGrowBy;    // 0x1c
};

void IndexArray_141bbeff0::NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetAt(uint32_t uiIndex, const uint32_t& element)
{
        if (uiIndex >= size)
        {
            size = uiIndex + 1;
            if (element != 0)
                ++usedSize;
        }
        else if (element != 0)
        {
            if (base[uiIndex] == 0)
                ++usedSize;
        }
        else if (base[uiIndex] != 0)
        {
            --usedSize;
        }
        base[uiIndex] = element;
    }

// @f4 0x141bbf050  gamebryo/corelibs/nimain/NiTLargeArray.inl:150
// NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::SetAt
// src: PC_PDB_2019 0x141bbf050
// src: New Vegas twin NiTLargeArray::SetAt (fnv_decomp gamebryo2.2/corelibs/nimain/nistream.cpp), CC0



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

template void NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > >::SetAt(unsigned int, const NiPointer<NiObject>&);

// @f4 0x141bbf0e0  gamebryo/corelibs/nimain/NiTLargeArray.inl:150
namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt {
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
    bool operator!=(const BSFixedString& other) const { return pData != other.pData; }

    const char* pData;
};

void BSFixedString_operator_assign(BSFixedString* target, const BSFixedString& value);

struct NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString
{
    void* unk00;
    BSFixedString* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;

    void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt(uint32_t index, const BSFixedString& value);
};

void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString::NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt(uint32_t uiIndex, const BSFixedString& element)
{
    if (uiIndex >= m_uiSize)
    {
        m_uiSize = uiIndex + 1;
        if (element != BSFixedString(0))
            ++m_uiESize;
    }
    else
    {
        bool nonEmpty = element != BSFixedString(0);
        if (nonEmpty)
        {
            if (m_pBase[uiIndex] == BSFixedString(0))
                ++m_uiESize;
        }
        else
        {
            if (m_pBase[uiIndex] != BSFixedString(0))
                --m_uiESize;
        }
    }
    BSFixedString_operator_assign(&m_pBase[uiIndex], element);
}
}   // namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt

// @f4 0x141bbf1c0  gamebryo/corelibs/nimain/nitmapbase.inl:53
namespace ns_NiTMapBase_SetAt_NiObject {
struct NiTMapItem_NiObject_ptr_unsigned_int {
    NiTMapItem_NiObject_ptr_unsigned_int* m_pkNext;
    void* m_key;
    int m_val;
};

class NiTMapBase {
public:
    virtual void Unk_00();
    virtual uint32_t Hash(void* key);
    virtual bool Equals(void* key, void* other);
    virtual void Initialize(NiTMapItem_NiObject_ptr_unsigned_int* node, void* key, int value);
    virtual void ClearValue();
    virtual NiTMapItem_NiObject_ptr_unsigned_int* AllocateNode();

    uint64_t unk08;
    NiTMapItem_NiObject_ptr_unsigned_int** m_ppkHashTable;
    uint32_t m_kAllocator;
};

void NiTMapBase_SetAt_NiTPointerAllocator(NiTMapBase* table, void* key, int val)
{
    uint32_t uiIndex = table->Hash(key);
    for (NiTMapItem_NiObject_ptr_unsigned_int* node = table->m_ppkHashTable[uiIndex]; node; node = node->m_pkNext) {
        if (table->Equals(key, node->m_key)) {
            node->m_val = val;
            return;
        }
    }
    NiTMapItem_NiObject_ptr_unsigned_int* created = table->AllocateNode();
    table->Initialize(created, key, val);
    created->m_pkNext = table->m_ppkHashTable[uiIndex];
    table->m_ppkHashTable[uiIndex] = created;
    table->m_kAllocator++;
}
}   // namespace ns_NiTMapBase_SetAt_NiObject

// @f4 0x141bbf290  gamebryo/corelibs/nimain/nitstringmap.inl:145
namespace ns_NiTStringTemplateMap_SetAt_ushort {
struct NiTMapItem_char_ptr_unsigned_short {
    NiTMapItem_char_ptr_unsigned_short* m_pkNext;
    void* m_key;
    uint16_t m_val;
};

struct Pool {
    uint32_t m_kAllocator;
    uint32_t unk04;
};

class NiTStringTemplateMap {
public:
    virtual void Unk_00();
    virtual uint32_t Hash(void* key);
    virtual bool Equals(void* key, void* other);
    virtual void Initialize(NiTMapItem_char_ptr_unsigned_short* node, void* key, uint16_t value);
    virtual void ClearValue();
    virtual void NewItem();

    uint64_t unk08;
    NiTMapItem_char_ptr_unsigned_short** m_ppkHashTable;
    Pool pool;
    uint8_t m_bCopy;
};

NiTMapItem_char_ptr_unsigned_short* BSPointerAllocator_Allocate(Pool* pool);

void NiTStringTemplateMap_SetAt_ushort(NiTStringTemplateMap* table, void* pcKey, uint16_t val)
{
    uint32_t uiIndex = table->Hash(pcKey);
    for (NiTMapItem_char_ptr_unsigned_short* node = table->m_ppkHashTable[uiIndex]; node; node = node->m_pkNext) {
        if (table->Equals(pcKey, node->m_key)) {
            if (!table->m_bCopy)
                node->m_key = pcKey;
            node->m_val = val;
            return;
        }
    }
    NiTMapItem_char_ptr_unsigned_short* created = BSPointerAllocator_Allocate(&table->pool);
    table->Initialize(created, pcKey, val);
    created->m_pkNext = table->m_ppkHashTable[uiIndex];
    table->m_ppkHashTable[uiIndex] = created;
    table->pool.m_kAllocator++;
}
}   // namespace ns_NiTStringTemplateMap_SetAt_ushort

// @f4 0x141bbf360  gamebryo/corelibs/nimain/nitstringmap.inl:145
namespace ns_NiTStringTemplateMap_SetAt_NiObject {
struct NiTMapItem_char_ptr_NiObject_void {
    NiTMapItem_char_ptr_NiObject_void* m_pkNext;
    void* m_key;
    void* m_val;
};

struct LocalPool {
    uint32_t m_kAllocator;
    uint32_t unk04;
};

class NiTStringTemplateMap {
public:
    virtual void Unk_00();
    virtual uint32_t Hash(void* key);
    virtual bool Equals(void* key, void* other);
    virtual void Initialize(NiTMapItem_char_ptr_NiObject_void* node, void* key, void* value);
    virtual void ClearValue();
    virtual void NewItem();

    uint64_t unk08;
    NiTMapItem_char_ptr_NiObject_void** m_ppkHashTable;
    LocalPool pool;
    uint8_t m_bCopy;
};

struct Node;
struct Pool;
Node* BSPointerAllocator_Allocate(Pool* pool);

void NiTStringTemplateMap_SetAt_NiObject(NiTStringTemplateMap* table, void* pcKey, void* val)
{
    uint32_t uiIndex = table->Hash(pcKey);
    for (NiTMapItem_char_ptr_NiObject_void* node = table->m_ppkHashTable[uiIndex]; node; node = node->m_pkNext) {
        if (table->Equals(pcKey, node->m_key)) {
            if (!table->m_bCopy)
                node->m_key = pcKey;
            node->m_val = val;
            return;
        }
    }
    NiTMapItem_char_ptr_NiObject_void* created = reinterpret_cast<NiTMapItem_char_ptr_NiObject_void*>(BSPointerAllocator_Allocate(reinterpret_cast<Pool*>(&table->pool)));
    table->Initialize(created, pcKey, val);
    created->m_pkNext = table->m_ppkHashTable[uiIndex];
    table->m_ppkHashTable[uiIndex] = created;
    table->pool.m_kAllocator++;
}
}   // namespace ns_NiTStringTemplateMap_SetAt_NiObject

// @f4 0x141bbf420  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_SetAtGrow_NiStream {
struct NiTArray
{
    uint8_t unknown000[0x10];
    uint16_t m_usMaxSize;
    uint8_t unknown012[0x4];
    uint16_t m_usGrowBy;
};

void NiTArray_SetSize_NiStream(NiTArray* object, uint32_t index);
void NiTArray_SetAt_NiStream(NiTArray* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow_NiStream(NiTArray* object, uint32_t uiIndex, void* element)
{
    if (uiIndex >= object->m_usMaxSize)
    {
        NiTArray_SetSize_NiStream(object, object->m_usGrowBy + uiIndex);
    }
    NiTArray_SetAt_NiStream(object, uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_SetAtGrow_NiStream

// @f4 0x141bbf470  gamebryo/corelibs/nimain/NiTLargeArray.inl:185
namespace ns_NiTLargeArray_SetAtGrow {
// A slot of the sparse array: one reference-counted pointer.
struct Slot
{
    void* m_pObject;  // 0x00
};

// The sparse slot array; only the fields this wrapper touches are modelled.
struct NiTLargeArray
{
    unsigned char m_pad000[0x08];  // 0x00
    Slot* m_pBase;                  // 0x08
    unsigned int m_uiMaxSize;           // 0x10
    unsigned int m_uiSize;        // 0x14
    unsigned int m_uiESize;        // 0x18
    unsigned int m_uiGrowBy;         // 0x1c
};

extern "C" void NiTLargeArray_SetSize(NiTLargeArray* self, unsigned int count);
extern "C" void NiTLargeArray_SetAt(NiTLargeArray* self, unsigned int index, const Slot* value);

// Stores the pointer at the index, growing the array far enough to hold it.
unsigned int NiTLargeArray_SetAtGrow(NiTLargeArray* self, unsigned int uiIndex, const Slot* element)
{
    if (uiIndex >= self->m_uiMaxSize)
        NiTLargeArray_SetSize(self, self->m_uiGrowBy + uiIndex);
    NiTLargeArray_SetAt(self, uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTLargeArray_SetAtGrow

// @f4 0x141bbf4c0  gamebryo/corelibs/nimain/NiTLargeArray.inl:185
namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAtGrow {
struct ArrayElement;

struct NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString
{
    const void* dispatch;
    ArrayElement* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    uint32_t m_uiGrowBy;
};

void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetSize(NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString* array, uint32_t capacity);
void NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt(NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString* array, uint32_t index, const ArrayElement& value);

uint32_t NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAtGrow(NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString* array, uint32_t uiIndex, const ArrayElement& element)
{
    if (uiIndex >= array->m_uiMaxSize)
        NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetSize(array, uiIndex + array->m_uiGrowBy);
    NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAt(array, uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTLargeArray_BSFixedString_NiTNewInterface_BSFixedString_SetAtGrow

// @f4 0x141bbf510  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_SetSize_NiStream {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_SetSize_NiStream(PointerArray* array, uint16_t uiMaxSize)
{
    if (uiMaxSize == array->capacity)
        return;

    if (uiMaxSize < array->size)
    {
        for (uint16_t i = uiMaxSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = uiMaxSize;
    }

    void** pSaveBase = array->data;
    array->capacity = uiMaxSize;

    if (uiMaxSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(uiMaxSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = pSaveBase[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(pSaveBase);
}
}   // namespace ns_NiTArray_SetSize_NiStream

// @f4 0x141bbf600  gamebryo/corelibs/nimain/NiTLargeArray.inl:75
namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize {
void* NiMalloc_uint64(size_t bytes);      // NiAlloc
void NiFree(void* p);

// Gamebryo NiTPrimitiveArray<uint32_t> (src: Gamebryo SDK layout) with 32-bit sizes.
class NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int
{
public:
    virtual ~NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int();
    void NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(uint32_t newMaxSize);

    uint32_t* m_pBase;         // 0x08
    uint32_t m_uiMaxSize;       // 0x10
    uint32_t m_uiSize;          // 0x14
    uint32_t m_uiESize;      // 0x18
};

void NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int::NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(uint32_t uiMaxSize)
{
    if (uiMaxSize == m_uiMaxSize)
        return;

    if (uiMaxSize < m_uiSize)
    {
        for (uint32_t i = uiMaxSize; i < m_uiSize; ++i)
        {
            if (m_pBase[i] != 0)
            {
                m_pBase[i] = 0;
                --m_uiESize;
            }
        }
        m_uiSize = uiMaxSize;
    }

    uint32_t* pSaveBase = m_pBase;
    m_uiMaxSize = uiMaxSize;
    if (uiMaxSize > 0)
    {
        m_pBase = (uint32_t*)NiMalloc_uint64(uiMaxSize * sizeof(uint32_t));
        for (uint32_t i = 0; i < m_uiSize; ++i)
            m_pBase[i] = pSaveBase[i];
        for (uint32_t i = m_uiSize; i < m_uiMaxSize; ++i)
            m_pBase[i] = 0;
    }
    else
    {
        m_pBase = 0;
    }
    NiFree(pSaveBase);
}
}   // namespace ns_NiTLargeArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize

// @f4 0x141bbf880  gamebryo/corelibs/nimain/nitmapbase.inl:189
namespace ns_NiTMapBase_SetValue_ushort {
struct NiTMapItem_char_ptr_unsigned_short;

struct NiTMapItem_char_ptr_unsigned_short
{
	char pad00[0x8];
	unsigned __int64 m_key;
	unsigned short m_val;
};

void NiTMapBase_SetValue_ushort(void*, NiTMapItem_char_ptr_unsigned_short* pkItem, unsigned __int64 key, unsigned short val)
{
	pkItem->m_key = key;
	pkItem->m_val = (unsigned short)val;
}
}   // namespace ns_NiTMapBase_SetValue_ushort

// @f4 0x141bbf890  gamebryo/corelibs/nimain/nitmapbase.inl:189
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};

struct WorldOffsetMapItem
{
    WorldOffsetMapItem* m_pkNext;
    TESFile* m_key;
    TESWorldSpace::OFFSET_DATA* m_val;
};

class WorldOffsetMap
{
public:
    void NiTMapBase_SetValue_NiObject(WorldOffsetMapItem* pkItem, TESFile* key, TESWorldSpace::OFFSET_DATA* val);
};

void WorldOffsetMap::NiTMapBase_SetValue_NiObject(WorldOffsetMapItem* pkItem, TESFile* key, TESWorldSpace::OFFSET_DATA* val)
{
    pkItem->m_key = key;
    pkItem->m_val = val;
}

// @f4 0x141bbf8a0  gamebryo/corelibs/nimain/nitmapbase.inl:189
namespace ns_NiTMapBase_SetValue_NiObject_uint {
struct NiTMapItem_NiObject_ptr_unsigned_int
{
    unsigned __int64 m_pkNext;
    void* m_key;
    unsigned int m_val;
};

// src: reasoned - assigns the record's pointer and 32-bit value.
void SetRecordPointerAndValue(const void*, NiTMapItem_NiObject_ptr_unsigned_int* pkItem, void* key, unsigned int val)
{
    pkItem->m_key = key;
    pkItem->m_val = val;
}
}   // namespace ns_NiTMapBase_SetValue_NiObject_uint

// @f4 0x141bbf8b0  gamebryo/corelibs/nimain/nitstringmap.inl:88
namespace ns_NiTStringTemplateMap_SetValue_ushort {
void* NiMalloc_uint64(size_t bytes);      // NiAlloc

struct NiTMapItem_char_ptr_unsigned_short {
    void* m_pkNext;                 // 0x00
    const char* m_key;            // 0x08
    uint16_t m_val;             // 0x10
};

class NiTStringTemplateMap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void NiTStringTemplateMap_SetValue(NiTMapItem_char_ptr_unsigned_short* node, const char* key, uint16_t value);

    uint8_t pad08[0x18];
    bool m_bCopy;              // 0x20
};

void NiTStringTemplateMap::NiTStringTemplateMap_SetValue(NiTMapItem_char_ptr_unsigned_short* pkItem, const char* pcKey, uint16_t val)
{
    if (m_bCopy) {
        size_t uiLen = strlen(pcKey) + 1;
        char* copy = (char*)NiMalloc_uint64(uiLen);
        pkItem->m_key = copy;
        strcpy_s(copy, uiLen, pcKey);
    } else {
        pkItem->m_key = pcKey;
    }
    pkItem->m_val = val;
}
}   // namespace ns_NiTStringTemplateMap_SetValue_ushort

// @f4 0x141bbf940  gamebryo/corelibs/nimain/nitstringmap.inl:88
namespace ns_NiTStringTemplateMap_SetValue_NiObject {
// src: RTTI (NiTStringTemplateMap<NiTPointerMap<const char*, NiObject*(*)()>, NiObject*(*)()>, slot 3);
// Gamebryo NiTStringTemplateMap::SetValue: copy the key when the map owns its strings.

void* NiMalloc_uint64(size_t size);  // NiAlloc-style allocator

typedef void* (*CreateFunction)();

struct NiTMapItem
{
    NiTMapItem* m_pkNext;      // 00
    const char* m_key;         // 08
    CreateFunction m_val;      // 10
};

class NiTStringTemplateMap
{
public:
    virtual ~NiTStringTemplateMap();
    virtual unsigned int KeyToHashIndex(const char* key) const;
    virtual bool IsKeysEqual(const char* key1, const char* key2) const;
    virtual void SetValue(NiTMapItem* pkItem, const char* pcKey, CreateFunction val);

    unsigned int m_uiHashSize;         // 08
    NiTMapItem** m_ppkHashTable;       // 10
    struct AntiBloatAllocator
    {
        unsigned int m_uiCount;
        unsigned int m_uiReserved;     // layout only: the allocator spans 8 bytes in this build
    } m_kAllocator;                    // 18
    bool m_bCopy;                      // 20
};

// src: reasoned name (Gamebryo NiTStringTemplateMap::SetValue)
void NiTStringTemplateMap::SetValue(NiTMapItem* pkItem, const char* pcKey, CreateFunction val)
{
    if (m_bCopy)
    {
        size_t uiLen = strlen(pcKey) + 1;
        pkItem->m_key = (const char*)NiMalloc_uint64(uiLen);
        strcpy_s((char*)pkItem->m_key, uiLen, pcKey);
    }
    else
    {
        pkItem->m_key = pcKey;
    }
    pkItem->m_val = val;
}
}   // namespace ns_NiTStringTemplateMap_SetValue_NiObject

// @f4 0x142aef420  gamebryo/corelibs/nimain/NiStream.cpp:70
namespace ns_init_NiStream_ms_kCleanupCriticalSection {
extern unsigned char NiStream_ms_kCleanupCriticalSection[];
extern unsigned char atexit_NiStream_ms_kCleanupCriticalSection[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_NiStream_ms_kCleanupCriticalSection()
{
    InitializeCriticalSection(&NiStream_ms_kCleanupCriticalSection);
    atexit_atonexit((void (*)())&atexit_NiStream_ms_kCleanupCriticalSection);
}
}   // namespace ns_init_NiStream_ms_kCleanupCriticalSection

// @f4 0x142aef470  gamebryo/corelibs/nimain/NiQuaternion.inl:222
// init_ISQRT_FACTOR_NiStream: static initialiser: ISQRT_FACTOR_NiStream = real_bf000000 / (a * sqrt(a)) * real_3f800a31,
// where a = real_3f758559.

extern float ISQRT_FACTOR_NiStream;

void init_ISQRT_FACTOR_NiStream()
{
    __m128 value = _mm_set_ss(0.959066f);
    __m128 numerator = _mm_set_ss(-0.5f);
    __m128 scale = _mm_mul_ss(_mm_sqrt_ps(value), value);
    ISQRT_FACTOR_NiStream = _mm_cvtss_f32(_mm_div_ss(numerator, scale)) * 1.000311f;
}

// @f4 0x142bfe090
namespace ns_atexit_NiStream_ms_kCleanupCriticalSection {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION NiStream_ms_kCleanupCriticalSection;

void atexit_NiStream_ms_kCleanupCriticalSection()
{
    DeleteCriticalSection(&NiStream_ms_kCleanupCriticalSection);
}
}   // namespace ns_atexit_NiStream_ms_kCleanupCriticalSection
