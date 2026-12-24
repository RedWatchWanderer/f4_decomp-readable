// Functions of gamebryo/corelibs/nimain/BSSkinInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x141bb2e20
namespace ns_BSSkin_Instance_CreateObject {
extern __declspec(thread) int32_t etMemContextS_2;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
    friend class BSSkin;
    friend class NiObject;
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
};
class BSSkin;
class NiObject {
public:
    virtual void Slot0();
    char pad[8];
};

class BSSkin {
public:
    class Instance : public NiObject {
    public:
        Instance() throw();
        static NiObject* CreateObject();
        static void* operator new(size_t size) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemAccess::Update();
            return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0x10, true);
        }
        char pad2[0xc0 - 16];
    };
};

// src: PC_PDB_2019 0x141bb2e20
NiObject* BSSkin::Instance::CreateObject()
{
    MemoryContextScope scope(0x3d);
    return new BSSkin::Instance();
}
}   // namespace ns_BSSkin_Instance_CreateObject

// @f4 0x141bb2eb0
namespace ns_BSSkin_Instance_ctor {
class NiObject {
public:
    virtual ~NiObject();
    uint64_t refCount;
protected:
    NiObject();
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(this); BSTArrayBase_ctor(&base); }
    BSTArrayBase base;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    T* pObject;
};

class NiAVObject;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

extern const __m128 NiTransform_IDENTITY;
extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x;
extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x;
extern const __m128 NiTransform_IDENTITY_m_Translate_x;

class NiMatrix3 {
public:
    NiMatrix3() {
        _mm_store_ps(&m_pEntry[0].m128_f32[0], _mm_load_ps(&NiTransform_IDENTITY.m128_f32[0]));
        _mm_store_ps(&m_pEntry[1].m128_f32[0], _mm_load_ps(&NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x.m128_f32[0]));
        _mm_store_ps(&m_pEntry[2].m128_f32[0], _mm_load_ps(&NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x.m128_f32[0]));
    }
    __m128 m_pEntry[3];
};
class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) { m_Translate = NiTransform_IDENTITY_m_Translate_x; }
    NiMatrix3 m_Rotate;
    union { __m128 m_Translate; struct { float x, y, z, m_fScale; }; };
};

namespace BSSkin {
class BoneData;

class Instance : public NiObject {
public:
    Instance();
    virtual ~Instance();

    BSTArray<const NiAVObject*> BoneA;
    BSTArray<const NiTransform*> BoneTransA;
    NiPointer<BoneData> spBoneData;
    const NiAVObject* pRootParent;
    NiPoint3A* pScaleA;
    struct SpinLockInit : BSSpinLock {
        SpinLockInit() { owningThread = 0; lockCount = 0; }
    } ProcessingBonesLock;
    NiTransform kPivotOriginOffset;
    void* pvBoneMatrices;
    void* pvPrevBoneMatrices;
    unsigned int uiNumMatrices;
    unsigned int uiNumRegisters;
    unsigned int uiAllocatedSize;
    unsigned int uiFrameID;
};

// src: PC_PDB_2019 0x141bb2eb0
Instance::Instance()
    : pRootParent(0)
    , pScaleA(0)
    , pvBoneMatrices(0)
    , pvPrevBoneMatrices(0)
    , uiNumMatrices(0)
    , uiNumRegisters(0)
    , uiAllocatedSize(0)
    , uiFrameID(~0U)
{
}
}
}   // namespace ns_BSSkin_Instance_ctor
