// Functions of game/ai/animation/AnimationObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"

// @f4 0x140f8c8f0
namespace ns_AnimationObject_dtor {
class TESObjectANIO;
class HandleManager;
class NiLight;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    unsigned int m_uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class NiAVObject : public NiRefObject
{
};

class ShadowSceneNode
{
public:
    void RemoveLight(NiLight* apLight);
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;  // +08 in a class with a vtable
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement((long*)&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess

    BSTSmartPointer() : pPtr(0) {}
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
};

class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager>& arspManager);
};

class BSAnimationGraphEvent;
class BSTAnimationGraphDataChannel;

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VirtualSlot08();  // placeholder: not used here
    virtual void VirtualSlot10();  // placeholder: not used here
    virtual void VirtualSlot18();  // placeholder: not used here
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const
    {
        return GetAnimationGraphManagerImpl(arspGraphManager);
    }
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
protected:
    virtual ~SimpleAnimationGraphManagerHolder();

    BSTSmartPointer<BSAnimationGraphManager> spAnimationGraphManager;  // +08 guess
    unsigned __int64 uiUnknown10;                                       // +10 meaning unknown
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }

// Only the bases up to the animation graph holder are needed here.
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

class QueuedAnimationObject
{
public:
    virtual ~QueuedAnimationObject();

    void DecRefCount()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    unsigned __int64 uiUnknown08;  // +08 meaning unknown
    unsigned __int64 uiUnknown10;  // +10 meaning unknown
    unsigned __int64 uiUnknown18;  // +18 meaning unknown
    unsigned __int64 uiUnknown20;  // +20 meaning unknown
    unsigned __int64 uiUnknown28;  // +28 meaning unknown
    unsigned int uiRefCount;       // +30
};

class TaskQueueInterface
{
public:
    void QueueNodeDetach(NiAVObject* __restrict apNode);
};

extern ShadowSceneNode* BSShaderManager_St;     // the main shadow scene node (guess)
extern TaskQueueInterface* TaskQueueInterface_pInstance;  // TaskQueueInterface singleton

// Stands in for the source's lambda (it captures the shadow scene node by reference): it removes every light
// in the scene graph from the shadow scene node.
struct RemoveSceneLights
{
    ShadowSceneNode*& rpShadowSceneNode;

    RemoveSceneLights(ShadowSceneNode*& arpShadowSceneNode) : rpShadowSceneNode(arpShadowSceneNode) {}
};

// BSVisit::TraverseScenegraphAVObjects instantiated for that lambda.
int BSVisit_TraverseScenegraphAVObjects_lambda_1c70347b(NiAVObject* apObject, const RemoveSceneLights& arFunctor);

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationObject();

    BSPointerHandle<TESObjectREFR> hRef;           // +1C
    TESObjectANIO* pTESAnimObject;                 // +20
    NiPointer<NiAVObject> spLoaded3D;              // +28
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;  // +30
    unsigned __int64 BackupCheckOnRelease;         // +38
    bool bAttachVisible;                           // +40
    bool bLoadOnFinishLoadSave;                    // +41
};

// src: PC_PDB_2019 0x140f8c8f0
AnimationObject::~AnimationObject()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);

    if (spLoaded3D)
    {
        ShadowSceneNode* pssn = BSShaderManager_St;
        if (pssn)
        {
            BSVisit_TraverseScenegraphAVObjects_lambda_1c70347b(spLoaded3D, RemoveSceneLights(pssn));
        }
        TaskQueueInterface_pInstance->QueueNodeDetach(spLoaded3D);
    }

    BSTSmartPointer<BSAnimationGraphManager> spobjectAnimGraph;
    if (spref && GetAnimationGraphManager(spobjectAnimGraph))
    {
        BSTSmartPointer<BSAnimationGraphManager> spactorAnimGraph;
        if (spref->GetAnimationGraphManager(spactorAnimGraph))
            spactorAnimGraph->RemoveDependentManager(spobjectAnimGraph);
    }

    spLoaded3D = 0;
}
}   // namespace ns_AnimationObject_dtor

