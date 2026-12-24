// Functions of bshavok/BSConnectPoint in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiObject.h"
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include "BSIntrusiveRefCounted.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"

// @f4 0x141d66b40
namespace ns_BSConnectPoint_Parent_ctor {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pString;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;            // 0x00
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}

    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;      // NiPoint3::ZERO

class NiQuaternion
{
public:
    float m_fW, m_fX, m_fY, m_fZ;
};

extern const NiQuaternion NiQuaternion_IDENTITY;  // NiQuaternion::IDENTITY

namespace BSConnectPoint
{
    class Parent : public BSIntrusiveRefCounted
    {
    public:
        Parent();

        BSFixedString ParentName;   // 0x08
        BSFixedString Name;         // 0x10
        NiQuaternion Rot;           // 0x18
        NiPoint3 Pos;               // 0x28
        float fScale;               // 0x34
    };
}

// src: PC_PDB_2019 0x141d66b40
BSConnectPoint::Parent::Parent() : Rot(NiQuaternion_IDENTITY), Pos(NiPoint3_ZERO), fScale(1.0f)
{
}
}   // namespace ns_BSConnectPoint_Parent_ctor

// @f4 0x141d67440
namespace ns_BSConnectPoint_Parents_LoadBinary {
class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};

class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState (protected)
extern unsigned MemoryManager_Instance_uiinitFence;

struct NiQuaternion {
    float w, x, y, z;
};
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiQuaternion NiQuaternion_IDENTITY;
extern const NiPoint3 NiPoint3_ZERO;

class NiExtraData {
public:
    virtual void DeleteThis();
    char extraState[16];
    void LoadBinary(NiStream& kStream) throw();
};

struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(data);
        return iterator(first);
    }
    iterator end() {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(data) + size;
        return iterator(last);
    }
    bool SetSize(unsigned int aiNewSize) throw();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer& operator=(T* apNew) {
        T* pOld = ptr;
        if (apNew != pOld) {
            if (apNew) _InterlockedIncrement(&apNew->refCount);
            ptr = apNew;
            if (pOld && !_InterlockedDecrement(&pOld->refCount)) {
                pOld->~T();
                T::operator delete(pOld);
            }
        }
        return *this;
    }
    T* operator->() const { return ptr; }
};

namespace BSConnectPoint {
class Parent {
public:
    long refCount;
    BSFixedString ParentName, Name;
    NiQuaternion Rot;
    NiPoint3 Pos;
    float fScale;
    Parent() throw() : refCount(0), Rot(NiQuaternion_IDENTITY), Pos(NiPoint3_ZERO), fScale(1.0f) {}
    void LoadBinary(NiStream& arStream) throw();
    static void* operator new(size_t n) throw() {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(n, 0, false);
    }
    static void operator delete(void* p) throw() {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(p, false);
    }
};

class Parents : public NiExtraData {
public:
    BSTArray<BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> pParentA;
    virtual void LoadBinary(NiStream& arStream);
};

// src: PC_PDB_2019 0x141d67440
void Parents::LoadBinary(NiStream& arStream) {
    NiExtraData::LoadBinary(arStream);
    unsigned int uiparents = 0;
    arStream.Read(uiparents);
    pParentA.SetSize(uiparents);
    for (BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>& spparent : pParentA) {
        spparent = new Parent;
        spparent->LoadBinary(arStream);
    }
}
}
}   // namespace ns_BSConnectPoint_Parents_LoadBinary

// @f4 0x141d67a30
namespace ns_BSConnectPoint_Parents_FindMatch_BSFixedString {
class BSFixedString {
public:
    const char* QString() const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
    T* pointer;

public:
    BSTSmartPointer(const BSTSmartPointer& other);
    ~BSTSmartPointer();
};

namespace BSConnectPoint {
class Parent;
typedef BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;

class ConnectPointName {
    char pointName[128];
    char parentName[128];

public:
    explicit ConnectPointName(const char* name)
    {
        const char* source = name + 2;
        char* point = pointName;
        char* parent = parentName;
        enum Part { kPoint, kParent };
        unsigned int part = kPoint;
        for (;;) {
            const char ch = *source++;
            switch (part) {
            case kPoint:
                if (ch == ',' || ch == '|') {
                    part = kParent;
                    continue;
                }
                *point++ = ch;
                if (ch != '\0' && point < pointName + sizeof(pointName) - 1)
                    continue;
                break;
            case kParent:
                *parent++ = ch;
                if (ch != '\0' && parent < parentName + sizeof(parentName) - 1)
                    continue;
                break;
            }
            break;
        }
        *parent = '\0';
        *point = '\0';
    }

