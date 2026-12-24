// Functions of shared/distantterrain/BGSDistantObjectBlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x1407a8330
namespace ns_BGSDistantObjectBlock_Prepare {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned n) : previous(etMemContextS_2) { etMemContextS_2 = n; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class NiUpdateData {
public:
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
};

class BSGeometrySegmentData {
public:
  void EnableAllSegments();
};
class NiShadeProperty;
class BSGeometry;
class BSShaderProperty;
class BSFadeNode;
class NiNode;

struct NiAVObjectMethods {
  const void *m00[4];
  NiNode *(*IsNode)(void *);
  const void *m05[2];
  BSFadeNode *(*IsFadeNode)(void *);
  const void *m08[5];
  BSGeometry *(*IsGeometry)(void *);
  const void *m0e[45];
  BSGeometrySegmentData *(*GetSegmentData)(void *);
};

class NiAVObject {
public:
  NiAVObjectMethods *methods;
  NiNode *IsNode() { return methods->IsNode(this); }
  BSFadeNode *IsFadeNode() { return methods->IsFadeNode(this); }
  BSGeometry *IsGeometry() { return methods->IsGeometry(this); }
  void Update(NiUpdateData &arData);
};

class NiNode : public NiAVObject {
public:
  char pad08[0x128 - 0x08];
  NiAVObject **m_pBase;
  char pad130[4];
  unsigned short m_usSize;
  unsigned short GetArrayCount() const { return m_usSize; }
  NiAVObject *GetAt(unsigned i) const { return m_pBase[i]; }
};

class BSFadeNode : public NiNode {
public:
  char pad138[0x148 - 0x138];
  unsigned uiPrepared;
};

struct BSShaderPropertyMethods {
  const void *m00[42];
  void (*SetupGeometry)(BSShaderProperty *, BSGeometry *);
  const void *m2b[13];
  NiShadeProperty *(*Clone)(BSShaderProperty *, BSGeometry *, void *, bool);
};
class BSShaderProperty {
public:
  BSShaderPropertyMethods *methods;
  void SetFlag(unsigned aiFlag, bool abSetFlag);
};

class BSGeometry : public NiAVObject {
public:
  char pad08[0x138 - 0x08];
  BSShaderProperty *pShaderProperty;
  BSGeometrySegmentData *GetSegmentData() {
    return methods->GetSegmentData(this);
  }
  void AttachProperty(NiShadeProperty *apProp);
};

class BGSTerrainNode {
public:
  char pad00[0x40];
  unsigned uiLODLevel;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};

class BGSDistantObjectBlock {
public:
  BGSTerrainNode *pNode;
  NiPointer<NiNode> spNode;
  char pInstanceGroups[0x18];
  bool bDoneLoading;
  bool bAttached;
  bool bPrepared;

  void UpdateToggles();

private:
  void Prepare();
};

// src: PC_PDB_2019 0x1407a8330
void BGSDistantObjectBlock::Prepare() {
  MemoryContext context(0x54);
  if (!bPrepared && spNode) {
    for (unsigned i = 0; i < spNode->GetArrayCount(); ++i) {
      BSFadeNode *pFade =
          i < spNode->GetArrayCount() ? spNode->GetAt(i)->IsFadeNode() : 0;
      pFade->uiPrepared = 1;
      BSGeometry *pGeom =
          i < spNode->GetArrayCount()
              ? spNode->GetAt(i)->IsNode()->GetAt(0)->IsGeometry()
              : 0;
      if (!pGeom)
        return;
      pGeom->GetSegmentData()->EnableAllSegments();
      BSShaderProperty *pShader = pGeom->pShaderProperty;
      NiShadeProperty *pClone = pShader->methods->Clone(pShader, pGeom, 0, true);
      if (pClone) {
        pShader = reinterpret_cast<BSShaderProperty *>(pClone);
        pGeom->AttachProperty(pClone);
      }
      if ((pNode->uiLODLevel & 0x7f800000) == 0x800000)
        pShader->SetFlag(9, true);
      pShader->methods->SetupGeometry(pShader, pGeom);
      NiUpdateData upd;
      pGeom->Update(upd);
      UpdateToggles();
    }
    NiUpdateData foo;
    spNode->Update(foo);
    bPrepared = true;
  }
}
}   // namespace ns_BGSDistantObjectBlock_Prepare

