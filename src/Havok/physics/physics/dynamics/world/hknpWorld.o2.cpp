// Functions of Havok/physics/physics/dynamics/world/hknpWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include <algorithm>
#include <intrin.h>
#include <type_traits>

// @f4 0x1414d3120
namespace ns_hknpBodyManager_destroyBody {
// src: PC_PDB_2019 0x1414d3120  hknpBodyManager::destroyBody (Havok 2014.1, hknpBodyManager.cpp)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
};

class hknpShape : public hkReferencedObject
{
};

extern hkBool hknpBody_s_isShapeReferenceCountingEnabled;   // shape reference counting enabled

class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_KEYFRAMED = 1 << 2,
        IS_ACTIVE = 1 << 3,
    };

    hkUint8 m_pad0[0x40];
    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_pad50[0x90 - 0x50];
};

class hknpBodyManager
{
public:
    struct ScheduledBodyChange
    {
        enum ChangeFlags
        {
            ADD_ACTIVE = 1 << 0,
            ADD_INACTIVE = 1 << 2,
            DESTROY = 1 << 4,
        };
        void clear();

        hknpBodyId m_bodyId;
        hkFlags<ChangeFlags, hkUint16> m_scheduledBodyFlags;
        int m_pendingAddIndex;
    };

    void destroyBody(hknpBodyId bodyId);

    __forceinline ScheduledBodyChange& getOrCreateScheduledBodyChange(hknpBodyId bodyId)
    {
        int& changeIndex = m_scheduledBodyChangeIndices[bodyId.value()];
        if (changeIndex != 0x7fffffff)
        {
            return m_scheduledBodyChanges[changeIndex];
        }
        changeIndex = m_scheduledBodyChanges.getSize();
        ScheduledBodyChange& change = m_scheduledBodyChanges.expandOne();
        change.clear();
        change.m_bodyId = bodyId;
        return change;
    }


    hkUint8 m_pad0[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_pad20[0x5c - 0x20];
    hkUint32 m_numMarkedBodies;
    hkUint8 m_pad60[0x88 - 0x60];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<int> m_scheduledBodyChangeIndices;
};

void hknpBodyManager::destroyBody(hknpBodyId bodyId)
{
    hknpBody& body = m_bodies[bodyId.value()];
    body.m_flags.clear(hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC | hknpBody::IS_KEYFRAMED | hknpBody::IS_ACTIVE);
    if (body.m_shape && hknpBody_s_isShapeReferenceCountingEnabled)
    {
        body.m_shape->removeReference();
    }

    ScheduledBodyChange& change = getOrCreateScheduledBodyChange(bodyId);
    change.m_scheduledBodyFlags.orWith(ScheduledBodyChange::DESTROY);
    m_numMarkedBodies++;
}
}   // namespace ns_hknpBodyManager_destroyBody

// @f4 0x1414d3240
namespace ns_hknpConstraintManager_destroyConstraint {
struct ConstraintId
{
    unsigned int m_value;
};

struct Constraint
{
    ConstraintId id;
    ConstraintId next;
    char pad08[0x30];
};

void hknpConstraint_scalar_deleting_dtor(Constraint*, unsigned int);

struct ConstraintManager
{
    void* m_world;
    Constraint* m_constraintBuffer;
    unsigned int m_capacity;
    char m_constraintBufferIsUserOwned;
    ConstraintId m_firstDestroyedConstraintId;
    ConstraintId m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    ConstraintId m_peakConstraintId;
};

// src: PC_PDB_2019 0x1414d3240
void hknpConstraintManager_destroyConstraint(ConstraintManager* manager, ConstraintId id)
{
    Constraint* constraint = &manager->m_constraintBuffer[id.m_value];
    hknpConstraint_scalar_deleting_dtor(constraint, 0);
    constraint->id.m_value = 0x7fffffff;
    constraint->next = manager->m_firstDestroyedConstraintId;
    (&manager->m_firstDestroyedConstraintId)[0] = id;
    ++manager->m_numDestroyedConstraints;
    --manager->m_numAllocatedConstraints;
}
}   // namespace ns_hknpConstraintManager_destroyConstraint

// @f4 0x1414d3290
namespace ns_hknpSetShapeKeyACdDetector_destructAndKillJacobian {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
struct hknpCdBodyBase;
struct hknpCollisionCacheDestructReason { enum Enum { eInvalid = -1 }; };

class hknpShapeKeyArrayCacheCdDetector {
public:
    virtual void hknpSetShapeKeyACdDetector_destructAndKillJacobian(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpCollisionCache* cacheToDestruct,
        hknpCollisionCacheStream* childCdCacheStream,
        hknpCollisionCacheStream* childCdCacheStreamPpu,
        hknpCdBodyBase* __restrict cdBodyA,
        hknpCdBodyBase* __restrict cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1414d3290
void hknpShapeKeyArrayCacheCdDetector::hknpSetShapeKeyACdDetector_destructAndKillJacobian(
    hknpSimulationThreadContext const&,
    hknpModifierSharedData const&,
    hknpCollisionCache*,
    hknpCollisionCacheStream*,
    hknpCollisionCacheStream*,
    hknpCdBodyBase* __restrict,
    hknpCdBodyBase* __restrict,
    hknpCollisionCacheDestructReason::Enum) {}
}   // namespace ns_hknpSetShapeKeyACdDetector_destructAndKillJacobian

// @f4 0x1414d32a0
namespace ns_hknpShapeKeyArrayCacheCdDetector_destructAndKillJacobian {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
struct hknpCdBodyBase;
struct hknpCollisionCacheDestructReason
{
    enum Enum { kUnknown = 0 };
};

class hknpShapeKeyArrayCacheCdDetector
{
public:
    virtual void destructAndKillJacobian(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCollisionCache* cacheToDestruct,
                                         hknpCollisionCacheStream* childCdCacheStream,
                                         hknpCollisionCacheStream* childCdCacheStreamPpu,
                                         hknpCdBodyBase* __restrict cdBodyA,
                                         hknpCdBodyBase* __restrict cdBodyB,
                                         hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1414d32a0
void hknpShapeKeyArrayCacheCdDetector::destructAndKillJacobian(hknpSimulationThreadContext const& tl,
                                                               hknpModifierSharedData const& sharedData,
                                                               hknpCollisionCache* cacheToDestruct,
                                                               hknpCollisionCacheStream* childCdCacheStream,
                                                               hknpCollisionCacheStream* childCdCacheStreamPpu,
                                                               hknpCdBodyBase* __restrict cdBodyA,
                                                               hknpCdBodyBase* __restrict cdBodyB,
                                                               hknpCollisionCacheDestructReason::Enum reason)
{
}
}   // namespace ns_hknpShapeKeyArrayCacheCdDetector_destructAndKillJacobian

// @f4 0x1414d32b0
namespace ns_hknpSimulationThreadContext_endCommands {
class hkBlockStreamBase
{
public:
    struct Block
    {
        hkUint8 m_header[0x20];         // +0x00
        hkUint8 m_data[0xfe0];          // +0x20
    };
    struct Stream
    {
        void* m_allocator;          // +0x00
        int m_numTotalElements;     // +0x08
    };