    void SetParentName(const char* overrideName)
    {
        char* dest = parentName;
        while (*overrideName && dest < parentName + sizeof(parentName))
            *dest++ = *overrideName++;
        *dest = '\0';
    }
};

class Parents {
public:
    ParentPtr FindMatch(const BSFixedString& name, const char* parentName) const;
    ParentPtr FindMatch(const ConnectPointName& name) const;
};

// src: PC_PDB_2019 0x141d67a30
ParentPtr Parents::FindMatch(const BSFixedString& name, const char* parentName) const
{
    ConnectPointName match(name.QString());
    if (parentName)
        match.SetParentName(parentName);
    return FindMatch(match);
}
}
}   // namespace ns_BSConnectPoint_Parents_FindMatch_BSFixedString

// @f4 0x141d67b50
namespace ns_BSConnectPoint_Parents_FindMatch_ConnectPointName {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString() throw();
    const char* QString() const throw();
};
class NiExtraData {
public:
    char pad[0x18];
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*) throw();
extern void MemoryManager_Deallocate(void*, void*, bool) throw();

namespace BSConnectPoint {
class Parent {
public:
    long refCount;
    BSFixedString ParentName, Name;
    static void operator delete(void* p) throw() {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
    }
};
}
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw() { T* p = ptr; if (p && !_InterlockedDecrement(&p->refCount)) delete p; }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& r) throw() {
        T* p = r.ptr;
        T* old = ptr;
        if (p != old) {
            if (p) _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && !_InterlockedDecrement(&old->refCount)) delete old;
        }
        return *this;
    }
};
template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() const { return !size ? 0 : static_cast<T*>(this->data); }
    T* end() const { return !size ? 0 : static_cast<T*>(this->data) + size; }
};
namespace BSConnectPoint {
typedef BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;
class ConnectPointName {
public:
    char name[128], suffix[128];
    __forceinline ConnectPointName(const BSFixedString& text) throw() {
        const char* src = text.QString() + 2;
        char* n = name;
        char* s = suffix;
        unsigned part = 0;
        for (;;) {
            char c = *src++;
            switch (part) {
            case 0:
                if (c == ',' || c == '|') { ++part; continue; }
                *n++ = c;
                if (c && n < name + 127) continue;
                break;
            case 1:
                *s++ = c;
                if (c && s < suffix + 127) continue;
                break;
            }
            break;
        }
        *s = 0;
        *n = 0;
    }
};
class Parents : public NiExtraData {
public:
    BSTArray<ParentPtr> pParentA;
    ParentPtr FindMatch(const ConnectPointName& arName) const;
};

// src: PC_PDB_2019 0x141d67b50
ParentPtr Parents::FindMatch(const ConnectPointName& arName) const {
    ParentPtr spResult;
    for (ParentPtr* it = pParentA.begin(), *e = pParentA.end(); it != e; ++it) {
        ConnectPointName searchName((*it).ptr->Name);
        bool bSuffix = true;
        if (searchName.suffix[0] && arName.suffix[0])
            bSuffix = _stricmp(searchName.suffix, arName.suffix) == 0;
        if (bSuffix && strcmp(searchName.name, arName.name) == 0) {
            spResult = *it;
            break;
        }
    }
    return spResult;
}
}
}   // namespace ns_BSConnectPoint_Parents_FindMatch_ConnectPointName

