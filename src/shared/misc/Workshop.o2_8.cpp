// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140252030
#pragma push_macro("MemoryManager_1402522d0")
namespace ns_std_allocator_allocate_Workshop_6 {
// addr: 0x1402522d0
// src: Fallout allocator wrapper (PC_PDB_2019 0x1402522d0)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_1402522d0 MemoryManager
class MemoryManager_1402522d0
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager_1402522d0 MemoryManager_Instance_cbuffer;

struct Elem24 { char b[24]; };

extern unsigned int MemoryManager_Instance_uiinitFence;
void* MemoryManager_1402522d0::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_1402522d0::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 24, 0, false);
}

Elem24* std_allocator_allocate_Workshop_6(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0xaaaaaaaaaaaaaaaULL || (p = MemoryManager_1402522d0::Alloc(count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem24*)p;
}
}   // namespace ns_std_allocator_allocate_Workshop_6
#pragma pop_macro("MemoryManager_1402522d0")

// @f4 0x1402520a0
#pragma push_macro("MemoryManager_140251e00")
namespace ns_std_allocator_allocate_Workshop_7 {
// addr: 0x140251e00
// src: Fallout allocator wrapper (PC_PDB_2019 0x140251e00)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_140251e00 MemoryManager
class MemoryManager_140251e00
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager_140251e00 MemoryManager_Instance_cbuffer;

struct Elem32 { char b[32]; };

void* MemoryManager_140251e00::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_140251e00::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 32, 0, false);
}

Elem32* std_allocator_allocate_Workshop_7(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0x7ffffffffffffffULL || (p = MemoryManager_140251e00::Alloc(count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem32*)p;
}
}   // namespace ns_std_allocator_allocate_Workshop_7
#pragma pop_macro("MemoryManager_140251e00")

// @f4 0x140252110
namespace ns_std_allocator_allocate_Workshop_8 {
extern char     MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
	}
	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

namespace std { __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(); }

// src: PC_PDB_2019 0x140252110 - std::allocator<_Func_impl<lambda,...>>::allocate (24-byte function object)
struct FuncImplStorage { uint64_t raw[3]; };

struct FuncImplAllocator
{
	FuncImplStorage* std_allocator_allocate_Workshop_8(size_t count);
};

FuncImplStorage* FuncImplAllocator::std_allocator_allocate_Workshop_8(size_t count)
{
	void* ptr = 0;
	if (count == 0)
		;
	else if (static_cast<size_t>(-1) / sizeof(FuncImplStorage) < count || (ptr = MemoryManager::GetSingleton().Allocate(count * sizeof(FuncImplStorage), 0, false)) == 0)
		std::_Xbad_alloc();
	return static_cast<FuncImplStorage*>(ptr);
}
}   // namespace ns_std_allocator_allocate_Workshop_8

// @f4 0x140252180
namespace ns_std_allocator_allocate_Workshop_9 {
// std_allocator_allocate_Workshop_9: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_Workshop_9(size_t a_count);
};

Item* Allocator::std_allocator_allocate_Workshop_9(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_Workshop_9

// @f4 0x1402521f0
#pragma push_macro("MemoryManager_140251e00")
namespace ns_std_allocator_allocate_Workshop_10 {
// addr: 0x140251e00
// src: Fallout allocator wrapper (PC_PDB_2019 0x140251e00)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_140251e00 MemoryManager
class MemoryManager_140251e00
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager_140251e00 MemoryManager_Instance_cbuffer;

struct Elem32 { char b[32]; };

void* MemoryManager_140251e00::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_140251e00::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 32, 0, false);
}

Elem32* std_allocator_allocate_Workshop_10(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0x7ffffffffffffffULL || (p = MemoryManager_140251e00::Alloc(count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem32*)p;
}
}   // namespace ns_std_allocator_allocate_Workshop_10
#pragma pop_macro("MemoryManager_140251e00")

