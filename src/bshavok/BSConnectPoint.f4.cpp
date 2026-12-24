// Functions of bshavok/BSConnectPoint in the original source (src: PDB 1.10.155).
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

// @f4 0x141d66b40
namespace ns_BSConnectPoint_Parent_ctor_void {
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

extern const NiPoint3 NiPoint3_ZERO_2;      // NiPoint3::ZERO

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
BSConnectPoint::Parent::Parent() : Rot(NiQuaternion_IDENTITY), Pos(NiPoint3_ZERO_2), fScale(1.0f)
{
}
}   // namespace ns_BSConnectPoint_Parent_ctor_void

// @f4 0x141d66e10
namespace ns_BSConnectPoint_Parent_FindOrCreateNode {
// BSFixedString::BSFixedString()
void BSFixedString_ctor_void(BSFixedString* apThis);
// BSFixedString::~BSFixedString()
void BSFixedString_dtor(BSFixedString* apThis);

// A function-local string: built empty, released at scope exit.
class BSFixedStringLocal : public BSFixedString
{
public:
    BSFixedStringLocal() { BSFixedString_ctor_void(this); }
    ~BSFixedStringLocal() { BSFixedString_dtor(this); }
};

template <class T>
inline T NiAbs(T a)
{
    return a < 0 ? -a : a;
}

class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        w = arPoint.w;
        return *this;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 entry[3];
    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        entry[0] = arOther.entry[0];
        entry[1] = arOther.entry[1];
        entry[2] = arOther.entry[2];
        return *this;
    }
};

class NiTransform
{
public:
    NiTransform operator*(const NiTransform& arOther) const;
    NiTransform& operator=(const NiTransform& arOther)
    {
        m_Rotate = arOther.m_Rotate;
        m_fScale = arOther.m_fScale;
        m_Translate.x = arOther.m_Translate.x;
        m_Translate.y = arOther.m_Translate.y;
        m_Translate.z = arOther.m_Translate.z;
        return *this;
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& arMatrix) const;

    float w;
    float x;
    float y;
    float z;
};

class NiBound
{
public:
    NiPoint3 center;      // name is a guess
    float fRadius;        // name is a guess
};

class NiCamera;

class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiNode;

class NiAVObject
{
public:
    // Slots 0x00-0x10 are not used here.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    // Slots 0x28-0x178 are not used here.
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int auiFlags);

    static void* operator new(size_t uiSize)
    {
        return MemoryManager::Instance().Allocate(uiSize, 16, true);
    }

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;      // NiPointer<NiCollisionObject>, not used here
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiChildArraySize);
    // Slots 0x188-0x1c8 are not used here.
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    // NiTObjectArray<NiPointer<NiAVObject> > m_kChildren (24 bytes), not used here.
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

// NiObjectNET::SetName (not bound in the symbol map).
void NiObjectNET_SetName_NiObjectNET(NiAVObject* apObject, const BSFixedString& arName);

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abNoAllocate);
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};

namespace BSConnectPoint
{
bool GetNewName(const BSFixedString& arName, const char* apSuffix, BSFixedString& arNewName);

class Parent : public BSIntrusiveRefCounted
{
public:
    NiNode* FindParent(NiNode* apRoot, const char* apSuffix, NiNode* apAltSearchRoot) const;
    NiNode* FindOrCreateNode(NiNode* apRoot, const char* apSuffix, NiNode* apAltSearchRoot, void (*aAttachFunc)(NiAVObject*, NiNode*)) const;