// @f4 0x141d67e20
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSConnectPoint_FindOrCreateNode {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class NiAVObject;

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }
    static unsigned int Release(T* apObj)
    {
        return static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)));
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    // Q14: local copy after Release preserves the post-decrement reload without emitting a redundant null check
    ~BSTSmartPointer()
    {
        if (pPtr && RefManager<T>::Release(pPtr) == 0)
        {
            T* p = pPtr;
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pPtr != arOther.pPtr)
        {
            T* pOld = pPtr;
            if (arOther.pPtr)
                RefManager<T>::Acquire(arOther.pPtr);
            pPtr = arOther.pPtr;
            if (pOld && RefManager<T>::Release(pOld) == 0)
            {
                pOld->~T();
                MemoryManager::Instance().Deallocate(pOld, false);
            }
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 NiExtraData
// src: PC_PDB_2019 NiObjectNET
class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

// src: PC_PDB_2019 NiNode
class NiNode : public NiObjectNET
{
};

namespace BSConnectPoint
{
// src: PC_PDB_2019 BSConnectPoint::ConnectPointName
class ConnectPointName
{
public:
    ConnectPointName(const BSFixedString& arName)
    {
        Init(arName);
    }

    ConnectPointName(const BSFixedString& arName, const char* apSuffix)
    {
        Init(arName);
        if (apSuffix)
        {
            char* pDest = SuffixA;
            while (*apSuffix && pDest < SuffixA + sizeof(SuffixA))
                *pDest++ = *apSuffix++;
            *pDest = 0;
        }
    }

    // Splits "XX<base>,<suffix>" (or '|') into the base name and suffix buffers.
    // Q14: unsigned state and indexed scan match the switch lowering and register assignment.
    void Init(const BSFixedString& arName)
    {
        const char* pSource = arName.QString();
        char* pBase = BaseNameA;
        char* pSuffix = SuffixA;
        unsigned int iPart = 0;
        size_t i = 2;
        bool bDone = false;
        while (!bDone)
        {
            char c = pSource[i++];
            switch (iPart)
            {
            case 0:
                if (c == ',' || c == '|')
                {
                    iPart = 1;
                }
                else
                {
                    *pBase++ = c;
                    if (!c || pBase >= BaseNameA + sizeof(BaseNameA) - 1)
                        bDone = true;
                }
                break;
            case 1:
                *pSuffix++ = c;
                if (!c || pSuffix >= SuffixA + sizeof(SuffixA) - 1)
                    bDone = true;
                break;
            default:
                bDone = true;
                break;
            }
        }
        *pSuffix = 0;
        *pBase = 0;
    }

    bool Match(const ConnectPointName& arOther) const
    {
        if (SuffixA[0] && arOther.SuffixA[0])
        {
            if (_stricmp(SuffixA, arOther.SuffixA) != 0)
                return false;
        }
        return strcmp(BaseNameA, arOther.BaseNameA) == 0;
    }

    char BaseNameA[128];
    char SuffixA[128];
};

// src: PC_PDB_2019 BSConnectPoint::Parent
class Parent : public BSIntrusiveRefCounted
{
public:
    NiNode* FindOrCreateNode(NiNode* apRoot, const char* apSuffix, NiNode* apAltSearchRoot,
                             void (*aAttachFunc)(NiAVObject*, NiNode*)) const;

    BSFixedString ParentName;
    BSFixedString Name;
    float fRotW;
    float fRotX;
    float fRotY;
    float fRotZ;
    NiPoint3 Pos;
    float fScale;
};

// src: PC_PDB_2019 BSConnectPoint::Parents
class Parents : public NiExtraData
{
public:
    BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const ConnectPointName& arName) const;

    BSTArrayHeapAllocator kPointsAlloc;
    BSTArrayBase kPointsBase;
};

// Q14: Parents::FindMatch resides in the same translation unit above FindOrCreateNode;
// its body allows escape analysis to keep spParent.pPtr in rbx across Parent::FindOrCreateNode.
// @f4-second-body 0x141d67b50
BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> Parents::FindMatch(const ConnectPointName& arName) const
{
    BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> spResult;
    const BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>* pData =
        static_cast<const BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>*>(kPointsAlloc.data);
    const BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>* pBegin = kPointsBase.size ? pData : 0;
    const BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>* pEnd =
        kPointsBase.size ? pData + kPointsBase.size : 0;
    for (const BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>* pIt = pBegin; pIt != pEnd; ++pIt)
    {
        ConnectPointName pointName((*pIt)->Name);
        if (pointName.Match(arName))
        {
            spResult = *pIt;
            break;
        }
    }
    return spResult;
}

NiNode* FindOrCreateNode(NiNode* apRoot, const BSFixedString& arName, const char* apSuffix, NiNode* apAltSearchRoot,
                         void (*aAttachFunc)(NiAVObject*, NiNode*));
}

// Extra data key name for connect point parents ("CPA").
extern BSFixedString BSConnectPoint_Parents_TagS;

// src: PC_PDB_2019 0x141d67e20
NiNode* BSConnectPoint::FindOrCreateNode(NiNode* apRoot, const BSFixedString& arName, const char* apSuffix,
                                         NiNode* apAltSearchRoot, void (*aAttachFunc)(NiAVObject*, NiNode*))
{
    NiNode* pRet = 0;
    if (apRoot)
    {
        const Parents* pcpa = static_cast<const Parents*>(apRoot->GetExtraData(BSConnectPoint_Parents_TagS));
        if (pcpa)
        {
            ConnectPointName searchName(arName, apSuffix);
            BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> spParent = pcpa->FindMatch(searchName);
            if (spParent)
                pRet = spParent->FindOrCreateNode(apRoot, apSuffix, apAltSearchRoot, aAttachFunc);
        }
    }
    return pRet;
}
}   // namespace ns_BSConnectPoint_FindOrCreateNode
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141d68010
namespace ns_BSConnectPoint_GetNewName {
// BSConnectPoint::GetNewName  src: PDB 1.10.155

class BSFixedString {
public:
    BSFixedString(const char* str);
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(BSFixedString&& other);
    ~BSFixedString();

