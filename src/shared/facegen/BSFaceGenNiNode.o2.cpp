// Functions of shared/facegen/BSFaceGenNiNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x140685150
namespace ns_lambda_3917b636_operator_call_BSFaceGenNiNode {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_BSFaceGenNiNode(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BSFaceGenNiNode

// @f4 0x1406851a0
namespace ns_lambda_4b841932_operator_call_BSFaceGenNiNode {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_BSFaceGenNiNode(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BSFaceGenNiNode

// @f4 0x1406852d0
namespace ns_BSFaceGenNiNode_CopyMembers {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& ptr)
    {
        return operator=(ptr.m_pObject);
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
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
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCloningProcess;
class NiNode;

class NiObjectNET : public NiRefObject
{
public:
    const char* m_kName;
    void* m_spControllers;
    void* pExtra;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// NiTObjectArray<NiPointer<NiAVObject> >
class NiAVObjectArray
{
public:
    virtual ~NiAVObjectArray();

    NiPointer<NiAVObject>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    void CopyMembers(NiNode* apDest, NiCloningProcess& arCloneData);

    NiAVObjectArray m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSFaceGenAnimationData : public NiRefObject
{
};

namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    template <class TRAITS>
    class EntryDB;

    template <class TRAITS, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs;
    };

    template <class T, class ARGS>
    class Entry
    {
    public:
        void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }

        void* pNext;
        unsigned int uiState;
        unsigned int uiRefCount;
    };

    // A counted handle to a resource entry. Assigning a raw entry pointer takes over a reference the caller
    // already added.
    template <class T, class DB>
    class RHandleType
    {
    public:
        RHandleType& operator=(const RHandleType& arRHS)
        {
            T* pEntry = arRHS.pEntry;
            if (pEntry)
                pEntry->IncRef();
            return operator=(pEntry);
        }

        RHandleType& operator=(T* apEntry);

        T* pEntry;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

class BSFaceGenNiNode : public NiNode
{
public:
    void CopyMembers(BSFaceGenNiNode* apDest, NiCloningProcess& arCloneData);

    NiMatrix3 BaseRotation;
    NiPointer<BSFaceGenAnimationData> spAnimationData;
    float fLastTime;
    unsigned short usFlags;
    BSResource::RHandleType<ModelEntry, ModelDB> SourceModel;
};

// src: PC_PDB_2019 0x1406852d0
void BSFaceGenNiNode::CopyMembers(BSFaceGenNiNode* apDest, NiCloningProcess& arCloneData)
{
    if (!apDest)
        return;

    NiNode::CopyMembers(apDest, arCloneData);
    apDest->spAnimationData = spAnimationData;
    apDest->BaseRotation = BaseRotation;
    apDest->usFlags = usFlags;
    apDest->fLastTime = fLastTime;
    if (SourceModel.pEntry)
        apDest->SourceModel = SourceModel;
}
}   // namespace ns_BSFaceGenNiNode_CopyMembers

// @f4 0x140685420
namespace ns_BSFaceGenNiNode_ctor {
extern __declspec(align(16)) const float NiMatrix3_IDENTITY[4];
extern __declspec(align(16)) const float NiMatrix3_IDENTITY_m_pEntry_1_v_x[4];
extern __declspec(align(16)) const float NiMatrix3_IDENTITY_m_pEntry_2_v_x[4];

struct Matrix_140685420 {
    Matrix_140685420()
    {
        _mm_store_ps(entry[0], _mm_load_ps(NiMatrix3_IDENTITY));
        _mm_store_ps(entry[1], _mm_load_ps(NiMatrix3_IDENTITY_m_pEntry_1_v_x));
        _mm_store_ps(entry[2], _mm_load_ps(NiMatrix3_IDENTITY_m_pEntry_2_v_x));
    }

    __declspec(align(16)) float entry[3][4];
};

extern bool bFacegenDisableMorphs_uValue_str;

struct AnimationPointer_140685420 {
    AnimationPointer_140685420() : object(0) {}

    void* object;
};

struct ModelHandle_140685420 {
    ModelHandle_140685420() : entry(0) {}

    void* entry;
};

// src: PC_PDB_2019 0x141b98920
class NiNode {
public:
    NiNode(uint32_t childCount);  // src: PC_PDB_2019 0x141b98920
    virtual ~NiNode(); // src: PC_PDB_2019 0x141b989c0

    char unk08[0x138];
};

// src: RTTI
class BSFaceGenNiNode : public NiNode {
public:
    BSFaceGenNiNode();

    Matrix_140685420 BaseRotation;
    AnimationPointer_140685420 spAnimationData;
    float fLastTime;
    uint16_t usFlags;
    ModelHandle_140685420 SourceModel;
};

// src: PC_PDB_2019 0x140685420
BSFaceGenNiNode::BSFaceGenNiNode()
    : NiNode(0),
      fLastTime(-1.0f),
      usFlags((bFacegenDisableMorphs_uValue_str ? 0x80 : 0) | 0xc)
{
}
}   // namespace ns_BSFaceGenNiNode_ctor

// @f4 0x1406854b0
namespace ns_BSFaceGenNiNode_dtor {
class NiAVObject;

class NiMatrix3 { public: float m[9]; };

class NiRefObject {

public:

    virtual ~NiRefObject();

    virtual void DeleteThis();

    volatile long m_uiRefCount;

};

template <class T> class NiPointer {

public:

    T* m_pObject;

    ~NiPointer() {

        T* p = m_pObject;

        if (p) {

            uint32_t newRefCount = _InterlockedDecrement(&p->m_uiRefCount);

            if (newRefCount == 0)

                p->DeleteThis();

        }

    }

};

class BSFaceGenAnimationData : public NiRefObject {

public:

    ~BSFaceGenAnimationData();

};

class NiNode {

public:

    virtual ~NiNode();

    uint8_t unk008[0x138];

};

class DoClearMorphingData {

public:

    uint8_t unk0;

};

namespace BSVisit {

    enum BSVisitControl { BSVC_CONTINUE = 0, BSVC_SKIP = 1, BSVC_STOP = 2 };

    template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, F& arFunctor);

}

namespace BSModelDB { struct DBTraits {}; }

namespace BSResource {

    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits { struct CArgs {}; };

    template <class T, class A> class Entry {};

    struct EntryDBBaseUtil {

        static bool ReleaseEntryAction(EntryBase* apEntry);

    };

    template <class T> class EntryQueue {

    public:

        void* pHead;

        void* pTail;

        uint32_t uiCount;

        void Push(T* apEntry);

    };

}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

namespace BSResource {

    template <class T, uint32_t N> class EntryBucketQueue {

    public:

        EntryQueue<T> Buckets[N];

        volatile uint32_t uiStep;

        // Puts the entry in the bucket before the current step.

        void Push(T* apEntry) {

            const size_t ruiPrev = uiStep + (N - 1);

            Buckets[ruiPrev & (N - 1)].Push(apEntry);

        }

    };

    template <> class EntryDB<BSModelDB::DBTraits> {

    public:

        uint8_t unk000[0x88700];

        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;

    };

}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_4;

namespace BSResource {

    template <class T, class DB> class RHandleType {

    public:

        T* pEntry;

        ~RHandleType() {

            T* p = this->pEntry;

            if (p) {

                DB* pDB = BSTSingletonSDMBase_pinstanceS_4;

                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)p)) {

                    pDB->ReleaseQueue.Push(p);

                }

            }

        }

    };

}

class BSFaceGenNiNode : public NiNode {

public:

    __declspec(nothrow) virtual ~BSFaceGenNiNode();

    NiMatrix3 BaseRotation;

    uint8_t unk164[0xc];

    NiPointer<BSFaceGenAnimationData> spAnimationData;

    float fLastTime;

    uint16_t usFlags;

    BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > SourceModel;

};

// src: PC_PDB_2019 0x1406854b0

BSFaceGenNiNode::~BSFaceGenNiNode() {

    DoClearMorphingData kClear;

    BSVisit::TraverseScenegraphGeometries<DoClearMorphingData>((NiAVObject*)this, kClear);

}
}   // namespace ns_BSFaceGenNiNode_dtor

// @f4 0x140685560
namespace ns_BSFaceGenNiNode_SetAnimationData {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x170.  src: reasoned name
struct Holder {
    char unknown000[0x170];
    RefObject* object;

