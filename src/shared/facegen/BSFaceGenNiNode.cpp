// Functions of shared/facegen/BSFaceGenNiNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "shared/ChainTarget.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/NiTNewInterface.h"
#include "shared/OwnerStandIn.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "NiExtraData.h"
#include "types/NiCloningProcess.h"
#include "types/NiNode.h"
#include "types/BSTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/ScrapHeap.h"
#include "types/BSFaceGenModel.h"
#include "types/NiRTTI.h"
#include "types/NiAlphaProperty.h"
#include "enums/BSVisit.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSResource_RHandleType_Entry_TriData.h"

// @f4 0x140685150  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenNiNode_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenNiNode_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BSFaceGenNiNode_lambda_3917b636_operator_call

// @f4 0x1406851a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenNiNode_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BSFaceGenNiNode_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BSFaceGenNiNode_lambda_4b841932_operator_call

// @f4 0x1406852d0  shared/facegen/BSFaceGenNiNode.cpp:456
namespace ns_BSFaceGenNiNode_CopyMembers {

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


class NiNode;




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
        void IncRef() { _InterlockedIncrement((long*)&Ctrl); }

        void* pNext;
        unsigned int NameID_uiDir;
        unsigned int Ctrl;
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

// @f4 0x140685420  shared/facegen/BSFaceGenNiNode.cpp:93
namespace ns_BSFaceGenNiNode_ctor {
extern __declspec(align(16)) const float NiMatrix3_IDENTITY[4];
extern __declspec(align(16)) const float NiMatrix3_IDENTITY_m_pEntry_1_v_x[4];
extern __declspec(align(16)) const float NiMatrix3_IDENTITY_m_pEntry_2_v_x[4];

struct NiMatrix3 {
    NiMatrix3()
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

    NiMatrix3 BaseRotation;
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

// @f4 0x1406854b0  shared/facegen/BSFaceGenNiNode.cpp:99
namespace ns_BSFaceGenNiNode_dtor {

class NiMatrix3 { public: float m[9]; };



class BSFaceGenAnimationData : public NiRefObject {

public:

    ~BSFaceGenAnimationData();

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

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource {

    template <class T, class DB> class RHandleType {

    public:

        T* pEntry;

        ~RHandleType() {

            T* p = this->pEntry;

            if (p) {

                DB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;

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

    BSVisit::TraverseScenegraphGeometries<DoClearMorphingData>(this, kClear);

}
}   // namespace ns_BSFaceGenNiNode_dtor

// @f4 0x140685560  shared/facegen/BSFaceGenNiNode.cpp:105
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long m_uiRefCount;
};

// An object holding a counted pointer at +0x170.  src: reasoned name
struct Holder {
    char unknown000[0x170];
    RefObject* spAnimationData;

    void BSFaceGenNiNode_SetAnimationData(RefObject* apData);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSFaceGenNiNode_SetAnimationData(RefObject* apData)
{
    RefObject* old = spAnimationData;
    if (old != apData) {
        if (apData)
            _InterlockedIncrement(&apData->m_uiRefCount);
        spAnimationData = apData;
        if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
}

// @f4 0x1406855a0  shared/facegen/BSFaceGenNiNode.cpp:113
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
    M55A0Row m_pEntry[3];   // 00
};

// The object whose rotation is set.
struct M55A0Object {
    char unk000[0x30];          // 000
    M55A0Matrix m_kLocal_m_Rotate;        // 030
    char unk060[0xE0];          // 060
    M55A0Matrix BaseRotation;         // 140
    char unk170[0x0C];          // 170
    uint16_t usFlags;             // 17C (bit 3: rotation set)
};

// src: reasoned name (sets an object's rotation; the real name is not known yet).
// Stores the rotation as the target, marks it set and makes it the current rotation too.
void BSFaceGenNiNode_SetBaseRotation(M55A0Object* object, const M55A0Matrix* aRot)
{
    object->BaseRotation = *aRot;
    object->usFlags |= 8;
    object->m_kLocal_m_Rotate = object->BaseRotation;
}

// @f4 0x1406856d0  shared/facegen/BSFaceGenNiNode.cpp:430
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

void BSFaceGenNiNode::BSFaceGenNiNode_UpdateDownwardPass(NiUpdateData& UpdateData, uint32_t auiFlags)
{
    if (!GetAppCulled())
        BSFaceGenNiNode_UpdateMorphing(UpdateData);
    NiNode::NiNode_UpdateDownwardPass(UpdateData, auiFlags);
}
}   // namespace ns_BSFaceGenNiNode_UpdateDownwardPass

// @f4 0x140685870  shared/facegen/BSFaceGenNiNode.cpp:569
namespace ns_BSFaceGenNiNode_FixSkinInstances_BSTriShape {
extern unsigned char BSTScatterTableKernel_deadbeef_NiAVObject_BSTScatterTableScrapAllocator[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(unsigned char* a, unsigned int* b);
extern void* MemoryManager_GetThreadScrapHeap(unsigned char* a);
extern void* ScrapHeap_Allocate(void* heap, size_t size, unsigned int alignment);
extern void BSFaceGenNiNode_FixSkinInstances_BSTScrapHashMap(void* self, void* root, void* tri, void* map, bool warn);
extern void BSTScatterTableBase_dtor_NiAVObject_BSTScatterTableScrapAllocator(void* base);

// Entry in the scatter table: the key and value precede the chain link.
struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr
{
    void* Key;
    void* Value;
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pNext;
};

// Shared scatter-table header, followed by the scrap allocator in the map.
struct BSTDefaultScrapScatterTable_BSFixedString_NiAVObject_ptr
{
    uint32_t reserved;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pTable;
};

struct BoneMap
{
    void* allocator;
    BSTDefaultScrapScatterTable_BSFixedString_NiAVObject_ptr base;

    explicit BoneMap(uint32_t minSize)
    {
        uint32_t size = 1;
        uint32_t maxShift = 31;
        while (size < minSize && maxShift--)
            size <<= 1;
        base.uiSize = size;
        base.uiFree = size;
        base.uiLastFree = size;
        base.pTerminator = BSTScatterTableKernel_deadbeef_NiAVObject_BSTScatterTableScrapAllocator;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        base.pThreadScrapHeap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
        void* table = ScrapHeap_Allocate(base.pThreadScrapHeap, (size_t)base.uiSize * sizeof(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr), 16);
        base.pTable = (BSTScatterTableEntry_BSFixedString_NiAVObject_ptr*)table;
        if (table)
        {
            uint32_t count = base.uiSize;
            if (count)
            {
                BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* entry = (BSTScatterTableEntry_BSFixedString_NiAVObject_ptr*)table;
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
struct BSFaceGenNiNode
{
    void FixSkinInstances(NiNode* apRoot, BSTriShape* apTri, bool abWarnOnFail);
};

void BSFaceGenNiNode::FixSkinInstances(NiNode* apRoot, BSTriShape* apTri, bool abWarnOnFail)
{
    BoneMap boneMap(0x80);

    BSFaceGenNiNode_FixSkinInstances_BSTScrapHashMap(this, apRoot, apTri, &boneMap, abWarnOnFail);
    BSTScatterTableBase_dtor_NiAVObject_BSTScatterTableScrapAllocator(&boneMap.base);
}
}   // namespace ns_BSFaceGenNiNode_FixSkinInstances_BSTriShape

// @f4 0x140685980  shared/facegen/BSFaceGenNiNode.cpp:580
namespace ns_BSFaceGenNiNode_FixSkinInstances_BSTScrapHashMap {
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

struct BSTArray_NiAVObject_ptr
{
    NiAVObject_140685980** pBuffer;
    uint32_t iAllocSize;
    uint32_t pad0c;
    uint32_t iSize;

    NiAVObject_140685980** range(NiAVObject_140685980**& e) { uint32_t n = iSize; NiAVObject_140685980** b = 0; if (n) b = pBuffer; e = 0; if (n) e = pBuffer + n; return b; }
};

class BSFaceGenNiNode;

struct Instance
{
    char pad00[0x10];
    BSTArray_NiAVObject_ptr BoneA;             // 0x10
    char pad28[0x20];
    BSFaceGenNiNode* pRootParent; // 0x48
};

// captures of the per-bone functor
struct FixSkinLambda_140685980
{
    NiExtraData_140685980** pextra;
    int* I;
    BoneMap_140685980* arBoneMap;
    NiNode_140685980** apRoot;
    Instance** pskin;
};

ForEachResult_140685980 BSFaceGenNiNode_lambda_2e2ed5c7_operator_call(FixSkinLambda_140685980* apThis, NiAVObject_140685980*& arBone);

class BSTriShape
{
public:
    // NiObjectNET::GetExtraData
    NiExtraData_140685980* NiObjectNET_GetExtraData(const BSFixedString_140685980& arName) const;
    char pad00[0x140];
    Instance* spSkinInstance;        // 0x140
};

class BSFaceGenNiNode
{
public:
    void BSFaceGenNiNode_FixSkinInstances_BSTScrapHashMap(NiNode_140685980* apRoot, BSTriShape* apTri, BoneMap_140685980& arBoneMap, bool abWarnOnFail);
};

void BSFaceGenNiNode::BSFaceGenNiNode_FixSkinInstances_BSTScrapHashMap(NiNode_140685980* apRoot, BSTriShape* apTri, BoneMap_140685980& arBoneMap, bool abWarnOnFail)
{
    if (apTri)
    {
        Instance* pskin = apTri->spSkinInstance;
        if (pskin)
        {
            int I = 0;
            NiExtraData_140685980* pextra = apTri->NiObjectNET_GetExtraData(BSFaceGenModelExtraData_sTag);
            FixSkinLambda_140685980 kFunctor;
            kFunctor.pextra = &pextra;
            kFunctor.I = &I;
            kFunctor.arBoneMap = &arBoneMap;
            kFunctor.apRoot = &apRoot;
            kFunctor.pskin = &pskin;
            NiAVObject_140685980** pEnd;
            NiAVObject_140685980** it = pskin->BoneA.range(pEnd);
            for (; it != pEnd; ++it)
            {
                if (BSFaceGenNiNode_lambda_2e2ed5c7_operator_call(&kFunctor, *it) != kContinue_140685980)
                {
                    break;
                }
            }
            pskin->pRootParent = this;
        }
    }
}
}   // namespace ns_BSFaceGenNiNode_FixSkinInstances_BSTScrapHashMap

// @f4 0x140685c80  shared/facegen/BSFaceGenNiNode.cpp:123
// The morph weights of a face (54 of them, from +0x18).
struct FaceMorphWeights {
    char unk00[0x18];       // 00
    float CurrentMorphData[0x36];    // 18

    // A weight, or zero past the end.
    float Get(uint32_t index) const { return index < 0x36 ? CurrentMorphData[index] : 0.0f; }
};

// The face being morphed: its weights at +0x170.
struct FaceMorphSource {
    char unk000[0x170];             // 000
    FaceMorphWeights* spAnimationData;       // 170
};

// The morph target: what is applied and where.
struct FaceMorphTarget {
    void* ptri;            // 00
    char unk08[0x18];       // 08
    void* pmorph;           // 20
};

void BSFaceGenMorphDataHead_ApplyMorphs(void* target, int64_t count, const uint32_t* indices, const float* weights, void* unk);  // applies morphs

// src: reasoned name (applies a face's active morphs; the real name is not known yet).
// Collects the morphs whose weight is above zero and at most one, then applies them to the target.
void BSFaceGenNiNode_ApplyFacialMorphs(FaceMorphSource* source, FaceMorphTarget* arObjData)
{
    uint32_t morphsA[0x36];
    float morphValuesA[0x36];
    uint32_t* pcurrMorph = morphsA;
    float* pcurrValue = morphValuesA;
    for (uint32_t i = 0; i < 0x36; ++i) {
        const float fval = source->spAnimationData->Get(i);
        if (fval > 0.0f && !(fval > 1.0f)) {
            *pcurrMorph++ = i;
            *pcurrValue++ = fval;
        }
    }
    BSFaceGenMorphDataHead_ApplyMorphs(arObjData->pmorph, pcurrMorph - morphsA, morphsA, morphValuesA, arObjData->ptri);
}

// @f4 0x140685e30  shared/facegen/BSFaceGenNiNode.cpp:140
namespace ns_BSFaceGenNiNode_ApplyMorphToChildren {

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
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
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
    unsigned int uiobjCount = m_size;
    for (unsigned int i = 0; i < uiobjCount; i++) {
        NiAVObject* pobj = m_children[i];
        if (pobj) {
            BSTriShape* ptri = pobj->AsTriShape();
            if (ptri) {
                BSFaceGenMorphDataHead* pmorphHead = BSFaceGenUtils::GetFaceGenMorphDataHead(ptri);
                if (pmorphHead)
                    pmorphHead->ApplyMorphs(1, &aeWhich, &afModifierValue, ptri);
            }
        }
    }
}
}   // namespace ns_BSFaceGenNiNode_ApplyMorphToChildren

// @f4 0x140685ed0  shared/facegen/BSFaceGenNiNode.cpp:166
namespace ns_BSFaceGenNiNode_QMorphLoaded {
extern "C" void* BSFaceGenUtils_GetFaceGenMorphDataHead(void* self);
extern "C" bool BSFaceGenMorphDataHead_MorphExists(void* self, uint8_t a);

struct BSFaceGenNiNode {
    uint8_t unk00[0x128];
    void** m_kChildren_m_pBase;
    uint8_t unk130[2];
    uint16_t m_kChildren_m_usSize;
};

extern "C" bool BSFaceGenNiNode_QMorphLoaded(const BSFaceGenNiNode* self, uint8_t auiWhich)
{
    uint32_t uiobjCount = self->m_kChildren_m_usSize;
    bool bresult = false;
    uint32_t i = 0;
    if (uiobjCount != 0) {
        do {
            void* pobj = self->m_kChildren_m_pBase[i];
            if (pobj != nullptr) {
                void* ptri = reinterpret_cast<NiObject*>(pobj)->IsTriShape();
                if (ptri != nullptr) {
                    void* pmorph = BSFaceGenUtils_GetFaceGenMorphDataHead(ptri);
                    if (pmorph != nullptr) {
                        if (BSFaceGenMorphDataHead_MorphExists(pmorph, auiWhich)) {
                            i = uiobjCount;
                            bresult = true;
                        }
                    }
                }
            }
            ++i;
        } while (i < uiobjCount);
    }
    return bresult;
}
}   // namespace ns_BSFaceGenNiNode_QMorphLoaded

// @f4 0x140685f80  shared/facegen/BSFaceGenNiNode.cpp:196
namespace ns_BSFaceGenNiNode_ResetFaceBaseMorphData {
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
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
};

struct BSFaceGenNiNode {
    uint8_t unk000[0x128];
    NiObject** m_kChildren_m_pBase;
    uint8_t unk130[0x2];
    uint16_t m_kChildren_m_usSize;
    void ResetFaceBaseMorphData();
};

extern uint8_t BSFaceGenBaseMorphExtraData_sTag;

void* BSFaceGenUtils_GetFaceGenMorphDataHead(void* object);
void* NiObjectNET_GetExtraData(void* object, void* type);
void BSFaceGenBaseMorphExtraData_ResetAllBaseVertices(void* target, void* source);

void BSFaceGenNiNode::ResetFaceBaseMorphData()
{
    uint16_t count = m_kChildren_m_usSize;
    for (uint32_t i = 0; i < count; ++i)
    {
        NiObject* pobj = m_kChildren_m_pBase[i];
        if (pobj == 0)
            continue;

        void* something = pobj->IsTriShape();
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

// @f4 0x140686020  shared/facegen/BSFaceGenNiNode.cpp:642
// Reasoned: calls BSVisit_TraverseScenegraphGeometries_DoClearMorphingData with a scratch output it does not use.
struct BSFaceGenNiNode_ClearMorphingDataFromChildren_Object
{
    uint32_t BSVisit_TraverseScenegraphGeometries_DoClearMorphingData(uint32_t* out);
    uint32_t BSFaceGenNiNode_ClearMorphingDataFromChildren();
};

uint32_t BSFaceGenNiNode_ClearMorphingDataFromChildren_Object::BSFaceGenNiNode_ClearMorphingDataFromChildren()
{
    uint32_t processClearMorphingData;
    return BSVisit_TraverseScenegraphGeometries_DoClearMorphingData(&processClearMorphingData);
}

// @f4 0x140686270  shared/facegen/BSFaceGenNiNode.cpp:591
namespace ns_BSFaceGenNiNode_lambda_2e2ed5c7_operator_call {
extern "C" int __cdecl atexit(void(__cdecl*)(void)) throw();

void BSFixedString_ctor_char(BSFixedString* apThis, const char* apString) throw();
unsigned int BSFixedString_QLength(const BSFixedString* apThis) throw();
void BSCRC32_GenerateCRC_uint64(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
void __cdecl atexit_BSFixedString_QEmptyString_empty();

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;

class NiAVObject {
public:
	virtual void Unk00();
	char unk08[0x8];
	BSFixedString m_kName;
};

class NiNode {
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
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
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled();
	virtual NiAVObject* GetObjectByName(const BSFixedString& arName);
};

class BSFaceGenModelExtraData {
public:
	char unk00[0x20];
	BSFixedString BoneNames[0x80];

	const BSFixedString& GetBoneNameInline(unsigned int auiIndex) const
	{
		if (auiIndex < 0x80)
			return BoneNames[auiIndex];
		if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
			BSFixedString_QEmptyString_local_static_guard |= 1;
			BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
			atexit(atexit_BSFixedString_QEmptyString_empty);
		}
		return BSFixedString_QEmptyString_empty;
	}
};

const BSFixedString& BSFaceGenModelExtraData_GetBoneName(BSFaceGenModelExtraData* apThis, unsigned int auiIndex) throw();

struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr {
	BSFixedString Key;
	NiAVObject* Value;
	BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pNext;
};


struct ScatterKernel {
	unsigned int unk00;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiLastFree;
	BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pSentinel;
	void* pAllocator;
	BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pEntries;

	void SetAt(const BSFixedString& arKey, NiAVObject* aValue);
};

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode(ScatterKernel* apThis, BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* apEntries, unsigned int auiHash, const BSFixedString& arKey, NiAVObject* const& arValue, NoOpPreviousValueFunctor& arFunctor) throw();
void BSTScatterTableBase_Rehash_NiAVObject_BSTScatterTableScrapAllocator(ScatterKernel* apThis) throw();

__forceinline unsigned int HashName(const BSFixedString& arKey)
{
	unsigned int uiHash;
	BSCRC32_GenerateCRC_uint64(uiHash, (unsigned __int64)arKey.pData, 0);
	return uiHash;
}

__forceinline void ScatterKernel::SetAt(const BSFixedString& arKey, NiAVObject* aValue)
{
	NoOpPreviousValueFunctor kFunctor;
	unsigned int uiHash = HashName(arKey);
	while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode(this, pEntries, uiHash, arKey, aValue, kFunctor))
		BSTScatterTableBase_Rehash_NiAVObject_BSTScatterTableScrapAllocator(this);
}

struct ScatterTable {
	void* unk00;
	ScatterKernel kKernel;

	__forceinline BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* FindEntry(const BSFixedString& arKey) const
	{
		unsigned int uiHash = HashName(arKey);
		BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pResult = 0;
		if (kKernel.pEntries) {
			BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pEntry = &kKernel.pEntries[(kKernel.uiCapacity - 1) & uiHash];
			if (pEntry && pEntry->pNext) {
				do {
					if (pEntry->Key.pData == arKey.pData) {
						pResult = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
					if (!pEntry)
						break;
				} while (pEntry != kKernel.pSentinel);
			}
		}
		return pResult;
	}

	__forceinline bool GetAt(const BSFixedString& arKey, NiAVObject*& arValue) const
	{
		BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pEntry = FindEntry(arKey);
		bool bFound = pEntry != 0;
		if (bFound)
			arValue = pEntry->Value;
		return bFound;
	}

};

struct BoneOutput {
	char unk00[0x10];
	NiAVObject** ppBones;
	char unk18[0x10];
	void** ppTransforms;
};

namespace BSContainer {
enum ForEachResult {
	FER_STOP = 0,
	FER_CONTINUE = 1
};
}

struct BoneLambda {
	BSFaceGenModelExtraData*& pextra;
	unsigned int& I;
	ScatterTable& arBoneMap;
	NiNode*& apRoot;
	BoneOutput*& pskin;

	BSContainer::ForEachResult BSFaceGenNiNode_lambda_2e2ed5c7_operator_call(NiAVObject*& arBone) const;
};

// src: PC_PDB_2019 0x140686270
BSContainer::ForEachResult BoneLambda::BSFaceGenNiNode_lambda_2e2ed5c7_operator_call(NiAVObject*& arBone) const
{
	const BSFixedString* pbone;
	if (pextra && BSFixedString_QLength(&pextra->GetBoneNameInline(I)) != 0)
		pbone = &BSFaceGenModelExtraData_GetBoneName(pextra, I);
	else
		pbone = &arBone->m_kName;
	NiAVObject* pObject;
	if (!arBoneMap.GetAt(*pbone, pObject)) {
		pObject = apRoot->GetObjectByName(*pbone);
		arBoneMap.kKernel.SetAt(*pbone, pObject);
	}
	if (pObject) {
		unsigned int uiBone = I;
		BoneOutput* pOut = pskin;
		pOut->ppBones[uiBone] = pObject;
		pOut->ppTransforms[uiBone] = (char*)pObject + 0x70;
	}
	++I;
	return BSContainer::FER_CONTINUE;
}
}   // namespace ns_BSFaceGenNiNode_lambda_2e2ed5c7_operator_call

// @f4 0x140686480  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* queue, layout::BSResource_Entry_TriData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenNiNode_lambda_1d0133c6_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_TriData* value) {
    if (value->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(&BSTSingletonSDMBase_pinstanceS_TRI->field_0200, value->pEntry, *key);
    }
    return false;
}

// @f4 0x140686510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenNiNode_lambda_3d331878_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(DispatchSink* sink, Record* record);

bool BSFaceGenNiNode_lambda_3d331878_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_TRI;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BSFaceGenNiNode_lambda_3d331878_operator_call

// @f4 0x140686560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenNiNode_lambda_3d331878_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSFaceGenNiNode_lambda_3d331878_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSFaceGenNiNode_lambda_3d331878_helper_func_cdecl

// @f4 0x140686600  bscore/BSTArray.h:712
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_2e2ed5c7 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSFaceGenNiNode_lambda_2e2ed5c7_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_2e2ed5c7(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSFaceGenNiNode_lambda_2e2ed5c7_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_2e2ed5c7

// @f4 0x140686680  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode {
struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pTerminator;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* buckets, uint32_t hash, const BSFixedString* key, uint64_t* outVal);
};

bool BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* apTable, uint32_t auiHashValue, const BSFixedString* aKey, uint64_t* aValue) {
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* found = 0;
    if (apTable) {
        BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* nd = &apTable[(uiSize - 1) & auiHashValue];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == reinterpret_cast<uint64_t>(aKey->pData)) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode

// @f4 0x140686710  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiAVObject_BSTScatterTableScrapAllocator {
struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr {
    void* Key;
    uint64_t Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pTable;
};

typedef void (*Callback)(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_NiAVObject_BSTScatterTableScrapAllocator(BSTScatterTableBase* table, Callback aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pentry = table->pTable;
    if (pentry) {
        uint32_t uisize = table->uiSize;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext) {
                    aFunctor(pentry, &pentry->Value);
                    pentry->pNext = 0;
                    BSFixedString_dtor(pentry);
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
            table->uiSize = 0;
            table->pTable = 0;
        }
    } else {
        table->uiSize = 0;
    }
    table->uiFree = table->uiSize;
    table->uiLastFree = table->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiAVObject_BSTScatterTableScrapAllocator

// @f4 0x1406867b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* pData;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr
{
	BSFixedString Key;           // 00
	void* Value;                 // 08
	BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pNext;     // 10

	BSTScatterTableEntry_BSFixedString_NiAVObject_ptr(const BSFixedString& a_key, void* const& a_value, BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* a_next) :
		Key(a_key), Value(a_value), pNext(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_NiAVObject_BSTScatterTableScrapAllocator(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* a_entry, BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* m_eolPtr;   // 10

	BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTScatterTableScrapAllocator(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* Find(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* a_start, const BSFixedString& a_key) const
	{
		BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* iter = a_start;
		do {
			if (iter->Key.pData == a_key.pData) {
				return iter;
			}
			iter = iter->pNext;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->pNext) {
			new (entry) BSTScatterTableEntry_BSFixedString_NiAVObject_ptr(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* found = Find(entry, aKey);
			if (found) {
				found->Value = aValue;
				inserted = true;
			} else {
				BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* freeEntry = BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTScatterTableScrapAllocator(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->Key.pData, 0);
					BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_NiAVObject_BSTScatterTableScrapAllocator(freeEntry, entry->pNext, aKey, aValue);
						entry->pNext = freeEntry;
					} else {
						BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* prev = home;
						while (prev->pNext != entry) {
							prev = prev->pNext;
						}
						memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr), entry, sizeof(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr));
						prev->pNext = freeEntry;
						BSTScatterTableKernel_ConstructEntry_NiAVObject_BSTScatterTableScrapAllocator(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode

// @f4 0x140686920  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct BSTScatterTableBase {
    uint8_t pad00[0x20];  // 00
    void* pTable;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode(BSTScatterTableBase* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_NiAVObject_BSTScatterTableScrapAllocator(BSTScatterTableBase* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode(BSTScatterTableBase* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode(table, table->pTable, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_NiAVObject_BSTScatterTableScrapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode

// @f4 0x1406869b0  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_DoClearMorphingData {
// Walks a scene graph depth first and hands every geometry to the visitor until the visitor asks to stop.
// This instance removes the morphing extra data from every geometry.

class NiRTTI;
class NiNode;
class NiSwitchNode;

// src: PC_PDB_2019 (BSVisit::BSVisitControl)
namespace BSVisit {
enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};
}

// The root of the scene-graph classes.  src: RTTI (NiObject); virtual function names: modding community
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject {
public:
    // src: PC_PDB_2019 0x141b97a60
    bool RemoveExtraData(const BSFixedString& kKey);

    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
};

// src: RTTI (NiAVObject)
class NiAVObject : public NiObjectNET {
public:
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }
    T* operator->() const { return object; }

    T* object;
};

// src: PC_PDB_2019 (class name)
template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};


// Extra data names of the face morphing data.
extern BSFixedString BSFaceGenBaseMorphExtraData_sTag;
extern BSFixedString BSFaceGenModelExtraData_sTag;

// src: PC_PDB_2019 (DoClearMorphingData)
class DoClearMorphingData {
public:
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry)
    {
        apGeometry->RemoveExtraData(BSFaceGenBaseMorphExtraData_sTag);
        apGeometry->RemoveExtraData(BSFaceGenModelExtraData_sTag);
        return BSVisit::kContinue;
    }
};

namespace BSVisit {
// src: PC_PDB_2019 0x1406869b0
template <class T>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, T& visitor)
{
    BSVisitControl econtrol = kContinue;
    if (apAVObject) {
        BSGeometry* pgeom = apAVObject->IsGeometry();
        if (pgeom) {
            econtrol = visitor(pgeom);
        } else {
            NiNode* pnode = apAVObject->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount && econtrol != kStop; ++i) {
                    econtrol = TraverseScenegraphGeometries(pnode->GetAt(i), visitor);
                }
            }
        }
    }
    return econtrol;
}

template BSVisitControl TraverseScenegraphGeometries<DoClearMorphingData>(NiAVObject* apAVObject,
                                                                          DoClearMorphingData& visitor);
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_DoClearMorphingData

// @f4 0x140686a90  bscore/bstscraphashmap.h:63
void BSTScatterTableBase_ctor_BSFixedString_NiAVObject(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_NiAVObject_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_NiAVObject(apThis);
	return apThis;
}

// @f4 0x140686ab0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_NiAVObject {
void BSTScatterTableBase_ctor_BSFixedString_NiAVObject(void*);

void* BSTHashMapBase_ctor_BSFixedString_NiAVObject(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_NiAVObject(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_NiAVObject

// @f4 0x140686ad0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_NiAVObject {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_NiAVObject_BSTScatterTableScrapAllocator;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr {
    uint64_t payload[2];
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pNext;
};

struct ScrapStorage {
    ScrapHeap* pThreadScrapHeap;
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pTable;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        pThreadScrapHeap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* e = storage.pTable;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->pNext = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_NiAVObject_BSTScatterTableScrapAllocator),
      lastFreeIndex(capacity)
{
    storage.pTable = auiSize != 0
        ? static_cast<BSTScatterTableEntry_BSFixedString_NiAVObject_ptr*>(ScrapHeap_Allocate(storage.pThreadScrapHeap, static_cast<size_t>(capacity) * sizeof(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_NiAVObject

// @f4 0x140686bc0  bscore/BSTScatterTable.h:1611
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}

// @f4 0x140686bf0  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t Value;
    uint64_t pNext;

    PairItem* BSTScatterTableEntry_ctor_NiAVObject(uint64_t apNext, const void* aKey, const uint64_t& aValue);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_NiAVObject(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    Value = aValue;
    pNext = apNext;
    return this;
}

// @f4 0x140686c80  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BSFixedString_NiAVObject {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSFixedString_NiAVObject(BSTScatterTableScrapAllocator* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    apArg1->pThreadScrapHeap = reinterpret_cast<ScrapHeap*>(result);
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSFixedString_NiAVObject

// @f4 0x140686cc0  bscore/bstscraphashmap.h:83
void BSTScatterTableBase_ctor_BSFixedString_NiAVObject(void*);

void* BSTScrapHashMap_BSFixedString_NiAVObject_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_NiAVObject(ptr);
    return apArg1;
}

// @f4 0x140686d70  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiAVObject_BSTScatterTableScrapAllocator {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct EntryPool;
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTScatterTableScrapAllocator(Entry* entry, void** value);
void BSFixedString_dtor(Entry* entry);
void ScrapHeap_Deallocate(EntryPool* pool, Entry* entries);

struct EntryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const Entry* chainEnd;
    EntryPool* pool;
    Entry* entries;
};

void BSTScatterTableBase_dtor_NiAVObject_BSTScatterTableScrapAllocator(EntryTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTScatterTableScrapAllocator(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->pool, table->entries);
        table->capacity = table->freeCount = 0;
        table->entries = 0;
        table->nextProbe = 0;
    }
    else
    {
        table->capacity = table->freeCount = 0;
        table->nextProbe = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_NiAVObject_BSTScatterTableScrapAllocator

// @f4 0x140686e80  gamebryo/corelibs/nimain/nismartpointer.h:143
// Private stand-in for NiPointer_BSFaceGenAnimationData_operator_assign_BSFaceGenNiNode (Q5 debt until a shared header lands):
// a reference-counted object; the count lives at +0x8.
class Counted {
public:
    virtual void acquire();              // vft[0]
    virtual void DeleteThis();              // vft[1] — called when the count drops
    long m_uiRefCount;                 // 0x08
};

class Handle {
public:
    Counted* m_pObject;               // 0x00
};

// Shared-reference assignment: retain the new object, reseat, then release
// the previous one, destroying it when the last reference drops.
Handle* NiPointer_BSFaceGenAnimationData_operator_assign_BSFaceGenNiNode(Handle* self, Handle* arPtr)
{
    Counted* next = arPtr->m_pObject;
    Counted* ptmp = self->m_pObject;

    if (ptmp != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->m_uiRefCount);
        }
        self->m_pObject = next;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->DeleteThis();
            }
        }
    }

    return self;
}

// @f4 0x140686ec0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSFaceGenAnimationData_operator_assign_BSFaceGenNiNode_2(RefCell42a* self, RefCounted42a* apObject)
{
    RefCounted42a* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}

// @f4 0x140686f20  shared/facegen/BSFaceGenNiNode.cpp:629
namespace ns_DoClearMorphingData_operator_call {
extern unsigned char BSFaceGenModelExtraData_sTag[];
extern unsigned char BSFaceGenBaseMorphExtraData_sTag[];
void NiObjectNET_RemoveExtraData(void*, void*);

int DoClearMorphingData_operator_call(void* apArg1, void* apGeometry)
{
    NiObjectNET_RemoveExtraData(apGeometry, BSFaceGenBaseMorphExtraData_sTag);
    NiObjectNET_RemoveExtraData(apGeometry, BSFaceGenModelExtraData_sTag);
    return BSVisit::Continue;
}
}   // namespace ns_DoClearMorphingData_operator_call

// @f4 0x140686f50
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_NiAVObject(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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

// @f4 0x140686fb0
namespace ns_BSFaceGenNiNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSFaceGenNiNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BSFaceGenNiNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFaceGenNiNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSFaceGenNiNode_scalar_deleting_dtor

// @f4 0x140687040  bscore/BSTScatterTable.h:209
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_NiAVObject_BSTScatterTableScrapAllocator(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}

// @f4 0x1406870c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* SlotFor(const BSTScatterTableKernel* table, BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode_2(BSTScatterTableKernel* table, BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* apTable, uint32_t aHashValue, const BSFixedString* aKey)
{
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* presult = NULL;
    if (apTable) {
        BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pentry = SlotFor(table, apTable, aHashValue);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == reinterpret_cast<uint64_t>(aKey->pData)) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode_2

// @f4 0x140687120  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_BSTScatterTableScrapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr *pTerminator;       // +0x10
    uint64_t pThreadScrapHeap;      // +0x18
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_NiAVObject_BSTScatterTableScrapAllocator(BSTScatterTableBase *table, const BSFixedString* aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey->pData, 0);

    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr *found = 0;
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry_BSFixedString_NiAVObject_ptr *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == reinterpret_cast<void*>(aKey->pData)) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_BSTScatterTableScrapAllocator

// @f4 0x1406871d0  shared/facegen/BSFaceGenModel.h:177
// Shared data and callees of this function (the unit supplies the same declarations).
extern unsigned char BSFixedString_QEmptyString_empty[];         // the shared empty BSFixedString
extern unsigned BSFixedString_QEmptyString_local_static_guard;                // its one-time-initialization guard

void BSFixedString_ctor_char(__int64, __int64);  // BSFixedString::BSFixedString(const char*)
void atexit_atonexit(__int64);           // atexit
void atexit_BSFixedString_QEmptyString_empty();                  // the empty string's dynamic atexit destructor



// Bone-name lookup data attached to face-gen models. // src: PDB 1.10.155
class BSFaceGenModelExtraData : public NiExtraData
{
public:
	BSFaceGenModel* spModel;                  // NiPointer<BSFaceGenModel>
	BSFixedString sBoneNames[128];  // one name slot per face bone
	const BSFixedString* GetBoneName(unsigned int auiBone);
};

// BSFaceGenModelExtraData::GetBoneName // src: PDB 1.10.155
// Returns the requested bone-name slot, or the shared empty string for an out-of-range index.
const BSFixedString* BSFaceGenModelExtraData::GetBoneName(unsigned int auiBone)
{
	if (auiBone < 0x80)
		return &sBoneNames[auiBone];

	// First use initializes the shared empty string and registers its destructor.
	if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
	{
		BSFixedString_QEmptyString_local_static_guard |= 1;
		BSFixedString_ctor_char((__int64)(BSFixedString*)BSFixedString_QEmptyString_empty, (__int64)"");
		atexit_atonexit((__int64)&atexit_BSFixedString_QEmptyString_empty);
	}
	return (const BSFixedString*)BSFixedString_QEmptyString_empty;
}

// @f4 0x140687270  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTScatterTableScrapAllocator {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr {
    uint64_t Key;          // 00
    uint64_t Value;        // 08
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTScatterTableScrapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* apTable)
{
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTScatterTableScrapAllocator

// @f4 0x1406872d0  shared/facegen/BSFaceGenNiNode.h:45
namespace ns_BSFaceGenNiNode_GetRTTI {
extern const NiRTTI BSFaceGenNiNode_ms_RTTI;

class BSFaceGenNiNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenNiNode::GetRTTI() const
{
    return &BSFaceGenNiNode_ms_RTTI;
}
}   // namespace ns_BSFaceGenNiNode_GetRTTI

// @f4 0x1406872e0  shared/facegen/BSFaceGenNiNode.h:96
// An object that keeps part of its state packed into a single word. Only that word is read here.
struct Flagged {
    uint8_t unknown00[0x17c];   // +0x00  the rest of the object, untouched here
    uint16_t usFlags;             // +0x17c  the packed state, several flags to a word
};

// Whether this one flag is raised. The flag is the fourteenth bit of the packed word, so the word is
// read as it stands and brought down until the flag is the low bit of what remains, and the bit left
// over is the answer. Raised reads as one, anything else as zero.
uint32_t BSFaceGenNiNode_GetSex(Flagged* self)
{
    uint8_t lowered = self->usFlags >> 13;
    return lowered & 1;
}

// @f4 0x1406872f0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x140687310  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode_2(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x140687330  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_NiAVObject_BSTScatterTableScrapAllocator(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}

// @f4 0x140687340  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t uiSize;
};

void BSTScatterTableKernel_InitializeTable_NiAVObject_BSTScatterTableScrapAllocator(ArrayObject* obj, void** apTable)
{
    if (!apTable)
        return;
    if (obj->uiSize == 0)
        return;

    void** p = (void**)((uint8_t*)apTable + 0x10);
    int uisize = obj->uiSize;
    while (uisize--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x140687360  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSTScatterTableScrapAllocator()
{
}

// @f4 0x140687370  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_QKey(void* self) { return self; }

// @f4 0x140687380  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BSFixedString_NiAVObject(void* self) { return self; }

// @f4 0x140687390  shared/facegen/BSFaceGenManager.h:168
extern float BSFaceGenManager_fLodDistance_uValue_str;

float BSFaceGenManager_QLodDistance()
{
    return BSFaceGenManager_fLodDistance_uValue_str;
}

// @f4 0x1406873a0  shared/facegen/BSFaceGenManager.h:169
extern float BSFaceGenManager_fTalkingDistance_uValue_str;

float BSFaceGenManager_QTalkingLodDistance()
{
    return BSFaceGenManager_fTalkingDistance_uValue_str;
}

// @f4 0x1406873b0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_NiAVObject_BSTScatterTableScrapAllocator {
extern void* BSTScatterTableKernel_deadbeef_NiAVObject_BSTScatterTableScrapAllocator;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437341e0.
void* BSTScatterTableKernel_QTerminatorAddr_NiAVObject_BSTScatterTableScrapAllocator()
{
    return &BSTScatterTableKernel_deadbeef_NiAVObject_BSTScatterTableScrapAllocator;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_NiAVObject_BSTScatterTableScrapAllocator

// @f4 0x1406873c0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_QValue {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_NiAVObject_QValue

// @f4 0x1406873d0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFixedString_NiAVObject {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_BSFixedString_NiAVObject(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFixedString_NiAVObject

// @f4 0x1406873e0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiAVObject_BSTScatterTableScrapAllocator {
// Element of the hashed array (0x18 bytes).
struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr {
    void* Key;
    void* Value;
    void* pNext;
};

// Stand-in (Q5 flagged until include/ has the class).
class BSTScatterTableBase {
public:
    uint32_t unk00;         // +0x00
    uint32_t uiSize;           // +0x04 count
    uint32_t uiFree;           // +0x08
    uint32_t uiLastFree;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* pThreadScrapHeap;              // +0x18 allocator context
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pTable;     // +0x20 data

    void BSTScatterTableBase_Rehash_NiAVObject_BSTScatterTableScrapAllocator();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode_2(BSTScatterTableBase*, BSTScatterTableEntry_BSFixedString_NiAVObject_ptr*, int, BSTScatterTableEntry_BSFixedString_NiAVObject_ptr*);
extern void ScrapHeap_Deallocate(void*, void*);

void BSTScatterTableBase::BSTScatterTableBase_Rehash_NiAVObject_BSTScatterTableScrapAllocator()
{
    uint32_t count = uiSize;
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* poldTable = pTable;
    uint32_t uinewsize = count ? count * 2 : 8;
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* data = (BSTScatterTableEntry_BSFixedString_NiAVObject_ptr*)ScrapHeap_Allocate(pThreadScrapHeap, (uint64_t)uinewsize * sizeof(BSTScatterTableEntry_BSFixedString_NiAVObject_ptr), 16);
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = data;
    uiLastFree = uinewsize;
    if (data) {
        BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* q = data;
        for (uint32_t i = uinewsize; i != 0; --i) {
            q->pNext = 0;
            ++q;
        }
    }
    if (poldTable) {
        BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pentry = poldTable;
        uint32_t uioldsize = count;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->pNext) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode_2(this, pTable, h, pentry);
            }
            ++pentry;
        }
        ScrapHeap_Deallocate(pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiAVObject_BSTScatterTableScrapAllocator

// @f4 0x140687510  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTScatterTableScrapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(hash) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), entry, sizeof(*entry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTScatterTableScrapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = phead->next;
                phead->next = freeEntry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
                pcoll->next = freeEntry;
                memcpy_s(phead, sizeof(*phead), entry, sizeof(*entry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}

// @f4 0x140687660  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiAVObject_BSTScatterTableScrapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_NiAVObject_BSTScatterTableScrapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiAVObject_BSFaceGenNiNode_2

// @f4 0x142a541e0  shared/facegen/BSFaceGenNiNode.cpp:83
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSFaceGenNiNode_ms_RTTI;
extern uint8_t NiNode_ms_RTTI;
}

// src: string BSFaceGenNiNode; registers this Gamebryo type.
void RegisterType_BSFaceGenNiNode()
{
    NiRTTI_ctor(&BSFaceGenNiNode_ms_RTTI, "BSFaceGenNiNode", &NiNode_ms_RTTI);
}
