// Functions of shared/havok/SpecificItemCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "Setting.h"
#include "havok_base.h"
#include "NiRefObject.h"

// @f4 0x14063b220
namespace ns_lambda_3917b636_operator_call_SpecificItemCollector {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_SpecificItemCollector(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_SpecificItemCollector

// @f4 0x14063b270
namespace ns_lambda_4b841932_operator_call_SpecificItemCollector {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_SpecificItemCollector(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_SpecificItemCollector

// @f4 0x14063b2c0
namespace ns_SpecificItemCollector_ctor_Actor {
struct Actor;

struct SpecificItemCollector
{
    void* volatile m0;
    int m8;
    uint8_t padc[0x4];
    __m128 m10;
    __m128 m20;
    __m128 m30;
    int m40;
    uint8_t pad44[0x4];
    int m48;
    unsigned short m4c;
    uint8_t pad4e[0x2];
    unsigned int m50;
    unsigned int m54;
    void* volatile m58;
    int m60;
    unsigned short m64;
    uint8_t pad66[0x2];
    unsigned int m68;
    int m6c;
    void* m70;
    void* m78;
    unsigned char m80;
    uint8_t pad81[0xf];
    volatile int m90;
    float fMinHitFraction;
};

extern __m128 g_vectorfConstants_34_m128_f32_0;
extern unsigned char hknpCollisionQueryCollector_vftable[];
extern unsigned char hknpClosestHitCollector_vftable[];
extern unsigned char SpecificItemCollector_vftable[];
extern "C" void* __stdcall Actor_GetCollisionFilter(void*, void*);

void* SpecificItemCollector_ctor(SpecificItemCollector* apThis, Actor* apMob)
{
    __declspec(align(8)) int ifltr;
    apThis->m0 = hknpCollisionQueryCollector_vftable;
    apThis->m8 = 0;
    (&apThis->m10)[0] = g_vectorfConstants_34_m128_f32_0;
    apThis->m0 = hknpClosestHitCollector_vftable;
    apThis->m78 = 0;
    apThis->m20 = _mm_setzero_ps();
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m48 = 0x7fffffff;
    (&apThis->m50)[0] = 0xffffffff;
    apThis->m4c = 0xffff;
    (&apThis->m54)[0] = 0;
    (&apThis->m58)[0] = 0;
    apThis->m60 = 0x7fffffff;
    (&apThis->m68)[0] = 0xffffffff;
    apThis->m64 = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    (&apThis->m10)[0] = g_vectorfConstants_34_m128_f32_0;
    apThis->m78 = 0;
    apThis->m20 = _mm_setzero_ps();
    apThis->m40 = 0x7f7fffee;
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    (&apThis->m50)[0] = 0xffffffff;
    apThis->m4c = 0xffff;
    (&apThis->m54)[0] = 0;
    apThis->m58 = 0;
    (&apThis->m60)[0] = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    (&apThis->m80)[0] = 0;
    (&apThis->m0)[0] = SpecificItemCollector_vftable;
    apThis->m90 = 0;
    if (apMob != 0)
    {
        Actor_GetCollisionFilter(apMob, &ifltr);
        apThis->fMinHitFraction = 0.0f;
        apThis->m90 = ifltr;
    }
    return (void*)(apThis);
}
}   // namespace ns_SpecificItemCollector_ctor_Actor

// @f4 0x14063b3e0
namespace ns_SpecificItemCollector_addHit {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> {};
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> {};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUlong m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkUint32 m_hitFlags;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

private:
    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
    virtual void addHit(const hknpCollisionResult& hit);

private:
    hknpCollisionResult m_hit;
    bool m_hasHit;
};

class CFilter {
public:
    explicit CFilter(hkUint32 filter) { memcpy(&m_filterBits, &filter, sizeof(filter)); }

    hkUint32 layer() const { return m_filterBits.layer; }
    hkUint32 systemGroup() const { return m_filterBits.systemGroup; }

private:
    struct FilterBits {
        hkUint32 layer : 7;
        hkUint32 flags : 9;
        hkUint32 systemGroup : 16;
    };
    FilterBits m_filterBits;
};

class SpecificItemCollector : public hknpClosestHitCollector {
public:
    void addHit(const hknpCollisionResult& hit) override;

private:
    CFilter m_filter;
    float m_minFraction;
};

// src: PC_PDB_2019 0x14063b3e0
void SpecificItemCollector::addHit(const hknpCollisionResult& hit)
{
    if (!(hit.m_fraction >= m_minFraction)) {
        return;
    }
    const CFilter hitFilter(hit.m_hitBodyInfo.m_collisionFilterInfo);
    if (hitFilter.layer() == m_filter.layer() && hitFilter.systemGroup() != m_filter.systemGroup()) {
        return;
    }
    hknpClosestHitCollector::addHit(hit);
}
}   // namespace ns_SpecificItemCollector_addHit

// @f4 0x14063b420
namespace ns_SpecificItemCollector_Init {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x90];
	unsigned int u90;
	unsigned int u94;
};

struct Arg1
{
	unsigned int u0;
};

void SpecificItemCollector_Init(Object* apThis, Arg1* apArg1)
{
	apThis->u94 = 0;
	unsigned int v0 = apArg1->u0;
	apThis->u90 = v0;
}
}   // namespace ns_SpecificItemCollector_Init

// @f4 0x14063b440
namespace ns_lambda_44d31f6a_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_44d31f6a_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_44d31f6a_ctor

// @f4 0x14063b450
namespace ns_lambda_44d31f6a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_44d31f6a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_44d31f6a_operator_call

// @f4 0x14063b4d0
namespace ns_lambda_8eededc2_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_8eededc2_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_8eededc2_operator_call

// @f4 0x14063b560
namespace ns_lambda_f164c41f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_f164c41f_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_f164c41f_operator_call

// @f4 0x14063b580
namespace ns_lambda_f164c41f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_f164c41f_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_f164c41f_helper_func_cdecl

// @f4 0x14063b5d0
namespace ns_lambda_133fb9ab_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_133fb9ab_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_133fb9ab_operator_call

// @f4 0x14063b620
namespace ns_lambda_133fb9ab_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_133fb9ab_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_133fb9ab_helper_func_cdecl

// @f4 0x14063b690
namespace ns_SpecificItemCollector_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// scalar deleting destructor of a class derived from hkBaseObject, with a fixed-size Havok class allocator
void* SpecificItemCollector_scalar_deleting_dtor(hkBaseObject* self, unsigned int flags)
{
    self->hkBaseObject::~hkBaseObject();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x90);
    }
    return self;
}
}   // namespace ns_SpecificItemCollector_scalar_deleting_dtor