    const char* QString() const;

private:
    void* m_data;
};

bool BSConnectPoint_GetNewName(const BSFixedString& base, const char* name, BSFixedString& result)
{
    bool ok = false;
    if (name && *name) {
        const char* path = base.QString();
        const char* bar = strrchr(path, '|');
        if (bar && bar[1] == '0') {
            const size_t prefixLen = static_cast<size_t>(bar - path) + 1;
            const size_t nameLen = strlen(name);
            ok = prefixLen + 1 + nameLen < 0x100;
            if (ok) {
                char buffer[0x100];
                strncpy_s(buffer, prefixLen + 1, path, prefixLen);
                strncpy_s(buffer + prefixLen, nameLen + 1, name, nameLen);
                result = BSFixedString(buffer);
            }
        } else {
            ok = false;
        }
    }
    if (!ok) {
        result = base;
    }
    return ok;
}
}   // namespace ns_BSConnectPoint_GetNewName

// @f4 0x141d69ba0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiNode_ForEachChild_lambda_8e277268 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class NiObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T* iterator;
    iterator begin() {
        T* p = 0;
        if (size)
            p = static_cast<T*>(Allocator::data);
        return p;
    }
    iterator end() {
        if (!size)
            return 0;
        return static_cast<T*>(Allocator::data) + size;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    uint32_t Add(const T& arItem) {
        uint32_t uiIdx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
            BSScrapArrayAllocator::QAllocSize(),
            sizeof(T));
        if (uiIdx != 0xFFFFFFFFu) {
            T* pSlot = static_cast<T*>(BSScrapArrayAllocator::QBuffer()) + uiIdx;
            if (pSlot)
                new (pSlot) T(arItem);
        }
        return uiIdx;
    }
};

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class Storage, class HashPolicy, class Allocator, uint32_t InitialSize>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
public:
    BSTScatterTableBase(const uint32_t* apSentinel)
        : uiSize(0)
        , uiFreeCount(0)
        , uiLastFree(0)
        , pSentinel(apSentinel)
        , pTable(0) {}

protected:
    ~BSTScatterTableBase();

public:
    uint32_t uiHeader;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    const uint32_t* pSentinel;
    uint64_t uiAllocState;
    void* pTable;
};

