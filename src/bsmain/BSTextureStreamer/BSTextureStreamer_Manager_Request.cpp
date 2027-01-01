#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <memory>
#include "NiPointer.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"

class NiTexture;

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);

    const char* pData;
};

namespace BSGraphics
{
    struct TextureHeader
    {
        uint64_t uiUnknown00;   // meaning unknown
    };
}

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class CArgs> class Entry;

    template <class E, class DB> class RHandleType
    {
    public:
        E* pEntry;
    };

    template <class E, class DB> void Replicate(RHandleType<E, DB>& arDest, const RHandleType<E, DB>& arSource);
}

namespace BSTLocklessQueue
{
    template <class T, unsigned int N, unsigned int M> class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T* apItem);

        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown
    };

    template <class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase
    {
    public:
        T aEntries[N];
        Ptr kUsed;   // name guessed: filled requests are added here
        Ptr kFree;   // name guessed: unused entries are taken from here
    };

    template <class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M>
    {
    };
}

class BSThread
{
public:
    virtual ~BSThread();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
};


namespace BSResource
{
    struct NameFoundEvent;

    namespace Archive2
    {
        struct RegisteredEvent;
        struct ClearRegistryEvent;
    }
}



class BSEventFlag
{
public:
    void Set() { SetEvent(hEvent); }

    HANDLE hEvent;
};

namespace BSTextureStreamer
{
    typedef BSResource::RHandleType<
        BSResource::Entry<NiPointer<NiTexture>,
            BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    struct TextureDescHeader
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
    };

    struct ChunkDesc
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        uint64_t uiUnknown40;   // meaning unknown
        uint64_t uiUnknown48;   // meaning unknown
        uint64_t uiUnknown50;   // meaning unknown
        uint64_t uiUnknown58;   // meaning unknown
    };

    template <class Header> struct NativeDesc : public TextureDescHeader
    {
        const NativeDesc& operator=(const NativeDesc& arDesc);

        Header Info;
        ChunkDesc ChunkA;
        BSFixedString StreamName;
    };

    struct TextureRequest
    {
        NativeDesc<BSGraphics::TextureHeader> Desc;   // field names below are guesses from the parameters they receive
        uint64_t uiUnknown80;           // meaning unknown
        uint64_t uiUnknown88;           // meaning unknown
        uint64_t uiParentAndBlack;           // meaning unknown
        uint64_t pLeft;           // meaning unknown
        uint64_t pRight;           // meaning unknown
        uint64_t ppRoot;           // meaning unknown
        uint64_t pNext;           // meaning unknown
        uint64_t pAuxBatchLink;           // meaning unknown
        TextureHandle Handle;
        uint64_t spTexture;           // meaning unknown
        BSFixedString Name;
        uint64_t puiUserTag;           // meaning unknown
        uint64_t pInputBuffer;           // meaning unknown
        unsigned int uiMinLODOrSlice;
        unsigned int uiPriority;
        unsigned int uiReqID;
        unsigned int uiTotalLoadSize;       // meaning unknown
        uint64_t uiUnknownF8;           // meaning unknown
        unsigned int uiUnknown100;      // meaning unknown
        unsigned int eType;      // meaning unknown
        bool bForceSRGB;
        bool bAllowDegrade;
        bool bEscalated;               // meaning unknown
        bool bQueueAllocated;   // meaning unknown
        bool bNeedTagSignal;   // meaning unknown
        bool bDegradeInProgress;   // meaning unknown
    };

    struct TextureEscalateRequest
    {
        uint64_t uiUnknown00;   // meaning unknown
    };

    class StreamDetailI;

    class Manager :
        public BSThread,
        public BSTEventSink<BSResource::NameFoundEvent>,
        public BSTEventSink<BSResource::Archive2::RegisteredEvent>,
        public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
        public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        bool Request(const TextureHandle& arHandle, const char* apName, const NativeDesc<BSGraphics::TextureHeader>& arDesc,
            bool abForceSRGB, unsigned int auiMinLOD, unsigned int auiPriority, bool aAllowDegrade);

        BSTLocklessQueue::ObjMultiProdCons<TextureRequest, 2048, 0> RequestQueue;
        BSTLocklessQueue::ObjMultiProdCons<TextureEscalateRequest, 32, 0> EscalateQueue;
        std::unique_ptr<StreamDetailI> pThreadZStream;
        void* pThreadShadowBuffer;
        TextureRequest* pRootRequest;
        TextureRequest* pLowestRequest;
        BSEventFlag HasWork;
    };
}

extern long BSTextureStreamer_GlobalReqID;   // request id counter, real name unknown

// src: PC_PDB_2019 0x141cb9760
bool BSTextureStreamer::Manager::Request(const TextureHandle& arHandle, const char* apName,
    const NativeDesc<BSGraphics::TextureHeader>& arDesc, bool abForceSRGB, unsigned int auiMinLOD,
    unsigned int auiPriority, bool aAllowDegrade)
{
    unsigned int sleeper = 0;
    TextureRequest* prequest = RequestQueue.kFree.Next();
    while (!prequest) {
        HasWork.Set();
        unsigned int uiSleep;
        if (sleeper < 10000) {
            ++sleeper;
            uiSleep = 0;
        } else {
            uiSleep = 1;
        }
        Sleep(uiSleep);
        prequest = RequestQueue.kFree.Next();
    }

    prequest->Desc = arDesc;
    prequest->pNext = 0;
    BSResource::Replicate(prequest->Handle, arHandle);
    prequest->Name = arDesc.StreamName;
    prequest->uiPriority = auiPriority;
    prequest->uiReqID = _InterlockedIncrement(&BSTextureStreamer_GlobalReqID) - 1;
    prequest->uiMinLODOrSlice = auiMinLOD;
    prequest->bForceSRGB = abForceSRGB;
    prequest->bAllowDegrade = aAllowDegrade;
    prequest->puiUserTag = 0;
    prequest->eType = 2;
    prequest->bEscalated = false;
    prequest->bNeedTagSignal = true;
    prequest->bDegradeInProgress = false;
    RequestQueue.kUsed.Add(prequest);
    HasWork.Set();
    return true;
}

static_assert(sizeof(BSTextureStreamer::TextureRequest) == 0x110, "TextureRequest size");
static_assert(sizeof(BSTextureStreamer::ChunkDesc) == 96, "ChunkDesc size");
static_assert(offsetof(BSTextureStreamer::Manager, RequestQueue) == 128, "RequestQueue offset");
static_assert(offsetof(BSTextureStreamer::Manager, EscalateQueue) == 623744, "EscalateQueue offset");
static_assert(offsetof(BSTextureStreamer::Manager, HasWork) == 626080, "HasWork offset");
