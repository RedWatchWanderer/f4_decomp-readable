// Functions of shared/facegen/BSFaceGenModel in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include <intrin.h>

// @f4 0x14067f110
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSFaceGenModel_LoadModelMesh {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// Layouts below: src: PC_PDB_2019 class layouts.

class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiProperty;
class NiCamera;
class NiRTTI;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
};

class NiObjectNET : public NiObject
{
public:
    void RemoveAllControllers();

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtra;
};

struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

struct NiTFlags
{
    unsigned __int64 Flags;
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(nullptr), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData& arData);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    NiAVObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

namespace BSSkin
{
class BoneData;

class Instance : public NiObject
{
public:
    BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
    BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;
    NiPointer<BoneData> spBoneData;
    const NiAVObject* pRootParent;
};
}

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    void* pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
};

class BSTriShape : public BSGeometry
{
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
};

// The cloning process's two hash maps (bssystem scatter tables), reduced to what the stack copies use.
struct BSTScatterTableDefaultKVStorage {};
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class K, class V, class S> struct BSTScatterTableEntry;
template<class E> struct BSTScatterTableHeapAllocator {};

template<class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef H HashPolicy;
    typedef A Allocator;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template<class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicy
{
public:
    BSTScatterTableKernel() {}


    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::Entry* pTerminator;
};

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator
{
public:
    BSTScatterTableBase() {}


protected:
    ~BSTScatterTableBase();

public:
    typename Traits::Entry* pTable;
};

template<class K, class V>
struct BSTHashMapTraits {};

// A map from cloned objects: an empty traits base, then the table.
template<class V>
class NiCloningMap
    : public BSTHashMapTraits<NiObject*, V>,
      public BSTScatterTableBase<BSTScatterTableTraits<NiObject*, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, V, BSTScatterTableDefaultKVStorage> >, 256> >
{
public:
    typedef BSTScatterTableEntry<NiObject*, V, BSTScatterTableDefaultKVStorage> Entry;

    NiCloningMap() {}

};

extern unsigned int BSTScatterTableKernel_deadbeef_38;   // the clone map's empty-table terminator (0xdeadbeef)
extern unsigned int BSTScatterTableKernel_deadbeef_39;   // the process map's empty-table terminator (0xdeadbeef)
extern int NiObjectNET_ms_eCopyType;            // the default copy type
extern char NiObjectNET_ms_cAppendCharacter;           // the default append character

class NiCloningProcess
{
public:
    NiCloningProcess() {}

    NiCloningMap<NiObject*> m_kCloneMap;
    NiCloningMap<bool> m_kProcessMap;
    int m_eCopyType;
    char m_cAppendChar;
    NiPoint3 Scale;
};

class BSCloningProcess : public NiCloningProcess
{
};

// Resource handles (bsresource).
namespace BSFaceGenDB
{
namespace TRI
{
class TriData;

struct DBTraits
{
    struct ArgsType
    {
        ArgsType(const char* apWrinkleMapPath, unsigned int auiBaseVertexCount, bool abHair, bool abHasWrinkleData)
            : WrinkleMapPath(apWrinkleMapPath)
        {
            bHair = abHair;
            uiBaseVertexCount = auiBaseVertexCount;
            bOverrideBaseVertexCount = false;
            bHasWrinkleData = abHasWrinkleData;
        }

        BSFixedString WrinkleMapPath;
        unsigned int uiBaseVertexCount;
        bool bHair;
        bool bOverrideBaseVertexCount;
        bool bHasWrinkleData;
    };
};
}
}

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T0, template<class> class T1> class BSTSmartPointer;

namespace BSResource
{
enum ErrorCode
{
    RC_OK = 0
};

struct EntryBase;

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template<class Traits> class EntryDB;

template<class Traits, class DB>
struct EntryDBTraits
{
    struct CArgs;
};

template<class T, class CArgs> class Entry;

template<class EntryT>
class EntryQueue
{
public:
    void Push(EntryT* apEntry);