// @f4 0x140252260
#pragma push_macro("MemoryManager_140252260")
namespace ns_std_allocator_allocate_Workshop_11 {
// addr: 0x140252260
// src: Fallout allocator wrapper (PC_PDB_2019 0x140252260)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_140252260 MemoryManager
class MemoryManager_140252260
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager_140252260 MemoryManager_Instance_cbuffer;

struct Elem16 { char b[16]; };

void* MemoryManager_140252260::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_140252260::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 16, 0, false);
}

Elem16* std_allocator_allocate_Workshop_11(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0xfffffffffffffffULL || (p = MemoryManager_140252260::Alloc(count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem16*)p;
}
}   // namespace ns_std_allocator_allocate_Workshop_11
#pragma pop_macro("MemoryManager_140252260")

// @f4 0x1402522d0
#pragma push_macro("MemoryManager_1402522d0")
namespace ns_std_allocator_allocate_Workshop_12 {
// addr: 0x1402522d0
// src: Fallout allocator wrapper (PC_PDB_2019 0x1402522d0)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_1402522d0 MemoryManager
class MemoryManager_1402522d0
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager_1402522d0 MemoryManager_Instance_cbuffer;

struct Elem24 { char b[24]; };

extern unsigned int MemoryManager_Instance_uiinitFence;
void* MemoryManager_1402522d0::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_1402522d0::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 24, 0, false);
}

Elem24* std_allocator_allocate_Workshop_12(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0xaaaaaaaaaaaaaaaULL || (p = MemoryManager_1402522d0::Alloc(count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem24*)p;
}
}   // namespace ns_std_allocator_allocate_Workshop_12
#pragma pop_macro("MemoryManager_1402522d0")

