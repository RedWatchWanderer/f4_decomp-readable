// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocatorBase.h"
#include "BSTEventSink.h"

// @f4 0x14080bf60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSSynchronizedAnimationInstance_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

struct BSTransformDeltaEvent;
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

// The allocator base constructor is out of line in the game and the shared header declares none,
// so it is called through its address.
extern void BSTAlignedHeapArrayAllocatorBase_ctor(BSTAlignedHeapArrayAllocatorBase* self);
extern const void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

struct AlignedAllocator {
    BSTAlignedHeapArrayAllocatorBase base;
    AlignedAllocator() { BSTAlignedHeapArrayAllocatorBase_ctor(&base); }
};

// The game's functor for this array is a plain two-word object: its vtable and the allocator it works on.
struct AlignedFunctor {
    const void* const* vtable;
    AlignedAllocator* allocator;
};

// Element of the scene array: only its size (0x150) matters here.
struct CharacterData {
    char data[0x150];
};

class CharacterArray : public AlignedAllocator, public BSTArrayBase {
public:
    explicit CharacterArray(unsigned int auiCount) {
        AlignedFunctor functor;
        functor.vtable = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
        functor.allocator = this;
        InitialReserve(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), auiCount, sizeof(CharacterData));
    }
};

struct HandleAllocator {
    unsigned int uiCapacity;
    unsigned int uiPad;
    char local[8];
    HandleAllocator() : uiCapacity(0x80000000) {}
};
// Small array of two handles: capacity word, inline buffer, then the element count; padded so the lock after it starts on 8 bytes.
class __declspec(align(8)) HandleSmallArray : public HandleAllocator, public BSTArrayBase {};

// The lock's constructor is the game's own out-of-line one; its second word is volatile.
struct BSReadWriteLock {
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
    BSReadWriteLock() throw();
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};
struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};
extern const NiMatrix3 NiTransform_IDENTITY;
extern const NiPoint4 NiTransform_IDENTITY_m_Translate_x;

struct NiTransform {
    NiMatrix3 m_Rotate;
    float x, y, z, m_fScale;
    NiTransform() : m_Rotate(NiTransform_IDENTITY), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(NiTransform_IDENTITY_m_Translate_x.m_pt));
    }
};

class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted {
public:
    explicit BGSSynchronizedAnimationInstance(unsigned int auiNumCharactersInScene);
    CharacterArray CurSceneCharactersA;
    HandleSmallArray AllSceneCharactersA;
    BSReadWriteLock CharacterALock;
    CharacterData* pLeadCharacter;
    NiTransform LeadOffsetMS;
    float fSceneLocalTimeOffset;
    float fTotalSyncTime;
    unsigned int uiFramesSinceProcessed;
    unsigned int uiNumCharactersInScene;
    unsigned int uiCurrentNumCharactersInScene;
    unsigned int uiCharacterUpdated;
    unsigned __int64 uiStartTime;
    unsigned int uiProcessEventsLockCount;
};

// src: PC_PDB_2019 0x14080bf60
BGSSynchronizedAnimationInstance::BGSSynchronizedAnimationInstance(unsigned int auiNumCharactersInScene)
    : CurSceneCharactersA(auiNumCharactersInScene), CharacterALock(BSReadWriteLock()), pLeadCharacter(0), fSceneLocalTimeOffset(0.0f), fTotalSyncTime(0.0f),
      uiFramesSinceProcessed(0), uiNumCharactersInScene(auiNumCharactersInScene), uiCurrentNumCharactersInScene(0),
      uiCharacterUpdated(0), uiStartTime(0), uiProcessEventsLockCount(0)
{
}
}   // namespace ns_BGSSynchronizedAnimationInstance_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