    BSFixedString ParentName;
    BSFixedString Name;
    NiQuaternion Rot;
    NiPoint3 Pos;
    float fScale;
};

// src: PC_PDB_2019 0x141d66e10
NiNode* Parent::FindOrCreateNode(NiNode* apRoot, const char* apSuffix, NiNode* apAltSearchRoot, void (*aAttachFunc)(NiAVObject*, NiNode*)) const
{
    NiNode* pNode = 0;
    if (apRoot)
    {
        BSFixedStringLocal newName;
        GetNewName(Name, apSuffix, newName);

        NiAVObject* pObject = BSUtilities::GetObjectByName(apRoot, newName, true, true);
        if (!pObject && apAltSearchRoot)
            pObject = BSUtilities::GetObjectByName(apAltSearchRoot, newName, true, true);
        if (pObject)
            pNode = pObject->IsNode();

        if (!pNode)
        {
            pNode = new NiNode(0);
            NiObjectNET_SetName_NiObjectNET(pNode, Name);
            Rot.ToRotation(pNode->m_kLocal.m_Rotate);
            pNode->m_kLocal.m_Translate = Pos;
            pNode->m_kLocal.m_fScale = NiAbs(fScale);

            NiNode* pParent = FindParent(apRoot, apSuffix, apAltSearchRoot);
            if (aAttachFunc)
            {
                aAttachFunc(pNode, pParent);
                NiTransform newWorld = pParent->m_kWorld * pNode->m_kLocal;
                pNode->m_kWorld = newWorld;
            }
            else
            {
                pParent->AttachChild(pNode, true);
                NiUpdateData UpdateData;
                UpdateData.fTime = 0.0f;
                UpdateData.pCamera = 0;
                UpdateData.Flags = 0;
                UpdateData.RenderObjects = 0;
                UpdateData.FadeNodeDepth = 0;
                pParent->UpdateDownwardPass(UpdateData, 0);
            }
        }
    }
    return pNode;
}
}
}   // namespace ns_BSConnectPoint_Parent_FindOrCreateNode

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
extern const NiPoint3 NiPoint3_ZERO_2;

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
    Parent() throw() : refCount(0), Rot(NiQuaternion_IDENTITY), Pos(NiPoint3_ZERO_2), fScale(1.0f) {}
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

// @f4 0x141d677a0
namespace ns_BSConnectPoint_Parents_CreateObject {
class BSFixedString {
public:
    BSFixedString(const char*);
    const char* data;
};
extern unsigned int MemoryManager_Instance_uiinitFence, BSFixedString_QEmptyString_local_static_guard;
extern char MemoryManager_Instance_cbuffer[];
extern BSFixedString BSFurnitureMarkerNode_TagS, BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern void atexit_BSFixedString_QEmptyString_empty();
class MemoryManager {
public:
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    static MemoryManager* GetInstance() {
        if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(uint64_t, unsigned int, bool);
};
class NiExtraData : public NiObject {
public:
    NiExtraData(const BSFixedString&);
    const char* name;
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
extern BSFixedString BSConnectPoint_Parents_TagS;
class NiExtraDataNamed : public NiObject {};
namespace BSConnectPoint {
struct ParentArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ParentArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
class Parents : public NiExtraData {
public:
    ParentArray parents;
    Parents();
    virtual ~Parents();
    static NiObject* CreateObject();
};
}namespace BSConnectPoint {
inline Parents::Parents() : NiExtraData(BSConnectPoint_Parents_TagS) {}
}
void NiExtraData_SetName(NiExtraData*, const BSFixedString&);
// src: PC_PDB_2019 0x141d677a0
NiObject* BSConnectPoint::Parents::CreateObject() {
    void* storage = MemoryManager::GetInstance()->Allocate(sizeof(Parents), 0, false);
    Parents* node = storage ? new(storage) Parents : 0;
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new(&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    NiExtraData_SetName(node, BSFixedString_QEmptyString_empty);
    return node;
}
}   // namespace ns_BSConnectPoint_Parents_CreateObject

// @f4 0x141d678c0
namespace ns_BSConnectPoint_Parents_ctor_u_int_BSConnectPoint_Parent {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: PC_PDB_2019 BSFixedString
class BSFixedString {
public:
    const char* data;
};

// The name the connect point parents are stored under.
extern BSFixedString BSConnectPoint_Parents_TagS;

// Named data attached to a scene graph object.  src: PC_PDB_2019 NiExtraData, f4decomp_symbols.json (NiExtraData ctor)
class NiExtraData {
public:
    NiExtraData(const BSFixedString& arName);
    virtual ~NiExtraData();

    uint32_t m_uiRefCount;
    BSFixedString m_kName;
};

namespace BSConnectPoint {

// A point a part attaches to its parent at.  src: PC_PDB_2019 BSConnectPoint::Parent
class Parent {
public:
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    Parent(const Parent& arParent);

    uint32_t uiRefCount;
    BSFixedString ParentName;
    BSFixedString Name;
    float Rot[4];
    float Pos[3];
    float fScale;
};

// A BSTArray<BSTSmartPointer<Parent>> on the heap allocator.
struct Unknown_Array {
    Unknown_Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, 8);
    }