// @f4 0x1402528d0
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin_void_Workshop {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin_void_Workshop() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin_void_Workshop() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin_void_Workshop

// @f4 0x140252940
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_begin_Workshop {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_begin_Workshop() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_begin_Workshop() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_begin_Workshop

// @f4 0x1402529b0
namespace ns_BSTObjectArena_begin_void_Workshop {
// addr: 0x1402529b0
// src: Fallout object arena iterator begin (PC_PDB_2019 0x1402529b0)

struct ArenaPage {
    uint8_t data[0x180];
    ArenaPage* pNext;
};

struct ArenaIterator {
    void* pos;
    void* page;
    ArenaIterator(void* a_pos, void* a_page) : pos(a_pos), page(a_page) {}
    ArenaIterator(const ArenaIterator& a_rhs) : pos(a_rhs.pos), page(a_rhs.page) {}
};

struct Arena {
    void* pad0;
    void* pHead;
    void* pad10;
    ArenaPage* pTail;
    void* pad20;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    char* GetAddPos()
    {
        char* pos = pCurrAddPos;
        if (pTail && pos >= (char*)&pTail->pNext && pTail->pNext)
            pos = (char*)pTail->pNext;
        return pos;
    }

    ArenaIterator BSTObjectArena_begin_Workshop();
};

ArenaIterator Arena::BSTObjectArena_begin_Workshop()
{
    return pCurrHeadPos == pCurrAddPos ? ArenaIterator(GetAddPos(), 0) : ArenaIterator(pHead ? pCurrHeadPos : 0, pHead);
}
}   // namespace ns_BSTObjectArena_begin_void_Workshop

// @f4 0x140252a20
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_begin_Workshop {
// addr: 0x140252a20
// src: Fallout object arena iterator begin (PC_PDB_2019 0x140252a20)

struct ArenaPage {
    uint8_t data[0x80];
    ArenaPage* pNext;
};

struct ArenaIterator {
    void* pos;
    void* page;
    ArenaIterator(void* a_pos, void* a_page) : pos(a_pos), page(a_page) {}
    ArenaIterator(const ArenaIterator& a_rhs) : pos(a_rhs.pos), page(a_rhs.page) {}
};

struct Arena {
    void* pad0;
    void* pHead;
    void* pad10;
    ArenaPage* pTail;
    void* pad20;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    char* GetAddPos()
    {
        char* pos = pCurrAddPos;
        if (pTail && pos >= (char*)&pTail->pNext && pTail->pNext)
            pos = (char*)pTail->pNext;
        return pos;
    }

    ArenaIterator BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_begin();
};

ArenaIterator Arena::BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_begin()
{
    return pCurrHeadPos == pCurrAddPos ? ArenaIterator(GetAddPos(), 0) : ArenaIterator(pHead ? pCurrHeadPos : 0, pHead);
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_begin_Workshop

// @f4 0x140252aa0
namespace ns_hknpShapeQueryInterface_castShape_Workshop {
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_inverseDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<hkReal> m_accuracy;
    hkPadSpu<hkReal> m_startTolerance;
    hkPadSpu<hkReal> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_numBits(0) {}

    hknpShapeKey m_key;
    int m_numBits;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo() : m_shapeToWorld(0)
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeKeyMask = 0;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
        m_shapeIsScaled = false;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkBool32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

namespace hknpCollisionQueryType
{
enum Enum { SHAPE_CAST = 2 };
}

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
                                           const hknpShape* shape, hknpQueryFilterData* filterData) const;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    void setEarlyOutThreshold(hkSimdFloat32Parameter maxFraction)
    {
        m_earlyOutThreshold.setMin(m_earlyOutThreshold, maxFraction);
    }

protected:
    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* context, const hknpShapeCastQuery& query,
                   const hknpShapeQueryInfo& queryInfo, const hknpShape* targetShape,
                   const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetInfo,
                   const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

class hknpShapeQueryInterface
{
public:
    static void castShape(hknpCollisionQueryContext* context, const hknpShapeCastQuery& query,
                          const hkRotationf& queryRotation, const hknpShape& targetShape,
                          const hkTransformf& targetTransform, hknpCollisionQueryCollector* collector,
                          hknpCollisionQueryCollector* startCollector);
};

extern unsigned long hkMonitorStream_m_instance;  // Monitor stream TLS slot.
extern const char string_92[];  // Timer end marker.

class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void addTimerCommand(const char* command)
    {
        if (m_end < m_capacityMinus16)
        {
            TimerCommand* timer = m_end;
            timer->m_command = command;
            timer->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = timer + 1;
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    TimerCommand* m_end;
    char* m_capacity;
    TimerCommand* m_capacityMinus16;
};

// src: PC_PDB_2019 0x140252aa0
void hknpShapeQueryInterface::castShape(hknpCollisionQueryContext* context, const hknpShapeCastQuery& query,
                                       const hkRotationf& queryRotation, const hknpShape& targetShape,
                                       const hkTransformf& targetTransform, hknpCollisionQueryCollector* collector,
                                       hknpCollisionQueryCollector* startCollector)
{
    hkMonitorStream& monitor = hkMonitorStream::getInstance();
    monitor.addTimerCommand("TtCastShape");

    hkTransformf queryTransform;
    const hkVector4f& origin = query.m_ray.m_origin;
    const hkRotationf& targetRotation = targetTransform.getRotation();
    hkVector4f& worldOrigin = queryTransform.getTranslation();
    worldOrigin.setMul(targetRotation.getColumn<0>(), origin.getComponent<0>());
    worldOrigin.addMul(targetRotation.getColumn<1>(), origin.getComponent<1>());
    worldOrigin.addMul(targetRotation.getColumn<2>(), origin.getComponent<2>());
    worldOrigin.add(targetTransform.getTranslation());
    queryTransform.setRotation(queryRotation);
    hknpShapeQueryInfo queryInfo;
    queryInfo.m_shapeToWorld = &queryTransform;

    hknpQueryFilterData targetFilterData;
    if (context->m_shapeTagCodec)
    {
        context->m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST, 0, &targetShape,
                                                           &targetFilterData);
    }

    hknpShapeQueryInfo targetInfo;
    targetInfo.m_shapeToWorld = &targetTransform;
    collector->setEarlyOutThreshold(query.m_ray.m_direction.getComponent<3>());

    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetInfo.m_shapeToWorld, *queryInfo.m_shapeToWorld);
    context->m_dispatcher->castShape(context, query, queryInfo, &targetShape, targetFilterData, targetInfo,
                                    queryToTarget, false, collector, startCollector);
    monitor.addTimerCommand(string_92);
}
}   // namespace ns_hknpShapeQueryInterface_castShape_Workshop

// @f4 0x140252d80
namespace ns_hkArrayBase_hknpShapeInstance_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x140252d80
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkMatrix3f
{
public:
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
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

class hknpShape : public hkReferencedObject
{
};

struct hknpShapeInstance
{
    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

template void hkArrayBase<hknpShapeInstance>::clear();
}   // namespace ns_hkArrayBase_hknpShapeInstance_clear

// @f4 0x140252e40
namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140252e40
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem
{
	char m_head[0x50];
	hkReferencedObject* m_ref;
	char m_tail[0x28];
	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x140252e40
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140252f10
namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkVector4f { public: __m128 m_quad; };
class hkAabb { public: hkVector4f m_min, m_max; };

// src: PC_PDB_2019 0x140252f10
template <>
void hkArray<hkAabb, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140252f70
namespace ns_hknpCapsuleShape_createInPlace {
class hkVector4f { public: __m128 m_quad; };

class hkReferencedObject
{
public:
    hkReferencedObject() throw() { m_refAndSize = 0xffff0001; }
    virtual ~hkReferencedObject() throw() {}
    long m_refAndSize;              // 0x08
};

class hknpShape : public hkReferencedObject
{
public:
    hknpShape(float radius) throw() { m_convexRadius = radius; }
    uint32_t m_flags;               // 0x10
    float m_convexRadius;           // 0x14
};

class hknpCapsuleShape : public hknpShape
{
public:
    virtual ~hknpCapsuleShape();
    static hknpCapsuleShape* createInPlace(const hkVector4f& posA, const hkVector4f& posB, float radius, unsigned char* buffer, int bufferSize);

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    hknpCapsuleShape(const hkVector4f& a, const hkVector4f& b, float radius) throw() : hknpShape(radius)
    {
        m_properties = 0;
        m_flags = 0x1000103;
        m_userData = 0;
        m_planesInfo = 0x400008;
        m_facesInfo = 0xb00008;
        m_edgesInfo = 0x12c0006;
        m_vertsInfo = 0x1480018;
        init(a, b);
    }

protected:
    void init(const hkVector4f& a, const hkVector4f& b);
public:

    void* m_userData;           // 0x18
    void* m_properties;         // 0x20
    char pad28[8];
    uint32_t m_planesInfo;      // 0x30
    char pad34[12];
    uint32_t m_facesInfo;       // 0x40
    uint32_t m_edgesInfo;       // 0x44
    uint32_t m_vertsInfo;       // 0x48
    char pad4c[4];
    hkVector4f m_a;             // 0x50
    hkVector4f m_b;             // 0x60
};

// src: PC_PDB_2019 0x140252f70
hknpCapsuleShape* hknpCapsuleShape::createInPlace(const hkVector4f& posA, const hkVector4f& posB, float radius, unsigned char* buffer, int bufferSize)
{
    hknpCapsuleShape* shape = new (buffer) hknpCapsuleShape(posA, posB, radius);
    long expected;
    do
    {
        expected = shape->m_refAndSize;
    } while (_InterlockedCompareExchange((long*)&shape->m_refAndSize, expected & 0xffff, expected) != expected);
    return shape;
}
}   // namespace ns_hknpCapsuleShape_createInPlace