// @f4 0x140f8cce0
namespace ns_AnimationObjects_QueueAnimationObject {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

// The thread's current memory context.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for the lifetime of the object.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

// A lock that a thread may take only once.
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        uint32_t uiSpins = 0;
        if (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            do
            {
                if (uiSpins < 10000)
                {
                    ++uiSpins;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange(&iLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

template <class T>
class BSAutoLock
{
public:
    explicit BSAutoLock(T& arLock) : pLock(&arLock) { pLock->Lock(); }
    ~BSAutoLock()
    {
        if (pLock)
        {
            pLock->Unlock();
        }
    }

    T* pLock;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// Reference count whose low ten bits count the strong references.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class TESModel
{
public:
    virtual ~TESModel();
};

class TESObjectANIO : public TESForm, public TESModel
{
};

class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    bool operator==(const BSUntypedPointerHandle& arHandle) const { return iBits == arHandle.iBits; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointer);
};

// The player's handle.
extern BSPointerHandle<TESObjectREFR> hPlayer_2;

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
        {
            pObject->IncRef();
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject)
    {
        if (pObject)
        {
            pObject->IncRef();
        }
        pObject = arPointer.pObject;
    }
    ~BSTSmartPointer()
    {
        if (pObject)
        {
            pObject->DecRef();
        }
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRef();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRef();
            }
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    template <class U>
    void Add(const U& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
        }
    }
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_HIGH
};

class QueuedFile
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    virtual ~QueuedFile();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            delete this;
        }
    }
    void QueueMe();

    uint8_t pad08[0x28];
    volatile long iRefCount;
};

class QueuedAnimationObject : public QueuedFile
{
public:
    QueuedAnimationObject(TESModel* apModel, IO_TASK_PRIORITY aePriority);

    uint8_t pad38[0xA8];
};

class SimpleAnimationGraphManagerHolder
{
protected:
    SimpleAnimationGraphManagerHolder();

public:
    virtual ~SimpleAnimationGraphManagerHolder();

    uint8_t pad08[0x10];
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    long uiRefCount;
};

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    AnimationObject(BSPointerHandle<TESObjectREFR> ahRef, TESObjectANIO* apANIO, const BSTSmartPointer<QueuedAnimationObject>& arspQueued)
        : hRef(ahRef), pANIO(apANIO), p3D(nullptr), spQueued(arspQueued), usFlags(0)
    {
    }
    virtual ~AnimationObject();

    BSPointerHandle<TESObjectREFR> hRef;
    TESObjectANIO* pANIO;
    void* p3D;
    BSTSmartPointer<QueuedAnimationObject> spQueued;
    void* pUnknown38;
    uint16_t usFlags;
};

class AnimationObjects
{
public:
    void QueueAnimationObject(BSPointerHandle<TESObjectREFR> ahRef, TESObjectANIO* apANIO);

    void* pUnknown00;
    BSTArray<BSTSmartPointer<AnimationObject> > Objects;
    uint8_t pad20[0xC];
    BSNonReentrantSpinLock Lock;
};

// src: PC_PDB_2019 0x140f8cce0
void AnimationObjects::QueueAnimationObject(BSPointerHandle<TESObjectREFR> ahRef, TESObjectANIO* apANIO)
{
    MemoryContextScope context(0x65);
    BSTSmartPointer<QueuedAnimationObject> spQueued;
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
    if (spRef)
    {
        {
            BSAutoLock<BSNonReentrantSpinLock> locker(Lock);
            for (uint32_t i = 0; i < Objects.size; ++i)
            {
                AnimationObject* pObject = Objects[i];
                if (pObject && pObject->hRef == ahRef && pObject->pANIO == apANIO)
                {
                    return;
                }
            }
            spQueued = new QueuedAnimationObject(apANIO, (ahRef == hPlayer_2) ? IO_TASK_PRIORITY_CRITICAL : IO_TASK_PRIORITY_HIGH);
            AnimationObject* pObject = new AnimationObject(ahRef, apANIO, spQueued);
            Objects.Add(pObject);
        }
        if (spQueued)
        {
            spQueued->QueueMe();
        }
    }
}
}   // namespace ns_AnimationObjects_QueueAnimationObject

// @f4 0x140f8e370
namespace ns_AnimationObjects_SaveAnimation {
class HandleManager;

// src: PC_PDB_2019 (TESObjectANIO: an animation object form)
class TESObjectANIO : public TESForm
{
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (BGSSaveGameBuffer, 0x18 bytes)
class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    void SaveFormID(unsigned int auiFormID, unsigned int auiFlags);

    void* pVTable;                // 0x00
    void* pBuffer;                // 0x08 (BGSSaveLoadBuffer)
    unsigned int iBufferSize;     // 0x10
    unsigned int iBufferPosition; // 0x14
};

// src: PC_PDB_2019 (IAnimationStreamWrite: the writer the animation graphs save through)
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite() {}
    virtual bool WriteFloat(const float& arValue) = 0;
    virtual bool WriteInt(const int& arValue) = 0;
    virtual bool WriteString(const char* apValue) = 0;
    virtual bool WriteFixedString(const void* apValue) = 0;
    virtual bool WritePoint3(const void* apValue) = 0;
    virtual bool WriteQuaternion(const void* apValue) = 0;
    virtual bool WriteBool(const bool& arValue) = 0;
    virtual bool WriteChar(const char& arValue) = 0;
    virtual bool WriteUChar(const unsigned char& arValue) = 0;
    virtual bool WriteShort(const short& arValue) = 0;
    virtual bool WriteUShort(const unsigned short& arValue) = 0;
    virtual bool WriteUInt(const unsigned int& arValue) = 0;
};

