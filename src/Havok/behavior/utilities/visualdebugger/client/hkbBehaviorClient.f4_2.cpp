// Functions of Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f437c0
namespace ns_hkbClientCharacterState_ctor_u_int64 {
// src: PC_PDB_2019 0x141f437c0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __m128 g_vectorfConstants_32_m128_f32_0;
extern "C" __m128 g_vectorfConstants_3_m128_f32_0;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkMemoryRouter {
    unsigned char m_fields[0x58];
    hkMemoryAllocator* m_heap;
    static __forceinline hkMemoryRouter& getInstance() {
        return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    short m_referenceCount;
    unsigned short m_memSizeAndFlags;

    __forceinline hkReferencedObject() : m_referenceCount(1), m_memSizeAndFlags(0xffff) {}
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
};

struct hkbClientSub16 {
    void* m_ptr;
    int m_a;
    int m_b;

    __forceinline hkbClientSub16() : m_ptr(0), m_a(0), m_b(-1) {}
    static void* operator new(size_t sz) {
        return hkMemoryRouter::getInstance().m_heap->blockAlloc((int)sz);
    }
};

class hkbClientCharacterState : public hkReferencedObject {
public:
    hkArray<void*> m_a10;
    hkArray<void*> m_a20;
    hkArray<void*> m_a30;
    hkArray<void*> m_a40;
    hkArray<void*> m_a50;
    hkArray<void*> m_a60;
    unsigned long long m_characterId;
    hkStringPtr m_s78;
    hkStringPtr m_s80;
    hkStringPtr m_s88;
    hkStringPtr m_s90;
    hkStringPtr m_s98;
    void* m_pA0;
    void* m_pA8;
    hkbClientSub16* m_pB0;
    bool m_bB8;
    int m_iBC;
    void* m_pC0;
    unsigned long long m_uC8;
    __m128 m_vD0;
    __m128 m_vE0;
    __m128 m_vF0;
    hkArray<void*> m_a100;
    hkArray<void*> m_a110;

    hkbClientCharacterState(unsigned long long characterId);
    virtual ~hkbClientCharacterState() {}
};

hkbClientCharacterState::hkbClientCharacterState(unsigned long long characterId)
    : m_characterId(characterId),
      m_pA0(0),
      m_pA8(0),
      m_pB0(0),
      m_bB8(false),
      m_iBC(0),
      m_pC0(0) {
    m_pB0 = new hkbClientSub16();
    m_vD0 = _mm_setzero_ps();
    m_vE0 = g_vectorfConstants_32_m128_f32_0;
    m_vF0 = g_vectorfConstants_3_m128_f32_0;
}
}   // namespace ns_hkbClientCharacterState_ctor_u_int64

// @f4 0x141f43940
namespace ns_hkbClientCharacterState_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f43940 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbClientCharacterState : public hkReferencedObject
{
public:
    hkbClientCharacterState(hkFinishLoadedObjectFlag);