// @f4 0x1407ab0e0
namespace ns_BGSBtoDB_DBTraits_ArgsType_dtor {
// src: PC_PDB_2019 0x1407ab0e0

class BGSTerrainNode;
class NiTexture;

template <typename T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSTextureDB
{
struct DBTraits
{
};
} // namespace BSTextureDB

namespace BSResource
{
struct EntryBase
{

};

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <typename T>
class EntryDB;

template <typename Traits, typename DB>
struct EntryDBTraits
{
    struct CArgs
    {
    };
};

template <typename Data, typename Args>
class Entry : public EntryBase
{
};

template <typename EntryType>
class EntryQueue
{
public:
    void Push(EntryType* apEntry);

    BSSpinLock lock;
    EntryType* first;
    EntryType** tail;
};

typedef Entry<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs>
    TextureEntry;

struct ReleaseQueue
{
    EntryQueue<TextureEntry> queues[64];
    uint32_t uiCurQueue;

    void Push(TextureEntry* apEntry)
    {
        const uint32_t& previous = uiCurQueue + 63;
        queues[previous & 0x3f].Push(apEntry);
    }
};

template <>
class EntryDB<BSTextureDB::DBTraits>
{
public:
    uint64_t databaseState[0x80 / sizeof(uint64_t)];
    uint64_t entryCache[0x80 / sizeof(uint64_t)];
    uint64_t entryStreamer[0x22600 / sizeof(uint64_t)];
    ReleaseQueue releaseQueue;

    void Release(TextureEntry* apEntry)
    {
        if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
        {
            releaseQueue.Push(apEntry);
        }
    }
};

template <typename EntryType, typename DBType>
struct RHandleType
{
    EntryType* pEntry;

    ~RHandleType();
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_23;

namespace BSResource
{
template <>
inline RHandleType<TextureEntry, EntryDB<BSTextureDB::DBTraits> >::~RHandleType()
{
    if (pEntry)
    {
        BSTSingletonSDMBase_pinstanceS_23->Release(pEntry);
    }
}
} // namespace BSResource

namespace BGSBtoDB
{
namespace DBTraits
{
class ArgsType
{
public:
    ~ArgsType();

    BGSTerrainNode* pNode;
    int iCellX;
    int iCellY;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Diffuse;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Normal;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Specular;
};
} // namespace DBTraits
} // namespace BGSBtoDB


BGSBtoDB::DBTraits::ArgsType::~ArgsType()
{
}
}   // namespace ns_BGSBtoDB_DBTraits_ArgsType_dtor

// @f4 0x1407ac220
namespace ns_BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantObjectBlock(void* queue);
extern void BSResource_Streamer_ScheduleRequest_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* aTable[0x400];
    uint8_t padTable[0x8000];
    uint8_t kQueue[0xa400];
    LightLock kLock;
    uint8_t padLock[0x94];
    StreamRequest* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1407ac220
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(kLock);
    bool bScheduled = false;