extern const uint32_t BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern const uint32_t BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern uint32_t NiObjectNET_ms_eCopyType;
extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;
extern uint8_t NiObjectNET_ms_cAppendCharacter;

typedef BSTScatterTableTraits<
    NiObject*,
    NiObject*,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >,
    256> NiCloneMapTraits;

typedef BSTScatterTableTraits<
    NiObject*,
    bool,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >,
    256> NiProcessMapTraits;

class NiCloneMap : public BSTScatterTableBase<NiCloneMapTraits> {
public:
    NiCloneMap() : BSTScatterTableBase<NiCloneMapTraits>(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256) {}
};

class NiProcessMap : public BSTScatterTableBase<NiProcessMapTraits> {
public:
    NiProcessMap() : BSTScatterTableBase<NiProcessMapTraits>(&BSTScatterTableKernel_deadbeef_NiObject_bool_256) {}
};

class NiCloningProcess {
public:
    NiCloningProcess()
        : kCloneMap()
        , kProcessMap()
        , uiCopyType(NiObjectNET_ms_eCopyType)
        , cAppendChar(NiObjectNET_ms_cAppendCharacter)
        , kAppendPos(NiPoint3_UNIT_ALL, NiPoint3_UNIT_ALL_y, NiPoint3_UNIT_ALL_z) {}

    uint64_t uiCloneMapPrefix;
    NiCloneMap kCloneMap;
    uint64_t uiProcessMapPrefix;
    NiProcessMap kProcessMap;
    uint32_t uiCopyType;
    uint8_t cAppendChar;
    NiPoint3 kAppendPos;
};

class BSGeometry;
class NiNode;

namespace BSSkin {
    class Instance : public NiObject {
    public:
        Instance* MakeClone(NiCloningProcess& arCloning);

        BSTArray<void*> aBones;
        uint64_t aSkinState[4];
        NiNode* pRootBone;
    };
}

class NiAVObject : public NiObject {
public:
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual BSGeometry* IsGeometry(); // slot 10 (+0x50)

    uint64_t aAVState[34];
};

class BSGeometry : public NiAVObject {
public:
    void SetSkinInstance(BSSkin::Instance* apInstance);

    uint64_t aGeomState[4];
    NiPointer<BSSkin::Instance> spSkinInstance;
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot30();
    virtual void vslot31();
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void vslot37();
    virtual void vslot38();
    virtual void vslot39();
    virtual void vslot40();
    virtual void vslot41();
    virtual void vslot42();
    virtual void vslot43();
    virtual void vslot44();
    virtual void vslot45();
    virtual void vslot46();
    virtual void vslot47();
    virtual void vslot48();
    virtual void vslot49();
    virtual void vslot50();
    virtual void vslot51();
    virtual void vslot52();
    virtual void vslot53();
    virtual void vslot54();
    virtual void vslot55();
    virtual void vslot56();
    virtual void vslot57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail); // slot 58 (+0x1d0)

    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

struct BoneRemapFunctor {
    NiNode** ppRootNode;
    BSSkin::Instance** ppSkin;
    uint32_t* pBoneIndex;
    const void* pBoneMap;
};

BSContainer::ForEachResult BSConnectPoint_lambda_41e9f0a5_operator_call(BoneRemapFunctor* apFunctor, void* apBone);

struct SkinAttachVisitor {
    BSContainer::ForEachResult operator()(NiAVObject* pChild) const {
        BSGeometry* pGeom = pChild->IsGeometry();
        BSSkin::Instance* pSkin = pGeom ? pGeom->spSkinInstance.m_pObject : 0;
        if (pSkin) {
            NiCloningProcess kClone;
            pSkin = pSkin->MakeClone(kClone);
            pGeom->SetSkinInstance(pSkin);

            uint32_t uiBoneIdx = 0;
            BoneRemapFunctor kBoneFunc = { ppRootNode, &pSkin, &uiBoneIdx, &pBoneMap };
            for (void* pBone : pSkin->aBones) {
                if (BSConnectPoint_lambda_41e9f0a5_operator_call(&kBoneFunc, pBone) != BSContainer::kContinue)
                    break;
            }

            pOutGeometries->Add(pGeom);
            pSkin->pRootBone = *ppRootNode;
            (*ppRootNode)->AttachChild(pGeom, true);
        }
        return BSContainer::kContinue;
    }