    uint8_t m_deformableSkinIds[0x10];   // 10 hkArray<unsigned __int64,hkContainerHeapAllocator>
    uint8_t m_rigidSkinIds[0x10];   // 20 hkArray<unsigned __int64,hkContainerHeapAllocator>
    uint8_t m_externalEventIds[0x10];   // 30 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_auxiliaryInfo[0x10];   // 40 hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>,hkContainerHeapAllocator>
    uint8_t m_activeEventIds[0x10];   // 50 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_activeVariableIds[0x10];   // 60 hkArray<short,hkContainerHeapAllocator>
    unsigned __int64 m_characterId;   // 70
    hkStringPtr m_instanceName;   // 78
    hkStringPtr m_templateName;   // 80
    hkStringPtr m_fullPathToProject;   // 88
    hkStringPtr m_localScriptsPath;   // 90
    hkStringPtr m_remoteScriptsPath;   // 98
    uint8_t m_behaviorData[0x8];   // A0 hkRefPtr<hkbBehaviorGraphData>
    uint8_t m_behaviorInternalState[0x8];   // A8 hkRefPtr<hkbBehaviorGraphInternalState>
    void* m_nodeIdToInternalStateMap;   // B0 hkPointerMap<unsigned short,hkReferencedObject *,hkContainerHeapAllocator>*
    uint8_t m_visible[0x4];   // B8 hkBool
    float m_elapsedSimulationTime;   // BC
    uint8_t m_skeleton[0x10];   // C0 hkRefPtr<hkaSkeleton>
    uint8_t m_worldFromModel[0x30];   // D0 hkQsTransformf
    uint8_t m_poseModelSpace[0x10];   // 100 hkArray<hkQsTransformf,hkContainerHeapAllocator>
    uint8_t m_rigidAttachmentTransforms[0x10];   // 110 hkArray<hkQsTransformf,hkContainerHeapAllocator>
};

hkbClientCharacterState::hkbClientCharacterState(hkFinishLoadedObjectFlag flag)
    : m_instanceName(flag), m_templateName(flag), m_fullPathToProject(flag), m_localScriptsPath(flag), m_remoteScriptsPath(flag)
{
}
}   // namespace ns_hkbClientCharacterState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f439b0
namespace ns_hkbClientCharacterState_dtor {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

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
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjectArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjectArray() {
        T* p = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            p[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class KEY>
struct hkMapOperations {};

template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    uint8_t m_storage[0x10];
};

template <class KEY, class VAL, class OPS, class ALLOC>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() {
        this->clearAndDeallocate(ALLOC::get());
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkMap)));
    }
};

class hkbAuxiliaryNodeInfo : public hkReferencedObject {};
class hkbBehaviorGraphData : public hkReferencedObject {};
class hkbBehaviorGraphInternalState : public hkReferencedObject {};
class hkaSkeleton : public hkReferencedObject {};

struct __declspec(align(16)) hkQsTransformf {
    float m_data[12];
};

// src: PC_PDB_2019 0x141f439b0
class hkbClientCharacterState : public hkReferencedObject {
public:
    virtual ~hkbClientCharacterState();

    hkPodArray<uint64_t> m_deformableSkinIds;
    hkPodArray<uint64_t> m_rigidSkinIds;
    hkPodArray<int16_t> m_externalEventIds;
    hkObjectArray<hkRefPtr<hkbAuxiliaryNodeInfo> > m_auxiliaryInfo;
    hkPodArray<int16_t> m_activeEventIds;
    hkPodArray<int16_t> m_activeVariableIds;
    uint64_t m_characterId;
    hkStringPtr m_instanceName;
    hkStringPtr m_templateName;
    hkStringPtr m_fullPathToProject;
    hkStringPtr m_localScriptsPath;
    hkStringPtr m_remoteScriptsPath;
    hkRefPtr<hkbBehaviorGraphData> m_behaviorData;
    hkRefPtr<hkbBehaviorGraphInternalState> m_behaviorInternalState;
    hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator>* m_nodeIdToInternalStateMap;
    uint8_t m_visible;
    float m_elapsedSimulationTime;
    hkRefPtr<hkaSkeleton> m_skeleton;
    hkQsTransformf m_worldFromModel;
    hkPodArray<hkQsTransformf> m_poseModelSpace;
    hkPodArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

// src: PC_PDB_2019 0x141f439b0
hkbClientCharacterState::~hkbClientCharacterState() {
    delete m_nodeIdToInternalStateMap;
}
}   // namespace ns_hkbClientCharacterState_dtor

// @f4 0x141f43e30
namespace ns_hkbBehaviorClient_dtor {
// src: PC_PDB_2019 0x141f43e30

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

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct hkStringMapOperations {};

template <class Ops, class Alloc>
class hkCachedHashMap {
public:
    uint8_t unk[0x18];
    ~hkCachedHashMap();
};

class hkRemoteObjectClientSideListener {
public:
    virtual ~hkRemoteObjectClientSideListener() {}
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    virtual ~hkbBehaviorClient();
    uint64_t unk18;                                                  // +0x18
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk20;               // +0x20
    hkPodArray<uint64_t> m_unk30;                                    // +0x30
    hkRefPtr<hkReferencedObject> m_unk40;                            // +0x40
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_unk48; // +0x48
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_unk60; // +0x60
};

hkbBehaviorClient::~hkbBehaviorClient() {
}
}   // namespace ns_hkbBehaviorClient_dtor
