// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140f0fdb0
namespace ns_ProcessLists_LoadTempEffects {
// src: PC_PDB_2019 0x140f0fdb0

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
    ~BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
public:
    ~BSTArray()
    {
        T* pData = static_cast<T*>(data);
        if (pData) {
            const uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i)
                pData[i].~T();
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    bool SetSize(uint32_t auiSize);
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDest) const;
};

class BGSSaveLoadScrapBuffer {
public:
    void* pBuffer;
    uint64_t unk08;
    uint64_t unk10;
};

class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
    uint32_t LoadVariableSizedValue();

    void* vtable;
    BGSSaveLoadScrapBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

enum TEMP_EFFECT_TYPE { TEMP_EFFECT_TYPE_COUNT = 7 };

class BSTempEffect : public NiRefObject {
public:
    static BSTempEffect* CreateEffectForLoadGame(TEMP_EFFECT_TYPE aeType);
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
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
};
extern uint32_t BSTempEffect_uiNextID;

class BGSDecalManager {
public:
    void LoadAllDecals(BGSLoadGameBuffer* apBuffer);
};
extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

template <class T>
struct BSSpinLockInlinePolicy {
    static __forceinline void Lock(T& arLock)
    {
        const uint32_t uiThread = GetCurrentThreadId();
        if (arLock.owningThread == uiThread) {
            _InterlockedIncrement((long*)&arLock.lockCount);
        } else {
            uint32_t uiSpins = 0;
            if (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0) {
                do {
                    if (uiSpins < 10000) {
                        ++uiSpins;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                } while (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0);
            }
            arLock.owningThread = uiThread;
            _mm_mfence();
        }
    }
    static void Unlock(T& arLock) { arLock.Unlock(); }
};

class ProcessLists {
public:
    void LoadTempEffects(BGSLoadGameBuffer* apLoadGameBuffer);

    char pad000[0xf8];
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> GlobalTempEffectA;
    BSSpinLock GlobalEffectsLock;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> MagicEffectA;
    BSSpinLock MagicEffectsLock;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> InterfaceEffectA;
    BSSpinLock InterfaceEffectsLock;
};

static __forceinline void LoadEffects(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arArray, BGSLoadGameBuffer* apBuffer)
{
    const uint32_t uiCount = apBuffer->LoadVariableSizedValue();
    arArray.SetSize(uiCount);
    if (uiCount) {
    uint64_t uiOffset = 0;
    for (uint32_t i = 0; i < uiCount; ++i) {
        char* pData = static_cast<char*>(arArray.data);
        TEMP_EFFECT_TYPE etype = TEMP_EFFECT_TYPE_COUNT;
        apBuffer->LoadDataEndian(&etype, 4, 4);
        *reinterpret_cast<NiPointer<BSTempEffect>*>(pData + uiOffset) = BSTempEffect::CreateEffectForLoadGame(etype);
        (*reinterpret_cast<NiPointer<BSTempEffect>*>(pData + uiOffset))->LoadGame(apBuffer);
        uiOffset += sizeof(NiPointer<BSTempEffect>);
    }}
}

void ProcessLists::LoadTempEffects(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BSTSingletonSDMBase_pinstanceS_BGSDecalManager->LoadAllDecals(apLoadGameBuffer);
    uint32_t uinextID = 0;
    apLoadGameBuffer->LoadDataEndian(&uinextID, 4, 4);
    BSTempEffect_uiNextID = uinextID;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> tempArray;
    LoadEffects(tempArray, apLoadGameBuffer);
    {
        BSAutoLock<BSSpinLock, BSSpinLockInlinePolicy> locker(GlobalEffectsLock);
        tempArray.AppendTo(GlobalTempEffectA);
    }
    LoadEffects(tempArray, apLoadGameBuffer);
    {
        BSAutoLock<BSSpinLock, BSSpinLockInlinePolicy> locker(MagicEffectsLock);
        tempArray.AppendTo(MagicEffectA);
    }
    LoadEffects(tempArray, apLoadGameBuffer);
    {
        BSAutoLock<BSSpinLock, BSSpinLockInlinePolicy> locker(InterfaceEffectsLock);
        tempArray.AppendTo(InterfaceEffectA);
    }
}
}   // namespace ns_ProcessLists_LoadTempEffects

// @f4 0x140f1aa10
namespace ns_BSTArray_DestructItems_PackageLocationsAwaitingPaths {
class MemoryManager { public: static MemoryManager* GetSingleton(); };
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired);
inline MemoryManager* MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}
extern void BSTArrayBase_dtor(BSTArrayBase* self);
class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[24];
    };
};
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* self);
extern void BSTArray_DestructItems_BSActorPathingMessage(void* self, unsigned int aiStartIndex, unsigned int aiCount);

struct MessageArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~MessageArray() {
        if ((capacity & 0x80000000U) ? local : heap) {
            BSTArray_DestructItems_BSActorPathingMessage(this, 0, size);
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};
struct PathMessages {
    long refCount;
    MessageArray messages;
    static void operator delete(void* ptr) {
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), ptr, false);
    }
};

struct PackageLocation {
    virtual ~PackageLocation();
    long refCount;
};

template<class T>
class BSTSmartPointer {
    T* ptr;
public:
    static void Release(T* old) {
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    ~BSTSmartPointer() { Release(ptr); }
};

namespace {
struct PackageLocationsAwaitingPaths {
    unsigned int actorHandle;
    BSTSmartPointer<PackageLocation> location;
    BSTSmartPointer<PathMessages> messages;
};
}
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template<>
// src: PC_PDB_2019 0x140f1aa10
void BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount) {
    PackageLocationsAwaitingPaths* item = static_cast<PackageLocationsAwaitingPaths*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i) {
        item->~PackageLocationsAwaitingPaths();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_PackageLocationsAwaitingPaths