    NiNode** ppRootNode;
    void* pBoneMap;
    BSScrapArray<BSGeometry*>* pOutGeometries;
};

// src: PC_PDB_2019 0x141d69ba0
template <>
BSContainer::ForEachResult NiNode::ForEachChild<SkinAttachVisitor>(const SkinAttachVisitor& aFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    uint32_t i = 0;
    while (eResult == BSContainer::kContinue && i < m_kChildren.m_usSize) {
        NiAVObject* pChild = m_kChildren.m_pBase[i].m_pObject;
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_8e277268
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141d69fc0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NiNode_ForEachChild_lambda_c6a322de {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the inner one of BSConnectPoint::SkinAttach::KillOldBones (inside the lambda it passes to its kill map).
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's members,
// layouts, virtual slots)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (member, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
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

// src: PDB 1.10.155 (member, the constructor from an object, the destructor, the conversion, the comparison, Acquire,
// Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(Acquire(apObject)) {}
    ~NiPointer() { Release(m_pObject); }

    operator T*() const { return m_pObject; }
    bool operator==(const NiPointer& ptr) const { return m_pObject == ptr.m_pObject; }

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

    T* m_pObject;
};

// src: PDB 1.10.155 (base); its virtual slots by their offset
// src: PDB 1.10.155 (base; the size, 0x28)
class NiObjectNET : public NiObject
{
private:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (base; the size, 0x120); its virtual slots by their offset
class NiAVObject : public NiObjectNET
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();

private:
    uint8_t unknown028[0xF8];
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (members, the virtual destructor, GetSize, GetAt and its parameter)
template <class T, class Interface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (base, member, AttachChild in slot 58 and its parameters, the member template ForEachChild and its
// parameter); a private stand-in until include/ has it
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);

    template <class ChildFunctor>
    BSContainer::ForEachResult ForEachChild(const ChildFunctor& aFunctor) const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class ScrapHeap;

// src: PDB 1.10.155 (members, QAllocSize and QBuffer); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, Add and its parameter); Add with the
// body of the game's own copy of this instance (0x1404294d0)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
        if (index != 0xFFFFFFFF)
            new (static_cast<T*>(this->QBuffer()) + index) T(aValue);
        return index;
    }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (members)
class BSFlattenedBoneRef
{
public:
    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: PDB 1.10.155 (the hash policy instance, Hash and its parameter): an object pointer's hash is the CRC of the
// smart pointer's eight bytes read as one integer, through the key's address, as the game's own copy of this policy
// reads it (0x140175130)
template <class KeyType>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject> >
{
    unsigned int Hash(const NiPointer<NiAVObject>& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

// src: PDB 1.10.155 (the scatter table's types, bases, members, methods and their parameters, layouts); a private
// stand-in until include/ has it
template <class KeyType, class StoredType>
struct BSTScatterTableDefaultKVStorage
{
    const KeyType& QKey() const { return Key; }

    KeyType Key;
    StoredType Value;
};

template <class KeyType, class StoredType>
struct BSTScatterTableEntry : protected BSTScatterTableDefaultKVStorage<KeyType, StoredType>
{
    const KeyType& QKey() const { return BSTScatterTableDefaultKVStorage<KeyType, StoredType>::QKey(); }

    BSTScatterTableEntry* pNext;
};

template <class KeyType, class StoredType>
struct BSTScatterTableTraits
{
};

template <class KeyType, class StoredType>
class BSTScatterTableKernel : public BSTScatterTableTraits<KeyType, StoredType>,
                              public BSTScatterTableDefaultHashPolicy<KeyType>
{
public:
    typedef BSTScatterTableEntry<KeyType, StoredType> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const Entry* presult = 0;
        if (apTable)
        {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext)
            {
                do
                {
                    if (pentry->QKey() == aKey)
                    {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    bool QContainsKey(const Entry* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        return GetAt(apTable, auiHashValue, aKey) != 0;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class T, unsigned int ItemCount>
struct StaticAllocator
{
    char Buffer[sizeof(T) * ItemCount];
};

template <class KeyType, class StoredType, class AllocatorType>
class BSTScatterTableBase : protected BSTScatterTableKernel<KeyType, StoredType>, public AllocatorType
{
public:
    bool QContainsKeyImpl(const KeyType& aKey) const { return this->QContainsKey(pTable, this->Hash(aKey), aKey); }

    typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pTable;
};

template <class KeyType, class StoredType, class AllocatorType>
class BSTScatterTable : public BSTScatterTableBase<KeyType, StoredType, AllocatorType>
{
};

template <class KeyType, class StoredType, unsigned int ItemCount>
struct BSTStaticHashMapBase
{
    struct Allocator;
    struct ScatterTableType;
};

// the nested types defined out of their class (the lint refuses the bare name Allocator inside it)
template <class KeyType, class StoredType, unsigned int ItemCount>
struct BSTStaticHashMapBase<KeyType, StoredType, ItemCount>::Allocator
    : StaticAllocator<BSTScatterTableEntry<KeyType, StoredType>, ItemCount>
{
};

template <class KeyType, class StoredType, unsigned int ItemCount>
struct BSTStaticHashMapBase<KeyType, StoredType, ItemCount>::ScatterTableType
    : BSTScatterTable<KeyType, StoredType, Allocator>
{
};

template <class KeyType, class StoredType, class TableType>
struct BSTHashMapTraits
{
};

template <class KeyType, class StoredType, class TableType>
class BSTHashMapBase : public BSTHashMapTraits<KeyType, StoredType, TableType>, private TableType
{
public:
    bool QContainsKey(const KeyType& aKey) const { return this->QContainsKeyImpl(aKey); }
};

template <class KeyType, class StoredType, class TableType>
class BSTHashMap : public BSTHashMapBase<KeyType, StoredType, TableType>
{
};

template <class KeyType, class StoredType, unsigned int ItemCount>
class BSTStaticHashMap
    : public BSTHashMap<KeyType, StoredType, typename BSTStaticHashMapBase<KeyType, StoredType, ItemCount>::ScatterTableType>
{
};

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
namespace BSConnectPoint
{
class SkinAttach
{
public:
    BSTStaticHashMap<NiPointer<NiAVObject>, BSFlattenedBoneRef, 256> KillMap;
};
}

// src: PDB 1.10.155 (the closure's members in its order and kind, its constructor, its call operator with its
// parameter; the closure's name and the first member's name are ours): the inner lambda of KillOldBones' lambda, which
// moves each child that is not itself a bone to kill onto the destination node and records it as a physics bone
struct SurvivingChildMover
{
    SurvivingChildMover(BSConnectPoint::SkinAttach* const& skinAttach, NiNode*& pdestNode,
                        BSScrapArray<NiAVObject*>& physicsBoneA)
        : skinAttach(skinAttach), pdestNode(pdestNode), physicsBoneA(physicsBoneA)
    {
    }

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        if (apChild && !skinAttach->KillMap.QContainsKey(apChild))
        {
            pdestNode->AttachChild(apChild, true);
            physicsBoneA.Add(apChild);
        }
        return BSContainer::Continue;
    }

    BSConnectPoint::SkinAttach* const& skinAttach;
    NiNode*& pdestNode;
    BSScrapArray<NiAVObject*>& physicsBoneA;
};

// The instance is written as its explicit specialization; the body is the template's. Each child of the node is
// passed to the functor while it answers Continue, and its last answer is returned.
template <>
BSContainer::ForEachResult NiNode::ForEachChild<SurvivingChildMover>(const SurvivingChildMover& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (unsigned int i = 0; result == BSContainer::Continue && i < m_kChildren.GetSize(); ++i)
    {
        NiAVObject* child = m_kChildren.GetAt(i);
        if (child)
            result = aFunctor(child);
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_c6a322de
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