    void Add(Parent* apParent)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Parent** slot = static_cast<Parent**>(allocator.data) + index;
            if (slot) {
                *slot = apParent;
                if (apParent) {
                    _InterlockedIncrement(reinterpret_cast<long*>(&apParent->uiRefCount));
                }
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The parents of a connect point set.  src: PC_PDB_2019 BSConnectPoint::Parents
class Parents : public NiExtraData {
public:
    Parents(uint32_t auiParents, const Parent* apArray);
    virtual ~Parents();

    Unknown_Array pParentA;
};

// Builds the set from auiParents copies of the parents in apArray.  src: PC_PDB_2019 0x141d678c0
Parents::Parents(uint32_t auiParents, const Parent* apArray) : NiExtraData(BSConnectPoint_Parents_TagS)
{
    pParentA.Reserve(auiParents);
    for (uint32_t i = 0; i < auiParents; ++i) {
        pParentA.Add(new Parent(apArray[i]));
    }
}

}
}   // namespace ns_BSConnectPoint_Parents_ctor_u_int_BSConnectPoint_Parent

// @f4 0x141d67a30
namespace ns_BSConnectPoint_Parents_FindMatch_BSFixedString_char {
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
}   // namespace ns_BSConnectPoint_Parents_FindMatch_BSFixedString_char

// @f4 0x141d67b50
namespace ns_BSConnectPoint_Parents_FindMatch_BSConnectPoint_ConnectPointName {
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
}   // namespace ns_BSConnectPoint_Parents_FindMatch_BSConnectPoint_ConnectPointName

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

// @f4 0x141d6b950
namespace ns_BSConnectPoint_SkinAttach_KillOldBones {
class NiNode;
class NiAVObject;
class NiExtraData;
class BSFixedString;
class NiObjectNET {
public:
  virtual void ObjectMethod0();
  virtual void ObjectMethod1();
  virtual void ObjectMethod2();
  virtual void ObjectMethod3();
  virtual NiNode *IsNode() throw();
  virtual void ObjectMethod5();
  virtual void ObjectMethod6();
  virtual void ObjectMethod7();
  virtual void ObjectMethod8();
  virtual void ObjectMethod9();
  virtual void ObjectMethod10();
  virtual void ObjectMethod11();
  virtual void ObjectMethod12();
  virtual void ObjectMethod13();
  virtual void ObjectMethod14();
  virtual void ObjectMethod15();
  virtual void ObjectMethod16();
  virtual void ObjectMethod17();
  virtual void ObjectMethod18();
  virtual void ObjectMethod19();
  virtual void ObjectMethod20();
  virtual void ObjectMethod21();
  virtual void ObjectMethod22();
  virtual void ObjectMethod23();
  virtual void ObjectMethod24();
  virtual void ObjectMethod25();
  virtual void ObjectMethod26();
  virtual void ObjectMethod27();
  virtual void ObjectMethod28();
  virtual void ObjectMethod29();
  virtual void ObjectMethod30();
  virtual void ObjectMethod31();
  virtual void ObjectMethod32();
  virtual void ObjectMethod33();
  virtual void ObjectMethod34();
  virtual void ObjectMethod35();
  virtual void ObjectMethod36();
  virtual void ObjectMethod37();
  virtual void ObjectMethod38();
  virtual void ObjectMethod39();
  virtual void ObjectMethod40();
  virtual void ObjectMethod41();
  virtual void ObjectMethod42();
  virtual void ObjectMethod43();
  virtual void ObjectMethod44();
  virtual void ObjectMethod45();
  virtual void ObjectMethod46();
  virtual void ObjectMethod47();
  virtual void ObjectMethod48();
  virtual void ObjectMethod49();
  virtual void ObjectMethod50();
  virtual void ObjectMethod51();
  virtual void ObjectMethod52();
  virtual void ObjectMethod53();
  virtual void ObjectMethod54();
  virtual void ObjectMethod55();
  virtual void ObjectMethod56();
  virtual void ObjectMethod57();
  virtual void ObjectMethod58();
  virtual void ObjectMethod59();
  virtual void ObjectMethod60();
  virtual void DetachChild(NiAVObject *apChild) throw();
  NiExtraData *GetExtraData(const BSFixedString &kKey) const throw();
};
class NiAVObject : public NiObjectNET {
public:
  char objectData[0x28 - sizeof(NiObjectNET)];
  NiNode *m_pkParent;
};
class NiNode : public NiAVObject {
public:
  char nodeData[0x134 - sizeof(NiAVObject)];
  unsigned short m_usChildCount;
};
extern BSFixedString BSConnectPoint_Parents_TagS;

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate() throw();
};
struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
class BoneArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BoneArray(unsigned reserve) throw() {
    BSTArrayBase_ctor(this);
    InitialReserve(reserve);
  }
  void InitialReserve(unsigned reserve) throw() {
    ScrapFunctor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &functor, reserve, sizeof(NiAVObject *));
  }
  ~BoneArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
extern bool bhkUtilFunctions_RecalcPhysicsSystem_BSScrapArray_NiAVObject(const BoneArray &arArray) throw();

struct BSFlattenedBoneRef {
  NiAVObject *pObject;
  int iIndex;
};
struct KillEntry {
  NiAVObject *key;
  BSFlattenedBoneRef value;
  KillEntry *next;
};
struct KillMap {
  char header[0xc];
  unsigned capacity;
  char storage[0x2020 - 0x10];
  KillEntry *entries;
  struct iterator {
    KillEntry *cur, *end;
    iterator(KillEntry *c, KillEntry *e) : cur(c), end(e) {}
    KillEntry &operator*() const { return *cur; }
    bool AtEmpty() const { return cur < end && !cur->next; }
    void operator++() {
      do
        ++cur;
      while (cur < end && !cur->next);
    }
    bool operator!=(const iterator &rhs) const { return cur != rhs.cur; }
  };
  iterator begin() const {
    iterator it(0, 0);
    if (entries) {
      it.end = entries + capacity;
      it.cur = entries;
      while (it.AtEmpty())
        ++it.cur;
    }
    return it;
  }
  iterator end() const {
    KillEntry *last = entries ? entries + capacity : 0;
    return iterator(last, last);
  }
};

namespace BSConnectPoint {
class SkinAttach;
}
struct KillBoneFunctor {
  BSConnectPoint::SkinAttach *pThis;
  BoneArray &physicsBoneA;
};
struct CollectBoneFunctor {
  KillBoneFunctor *pOuter;
  NiNode **ppTarget;
  BoneArray &physicsBoneA;
};
extern void NiNode_ForEachChild_lambda_c6a322de(NiAVObject *apRoot, const CollectBoneFunctor &arFunctor) throw();

namespace BSConnectPoint {
class SkinAttach {
public:
  KillMap kKillMap;
  void *spOriginData;
  NiNode *KillOldBones(NiNode *apSource, bool &arbKeptAnyBones);
};

// src: PC_PDB_2019 0x141d6b950
NiNode *SkinAttach::KillOldBones(NiNode *apSource, bool &arbKeptAnyBones) {
  BoneArray physicsBoneA(64);
  arbKeptAnyBones = true;
  {
    KillBoneFunctor kill = {this, physicsBoneA};
    for (KillEntry &entry : kKillMap) {
      NiAVObject *pOld = entry.key;
      if (pOld) {
        NiNode *pOldNode = pOld->IsNode();
        if (pOldNode && entry.value.iIndex < 0) {
          NiNode *pNewNode = entry.value.pObject->IsNode();
          if (pNewNode) {
            CollectBoneFunctor collect = {&kill, &pNewNode, kill.physicsBoneA};
            NiNode_ForEachChild_lambda_c6a322de(pOldNode, collect);
          }
        }
        NiNode *pParent = pOld->m_pkParent;
        if (pParent)
          pParent->DetachChild(pOld);
      }
    }
  }
  if (!apSource->m_usChildCount && !apSource->GetExtraData(BSConnectPoint_Parents_TagS)) {
    NiNode *pParent = apSource->m_pkParent;
    pParent->DetachChild(apSource);
    apSource = pParent;
    arbKeptAnyBones = false;
  }
  if (physicsBoneA.size)
    bhkUtilFunctions_RecalcPhysicsSystem_BSScrapArray_NiAVObject(physicsBoneA);
  return apSource;
}
} // namespace BSConnectPoint
}   // namespace ns_BSConnectPoint_SkinAttach_KillOldBones