    for (StreamRequest* pReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantObjectBlock(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantObjectBlock(kQueue)) {
        _mm_mfence();
        Entry* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_BGSDistantObjectBlock(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3ff);
                uint32_t slot = 0x400;
                uint32_t probes = 0x400;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3ff;
                    --probes;
                } while (slot == 0x400);
                bScheduled = true;
                StreamRequest** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock

// @f4 0x1407ac750
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSDistantObjectBlock {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

class BGSDistantObjectBlock;
namespace BGSBtoDB {
struct DBTraits {
    struct ArgsType {
        uint64_t a[5];
        __forceinline ArgsType() { a[0]=0; a[1]=0; a[2]=0; a[3]=0; a[4]=0; }
        ~ArgsType();
    };
};
}

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        BGSBtoDB::DBTraits::ArgsType userArgs;
        BSFixedString name;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BGSDistantObjectBlock*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BGSBtoDB::DBTraits>>, 512> streamer;
    uint8_t unk101[83456 - 0x101];
    EntryBucketQueue<EntryT, 128> loadQueue;

    void EmptyLoadQueue();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>>::EmptyLoadQueue() {
    typedef EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSDistantObjectBlock

// @f4 0x1407ac940
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BGSDistantObjectBlock {
class BSFixedString {
public:
    void* pData;
    BSFixedString();
    ~BSFixedString();
};

class BGSDistantObjectBlock;
class BGSTerrainNode;
namespace BGSBtoDB {
    struct DBTraits {
        class ArgsType {
        public:
            BGSTerrainNode* pNode;
            void* pUnk08;
            void* pUnk10;
            void* pUnk18;
            void* pUnk20;
            ArgsType() : pNode(0), pUnk08(0), pUnk10(0), pUnk18(0), pUnk20(0) {}
            ~ArgsType();
        };
    };
}

namespace BSResource {
    struct EntryBase {};
    class IEntryDB;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {
            typename D::ArgsType kArgs;
            BSFixedString strName;
        };
    };

    template <class T, class A> class Entry : public EntryBase {};

    struct EntryDBBaseUtil {
        enum TryFailAction { TFA_FAIL = 0, TFA_REQUEUE = 1 };
        static TryFailAction ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> aQueues[N];
        uint32_t uiQueueIndex;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
    };

    template <class H, uint32_t N> class Streamer;

    template <class Traits> class EntryDBBase;
}

typedef BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> > BtoTraits;
typedef BSResource::Entry<BGSDistantObjectBlock*, BtoTraits::CArgs> BtoEntry;

namespace BSResource {
    template <> class Streamer<RHandleType<BtoEntry, EntryDB<BGSBtoDB::DBTraits> >, 512> {
    public:
        uint8_t unk000[0x14500];
        BtoEntry* PopMatchingEntry(const BtoEntry* apEntry, BtoTraits::CArgs& arArgs);
    };

    template <> class EntryDBBase<BtoTraits> : public EntryDBBaseUtil {
    public:
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint8_t ECache[0x80];
        Streamer<RHandleType<BtoEntry, EntryDB<BGSBtoDB::DBTraits> >, 512> EStreamer;
        EntryBucketQueue<BtoEntry, 128> ReleaseQueue;
    protected:
        void ForceLoadEntry(BtoEntry* apEntry, IEntryDB& arIEntryDB);
    private:
        bool LoadEntryFromQueue(BtoEntry* apEntry, const BtoTraits::CArgs& arArgs, bool abFlag);
    };
}

// src: PC_PDB_2019 0x1407ac940
void BSResource::EntryDBBase<BtoTraits>::ForceLoadEntry(BtoEntry* apEntry, IEntryDB& arIEntryDB) {
    BtoTraits::CArgs cargs;
    if (EStreamer.PopMatchingEntry(apEntry, cargs)) {
        LoadEntryFromQueue(apEntry, cargs, false);
    } else if (ForceWaitAction(apEntry, arIEntryDB) == TFA_REQUEUE) {
        // The ring slot before the current one; kept as add/and like the shipped code.
        const uint64_t& ruiPrev = ReleaseQueue.uiQueueIndex + 127;
        ReleaseQueue.aQueues[ruiPrev & 127].Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BGSDistantObjectBlock

// @f4 0x1407ace30
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BGSDistantObjectBlock {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

class BGSTerrainNode;
class BGSDistantObjectBlock;

namespace BGSBtoDB {
struct DBTraits {
    typedef BGSDistantObjectBlock* DataType;
    class ArgsType {
    public:
        BGSTerrainNode* pNode;
        int32_t iCellX;
        int32_t iCellY;
        void* hDiffuse;
        void* hNormal;
        void* hSpecular;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BGSBtoDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[10400];
    EntryBucketQueue<EntryType, 128> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1407ace30
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BGSBtoDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BGSDistantObjectBlock

// @f4 0x1407ad1e0
namespace ns_BSResource_Streamer_PopBestRequest_BGSDistantObjectBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;

    inline StreamRequest* GetRight() { return pRight; }
    inline StreamRequest* GetParent() { return (StreamRequest*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest* GetLeft() { return pLeft; }
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest** appDeadHead) throw();
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest** appDeadHead) throw();
extern BSResource::Entry* BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest* pReq, BSResource::CArgs* apArgs);
extern void BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest*& arpDeadHead) throw();

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x14400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1407ad1e0
Entry* Streamer::PopBestRequest(CArgs* apArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(this, &pDeadHead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BGSDistantObjectBlock(this, &pDeadHead);
            if (pReq) {
                pResult = BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(this, pReq, apArgs);
                if (pReq == pBestNode) {
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = pReq->GetParent();
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = cur->GetParent();
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_BGSDistantObjectBlock

// @f4 0x1407ad370
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BGSDistantObjectBlock {
// Pops streamer requests of at least the given priority and loads them until one load fails to complete
// or the streamer has nothing left; returns whether any request was popped.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

class BGSTerrainNode;
class BGSDistantObjectBlock;
class NiTexture;

template <class T>
class NiPointer;

namespace BSResource
{
    template <class T, class Args>
    class Entry
    {
    public:
        typedef Args Args_t;

        uint64_t unk00;
    };

    template <class EntryType, class DB>
    class RHandleType
    {
    public:
        typedef EntryType Entry_t;

        RHandleType() : pEntry(0) {}
        ~RHandleType();

        EntryType* pEntry;
    };

    template <class HandleType, int SIZE>
    class Streamer
    {
    public:
        typedef typename HandleType::Entry_t Entry_t;
        typedef typename Entry_t::Args_t Args_t;

        Entry_t* PopRequestIfSameOrBetter(uint32_t aPriority, Args_t& args);

        uint64_t unk00;
    };

    template <class DBTraitsType>
    class EntryDB;

    template <class DBTraitsType, class DB>
    struct EntryDBTraits
    {
        typedef DBTraitsType DBTraits;
        typedef typename DBTraitsType::Value_t Value_t;

        struct CArgs : public DBTraitsType::ArgsType
        {
            BSFixedString name;
        };

        typedef Entry<Value_t, CArgs> Entry_t;
        typedef RHandleType<Entry_t, DB> Handle_t;
    };

    struct EntryDBBaseUtil
    {
        uint64_t unk00;
        uint64_t unk08;
    };

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil, public Traits::DBTraits
    {
        typedef typename Traits::Entry_t Entry_t;
        typedef typename Traits::CArgs CArgs;

    protected:
        bool PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);

    private:
        bool LoadEntryFromQueue(Entry_t* entry, const CArgs& args, bool abSkipIfBusy);

    public:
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
        Streamer<typename Traits::Handle_t, 512> EStreamer;  // 0x100
    };
}

namespace BSTextureDB
{
    struct DBTraits
    {
        typedef NiPointer<NiTexture> Value_t;

        class ArgsType;
    };
}

namespace BGSBtoDB
{
    typedef BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::Handle_t
        TextureHandle;

    struct DBTraits
    {
        typedef BGSDistantObjectBlock* Value_t;

        class ArgsType
        {
        public:
            ArgsType() : pNode(0), iCellX(0), iCellY(0) {}
            // src: PC_PDB_2019 0x1407ab0e0
            ~ArgsType();

            BGSTerrainNode* pNode;
            int iCellX;
            int iCellY;
            TextureHandle Diffuse;
            TextureHandle Normal;
            TextureHandle Specular;
        };

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
    };
}

// src: PC_PDB_2019 0x1407ad370
template <class Traits>
bool BSResource::EntryDBBase<Traits>::PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy)
{
    CArgs cargs;
    Entry_t* entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool popped = entry != 0;
    if (popped && !LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
        while ((entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs)) != 0) {
            if (LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
                break;
            }
        }
    }
    return popped;
}

template bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> > >::
    PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BGSDistantObjectBlock

// @f4 0x1407ad590
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BGSDistantObjectBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;

    inline StreamRequest* GetRight() { return pRight; }
    inline StreamRequest* GetParent() { return (StreamRequest*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest* GetLeft() { return pLeft; }
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest** appDeadHead) throw();
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest** appDeadHead) throw();
extern BSResource::Entry* BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest* pReq, BSResource::CArgs* apArgs);
extern void BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest*& arpDeadHead) throw();

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x14400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1407ad590
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs) {
    Entry* pResult = 0;
    StreamRequest* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(this, &pDeadHead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BGSDistantObjectBlock(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(this, pReq, apArgs);
                if (pReq == pBestNode) {
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = pReq->GetParent();
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = cur->GetParent();
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BGSDistantObjectBlock

// @f4 0x1407ad8c0
namespace ns_BGSBtoDB_DBTraits_ArgsType_QDiffuse {
class NiTexture : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer()
        : m_pObject(0)
    {
    }

    NiPointer(T* pObject)
    {
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    NiPointer(const NiPointer& aRhs)
    {
        T* pObject = aRhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSResource
{
    struct EntryBase
    {
        uint64_t uiField00;
        uint32_t uiField08;
        uint32_t uiFlags;
        uint64_t uiField10;
        uint64_t uiField18;

        bool QReady() const
        {
            uint32_t uiState = uiFlags & 0x70000000u;
            return uiState == 0x30000000u || uiState == 0x40000000u;
        }
    };

    template <class T>
    struct Entry : public EntryBase
    {
        T Data;
    };

    template <class EntryT>
    struct RHandleType
    {
        EntryT* volatile pEntry;

        bool QReady() const
        {
            EntryT* p = pEntry;
            return p && p->QReady();
        }
    };
}

namespace BGSBtoDB
{
    namespace DBTraits
    {
        class ArgsType
        {
        public:
            NiTexture* QDiffuse() const;

            void* pNode;
            int iCellX;
            int iCellY;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Diffuse;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Normal;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Specular;
        };
    }
}

// src: PC_PDB_2019 0x1407ad8c0
NiTexture* BGSBtoDB::DBTraits::ArgsType::QDiffuse() const
{
    return Diffuse.QReady() ? Diffuse.pEntry->Data : NiPointer<NiTexture>();
}
}   // namespace ns_BGSBtoDB_DBTraits_ArgsType_QDiffuse

// @f4 0x1407ada20
namespace ns_BGSBtoDB_DBTraits_ArgsType_QNormal {
class NiTexture : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer()
        : m_pObject(0)
    {
    }

    NiPointer(T* pObject)
    {
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    NiPointer(const NiPointer& aRhs)
    {
        T* pObject = aRhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSResource
{
    struct EntryBase
    {
        uint64_t uiField00;
        uint32_t uiField08;
        uint32_t uiFlags;
        uint64_t uiField10;
        uint64_t uiField18;

        bool QReady() const
        {
            uint32_t uiState = uiFlags & 0x70000000u;
            return uiState == 0x30000000u || uiState == 0x40000000u;
        }
    };

    template <class T>
    struct Entry : public EntryBase
    {
        T Data;
    };

    template <class EntryT>
    struct RHandleType
    {
        EntryT* volatile pEntry;

        bool QReady() const
        {
            EntryT* p = pEntry;
            return p && p->QReady();
        }
    };
}

namespace BGSBtoDB
{
    namespace DBTraits
    {
        class ArgsType
        {
        public:
            NiTexture* QDiffuse() const;
            NiTexture* QNormal() const;
            NiTexture* QSpecular() const;

            void* pNode;
            int iCellX;
            int iCellY;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Diffuse;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Normal;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Specular;
        };
    }
}

// src: PC_PDB_2019 0x1407ada20
NiTexture* BGSBtoDB::DBTraits::ArgsType::QNormal() const
{
    return Normal.QReady() ? Normal.pEntry->Data : NiPointer<NiTexture>();
}
}   // namespace ns_BGSBtoDB_DBTraits_ArgsType_QNormal

// @f4 0x1407adbb0
namespace ns_BGSBtoDB_DBTraits_ArgsType_QSpecular {
class NiTexture : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer()
        : m_pObject(0)
    {
    }

    NiPointer(T* pObject)
    {
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    NiPointer(const NiPointer& aRhs)
    {
        T* pObject = aRhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSResource
{
    struct EntryBase
    {
        uint64_t uiField00;
        uint32_t uiField08;
        uint32_t uiFlags;
        uint64_t uiField10;
        uint64_t uiField18;

        bool QReady() const
        {
            uint32_t uiState = uiFlags & 0x70000000u;
            return uiState == 0x30000000u || uiState == 0x40000000u;
        }
    };

    template <class T>
    struct Entry : public EntryBase
    {
        T Data;
    };

    template <class EntryT>
    struct RHandleType
    {
        EntryT* volatile pEntry;

        bool QReady() const
        {
            EntryT* p = pEntry;
            return p && p->QReady();
        }
    };
}

namespace BGSBtoDB
{
    namespace DBTraits
    {
        class ArgsType
        {
        public:
            NiTexture* QDiffuse() const;
            NiTexture* QNormal() const;
            NiTexture* QSpecular() const;

            void* pNode;
            int iCellX;
            int iCellY;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Diffuse;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Normal;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Specular;
        };
    }
}

// src: PC_PDB_2019 0x1407adbb0
NiTexture* BGSBtoDB::DBTraits::ArgsType::QSpecular() const
{
    return Specular.QReady() ? Specular.pEntry->Data : NiPointer<NiTexture>();
}
}   // namespace ns_BGSBtoDB_DBTraits_ArgsType_QSpecular

// @f4 0x1407adf00
namespace ns_BSResource_Streamer_ReleaseRequest_BGSDistantObjectBlock {
class BGSDistantObjectBlock;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSBtoDB { struct DBTraits { struct ArgsType { uint8_t unk00[0x28]; ~ArgsType(); }; }; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSBtoDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSBtoDB::DBTraits> {
public:
    uint8_t unk00[0x14700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x2200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSBtoDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_94;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_94;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BGSBtoDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x2000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x2200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x1407adf00
template <>
void BSResource::Streamer<BSResource::TargetHandle, 512>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_BGSDistantObjectBlock

// @f4 0x1407adfc0
namespace ns_BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock {
class BGSDistantObjectBlock;
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSBtoDB { struct DBTraits { struct ArgsType { uint8_t unk00[0x28]; ~ArgsType(); }; }; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSBtoDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSBtoDB::DBTraits> {
public:
    uint8_t unk00[0x14700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x2200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSBtoDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_94;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_94;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BGSBtoDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x2000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x2200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x1407adfc0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 512>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock

// @f4 0x1407ae7c0
namespace ns_BSResource_Streamer_Request_BGSDistantObjectBlock {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};

class BGSDistantObjectBlock;

namespace BGSBtoDB {
    struct DBTraits {
        // Layout unknown; only the 40-byte size is used here (the copy is out of line).
        struct ArgsType {
            unsigned long long auiUnknown[5];   // meaning unknown
        };
    };
}

class FileStream {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            CArgs(const CArgs& arOther);

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> > BtoTraits;

    template<class Value>
    class Entry<Value, BtoTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        FileStream* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<BGSDistantObjectBlock*, BtoTraits::CArgs>, EntryDB<BGSBtoDB::DBTraits> > ObjectHandle;

    template<>
    class __declspec(align(128)) Streamer<ObjectHandle, 512> {
    public:
        typedef StreamerTraits<ObjectHandle, 512>::StreamRequest StreamRequest;
        typedef BtoTraits::CArgs CArgs;

        bool Request(Entry<BGSDistantObjectBlock*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[1024];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 512, 0> Queue;
        CArgs CArgsA[512];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
    };
}

// src: PC_PDB_2019 0x1407ae7c0
bool BSResource::Streamer<BSResource::ObjectHandle, 512>::Request(Entry<BGSDistantObjectBlock*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSResource_Streamer_Request_BGSDistantObjectBlock