    EntryT* pHead;
    EntryT* pTail;
    unsigned int uiLock;
};

template<class EntryT, unsigned int N>
class EntryBucketQueue
{
public:
    // Queues the entry in the bucket before the current step.
    void Push(EntryT* apEntry) { size_t uiBucket = uiStep + N - 1; Buckets[uiBucket % N].Push(apEntry); }

    EntryQueue<EntryT> Buckets[N];
    volatile unsigned int uiStep;
};

typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> TRIEntry;

}
extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_27;   // the TRI database singleton
namespace BSResource
{
template<>
class EntryDB<BSFaceGenDB::TRI::DBTraits>
{
public:
    static EntryDB* QInstance() { return BSTSingletonSDMBase_pinstanceS_27; }

    // EntryDBBase (at +0x100) holds the release queue at its +0x11600; the cache and streamer before it are not modelled.
    EntryBucketQueue<TRIEntry, 32>& QReleaseQueue() { return *reinterpret_cast<EntryBucketQueue<TRIEntry, 32>*>(reinterpret_cast<char*>(this) + 0x11700); }

    void ReleaseEntry(TRIEntry* apEntry) { QReleaseQueue().Push(apEntry); }
};

template<class EntryT, class DB>
class RHandleType
{
public:
    RHandleType() : pEntry(nullptr) {}
    ~RHandleType()
    {
        EntryT* pOldEntry = pEntry;
        if (pOldEntry)
        {
            DB* pDB = DB::QInstance();
            if (EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<EntryBase*>(pOldEntry)))
                pDB->ReleaseEntry(pOldEntry);
        }
    }
    RHandleType& operator=(const RHandleType& arHandle);

    EntryT* pEntry;
};
}

extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_27;   // the TRI database singleton


namespace BSFaceGenDB
{
namespace TRI
{
typedef BSResource::RHandleType<BSResource::TRIEntry, BSResource::EntryDB<DBTraits> > HandleType;
BSResource::ErrorCode Demand(const char* apFilename, HandleType& arHandle, const DBTraits::ArgsType& arArgs);
}
}

namespace BSModelDB
{
struct DBTraits
{
    struct ArgsType
    {
        ArgsType()
            : eLODFadeMult(0), uiLoadLevel(3)
        {
            bPrepareAfterLoad = false;
            bFaceGenModel = true;
            bUseErrorMarker = false;
            bPerformProcess = true;
            bCreateFadeNode = false;
            bLoadTextures = true;
        }