// src: PC_PDB_2019 (AnimationStreamSaveGame: writes into a save game buffer)
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer* apBuffer) : pBuffer(apBuffer) {}
    virtual ~AnimationStreamSaveGame();
    virtual bool WriteFloat(const float& arValue);
    virtual bool WriteInt(const int& arValue);
    virtual bool WriteString(const char* apValue);
    virtual bool WriteFixedString(const void* apValue);
    virtual bool WritePoint3(const void* apValue);
    virtual bool WriteQuaternion(const void* apValue);
    virtual bool WriteBool(const bool& arValue);
    virtual bool WriteChar(const char& arValue);
    virtual bool WriteUChar(const unsigned char& arValue);
    virtual bool WriteShort(const short& arValue);
    virtual bool WriteUShort(const unsigned short& arValue);
    virtual bool WriteUInt(const unsigned int& arValue);

    BGSSaveGameBuffer* pBuffer;   // 0x08
};

// src: PC_PDB_2019 (AnimationObject: an animation object held by a reference)
class AnimationObject
{
public:
    // IAnimationGraphManagerHolder::SaveAnimationGraphManager (AnimationObject derives from it first)
    bool IAnimationGraphManagerHolder_SaveAnimationGraphManager_IAnimationStreamWrite_bool(IAnimationStreamWrite& arStream, bool abSaveGraph) const;

    void* pVTable;                // 0x00
    char cData08[0x1c - 0x08];
    ObjectRefHandle hRef;         // 0x1c
    TESObjectANIO* pAnimObject;   // 0x20
};

// src: PC_PDB_2019 (the save game version holder)
struct SaveGameVersion
{
    char cData00[0x18];
    unsigned int uiVersion;   // 0x18
};
extern SaveGameVersion* BSTSingletonSDMBase_pinstanceS_70;

// src: PC_PDB_2019 (AnimationObjects, 0x30 bytes)
class AnimationObjects
{
public:
    // A position in the animation object array.
    class iterator
    {
    public:
        explicit iterator(AnimationObject** appItem) : ppItem(appItem) {}
        AnimationObject*& operator*() const { return *ppItem; }
        iterator& operator++() { ++ppItem; return *this; }
        bool operator!=(const iterator& arOther) const { return ppItem != arOther.ppItem; }

        AnimationObject** ppItem;
    };

    iterator begin()
    {
        AnimationObject** ppFirst = 0;
        if (uiSize)
            ppFirst = pData;
        return iterator(ppFirst);
    }
    iterator end() { return iterator(!uiSize ? 0 : pData + uiSize); }

    void SaveAnimation(BGSSaveGameBuffer* apSaveGameBuffer);

    void* pVTable;                       // 0x00
    AnimationObject** pData;             // 0x08 (AnimObject: BSTArray<BSTSmartPointer<AnimationObject>>)
    unsigned int uiCapacity;             // 0x10
    unsigned int uiPad14;
    unsigned int uiSize;                 // 0x18
    unsigned int uiPad1c;
    void* pInputEnableLayer;             // 0x20
    unsigned int iInputLayerID;          // 0x28
    unsigned int ObjectALock;            // 0x2c
};

// Saves each animation object: the reference it plays on, its animation form and its graph, or empty entries.
// src: PC_PDB_2019 0x140f8e370
void AnimationObjects::SaveAnimation(BGSSaveGameBuffer* apSaveGameBuffer)
{
    if (apSaveGameBuffer)
    {
        AnimationStreamSaveGame saveStream(apSaveGameBuffer);
        const unsigned int uiVersion = BSTSingletonSDMBase_pinstanceS_70->uiVersion;
        static_cast<IAnimationStreamWrite&>(saveStream).WriteUInt(uiVersion);
        BGSSaveGameBuffer*& rpBuffer = apSaveGameBuffer;   // Q14: the loop reaches the buffer through a reference
        iterator it = begin();
        iterator& rit = it;   // Q14: the loop steps through a reference to the iterator
        for (const iterator itEnd = end(); rit != itEnd; ++rit)
        {
            if (*rit && (*rit)->pAnimObject)
            {
                {
                    ObjectRefHandle hRef = (*rit)->hRef;
                    NiPointer<TESObjectREFR> spRef;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
                    rpBuffer->SaveFormID(spRef, 0);
                }
                rpBuffer->SaveFormID((*rit)->pAnimObject->iFormID, 0);
                (*rit)->IAnimationGraphManagerHolder_SaveAnimationGraphManager_IAnimationStreamWrite_bool(saveStream, true);
            }
            else
            {
                rpBuffer->SaveFormID(0u, 0);
                rpBuffer->SaveFormID(0u, 0);
                const bool bSaveGraph = false;
                static_cast<IAnimationStreamWrite&>(saveStream).WriteBool(bSaveGraph);
            }
        }
    }
}
}   // namespace ns_AnimationObjects_SaveAnimation