    class Writer
    {
    protected:
        void* allocateAndAccessNewBlock();

    public:

        __forceinline void* reserve(int numBytes)
        {
            const int nextLocation = m_currentByteLocation + numBytes;
            if (nextLocation <= 0xfe0)
                return m_currentBlock->m_data + m_currentByteLocation;
            return allocateAndAccessNewBlock();
        }
        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

        Stream* m_blockStream;          // +0x00
        Block* m_currentBlock;          // +0x08
        int m_currentByteLocation;      // +0x10
        int m_currentBlockNumElems;     // +0x14
    };

    struct Range
    {
        void setEndPoint(const Writer* __restrict it);
        __forceinline bool isEmpty() const { return m_numElements == 0; }
        __forceinline void setStartPoint(const Writer* __restrict it)
        {
            const hkUint16 byteLocation = hkUint16(it->m_currentByteLocation);
            const hkUint16 blockNumElements = hkUint16(it->m_currentBlockNumElems);
            const int numElements = -(it->m_blockStream->m_numTotalElements + it->m_currentBlockNumElems);
            m_startBlock = it->m_currentBlock;
            m_startByteLocation = byteLocation;
            m_startBlockNumElements = blockNumElements;
            m_numElements = numElements;
        }

        Block* m_startBlock;                // +0x00
        hkUint16 m_startByteLocation;       // +0x08
        hkUint16 m_startBlockNumElements;   // +0x0a
        int m_numElements;                  // +0x0c
    };

    struct __declspec(align(16)) LinkedRange : public Range
    {
        __forceinline void appendPersistentRange(Writer* __restrict writer, const LinkedRange& range)
        {
            LinkedRange* __restrict r = (LinkedRange*)writer->reserve(sizeof(LinkedRange));
            *r = range;
            if (isEmpty()) {
                *this = *r;
            } else {
                r->m_next = m_next;
                m_next = r;
            }
            writer->advance(sizeof(LinkedRange));
        }
        LinkedRange* m_next;                // +0x10
    };
};

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    hkBlockStreamBase::Writer m_writer;     // +0x10
};

class hknpCommandGrid
{
public:
    __forceinline void addRange(hkBlockStreamBase::Writer& writer, int index, const hkBlockStreamBase::LinkedRange& range)
    {
        hkBlockStreamBase::LinkedRange& entry = m_entries[index];
        if (entry.isEmpty())
            entry = range;
        else
            entry.appendPersistentRange(&writer, range);
    }
    hkBlockStreamBase::LinkedRange* m_entries;
};

class hknpSimulationThreadContext
{
public:
    void endCommands(int gridEntryIndex) const;