        int eLODFadeMult;
        unsigned int uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};

BSResource::ErrorCode Demand(const char* apFilename, NiPointer<NiNode>& arModel, const DBTraits::ArgsType& arArgs);
}

// bscore's intrusive count (the shared header has no constructor; the game's zeroes the count).
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

class BSFaceGenMorphData : public NiRefObject
{
};

template<class T> class RawModelPtr
{
public:
    RawModelPtr() : p(0) {}
    RawModelPtr(const RawModelPtr& o) : p(o.p) {}
    operator T*() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class BSFaceGenModelMeshData : public BSIntrusiveRefCounted
{
public:
    BSFaceGenModelMeshData() {}
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

    RawModelPtr<NiNode> spModelRoot;
    NiPointer<BSTriShape> spModel;
    BSFaceGenDB::TRI::HandleType hTri;
    NiPointer<BSFaceGenMorphData> spCharGenMorphs;
};

template<>
class BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount>
{
public:
    const BSTSmartPointer& operator=(BSFaceGenModelMeshData* apData);
    BSFaceGenModelMeshData* operator->() const { return pPtr; }

    BSFaceGenModelMeshData* pPtr;
};

class BSFaceGenModel : public NiRefObject
{
private:
    bool LoadModelMesh(const char* apNIFFilename, const char* apTRIFilename, bool abHair, bool abHasWrinkleData, const char* apWrinkleMapPath);

public:
    BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> spMeshData;
    BSNonReentrantSpinLock MeshProtect;
};

// Files the thread's allocations under one memory context while it lives.
struct MemoryContextScope
{
    explicit MemoryContextScope(unsigned int auiContext) : uiOldContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiOldContext; }

    unsigned int uiOldContext;
};

// src: PC_PDB_2019 0x14067f110
bool BSFaceGenModel::LoadModelMesh(const char* apNIFFilename, const char* apTRIFilename, bool abHair, bool abHasWrinkleData, const char* apWrinkleMapPath)
{
    bool bResult = true;
    if (!spMeshData.pPtr)
    {
        MemoryContextScope memContext(79);

        spMeshData = new BSFaceGenModelMeshData;

        if (apNIFFilename)
        {
            NiPointer<NiNode> pn;
            if (BSModelDB::Demand(apNIFFilename, pn, BSModelDB::DBTraits::ArgsType()) == BSResource::RC_OK)
            {
                BSCloningProcess cloneProc;
        cloneProc.m_kCloneMap.uiSize = 0;
        cloneProc.m_kCloneMap.uiFree = 0;
        cloneProc.m_kCloneMap.uiLastFree = 0;
        cloneProc.m_kCloneMap.pTerminator = reinterpret_cast<NiCloningMap<NiObject*>::Entry*>(&BSTScatterTableKernel_deadbeef_38);
        cloneProc.m_kCloneMap.pTable = 0;
        cloneProc.m_kProcessMap.uiSize = 0;
        cloneProc.m_kProcessMap.uiFree = 0;
        cloneProc.m_kProcessMap.uiLastFree = 0;
        cloneProc.m_kProcessMap.pTerminator = reinterpret_cast<NiCloningMap<bool>::Entry*>(&BSTScatterTableKernel_deadbeef_39);
        cloneProc.m_eCopyType = NiObjectNET_ms_eCopyType;
        cloneProc.m_cAppendChar = NiObjectNET_ms_cAppendCharacter;
                NiNode*& rpRoot = spMeshData->spModelRoot.p;
                NiNode* pNew = pn;
                NiNode* pOld = rpRoot;
        cloneProc.m_kProcessMap.pTable = 0;
        cloneProc.Scale.z = 1.0f;
        cloneProc.Scale.y = 1.0f;
        cloneProc.Scale.x = 1.0f;
                if (pOld != pNew)
                {
                    if (pNew) pNew->IncRefCount();
                    rpRoot = pNew;
                    if (pOld) pOld->DecRefCount();
                }
                if (spMeshData->spModelRoot)
                {
                    unsigned int uiCount = spMeshData->spModelRoot->m_kChildren.m_usSize;
                    for (unsigned int i = 0; i < uiCount; ++i)
                    {
                        if (spMeshData->spModel)
                            break;
                        NiAVObject* pChild = spMeshData->spModelRoot->m_kChildren.m_pBase[i];
                        if (pChild)
                            spMeshData->spModel = pChild->IsTriShape();
                    }

                    if (spMeshData->spModel)
                    {
                        spMeshData->spModel->RemoveAllControllers();
                        if (spMeshData->spModel->spSkinInstance)
                            spMeshData->spModel->spSkinInstance->pRootParent = spMeshData->spModel;
                        bResult = true;
                        spMeshData->spModel->m_uFlags.Flags |= 2;
                    }
                    else
                    {
                        bResult = false;
                    }

                    NiUpdateData updateData;
                    pn->Update(updateData);
                }
            }
            else
            {
                bResult = false;
            }
        }

        if (bResult && apTRIFilename && *apTRIFilename)
        {
            BSFaceGenDB::TRI::DBTraits::ArgsType args(apWrinkleMapPath, spMeshData->spModel->VertexCount, abHair, abHasWrinkleData);
            BSFaceGenDB::TRI::HandleType htri;
            if (BSFaceGenDB::TRI::Demand(apTRIFilename, htri, args) == BSResource::RC_OK)
                spMeshData->hTri = htri;
        }
    }
    return bResult;
}
}   // namespace ns_BSFaceGenModel_LoadModelMesh
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