// @f4 0x140f8e510
namespace ns_AnimationObjects_LoadAnimation {
template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSPointerHandle(const BSPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    bool operator==(const BSPointerHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }

    uint32_t uiHandle;
};

class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectREFR : public TESForm {
public:
    char pad08[0x28 - 8];
    uint32_t uiRefCount;   // 28
};

class TESObjectANIO : public TESForm {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->uiRefCount & 0x3ff) == 0)
        return BSPointerHandle<TESObjectREFR>();
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual uint8_t GetVersion() const;

    bool LoadFormID(unsigned int& arFormID);
};

struct IAnimationStreamRead_AnimationStreamLoadGame_dtor {
    virtual void Unk00();
    ~IAnimationStreamRead_AnimationStreamLoadGame_dtor();
};

class IAnimationStreamRead : public IAnimationStreamRead_AnimationStreamLoadGame_dtor {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual bool ReadImpl(unsigned int& arValue) = 0;

    bool Read(unsigned int& arValue) { return ReadImpl(arValue); }
};

class AnimationStreamLoadGame : public IAnimationStreamRead {
public:
    AnimationStreamLoadGame(BGSLoadGameBuffer* apBuffer) : pBuffer(apBuffer) {}
    virtual bool ReadImpl(unsigned int& arValue);

    BGSLoadGameBuffer* pBuffer;
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    long iRefCount;   // 08
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            p->DecRefCount();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    bool LoadAnimationGraphManager(IAnimationStreamRead& arStream);
    static bool LoadAnimationGraphManager(IAnimationStreamRead& arStream, const BSTSmartPointer<BSAnimationGraphManager>& arManager);
};

class QueuedAnimationObject;

class AnimationObject : public IAnimationGraphManagerHolder {
public:
    char pad08[0x1c - 8];
    BSPointerHandle<TESObjectREFR> hRef;     // 1c
    TESObjectANIO* pANIO;                    // 20
    void* pLoaded;                           // 28
    QueuedAnimationObject* pQueued;          // 30
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pItem[0] != aRhs.pItem[0]; }

        T* pItem[1];
    };

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

template <class T, class Buffer>
struct BSTSingletonSDM {
    uint8_t unk00;
};

struct BSTSingletonSDMOpStaticBuffer;
class BSInputEnableLayer;

class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer> {
public:
    void LoadAnimation(BGSLoadGameBuffer* apLoadGameBuffer);
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    bool Loaded(QueuedAnimationObject* apQueued, bool abForce);

    BSTArray<BSTSmartPointer<AnimationObject>, BSTArrayHeapAllocator> AnimObject;   // 08
    BSTSmartPointer<BSInputEnableLayer> pInputEnableLayer;                          // 20
    unsigned int iInputLayerID;                                                     // 28
    uint32_t ObjectALock;                                                           // 2c
};

// src: PC_PDB_2019 0x140f8e510
void AnimationObjects::LoadAnimation(BGSLoadGameBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer && apLoadGameBuffer->GetVersion() >= 0x11) {
        AnimationStreamLoadGame loadStream(apLoadGameBuffer);
        unsigned int count = 0;
        loadStream.Read(count);
        for (unsigned int i = 0; i < count; ++i) {
            unsigned int refID = 0;
            apLoadGameBuffer->LoadFormID(refID);
            BSPointerHandle<TESObjectREFR> href;
            href = GetHandle(dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(refID)));
            unsigned int anioID = 0;
            apLoadGameBuffer->LoadFormID(anioID);
            TESObjectANIO* panio = dynamic_cast<TESObjectANIO*>(TESForm::GetFormByNumericID(anioID));
            for (unsigned int j = 0; j < AnimObject.size; ++j) {
                AnimationObject* pobject = AnimObject[j];
                if (pobject && pobject->hRef == href && pobject->pANIO == panio && !pobject->pLoaded)
                    Loaded(pobject->pQueued, false);
            }
            bool bfound = false;
            bool* apfound[1] = { &bfound };
            for (BSTSmartPointer<AnimationObject>& spobject : AnimObject) {
                if (spobject && spobject->hRef == href && spobject->pANIO) {
                    spobject->LoadAnimationGraphManager(loadStream);
                    *apfound[0] = true;
                    break;
                }
            }
            if (!bfound) {
                BSTSmartPointer<BSAnimationGraphManager> spmanager;
                IAnimationGraphManagerHolder::LoadAnimationGraphManager(loadStream, spmanager);
            }
        }
    } else {
        LoadGame(apLoadGameBuffer);
    }
}
}   // namespace ns_AnimationObjects_LoadAnimation