    void BSFaceGenNiNode_SetAnimationData(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSFaceGenNiNode_SetAnimationData(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSFaceGenNiNode_SetAnimationData

// @f4 0x1406855a0
namespace ns_BSFaceGenNiNode_SetBaseRotation {
// One row of a rotation (four floats).
struct M55A0Row {
    float x;   // 00
    float y;   // 04
    float z;   // 08
    float w;   // 0C

    void Set(float newX, float newY, float newZ, float newW)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }

    M55A0Row& operator=(const M55A0Row& other)
    {
        Set(other.x, other.y, other.z, other.w);
        return *this;
    }
};

// A rotation matrix (three rows).
struct M55A0Matrix {
    M55A0Row rows[3];   // 00
};

// The object whose rotation is set.
struct M55A0Object {
    char unk000[0x30];          // 000
    M55A0Matrix current;        // 030
    char unk060[0xE0];          // 060
    M55A0Matrix target;         // 140
    char unk170[0x0C];          // 170
    uint16_t flags;             // 17C (bit 3: rotation set)
};

// src: reasoned name (sets an object's rotation; the real name is not known yet).
// Stores the rotation as the target, marks it set and makes it the current rotation too.
void BSFaceGenNiNode_SetBaseRotation(M55A0Object* object, const M55A0Matrix* rotation)
{
    object->target = *rotation;
    object->flags |= 8;
    object->current = object->target;
}
}   // namespace ns_BSFaceGenNiNode_SetBaseRotation

// @f4 0x1406856d0
namespace ns_BSFaceGenNiNode_UpdateDownwardPass {
// Updates the face node downward: its morphs first unless it is culled, then as any node.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class NiUpdateData;

// src: RTTI (NiAVObject); flags and GetAppCulled after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();

    bool GetAppCulled() const { return flags & 1; }

    unsigned char unknown008[0x100];
    uint64_t flags;   // 108
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject
{
public:
    void NiNode_UpdateDownwardPass(NiUpdateData& data, uint32_t flags);   // NiNode's UpdateDownwardPass
};

// src: RTTI (BSFaceGenNiNode)
class BSFaceGenNiNode : public NiNode
{
public:
    void BSFaceGenNiNode_UpdateDownwardPass(NiUpdateData& data, uint32_t updateFlags);   // UpdateDownwardPass (src: CommonLibF4 NiAVObject.h, slot 30)
    void BSFaceGenNiNode_UpdateMorphing(NiUpdateData& data);                          // updates the morphs
};

void BSFaceGenNiNode::BSFaceGenNiNode_UpdateDownwardPass(NiUpdateData& data, uint32_t updateFlags)
{
    if (!GetAppCulled())
        BSFaceGenNiNode_UpdateMorphing(data);
    NiNode::NiNode_UpdateDownwardPass(data, updateFlags);
}
}   // namespace ns_BSFaceGenNiNode_UpdateDownwardPass

// @f4 0x140685870
namespace ns_BSFaceGenNiNode_FixSkinInstances_NiNode_BSTriShape_bool {
extern unsigned char BSTScatterTableKernel_deadbeef_144[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(unsigned char* a, unsigned int* b);
extern void* MemoryManager_GetThreadScrapHeap(unsigned char* a);
extern void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, unsigned int alignment);
extern void BSFaceGenNiNode_FixSkinInstances_BSFaceGenNiNode(void* self, void* root, void* tri, void* map, bool warn);
extern void BSTScatterTableBase_dtor_BSFaceGenNiNode(void* base);

// Entry in the scatter table: the key and value precede the chain link.
struct ScatterEntry
{
    void* key;
    void* value;
    ScatterEntry* pNext;
};

// Shared scatter-table header, followed by the scrap allocator in the map.
struct ScatterBase
{
    uint32_t reserved;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    ScatterEntry* pTable;
};

struct BoneMap
{
    void* allocator;
    ScatterBase base;

    explicit BoneMap(uint32_t minSize)
    {
        uint32_t size = 1;
        uint32_t maxShift = 31;
        while (size < minSize && maxShift--)
            size <<= 1;
        base.uiSize = size;
        base.uiFree = size;
        base.uiLastFree = size;
        base.pTerminator = (void*)BSTScatterTableKernel_deadbeef_144;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        base.pThreadScrapHeap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
        void* table = ScrapHeap_Allocate_u_int64_u_int64(base.pThreadScrapHeap, (size_t)base.uiSize * sizeof(ScatterEntry), 16);
        base.pTable = (ScatterEntry*)table;
        if (table)
        {
            uint32_t count = base.uiSize;
            if (count)
            {
                ScatterEntry* entry = (ScatterEntry*)table;
                do
                {
                    entry->pNext = 0;
                    ++entry;
                } while (--count);
            }
        }
    }
};

// src: PC_PDB_2019 0x140685870
struct NiNode;
struct BSTriShape;
struct BSFaceGenNiNode
{
    void FixSkinInstances(NiNode* apRoot, BSTriShape* apTri, bool abWarnOnFail);
};

void BSFaceGenNiNode::FixSkinInstances(NiNode* apRoot, BSTriShape* apTri, bool abWarnOnFail)
{
    BoneMap boneMap(0x80);

    BSFaceGenNiNode_FixSkinInstances_BSFaceGenNiNode(this, apRoot, apTri, &boneMap, abWarnOnFail);
    BSTScatterTableBase_dtor_BSFaceGenNiNode(&boneMap.base);
}
}   // namespace ns_BSFaceGenNiNode_FixSkinInstances_NiNode_BSTriShape_bool

// @f4 0x140685980
namespace ns_BSFaceGenNiNode_FixSkinInstances_BSFaceGenNiNode {
// addr: 0x140685980
// src: public symbol name, PC_PDB_2019 0x140685980
// BSFaceGenNiNode::FixSkinInstances(apRoot, apTri, arBoneMap, abWarnOnFail)

class NiNode_140685980;
class NiAVObject_140685980;
class NiExtraData_140685980;
class BoneMap_140685980;

struct BSFixedString_140685980
{
    void* pData;
};

extern BSFixedString_140685980 BSFaceGenModelExtraData_sTag;

enum ForEachResult_140685980
{
    kStop_140685980 = 0,
    kContinue_140685980 = 1
};

struct BoneArray_140685980
{
    NiAVObject_140685980** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    NiAVObject_140685980** range(NiAVObject_140685980**& e) { uint32_t n = size; NiAVObject_140685980** b = 0; if (n) b = data; e = 0; if (n) e = data + n; return b; }
};

class BSFaceGenNiNode_140685980;

struct BSSkinInstance_140685980
{
    char pad00[0x10];
    BoneArray_140685980 kBones;             // 0x10
    char pad28[0x20];
    BSFaceGenNiNode_140685980* pRootParent; // 0x48
};

// captures of the per-bone functor
struct FixSkinLambda_140685980
{
    NiExtraData_140685980** ppExtra;
    int* piIndex;
    BoneMap_140685980* pBoneMap;
    NiNode_140685980** ppRoot;
    BSSkinInstance_140685980** ppSkin;
};

ForEachResult_140685980 lambda_2e2ed5c7_operator_call(FixSkinLambda_140685980* apThis, NiAVObject_140685980*& arBone);

class BSTriShape_140685980
{
public:
    // NiObjectNET::GetExtraData
    NiExtraData_140685980* NiObjectNET_GetExtraData(const BSFixedString_140685980& arName) const;
    char pad00[0x140];
    BSSkinInstance_140685980* pSkin;        // 0x140
};

class BSFaceGenNiNode_140685980
{
public:
    void BSFaceGenNiNode_FixSkinInstances_BSFaceGenNiNode(NiNode_140685980* apRoot, BSTriShape_140685980* apTri, BoneMap_140685980& arBoneMap, bool abWarnOnFail);
};

void BSFaceGenNiNode_140685980::BSFaceGenNiNode_FixSkinInstances_BSFaceGenNiNode(NiNode_140685980* apRoot, BSTriShape_140685980* apTri, BoneMap_140685980& arBoneMap, bool abWarnOnFail)
{
    if (apTri)
    {
        BSSkinInstance_140685980* pskin = apTri->pSkin;
        if (pskin)
        {
            int I = 0;
            NiExtraData_140685980* pextra = apTri->NiObjectNET_GetExtraData(BSFaceGenModelExtraData_sTag);
            FixSkinLambda_140685980 kFunctor;
            kFunctor.ppExtra = &pextra;
            kFunctor.piIndex = &I;
            kFunctor.pBoneMap = &arBoneMap;
            kFunctor.ppRoot = &apRoot;
            kFunctor.ppSkin = &pskin;
            NiAVObject_140685980** pEnd;
            NiAVObject_140685980** it = pskin->kBones.range(pEnd);
            for (; it != pEnd; ++it)
            {
                if (lambda_2e2ed5c7_operator_call(&kFunctor, *it) != kContinue_140685980)
                {
                    break;
                }
            }
            pskin->pRootParent = this;
        }
    }
}
}   // namespace ns_BSFaceGenNiNode_FixSkinInstances_BSFaceGenNiNode

// @f4 0x140685c80
namespace ns_BSFaceGenNiNode_ApplyFacialMorphs {
// The morph weights of a face (54 of them, from +0x18).
struct FaceMorphWeights {
    char unk00[0x18];       // 00
    float weights[0x36];    // 18

    // A weight, or zero past the end.
    float Get(uint32_t index) const { return index < 0x36 ? weights[index] : 0.0f; }
};

// The face being morphed: its weights at +0x170.
struct FaceMorphSource {
    char unk000[0x170];             // 000
    FaceMorphWeights* morphs;       // 170
};

// The morph target: what is applied and where.
struct FaceMorphTarget {
    void* unk00;            // 00
    char unk08[0x18];       // 08
    void* target;           // 20
};

void BSFaceGenMorphDataHead_ApplyMorphs(void* target, int64_t count, const uint32_t* indices, const float* weights, void* unk);  // applies morphs

// src: reasoned name (applies a face's active morphs; the real name is not known yet).
// Collects the morphs whose weight is above zero and at most one, then applies them to the target.
void BSFaceGenNiNode_ApplyFacialMorphs(FaceMorphSource* source, FaceMorphTarget* target)
{
    uint32_t indices[0x36];
    float weights[0x36];
    uint32_t* index = indices;
    float* weight = weights;
    for (uint32_t i = 0; i < 0x36; ++i) {
        const float value = source->morphs->Get(i);
        if (value > 0.0f && !(value > 1.0f)) {
            *index++ = i;
            *weight++ = value;
        }
    }
    BSFaceGenMorphDataHead_ApplyMorphs(target->target, index - indices, indices, weights, target->unk00);
}
}   // namespace ns_BSFaceGenNiNode_ApplyFacialMorphs

// @f4 0x140685e30
namespace ns_BSFaceGenNiNode_ApplyMorphToChildren {
class BSTriShape;

class BSFaceGenMorphDataHead
{
public:
    void ApplyMorphs(unsigned int aeCount, unsigned int* apWhich, float* apValues, BSTriShape* apTri);
};

namespace BSFaceGenUtils
{
    BSFaceGenMorphDataHead* GetFaceGenMorphDataHead(BSTriShape* apTri);
}

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual BSTriShape* AsTriShape();   // 0x50
};

class NiNode
{
public:
    char pad[0x128];
    NiAVObject** m_children;    // 0x128
    unsigned short m_capacity;  // 0x130
    unsigned short m_size;      // 0x132
};

class BSFaceGenNiNode : public NiNode
{
public:
    void ApplyMorphToChildren(unsigned int aeWhich, float afModifierValue);
};

// src: PC_PDB_2019 0x140685e30
void BSFaceGenNiNode::ApplyMorphToChildren(unsigned int aeWhich, float afModifierValue)
{
    unsigned int count = m_size;
    for (unsigned int i = 0; i < count; i++) {
        NiAVObject* child = m_children[i];
        if (child) {
            BSTriShape* tri = child->AsTriShape();
            if (tri) {
                BSFaceGenMorphDataHead* head = BSFaceGenUtils::GetFaceGenMorphDataHead(tri);
                if (head)
                    head->ApplyMorphs(1, &aeWhich, &afModifierValue, tri);
            }
        }
    }
}
}   // namespace ns_BSFaceGenNiNode_ApplyMorphToChildren

// @f4 0x140685ed0
namespace ns_BSFaceGenNiNode_QMorphLoaded {
extern "C" void* BSFaceGenUtils_GetFaceGenMorphDataHead(void* self);
extern "C" bool BSFaceGenMorphDataHead_MorphExists(void* self, uint8_t a);

struct Cls_140685ed0 {
    uint8_t unk00[0x128];
    void** unk128;
    uint8_t unk130[2];
    uint16_t unk132;
};

extern "C" bool BSFaceGenNiNode_QMorphLoaded(Cls_140685ed0* self, uint8_t a)
{
    uint32_t count = self->unk132;
    bool found = false;
    uint32_t i = 0;
    if (count != 0) {
        do {
            void* ptr = self->unk128[i];
            if (ptr != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(ptr);
                void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0xa])(ptr);
                if (r != nullptr) {
                    void* r2 = BSFaceGenUtils_GetFaceGenMorphDataHead(r);
                    if (r2 != nullptr) {
                        if (BSFaceGenMorphDataHead_MorphExists(r2, a)) {
                            i = count;
                            found = true;
                        }
                    }
                }
            }
            ++i;
        } while (i < count);
    }
    return found;
}
}   // namespace ns_BSFaceGenNiNode_QMorphLoaded

// @f4 0x140685f80
namespace ns_BSFaceGenNiNode_ResetFaceBaseMorphData {
struct Object_140685f80 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void* unk48();
    virtual void* unk50();
};

struct Table_140685f80 {
    uint8_t unk000[0x128];
    Object_140685f80** entries;
    uint8_t unk130[0x2];
    uint16_t count;
};

extern uint8_t BSFaceGenBaseMorphExtraData_sTag;

void* BSFaceGenUtils_GetFaceGenMorphDataHead(void* object);
void* NiObjectNET_GetExtraData(void* object, void* type);
void BSFaceGenBaseMorphExtraData_ResetAllBaseVertices(void* target, void* source);

void BSFaceGenNiNode_ResetFaceBaseMorphData(Table_140685f80* table)
{
    uint16_t count = table->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        Object_140685f80* entry = table->entries[i];
        if (entry == 0)
            continue;

        void* something = entry->unk50();
        if (something == 0)
            continue;

        void* found = BSFaceGenUtils_GetFaceGenMorphDataHead(something);
        if (found == 0)
            continue;

        void* typed = NiObjectNET_GetExtraData(something, &BSFaceGenBaseMorphExtraData_sTag);
        if (typed == 0)
            continue;

        BSFaceGenBaseMorphExtraData_ResetAllBaseVertices(typed, something);
    }
}
}   // namespace ns_BSFaceGenNiNode_ResetFaceBaseMorphData
