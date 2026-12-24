// Functions of Havok/behavior/utilities/utils/hkbProjectAssetManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14198e6e0
namespace ns_hkbProjectAssetManager_dtor {
// src: PC_PDB_2019 0x14198e6e0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

struct hkStringMapOperations {};

template <class Ops, class Alloc>
class hkCachedHashMap {
public:
    uint8_t unk[0x18];
    ~hkCachedHashMap();
};

template <class V, class Alloc>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc> {
public:
    void clear();
    __forceinline ~hkStorageStringMap() {
        clear();
    }
};

template <class K>
struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase {
public:
    uint8_t unk[0x10];
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <class K, class V, class Alloc>
class hkPointerMap {
public:
    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> > m_map;
    __forceinline ~hkPointerMap() {
        m_map.clearAndDeallocate(hkContainerHeapAllocator::get());
    }
};

class hkbProjectData;
class hkbBehaviorGraph;

class hkbProjectAssetManager : public hkReferencedObject {
public:
    struct CharacterInfo;
    struct ProjectDependencies;

    virtual ~hkbProjectAssetManager();
    void clearAssets();

    hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator> m_unk10;      // +0x10
    hkStorageStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator> m_unk28;    // +0x28
    hkStorageStringMap<CharacterInfo*, hkContainerHeapAllocator> m_unk40;       // +0x40
    hkPointerMap<uint64_t, uint64_t, hkContainerHeapAllocator> m_unk58;         // +0x58
    hkRefPtr<hkReferencedObject> m_unk68;                                       // +0x68
    hkRefPtr<hkReferencedObject> m_unk70;                                       // +0x70
    hkPointerMap<uint64_t, uint64_t, hkContainerHeapAllocator> m_unk78;         // +0x78
    uint64_t unk88;                                                             // +0x88
    hkStorageStringMap<ProjectDependencies*, hkContainerHeapAllocator> m_unk90; // +0x90
    hkRefPtr<hkReferencedObject> m_unkA8;                                       // +0xa8
};

hkbProjectAssetManager::~hkbProjectAssetManager() {
    clearAssets();
}
}   // namespace ns_hkbProjectAssetManager_dtor

// @f4 0x141993100
namespace ns_hkbProjectAssetManager_accessAnimationBindingSetInfo {
class hkMemoryAllocator;

extern "C" {
    extern unsigned long hkMemoryRouter_s_memoryRouter;
    extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

class hkbAnimationBindingSet;

class hkMemoryAllocator
{
public:
    virtual void* reserve0() = 0;
    virtual void* allocate(int size) = 0;
};

template <class K>
struct hkMapOperations
{
};

template <class K, class V, class OPS>
class hkMapBase
{
public:
    unsigned int insert(hkMemoryAllocator& allocator, K key, V value);
};

class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);
    char padding[0x18];
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buffer, int bufferSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

struct hkThreadMemory
{
    char padding[0x58];
    hkMemoryAllocator* allocator;
};

class hkbProjectAssetManager
{
    struct CharacterInfo
    {
        char padding[24];
    };

    struct AnimationBindingSetInfo
    {
        void* characterData;
        int characterCount;
        unsigned int characterCapacity;
        CharacterInfo* characterInfo;
    };

    AnimationBindingSetInfo* getAnimationBindingSetInfo(hkbAnimationBindingSet* animationBindingSet);
    AnimationBindingSetInfo* accessAnimationBindingSetInfo(hkbAnimationBindingSet* animationBindingSet,
                                                           CharacterInfo* characterInfo);

    char padding[0x58];
    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> > m_animationBindingSetInfos;
};

// src: PC_PDB_2019 0x141993100
hkbProjectAssetManager::AnimationBindingSetInfo* hkbProjectAssetManager::accessAnimationBindingSetInfo(
    hkbAnimationBindingSet* animationBindingSet, CharacterInfo* characterInfo)
{
    if (animationBindingSet == nullptr || characterInfo == nullptr)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, 0x200);
        ostr << "Invalid function input.";
        if (hkError::messageError(0x28958f25, assertBuf, "Utils\\hkbProjectAssetManager.cpp", 0x3f0) != 0)
        {
            __debugbreak();
        }
        return nullptr;
    }

    AnimationBindingSetInfo* info = getAnimationBindingSetInfo(animationBindingSet);
    if (info == nullptr)
    {
        hkThreadMemory* memory = static_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        info = static_cast<AnimationBindingSetInfo*>(memory->allocator->allocate(sizeof(AnimationBindingSetInfo)));
        if (info != nullptr)
        {
            info->characterData = nullptr;
            info->characterCount = 0;
            info->characterCapacity = 0x80000000u;
        }
        else
        {
            info = nullptr;
        }
        info->characterInfo = characterInfo;
        m_animationBindingSetInfos.insert(hkContainerHeapAllocator_s_alloc, reinterpret_cast<uint64_t>(animationBindingSet),
                                          reinterpret_cast<uint64_t>(info));
    }
    return info;
}
}   // namespace ns_hkbProjectAssetManager_accessAnimationBindingSetInfo

// @f4 0x1419936c0
namespace ns_hkbProjectAssetManager_CharacterInfo_dtor {
// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkbCharacterSetup)
class hkbCharacterSetup : public hkReferencedObject
{
};

// src: Havok (hkbRagdollInterface)
class hkbRagdollInterface : public hkReferencedObject
{
};

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (hkbProjectAssetManager, Havok/Behavior/Utilities/Utils/hkbProjectAssetManager.cpp)
class hkbProjectAssetManager
{
public:
    // src: PC_PDB_2019 (hkbProjectAssetManager::CharacterInfo)
    struct CharacterInfo
    {
        ~CharacterInfo();

        hkRefPtr<hkbCharacterSetup> m_characterSetup;        // 00
        hkRefPtr<hkbRagdollInterface> m_ragdollInterface;    // 08
        hkStringPtr m_projectName;                           // 10
    };
};

// src: PC_PDB_2019 0x1419936c0
// Releases the project name, then the ragdoll interface and character setup references.
hkbProjectAssetManager::CharacterInfo::~CharacterInfo()
{
}
}   // namespace ns_hkbProjectAssetManager_CharacterInfo_dtor