    char m_pad[0x3a0];
    hkBlockStreamCommandWriter* m_commandWriter;                    // +0x3a0
    hknpCommandGrid* m_commandGrid;                                 // +0x3a8
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange; // +0x3b0
};

// src: PC_PDB_2019 0x1414d32b0
void hknpSimulationThreadContext::endCommands(int gridEntryIndex) const
{
    hkBlockStreamBase::LinkedRange* range = &m_currentGridEntryRange;
    range->setEndPoint(&m_commandWriter->m_writer);
    hkBlockStreamBase::Writer* writer = &m_commandWriter->m_writer;
    if (!range->isEmpty())
        m_commandGrid->addRange(*writer, gridEntryIndex, *range);
    range->setStartPoint(&m_commandWriter->m_writer);
}
}   // namespace ns_hknpSimulationThreadContext_endCommands

// @f4 0x1414d33e0
namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_expandBy {
// hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::expandBy
// src: PDB 1.10.155 0x1414d33e0

struct hknpBodyIdPair
{
    uint32_t bodyId;
    uint32_t pad;
};

class hkMemoryAllocator;

// Returned by value through a hidden pointer, as the original's call site shows.
struct hkResult
{
    hkResult() {}
    hkResult(const hkResult&) {}
    int m_result;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray
{
    hknpBodyIdPair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hknpBodyIdPair* hkArray_hknpBodyIdPair_hkContainerHeapAllocator_expandBy(hkArray* array, int n)
{
    int oldSize = array->m_size;
    int newSize = oldSize + n;
    if ((array->m_capacityAndFlags & 0x3FFFFFFF) < newSize)
    {
        int grown = (array->m_capacityAndFlags & 0x3FFFFFFF) * 2;
        if (newSize < grown)
            newSize = grown;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, array, newSize, sizeof(hknpBodyIdPair));
    }
    array->m_size += n;
    return array->m_data + oldSize;
}
}   // namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_expandBy

// @f4 0x1414d3450
namespace ns_hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_expandOne {
class Object;

struct PairEntry
{
    void* unk00;
    uint64_t unk08;
};

struct PairEntryArray
{
    PairEntry* data;
    int32_t size;
    uint32_t flags;
};

extern Object hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, PairEntryArray* array, uint32_t count);

PairEntry* hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_expandOne(PairEntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x10);

    PairEntry* entry = array->data + array->size;
    if (entry != 0)
        entry->unk00 = 0;

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hkTaskGraph_TaskInfo_hkContainerHeapAllocator_expandOne

// @f4 0x1414d34b0
namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_expandOne {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        new (m_data + m_size) T();
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

// hkVector4f constants (1,0,0,0), (0,1,0,0), (0,0,1,0) in the game's data.
extern const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern const hkVector4f g_vectorfConstants_31_m128_f32_0;

class hkMatrix3f
{
public:
    void setZero()
    {
        m_col0.setZero();
        m_col1.setZero();
        m_col2.setZero();
    }

    void setIdentity()
    {
        m_col0.m_quad = g_vectorfConstants_29_m128_f32_0.m_quad;
        m_col1.m_quad = g_vectorfConstants_30_m128_f32_0.m_quad;
        m_col2.m_quad = g_vectorfConstants_31_m128_f32_0.m_quad;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }

    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

struct hkMassProperties
{
    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    float      m_volume;
    float      m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassElement()
    {
        m_transform.setIdentity();
    }

    hkMassProperties m_properties;
    hkTransformf     m_transform;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414d34b0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkMassElement& hkArray<hkMassElement, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_expandOne

// @f4 0x1414d3550
namespace ns_hkSignal1_hknpWorld_fire_hknpWorld_2 {
// hkSignal1_hknpWorld_fire_hknpWorld_2: calls every node of a singly linked list (its virtual at +0x10, with the given argument) while the list
// is marked busy. The low two bits of each link are flags: a node whose flags are set, before or after its call, is
// deleted and unlinked (the link keeps its own flags). The list's flags are cleared at the end. The list and its
// nodes are private stand-ins in own words.

class ListNode
{
public:
    virtual ~ListNode();
    virtual void unknown008();
    virtual void unknown010(void* argument);

    union
    {
        uintptr_t next;   // the next node, flags in the low two bits
        uint8_t flags;    // the low byte of the link
    };
};

struct NodeList
{
    void hkSignal1_hknpWorld_fire_hknpWorld_2(void* argument);

    uintptr_t head;   // the first node, flags in the low two bits
};

void NodeList::hkSignal1_hknpWorld_fire_hknpWorld_2(void* argument)
{
    head &= ~static_cast<uintptr_t>(2);
    head |= 1;
    uintptr_t* link = &head;
    ListNode* node = reinterpret_cast<ListNode*>(head & ~static_cast<uintptr_t>(3));
    while (node)
    {
        ListNode* next = reinterpret_cast<ListNode*>(node->next & ~static_cast<uintptr_t>(3));
        if (node->flags & 3)
        {
            delete node;
            *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
        }
        else
        {
            node->unknown010(argument);
            if (node->flags & 3)
            {
                delete node;
                *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
            }
            else
            {
                link = &node->next;
            }
        }
        node = next;
    }
    head &= ~static_cast<uintptr_t>(3);
}
}   // namespace ns_hkSignal1_hknpWorld_fire_hknpWorld_2

// @f4 0x1414d3620
namespace ns_hkSignal2_hknpWorld_hknpStepInput_fire_hknpWorld_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpStepInput_fire_hknpWorld_2(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpStepInput_fire_hknpWorld_2

// @f4 0x1414d36f0
namespace ns_hkSignal2_hknpWorld_hknpBodyManager_fire_hknpWorld_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpBodyManager_fire_hknpWorld_2(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpBodyManager_fire_hknpWorld_2

// @f4 0x1414d37c0
namespace ns_hkSignal2_hknpWorld_hknpConstraintManager_fire_hknpWorld_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpConstraintManager_fire_hknpWorld_2(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpConstraintManager_fire_hknpWorld_2

// @f4 0x1414d3890
namespace ns_hkSignal2_hknpWorld_hknpMotionManager_fire_hknpWorld_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpMotionManager_fire_hknpWorld_2(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpMotionManager_fire_hknpWorld_2

// @f4 0x1414d3960
namespace ns_hkSignal2_hknpWorld_hknpSolverData_fire_hknpWorld_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hknpSolverData_fire_hknpWorld_2(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpSolverData_fire_hknpWorld_2

// @f4 0x1414d3a30
namespace ns_hkSignal2_fire_hknpWorld_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;

struct hknpBodyId {
    uint32_t m_serial;
};

class hkSlotBase
{
public:
    virtual void Destroy(int mode);
    virtual void Slot1();
    virtual void Fire(hknpWorld* world, hknpBodyId bodyId);

    uintptr_t m_next;
};

template <class A, class B>
class hkSignal2
{
public:
    void _fire_1414d3a30(A p0, B p1);

    uintptr_t m_slots;
};

// src: PC_PDB_2019 0x1414d3a30
template <>
void hkSignal2<hknpWorld*, hknpBodyId>::_fire_1414d3a30(hknpWorld* p0, hknpBodyId p1)
{
    m_slots &= ~(uintptr_t)2;
    m_slots |= 1;
    uintptr_t current = m_slots & ~(uintptr_t)3;
    uintptr_t* link = &m_slots;
    while (current)
    {
        hkSlotBase* slot = (hkSlotBase*)current;
        uintptr_t next = slot->m_next & ~(uintptr_t)3;
        if ((*(uint8_t*)&slot->m_next & 3) != 0)
        {
            slot->Destroy(1);
            *link = (*link & 3) | next;
        }
        else
        {
            slot->Fire(p0, p1);
            if ((*(uint8_t*)&slot->m_next & 3) != 0)
            {
                slot->Destroy(1);
                *link = (*link & 3) | next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        current = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal2_fire_hknpWorld_2

// @f4 0x1414d3b10
namespace ns_hkSignal2_hknpWorld_hknpMotionId_fire_hknpWorld_2 {
class hknpWorld;

struct hknpMotionId
{
    unsigned int value;
};

// src: reasoned (Havok signal slot layout)
struct hkSlot
{
    virtual ~hkSlot() {}
    virtual int matchMethod(const void* methodData, int methodLength) const = 0;

    unsigned int hasNoSubscription() const { return (unsigned int)((uint64_t)m_next & (uint64_t)3); }
    hkSlot* getNext() const { return (hkSlot*)((uint64_t)m_next & ~(uint64_t)3); }

    hkSlot* m_next;
};

template <typename P0, typename P1>
struct hkSignal2Slot : hkSlot
{
    virtual void call(P0 p0, P1 p1) = 0;
};

template <typename P0, typename P1>
struct hkSignal2
{
    hkSlot* m_slots;
};

// hkSignal2<hknpWorld*, hknpMotionId>::fire  // src: PC_PDB_2019 0x1414d3b10
void hkSignal2_hknpWorld_hknpMotionId_fire_hknpWorld_2(hkSignal2<hknpWorld*, hknpMotionId>* self, hknpWorld* p0, hknpMotionId p1)
{
    self->m_slots = (hkSlot*)((uint64_t)self->m_slots & ~(uint64_t)2);
    self->m_slots = (hkSlot*)((uint64_t)self->m_slots | (uint64_t)1);

    hkSlot** prev = &self->m_slots;
    hkSlot* slot = (hkSlot*)((uint64_t)self->m_slots & ~(uint64_t)3);
    if (slot)
    {
        do
        {
            hkSlot* next = slot->getNext();
            if (slot->hasNoSubscription())
            {
                delete slot;
                *prev = (hkSlot*)((uint64_t)next | ((uint64_t)*prev & (uint64_t)3));
            }
            else
            {
                static_cast<hkSignal2Slot<hknpWorld*, hknpMotionId>*>(slot)->call(p0, p1);
                // The callback may have unsubscribed the slot, so check it again.
                if (slot->hasNoSubscription())
                {
                    delete slot;
                    *prev = (hkSlot*)((uint64_t)next | ((uint64_t)*prev & (uint64_t)3));
                }
                else
                {
                    prev = &slot->m_next;
                }
            }
            slot = next;
        } while (slot);
    }
    self->m_slots = (hkSlot*)((uint64_t)self->m_slots & ~(uint64_t)3);
}
}   // namespace ns_hkSignal2_hknpWorld_hknpMotionId_fire_hknpWorld_2

// @f4 0x1414d3bf0
namespace ns_hkSignal3_hknpWorld_hknpMotionCinfo_hknpMotionId_fire_hknpWorld_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;
struct hknpBodyCinfo;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

struct hkSlot;

struct hkSlotPtr {
    union {
        unsigned long long m_ptr;
        unsigned char m_flags;
    };

    hkSlot* getPtr() const { return reinterpret_cast<hkSlot*>(m_ptr & ~3ULL); }
    void setPtr(hkSlot* p) { m_ptr = (m_ptr & 3ULL) | reinterpret_cast<unsigned long long>(p); }
    bool hasFlags() const { return (m_flags & 3) != 0; }
};

struct hkSlot {
    virtual ~hkSlot() {}
    virtual void match() {}
    hkSlotPtr m_next;
};

template <typename P0, typename P1, typename P2>
class hkSignal3 {
public:
    struct Slot : public hkSlot {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    hkSlotPtr m_slots;

    void _fire_1414d3bf0(P0 p0, P1 p1, P2 p2);
};

// src: PC_PDB_2019 0x1414d3bf0
template <>
void hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId>::_fire_1414d3bf0(
    hknpWorld* p0, const hknpBodyCinfo* p1, hknpBodyId p2) {
    m_slots.m_ptr &= ~2ULL;
    m_slots.m_ptr |= 1ULL;

    hkSlotPtr* prevPtr = &m_slots;
    Slot* slot = static_cast<Slot*>(m_slots.getPtr());
    while (slot) {
        Slot* nextSlot = static_cast<Slot*>(slot->m_next.getPtr());
        if (slot->m_next.hasFlags()) {
            delete slot;
            prevPtr->setPtr(nextSlot);
        } else {
            slot->call(p0, p1, p2);
            if (slot->m_next.hasFlags()) {
                delete slot;
                prevPtr->setPtr(nextSlot);
            } else {
                prevPtr = &slot->m_next;
            }
        }
        slot = nextSlot;
    }

    m_slots.m_ptr &= ~3ULL;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpMotionCinfo_hknpMotionId_fire_hknpWorld_2

// @f4 0x1414d3cd0
namespace ns_hkSignal3_fire_hknpWorld_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hknpWorld;
struct hknpBodyCinfo;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

struct hkSlot;

struct hkSlotPtr {
    union {
        unsigned long long m_ptr;
        unsigned char m_flags;
    };

    hkSlot* getPtr() const { return reinterpret_cast<hkSlot*>(m_ptr & ~3ULL); }
    void setPtr(hkSlot* p) { m_ptr = (m_ptr & 3ULL) | reinterpret_cast<unsigned long long>(p); }
    bool hasFlags() const { return (m_flags & 3) != 0; }
};

struct hkSlot {
    virtual ~hkSlot() {}
    virtual void match() {}
    hkSlotPtr m_next;
};

template <typename P0, typename P1, typename P2>
class hkSignal3 {
public:
    struct Slot : public hkSlot {
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    hkSlotPtr m_slots;

    void _fire_1414d3cd0(P0 p0, P1 p1, P2 p2);
};

// src: PC_PDB_2019 0x1414d3cd0
template <>
void hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId>::_fire_1414d3cd0(
    hknpWorld* p0, const hknpBodyCinfo* p1, hknpBodyId p2) {
    m_slots.m_ptr &= ~2ULL;
    m_slots.m_ptr |= 1ULL;

    hkSlotPtr* prevPtr = &m_slots;
    Slot* slot = static_cast<Slot*>(m_slots.getPtr());
    while (slot) {
        Slot* nextSlot = static_cast<Slot*>(slot->m_next.getPtr());
        if (slot->m_next.hasFlags()) {
            delete slot;
            prevPtr->setPtr(nextSlot);
        } else {
            slot->call(p0, p1, p2);
            if (slot->m_next.hasFlags()) {
                delete slot;
                prevPtr->setPtr(nextSlot);
            } else {
                prevPtr = &slot->m_next;
            }
        }
        slot = nextSlot;
    }

    m_slots.m_ptr &= ~3ULL;
}
}   // namespace ns_hkSignal3_fire_hknpWorld_2

// @f4 0x1414d3db0
namespace ns_hkSignal3_hknpWorld_hknpBodyId_hknpBodyId_fire_hknpWorld_2 {
class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d3db0
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpBodyId_hknpBodyId_fire_hknpWorld_2

// @f4 0x1414d3e80
namespace ns_hkSignal3_hknpWorld_hknpBodyId_hknpMotionId_fire_hknpWorld_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414d3e80
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>::fire(hknpWorld* p0, hknpBodyId p1, hknpBodyId p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpBodyId_hknpMotionId_fire_hknpWorld_2

// @f4 0x1414d4080
namespace ns_hknpConstraintManager_getConstraintIterator {
void hknpConstraintManager_Iterator_ctor(void*, void*);

void* hknpConstraintManager_getConstraintIterator(void* apArg1, void* apArg2)
{
    hknpConstraintManager_Iterator_ctor(apArg2, apArg1);
    return apArg2;
}
}   // namespace ns_hknpConstraintManager_getConstraintIterator

// @f4 0x1414d40a0
namespace ns_hknpWorld_getConstraintIterator {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_pad0[2];
};

class hknpConstraintManager
{
public:
    class Iterator
    {
    public:
        Iterator(const hknpConstraintManager& manager) throw();

        const void* m_constraints;
        const unsigned int m_numConstraints;
        unsigned int m_index;
    };

    unsigned char m_storage[0x30];
};

class hknpWorld : public hkReferencedObject
{
public:
    hknpConstraintManager::Iterator getConstraintIterator() const;

    unsigned char m_pad10[0x120 - 0x10];
    hknpConstraintManager m_constraintManager;
    unsigned char m_pad150[0x690 - 0x150];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

private:
    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        ~ScopedReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

// src: PC_PDB_2019 0x1414d40a0
hknpConstraintManager::Iterator hknpWorld::getConstraintIterator() const
{
    ScopedReadAccess access(m_threadSafetyCheck);
    hknpConstraintManager::Iterator iterator(m_constraintManager);
    return iterator;
}
}   // namespace ns_hknpWorld_getConstraintIterator

// @f4 0x1414d40f0
namespace ns_hknpMxContactSolver_getContactSolverType {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hknpMxContactSolver_getContactSolverType()
{
    return 1;
}
}   // namespace ns_hknpMxContactSolver_getContactSolverType

// @f4 0x1414d4100
namespace ns_hknpStreamContactSolver_getContactSolverType {
struct hknpContactSolverType
{
    enum Enum { kUnknown = 0 };
};

class hknpStreamContactSolver
{
public:
    virtual hknpContactSolverType::Enum getContactSolverType();
};

// src: PC_PDB_2019 0x1414d4100
hknpContactSolverType::Enum hknpStreamContactSolver::getContactSolverType()
{
    return hknpContactSolverType::kUnknown;
}
}   // namespace ns_hknpStreamContactSolver_getContactSolverType

// @f4 0x1414d4110
namespace ns_hknpConstraintForceEventCreator_getEnabledFunctions {
// Returns the bitmask of enabled functions for the event creator.
int hknpConstraintForceEventCreator_getEnabledFunctions()
{
    return 0x40;
}
}   // namespace ns_hknpConstraintForceEventCreator_getEnabledFunctions

// @f4 0x1414d4120
namespace ns_hknpConstraintForceExceededEventCreator_getEnabledFunctions {
// src: PC_PDB_2019 0x1414d4120
class hknpConstraintForceExceededEventCreator
{
public:
    virtual int getEnabledFunctions();
};

int hknpConstraintForceExceededEventCreator::getEnabledFunctions()
{
    return 0x40;
}
}   // namespace ns_hknpConstraintForceExceededEventCreator_getEnabledFunctions

// @f4 0x1414d4130
namespace ns_hknpContactImpulseClippedEventCreator_getEnabledFunctions {
// Returns the bitmask of enabled event functions.
int hknpContactImpulseClippedEventCreator_getEnabledFunctions()
{
	return 33;
}
}   // namespace ns_hknpContactImpulseClippedEventCreator_getEnabledFunctions

// @f4 0x1414d4140
namespace ns_hknpContactImpulseEventCreator_getEnabledFunctions {
// Returns the bitmask of enabled functions for this event creator.
int hknpContactImpulseEventCreator_getEnabledFunctions()
{
    return 0x11;
}
}   // namespace ns_hknpContactImpulseEventCreator_getEnabledFunctions

// @f4 0x1414d4150
namespace ns_hknpManifoldEventCreator_getEnabledFunctions {
// hknpModifier is the polymorphic base; its vtable pointer makes hknpRestitutionModifier 8 bytes.
class hknpModifier {
public:
    virtual int getModifierFlags() const;
};

class hknpRestitutionModifier : public hknpModifier {
public:
    // src: PC_PDB_2019 0x1414d4150
    virtual int getEnabledFunctions();
};

int hknpRestitutionModifier::getEnabledFunctions()
{
    return 11;
}
}   // namespace ns_hknpManifoldEventCreator_getEnabledFunctions

// @f4 0x1414d4160
namespace ns_hknpMassChangerModifier_getEnabledFunctions {
// Base modifier type occupying vtable slot 0.
class hknpModifier {
public:
    virtual ~hknpModifier() {}
};

// Modifier whose enabled-function mask is reported to the world.
class hknpMassChangerModifier : public hknpModifier {
public:
    virtual int getEnabledFunctions();
};

// src: PC_PDB_2019 0x1414d4160
int hknpMassChangerModifier::getEnabledFunctions()
{
    return 2;
}
}   // namespace ns_hknpMassChangerModifier_getEnabledFunctions

// @f4 0x1414d4170
namespace ns_hknpRestitutionModifier_getEnabledFunctions {
class hknpModifier
{
public:
	virtual ~hknpModifier() {}
};

class hknpTriggerModifier : public hknpModifier
{
public:
	virtual int getEnabledFunctions();
};

// src: PC_PDB_2019 0x1414d4170
int hknpTriggerModifier::getEnabledFunctions()
{
	return 5;
}
}   // namespace ns_hknpRestitutionModifier_getEnabledFunctions

// @f4 0x1414d4180
namespace ns_hknpSoftContactModifier_getEnabledFunctions {
// Returns the enabled modifier functions as a bitmask.
int hknpSoftContactModifier_getEnabledFunctions()
{
    return 15;
}
}   // namespace ns_hknpSoftContactModifier_getEnabledFunctions

// @f4 0x1414d4190
namespace ns_hknpTriggerModifier_getEnabledFunctions {
// hknpTriggerModifier virtual slot 1: returns the enabled-function bitmask.
int hknpTriggerModifier_getEnabledFunctions()
{
    return 0x17;
}
}   // namespace ns_hknpTriggerModifier_getEnabledFunctions

// @f4 0x1414d41a0
namespace ns_hknpWorld_getEventDispatcher {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpEventDispatcher;

class hknpWorld
{
public:
    hknpEventDispatcher* getEventDispatcher() const;

    char pad00[0x648];
    hknpEventDispatcher* m_eventDispatcher;     // 0x648
    char pad650[0x690 - 0x650];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1414d41a0
hknpEventDispatcher* hknpWorld::getEventDispatcher() const
{
    ReadAccessGuard guard(m_threadSafetyCheck);
    return m_eventDispatcher;
}
}   // namespace ns_hknpWorld_getEventDispatcher

// @f4 0x1414d42b0
namespace ns_hkTask_getName {
// The Havok string buffer.  src: PC_PDB_2019 (hkStringBuf), 144 bytes
class hkStringBuf {
public:
    hkStringBuf& operator=(const char* apString);

private:
    uint8_t m_string[144];      // +0x00
};

// The base every referenced Havok object derives from.  src: PC_PDB_2019
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint8_t m_pad008[8];        // +0x08
};

// src: PC_PDB_2019 (hkTask), 16 bytes
class hkTask : public hkReferencedObject {
public:
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const;
};

// The empty string literal the node attribute buffer is set to.
// src: PC_PDB_2019 0x142c4bb83 (pooled "")
extern "C" const char string_2[];

// src: PC_PDB_2019 0x1414d42b0
//
// A task with no special name: the base name is "Unnamed" and, when the caller
// wants node attributes, they are cleared to the empty string.
void hkTask::getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const
{
    nameOut = "Unnamed";
    if (nodeAttributesOut != NULL)
        *nodeAttributesOut = string_2;
}
}   // namespace ns_hkTask_getName

// @f4 0x1414d42f0
namespace ns_hknpPostCollideTask_getName {
void hkStringBuf_operator_assign_char(void*, const char*);

void hknpPostCollideTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Post Collide");
}
}   // namespace ns_hknpPostCollideTask_getName

// @f4 0x1414d4300
namespace ns_hknpPostSolveTask_getName {
void hkStringBuf_operator_assign_char(void*, const char*);

void hknpPostSolveTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Post Solve");
}
}   // namespace ns_hknpPostSolveTask_getName

// @f4 0x1414d4310
namespace ns_hknpSimulationContext_getNumCpuThreads {
// src: PC_PDB_2019 0x1414d4310  hkArrayBase<unsigned int>::getSize
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hknpSimulationContext_getNumCpuThreads

// @f4 0x1414d4320
namespace ns_hknpSpaceSplitter_getNumLinks {
// src: PC_PDB_2019 0x1414d4320  hknpSpaceSplitter::getNumLinks
struct hknpSpaceSplitter
{
    uint8_t pad0[0x20];      // 0x00
    int numLinks;             // 0x20
    int getNumLinks() const;
};

int hknpSpaceSplitter::getNumLinks() const
{
    return numLinks;
}
}   // namespace ns_hknpSpaceSplitter_getNumLinks

// @f4 0x1414d4330
namespace ns_hkArrayBase_unsigned_int_getSize {
// src: PC_PDB_2019 0x1414d4330  hkArrayBase<hkTaskGraph::TaskInfo>::getSize
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_unsigned_int_getSize

// @f4 0x1414d4340
namespace ns_hkArrayBase_hknpDeactivatedIsland_getSize {
// src: PC_PDB_2019 0x1414d4340  hkArrayBase<hknpDeactivatedIsland*>::getSize
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpDeactivatedIsland_getSize

// @f4 0x1414d4350
namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_getSize {
// src: PC_PDB_2019 0x1414d4350  hkArrayBase<hknpDeactivationState>::getSize
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_getSize

// @f4 0x1414d4360
namespace ns_hkArrayBase_hknpSolverData_ThreadData_getSize {
// src: PC_PDB_2019 0x1414d4360  int hkArrayBase<hknpSolverData::ThreadData>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpSolverData_ThreadData_getSize

// @f4 0x1414d4370
namespace ns_hkArrayBase_hknpDeactivationState_getSize {
// src: PC_PDB_2019 0x1414d4370  int hkArrayBase<hkBlockStreamBase::Range>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpDeactivationState_getSize

// @f4 0x1414d4380
namespace ns_hkArrayBase_hkBlockStreamBase_LinkedRange_getSize {
// src: PC_PDB_2019 0x1414d4380  int hkArrayBase<hkBlockStreamBase::LinkedRange>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_LinkedRange_getSize

// @f4 0x1414d4390
namespace ns_hkArrayBase_hkBlockStreamBase_Range_getSize {
// src: PC_PDB_2019 0x1414d4390
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Range_getSize

// @f4 0x1414d43a0
namespace ns_hkArrayBase_hknpBody_getSize {
// src: PC_PDB_2019 0x1414d43a0  int hkArrayBase<hkBlockStreamBase::Range>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpBody_getSize

// @f4 0x1414d43b0
namespace ns_hkTask_getSpuElf {
class hkTask
{
public:
    virtual void* getSpuElf();
};

// src: PC_PDB_2019 0x1414d43b0
void* hkTask::getSpuElf()
{
    return NULL;
}
}   // namespace ns_hkTask_getSpuElf

// @f4 0x1414d43c0
namespace ns_hkTaskGraph_getTasks {
void* hkTaskGraph_getTasks(void* value)
{
    return value;
}
}   // namespace ns_hkTaskGraph_getTasks

// @f4 0x1414d43d0
namespace ns_hknpSimulationContext_getThreadContext_int {
// src: reasoned; a 0x3e0-byte entry
struct Entry {
    char data[0x3e0];
};

// src: reasoned layout: entries start at +0x10
struct Table {
    char header[0x10];
    Entry entries[1];  // 10
};

// src: reasoned; address of entry i. Name unknown.
Entry* hknpSimulationContext_getThreadContext_int(Table* table, int i)
{
    return &table->entries[i];
}
}   // namespace ns_hknpSimulationContext_getThreadContext_int

// @f4 0x1414d43f0
namespace ns_hkSignal_hasSubscriptions {
bool hkSignal_hasSubscriptions(const uint64_t* self)
{
    return (*self & 0xfffffffffffffffcULL) != 0;
}
}   // namespace ns_hkSignal_hasSubscriptions

// @f4 0x1414d4400
namespace ns_hknpDeactivationManager_initDeactivationManager {
void hknpDeactivationManager_initDeactivationManager(__int64* destination, __int64 value)
{
    *destination = value;
}
}   // namespace ns_hknpDeactivationManager_initDeactivationManager

// @f4 0x1414d4410
namespace ns_hknpConstraintManager_ConstraintOps_invalidate {
// src: REASONED sets the result to the largest signed 32-bit value.
void SetSignedMaximum(int32_t* value) {
    *value = 2147483647;
}
}   // namespace ns_hknpConstraintManager_ConstraintOps_invalidate

// @f4 0x1414d4420
namespace ns_hknpShapeManager_isAnyShapeMutated {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x20];
	unsigned char u20;
};

struct Arg1
{
	unsigned char u0;
};

Arg1* hknpShapeManager_isAnyShapeMutated(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = (unsigned char)apThis->u20;
	return apArg1;
}
}   // namespace ns_hknpShapeManager_isAnyShapeMutated

// @f4 0x1414d4430
namespace ns_hkArrayBase_hknpBodyManager_ScheduledBodyChange_isEmpty {
// src: reasoned layout: a count at +8
struct Counted {
    void* unk00;  // 00
    int count;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result. Name unknown.
bool* hkArrayBase_hknpBodyManager_ScheduledBodyChange_isEmpty(const Counted* object, bool* result)
{
    *result = object->count == 0;
    return result;
}
}   // namespace ns_hkArrayBase_hknpBodyManager_ScheduledBodyChange_isEmpty

// @f4 0x1414d4440
namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_isEmpty {
// src: reasoned layout: a count at +8
struct Counted {
    void* unk00;  // 00
    int count;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result (a second instantiation). Name unknown.
bool* hkArrayBase_hkTaskGraph_TaskInfo_isEmpty(const Counted* object, bool* result)
{
    *result = object->count == 0;
    return result;
}
}   // namespace ns_hkArrayBase_hkTaskGraph_TaskInfo_isEmpty

// @f4 0x1414d4450
namespace ns_hkBlockStreamBase_Range_isEmpty {
// src: reasoned - negated dword field test at 0xc
bool hkBlockStreamBase_Range_isEmpty(void* self)
{
    return !(*(int*)((char*)self + 0xc));
}
}   // namespace ns_hkBlockStreamBase_Range_isEmpty

// @f4 0x1414d4460
namespace ns_hknpConstraint_isEnabled {
// src: reasoned layout: a flag in bit 2 of the byte at +0x16
struct Flags {
    char unk00[0x16];
    unsigned char bit0 : 1;  // 16
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
};

// src: reasoned; true when bit 2 of the +0x16 byte is clear. Name unknown.
bool hknpConstraint_isEnabled(const Flags* flags)
{
    return !flags->bit2;
}
}   // namespace ns_hknpConstraint_isEnabled

// @f4 0x1414d4470
namespace ns_hknpBodyManager_isFull {
bool hknpBodyManager_isFull(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x24) == 0x7fffffff;
}
}   // namespace ns_hknpBodyManager_isFull

// @f4 0x1414d4480
namespace ns_hknpConstraintManager_isFull {
bool hknpConstraintManager_isFull(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x1c) == 0x7fffffffu;
}
}   // namespace ns_hknpConstraintManager_isFull

// @f4 0x1414d4490
namespace ns_hknpMotionManager_isFull {
bool hknpMotionManager_isFull(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x1c) == 0x7fffffffu;
}
}   // namespace ns_hknpMotionManager_isFull

// @f4 0x1414d44a0
namespace ns_hkSimdFloat32_isNotEqual {
// Whether the first lanes of the two vectors differ.
int32_t hkSimdFloat32_isNotEqual(const __m128* vector, const __m128* other) {
    return _mm_ucomineq_ss(*vector, *other);
}
}   // namespace ns_hkSimdFloat32_isNotEqual

// @f4 0x1414d44c0
namespace ns_hknpMotion_isStatic {
// src: reasoned - negated dword field test at 0x2c
bool hknpMotion_isStatic(void* self)
{
    return !(*(int*)((char*)self + 0x2c));
}
}   // namespace ns_hknpMotion_isStatic

// @f4 0x1414d44d0
namespace ns_hkHandle_unsigned_int_2147483647_hknpConstraintIdDiscriminant_isValid {
bool hkHandle_unsigned_int_2_hknpConstraintIdDiscriminant_isValid(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace ns_hkHandle_unsigned_int_2147483647_hknpConstraintIdDiscriminant_isValid

// @f4 0x1414d44e0
namespace ns_hkHandle_unsigned_int_2147483647_hknpMotionIdBaseDiscriminant_isValid {
bool hkHandle_unsigned_int_2_hknpMotionIdBaseDiscriminant_isValid(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace ns_hkHandle_unsigned_int_2147483647_hknpMotionIdBaseDiscriminant_isValid

// @f4 0x1414d44f0
namespace ns_hkHandle_unsigned_int_2147483647_hknpSolverIdDiscriminant_isValid {
bool hkHandle_unsigned_int_2_hknpSolverIdDiscriminant_isValid(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace ns_hkHandle_unsigned_int_2147483647_hknpSolverIdDiscriminant_isValid

// @f4 0x1414d4500
namespace ns_hknpConstraintManager_Iterator_isValid {
bool hknpConstraintManager_Iterator_isValid(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0xc) != 0x7fffffffu;
}
}   // namespace ns_hknpConstraintManager_Iterator_isValid

// @f4 0x1414d4510
namespace ns_hknpConstraint_isValid {
bool hknpConstraint_isValid(const uint32_t* self)
{
    return *self != 0x7fffffffu;
}
}   // namespace ns_hknpConstraint_isValid

// @f4 0x1414d4520
namespace ns_hkSignal2_MemberSlot_matchMethod_hknpWorld {
int hkSignal2_MemberSlot_matchMethod_hknpWorld(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_hknpWorld

// @f4 0x1414d4540
namespace ns_hkSignal1_MemberSlot_matchMethod_hknpWorld {
int hkSignal1_MemberSlot_matchMethod_hknpWorld(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal1_MemberSlot_matchMethod_hknpWorld

// @f4 0x1414d4560
namespace ns_hkSignal1_MemberSlot_matchMethod_hknpWorld_2 {
int hkSignal1_MemberSlot_matchMethod_hknpWorld_2(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal1_MemberSlot_matchMethod_hknpWorld_2

// @f4 0x1414d4580
namespace ns_hknpConstraintManager_Iterator_next {
uint32_t hknpConstraintManager_Iterator_next(int64_t *argument1)
{
  uint32_t value1;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  *(uint32_t *)((int64_t)argument1 + 0xc) = value1;
  if (value1 < ((uint32_t *)argument1)[2]) {
    do {
      if (*(int *)((uint64_t)value1 * 0x38 + *argument1) != 0x7fffffff) {
        return value1;
      }
      value1 = value1 + 1;
      *(uint32_t *)((int64_t)argument1 + 0xc) = value1;
    } while (value1 < ((uint32_t *)argument1)[2]);
  }
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0x7fffffff;
  return value1;
}
}   // namespace ns_hknpConstraintManager_Iterator_next

// @f4 0x1414d45d0
namespace ns_hkFlags_hknpConstraint_FlagsEnum_unsigned_char_noneIsSet {
// Whether none of the bits in a_mask are set in the flag byte, as a 32-bit 0 or 1.
int hkFlags_hknpConstraint_FlagsEnum_unsigned_char_noneIsSet(const unsigned char* a_flags, unsigned char a_mask)
{
	return (*a_flags & a_mask) == 0;
}
}   // namespace ns_hkFlags_hknpConstraint_FlagsEnum_unsigned_char_noneIsSet

// @f4 0x1414d45e0
namespace ns_hkFlags_hknpBodyManager_ScheduledBodyFlagsEnum_unsigned_short_noneIsSet {
// src: reasoned; 1 when none of the mask bits are set in the 16-bit value. Name unknown.
int hkFlags_hknpBodyManager_ScheduledBodyFlagsEnum_unsigned_short_noneIsSet(const unsigned short* value, unsigned short mask)
{
    return (*value & mask) == 0;
}
}   // namespace ns_hkFlags_hknpBodyManager_ScheduledBodyFlagsEnum_unsigned_short_noneIsSet

// @f4 0x1414d45f0
namespace ns_hkFlags_hknpConstraint_FlagsEnum_unsigned_char_orWith {
// src: reasoned; adds a set of bits to a flag byte.
void hkFlags_hknpConstraint_FlagsEnum_unsigned_char_orWith(uint8_t* flags, uint8_t bits)
{
    *flags |= bits;
}
}   // namespace ns_hkFlags_hknpConstraint_FlagsEnum_unsigned_char_orWith

// @f4 0x1414d4600
namespace ns_hknpMotionManager_overrideCellIndexInternal {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
};
void hknpMotionManager_overrideCellIndexInternal(UnknownRecord* record, unsigned char value)
{
    record->unk3e = value;
}
}   // namespace ns_hknpMotionManager_overrideCellIndexInternal

// @f4 0x1414d4610
namespace ns_hkSecondaryCommandDispatcher_print {
class hkCommand;
class hkOstream;

class hkSecondaryCommandDispatcher
{
public:
    virtual void print(hkCommand const& command, hkOstream& stream) const;
};

// src: PC_PDB_2019 0x1414d4610
void hkSecondaryCommandDispatcher::print(hkCommand const& command, hkOstream& stream) const
{
}
}   // namespace ns_hkSecondaryCommandDispatcher_print

// @f4 0x1414d4620
namespace ns_hknpPostCollideTask_process {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void hknpWorldEx_postCollide(void*, void*);

void hknpPostCollideTask_process(Object* apArg1)
{
    hknpWorldEx_postCollide(apArg1->m10, apArg1->m18);
}
}   // namespace ns_hknpPostCollideTask_process

// @f4 0x1414d4630
namespace ns_hknpPostSolveTask_process {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void hknpWorldEx_postSolve(void*, void*);

void hknpPostSolveTask_process(Object* apArg1)
{
    hknpWorldEx_postSolve(apArg1->m10, apArg1->m18);
}
}   // namespace ns_hknpPostSolveTask_process

// @f4 0x1414d4640
namespace ns_hkArray_pushBack_hkHandle_u_int_2147483647_hknpConstraintIdDiscriminant {
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Element { uint32_t value; };
struct ArrayStorage
{
    Element* data;
    int size;
    int capacityAndFlags;
};

void hkArray_pushBack_hkHandle_u_int_2_hknpConstraintIdDiscriminant(ArrayStorage& array, const Element& item)
{
    if (array.size == (array.capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &array, sizeof(Element));
    }
    std::copy_n(&item, 1, array.data + array.size);
    ++array.size;
}
}   // namespace ns_hkArray_pushBack_hkHandle_u_int_2147483647_hknpConstraintIdDiscriminant

// @f4 0x1414d4690
namespace ns_hkArray_hknpBodyId_hkContainerTempAllocator_pushBack {
struct HavokAllocator;

struct BodyId
{
    uint32_t value;
};

struct BodyIdArray
{
    BodyId* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

extern HavokAllocator hkContainerTempAllocator_s_alloc;

void hkArrayUtil_reserveMore(HavokAllocator* allocator, BodyIdArray* array, uint32_t elementSize);

void hkArray_hknpBodyId_hkContainerTempAllocator_pushBack(BodyIdArray* array, const BodyId& id)
{
    const int32_t capacity = static_cast<int32_t>(array->capacityAndFlags & 0x3fffffffu);
    if (array->size == capacity)
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, array, sizeof(BodyId));

    BodyId* entry = array->entries + array->size;
    if (entry)
        *entry = id;
    ++array->size;
}
}   // namespace ns_hkArray_hknpBodyId_hkContainerTempAllocator_pushBack

// @f4 0x1414d4740
namespace ns_hknpBodyManager_removeSingleBodyFromPendingAddLists {
// src: PC_PDB_2019 0x1414d4740  hknpBodyManager::removeSingleBodyFromPendingAddLists (Havok 2014.1, hknpBodyManager.cpp)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
};

class hknpBodyManager
{
public:
    struct ScheduledBodyChange
    {
        enum ChangeFlags
        {
            ADD_ACTIVE = 1 << 0,
            ADD_INACTIVE = 1 << 2,
        };
        hknpBodyId m_bodyId;
        hkFlags<ChangeFlags, hkUint16> m_scheduledBodyFlags;
        int m_pendingAddIndex;
    };

protected:
    hkBool32 removeSingleBodyFromPendingAddLists(hknpBodyId bodyId);

public:

    hkUint8 m_pad0[0x88];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<int> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive;
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;
};

hkBool32 hknpBodyManager::removeSingleBodyFromPendingAddLists(hknpBodyId bodyId)
{
    int changeIndex = m_scheduledBodyChangeIndices[bodyId.value()];
    if (changeIndex == 0x7fffffff)
    {
        return 0;
    }
    ScheduledBodyChange& change = m_scheduledBodyChanges[changeIndex];
    if (!change.m_scheduledBodyFlags.anyIsSet(ScheduledBodyChange::ADD_ACTIVE | ScheduledBodyChange::ADD_INACTIVE))
    {
        return 0;
    }
    hkArray<hknpBodyId>& list = change.m_scheduledBodyFlags.anyIsSet(ScheduledBodyChange::ADD_ACTIVE) ? m_bodiesToAddAsActive : m_bodiesToAddAsInactive;
    int last = list.getSize() - 1;
    int index = change.m_pendingAddIndex;
    if (index != last)
    {
        hknpBodyId movedId = list[last];
        m_scheduledBodyChanges[m_scheduledBodyChangeIndices[movedId.value()]].m_pendingAddIndex = index;
        list[index] = movedId;
    }
    list.popBack();
    change.m_pendingAddIndex = 0x7fffffff;
    change.m_scheduledBodyFlags.clear(ScheduledBodyChange::ADD_ACTIVE | ScheduledBodyChange::ADD_INACTIVE);
    return 1;
}
}   // namespace ns_hknpBodyManager_removeSingleBodyFromPendingAddLists

// @f4 0x1414d4800
namespace ns_hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_reserve

// @f4 0x1414d4860
namespace ns_hkArray_hknpSolverVelocity_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hknpSolverVelocity_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hknpSolverVelocity_hkContainerHeapAllocator_reserve

// @f4 0x1414d48e0
namespace ns_hknpDeactivationManager_reserveNumMotions {
struct ArrayStorage {
    void* data;
    unsigned size;
    unsigned capacity;
};

struct Sized {
    char pad0[8];
    ArrayStorage array;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(int* result, void* table, ArrayStorage* array, int newCapacity, int elemSize);

void hknpDeactivationManager_reserveNumMotions(Sized* self, int count) {
    if (count > (int)self->array.size) {
        int capacity = self->array.capacity & 0x3fffffff;
        ArrayStorage* array = &self->array;
        if (capacity < count) {
            int doubled = capacity * 2;
            int newCapacity = count < doubled ? doubled : count;
            int result;
            hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, array, newCapacity, 0x10);
        }
        array->size = count;
    }
}
}   // namespace ns_hknpDeactivationManager_reserveNumMotions

// @f4 0x1414d4960
namespace ns_hkRefPtr_hknpBodyQualityLibrary_setAndDontIncrementRefCount {
extern "C" long _InterlockedCompareExchange(long volatile* destination, long exchange, long comparand);

// src: reasoned name. The object is an intrusively reference-counted node: a 16-bit count
// packed next to a 16-bit flag word, released through its vtable when the count drops to zero.
class RefCountedObject {
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void Fn2();
    virtual void DeleteThis();

    union {
        volatile long m_refCountWord;
        struct {
            uint16_t m_refCount;
            uint16_t m_flags;
        } m_parts;
    };
};

// src: reasoned name. A single-owner handle that releases the object it used to point at.
class RefCountedHandle {
public:
    void hkRefPtr_hknpBodyQualityLibrary_setAndDontIncrementRefCount(RefCountedObject* object);

    RefCountedObject* m_ptr;
};

void RefCountedHandle::hkRefPtr_hknpBodyQualityLibrary_setAndDontIncrementRefCount(RefCountedObject* object)
{
    RefCountedObject* old = m_ptr;
    if (old && old != object && old->m_parts.m_flags != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = old->m_refCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&old->m_refCountWord, newValue, oldValue) != oldValue);
        if ((uint16_t)newValue == 0)
            old->DeleteThis();
    }
    m_ptr = object;
}
}   // namespace ns_hkRefPtr_hknpBodyQualityLibrary_setAndDontIncrementRefCount

// @f4 0x1414d49d0
namespace ns_hkRefPtr_hknpMaterialLibrary_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpMaterialLibrary_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpMaterialLibrary_setAndDontIncrementRefCount

// @f4 0x1414d4a40
namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpMotionPropertiesLibrary_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_setAndDontIncrementRefCount

// @f4 0x1414d4ae0
namespace ns_hkArray_hknpDeactivationState_hkContainerHeapAllocator_setSize {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_hknpDeactivationState_hkContainerHeapAllocator_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_hknpDeactivationState_hkContainerHeapAllocator_setSize

// @f4 0x1414d4b40
namespace ns_hkArray_hkBlockStreamBase_LinkedRange_hkContainerHeapAllocator_setSize {
namespace hkBlockStreamBase {
class LinkedRange { public:
 unsigned __int64 field00; unsigned field08; unsigned m_numElements; void* m_next; unsigned __int64 field18;
 LinkedRange():m_numElements(0),m_next(0){}
};
}
// src: PC_PDB_2019 0x1414d4b40
void hkArray_hkBlockStreamBase_LinkedRange_hkContainerHeapAllocator_setSize(hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator>* self,int size){ self->setSize(size); }
}   // namespace ns_hkArray_hkBlockStreamBase_LinkedRange_hkContainerHeapAllocator_setSize

// @f4 0x1414d4bd0
namespace ns_hknpGrid_hkBlockStreamBase_LinkedRange_setSize {
class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        __forceinline Range() { m_numElements = 0; }

        Block* m_startBlock;           // 00
        int m_startByteLocation;       // 08
        int m_numElements;             // 0C
    };

    __declspec(align(16)) class LinkedRange : public Range
    {
    public:
        __forceinline LinkedRange() { m_next = nullptr; }

        __forceinline void clearRange()
        {
            m_startBlock = nullptr;
            m_numElements = 0;
            m_next = nullptr;
        }

        LinkedRange* m_next;           // 10
    };
};

template <typename T>
class hknpGrid
{
public:
    void setSize(int size);

    hkArray<T, hkContainerHeapAllocator> m_entries;
};

// src: PC_PDB_2019 0x1414d4bd0
template <>
void hknpGrid<hkBlockStreamBase::LinkedRange>::setSize(int size)
{
    m_entries.setSize(size);
    for (int i = 0; i < m_entries.getSize(); i++)
    {
        m_entries[i].clearRange();
    }
}
}   // namespace ns_hknpGrid_hkBlockStreamBase_LinkedRange_setSize
