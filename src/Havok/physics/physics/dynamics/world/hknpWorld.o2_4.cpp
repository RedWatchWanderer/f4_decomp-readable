// Functions of Havok/physics/physics/dynamics/world/hknpWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hknpCollisionTypes.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <utility>

// @f4 0x1414c5320
namespace ns_hknpWorldEx_removeBodiesWhichLeftTheBroadPhase {
struct hknpActivationMode { enum Enum { Activate = 1 }; };
class hknpWorld { public: void removeBodies(const hknpBodyId*, int, hknpActivationMode::Enum); };
struct BodyRecord { unsigned char unknown[8]; hknpBodyId id; };

void hknpWorldEx_removeBodiesWhichLeftTheBroadPhase(hknpWorld* world, void*, const BodyRecord* record)
{
    world->removeBodies(&record->id, 1, hknpActivationMode::Activate);
}
}   // namespace ns_hknpWorldEx_removeBodiesWhichLeftTheBroadPhase

// @f4 0x1414c5340
namespace ns_hknpWorldEx_freezeBodiesWhichLeftTheBroadPhase {
// Default transform vector shared by the engine's transform tables.
extern const float g_vectorfConstants_2_m128_f32_0[4];

// Applies a transform to the indexed element using the supplied default vectors.
extern void hknpWorld_setBodyVelocity(void* owner, int index, const float* defaultA, const float* defaultB);
// Stores a 16-bit state tag on the indexed element.
extern void hknpWorld_setBodyMotionProperties(void* owner, int index, uint16_t state);

// A handle carrying the target element index at offset 8.
struct ElementHandle {
    uint32_t unk00;
    uint32_t unk04;
    int32_t index;
};

// src: reasoned name - applies the default transform to the indexed element, then tags it with state 3.
void SetIndexedTransformAndState(void* owner, void* reserved, ElementHandle* handle)
{
    hknpWorld_setBodyVelocity(owner, handle->index, g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);
    hknpWorld_setBodyMotionProperties(owner, handle->index, 3);
}
}   // namespace ns_hknpWorldEx_freezeBodiesWhichLeftTheBroadPhase

// @f4 0x1414c5390
namespace ns_hknpWorldEx_onMaterialAddedSignal {
uint64_t hknpThreadSafetyCheck_acquireReadAccess(uint64_t);
uint64_t hknpThreadSafetyCheck_releaseReadAccess(uint64_t);
uint64_t hkBitFieldBase_setSizeAndFill(uint64_t, uint32_t, uint32_t, uint32_t);

uint64_t hknpWorldEx_onMaterialAddedSignal(uint64_t arg1)
{
    hknpThreadSafetyCheck_acquireReadAccess((arg1 + 0x690));
    hknpThreadSafetyCheck_releaseReadAccess(arg1 + 0x690);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x5c8);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x30);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x5f0);
    if (value5 == value4) {
        return value3;
    }
    const uint64_t callResult3 = hkBitFieldBase_setSizeAndFill(arg1 + 0x5e0, 0, value4, 0);
    return callResult3;
}
}   // namespace ns_hknpWorldEx_onMaterialAddedSignal

// @f4 0x1414c53f0
namespace ns_hknpWorldEx_onMaterialModifiedSignal {
class hknpThreadSafetyCheck  // src: symbol registry
{
public:
	void acquireReadAccess();
	void releaseReadAccess();
};

struct hknpShortId
{
	uint16_t value;
};

class hknpIdBitTracker
{
public:
	void hknpWorldEx_onMaterialModifiedSignal(hknpShortId a_id);

	uint8_t               unk000[0x5E0];
	uint32_t*             bits;         // 5E0
	uint8_t               unk5E8[0xA8];
	hknpThreadSafetyCheck threadCheck;  // 690
};

void hknpIdBitTracker::hknpWorldEx_onMaterialModifiedSignal(hknpShortId a_id)
{
	threadCheck.acquireReadAccess();
	threadCheck.releaseReadAccess();
	int32_t index = a_id.value;
	bits[index >> 5] |= 1 << (index & 0x1F);
}
}   // namespace ns_hknpWorldEx_onMaterialModifiedSignal

// @f4 0x1414c5450
namespace ns_hknpWorldEx_onQualityModifiedSignal {
struct UpdateQueue;
void hknpThreadSafetyCheck_acquireReadAccess(UpdateQueue* queue);
void hknpThreadSafetyCheck_releaseReadAccess(UpdateQueue* queue);

struct BitIndex {
    uint8_t value;
};

struct UpdateSystem {
    void hknpWorldEx_onQualityModifiedSignal(BitIndex bit);

    uint8_t unk000[0x5f8];
    uint32_t* dirtyBits;
    uint8_t unk600[0x90];
    uint8_t queue[8];
};

// Flushes the queue and marks the bit dirty.
void UpdateSystem::hknpWorldEx_onQualityModifiedSignal(BitIndex bit) {
    hknpThreadSafetyCheck_acquireReadAccess(reinterpret_cast<UpdateQueue*>(queue));
    hknpThreadSafetyCheck_releaseReadAccess(reinterpret_cast<UpdateQueue*>(queue));
    int32_t index = bit.value;
    dirtyBits[index >> 5] |= 1 << (index & 0x1f);
}
}   // namespace ns_hknpWorldEx_onQualityModifiedSignal

// @f4 0x1414c54b0
namespace ns_setupModifierManager {
typedef uint64_t code_t(...);

void hknpModifierManager_addModifier(uint32_t *a1, uint32_t a2, int64_t *a3, int a4);
void hknpModifierManager_setSolver(int64_t a1, int a2, uint64_t a3);
void hknpModifierManager_setCollisionDetector(int64_t a1, int a2, uint64_t a3);
void hknpModifierManager_setCollisionFilter(int64_t a1, int64_t a2);

void setupModifierManager_hknpWorld(int64_t a1, int64_t *a2, uint64_t a3, uint64_t a4, int64_t a5)
{
  uint32_t u1;
  uint32_t u2;

  if (*(short *)((int64_t)a2 + 10) != 0) {
    do {
      u1 = *(uint32_t *)(a2 + 1);
      u2 = (u1 - 1 ^ u1) & 0xffff ^ u1;
    } while (_InterlockedCompareExchange((long *)(a2 + 1), (long)(u2), (long)(u1)) != (long)(u1));
    if ((short)u2 == 0) {
      (**(code_t **)(*a2 + 0x18))(a2);
    }
  }
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x60, a2 + 2, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x80, a2 + 3, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x200000, a2 + 0xc, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x100000, a2 + 10, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x400000, a2 + 4, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x800000, a2 + 0xe, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x1000000, a2 + 0xb, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x2000000, a2 + 0xd, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x40, a2 + 5, 1);
  hknpModifierManager_addModifier((uint32_t *)(a5), 0x80, a2 + 6, 1);
  *(int64_t **)(a5 + 0x550) = a2 + 7;
  *(int64_t **)(a5 + 0x558) = a2 + 8;
  *(int64_t **)(a5 + 0x560) = a2 + 9;
  int64_t ref = *(int64_t *)(a1 + 0xa8);
  if (ref != 0) {
    hknpModifierManager_setCollisionFilter(a5, ref);
  }
  hknpModifierManager_setCollisionDetector(a5, 1, (uint64_t)(a2 + 0x13));
  hknpModifierManager_setCollisionDetector(a5, 2, (uint64_t)(a2 + 0x11));
  hknpModifierManager_setCollisionDetector(a5, 6, (uint64_t)(a2 + 0xf));
  hknpModifierManager_setCollisionDetector(a5, 3, (uint64_t)(a2 + 0x15));
  hknpModifierManager_setCollisionDetector(a5, 4, (uint64_t)(a2 + 0x17));
  hknpModifierManager_setCollisionDetector(a5, 5, (uint64_t)(a2 + 0x19));
  hknpModifierManager_setCollisionDetector(a5, 0, (uint64_t)(a2 + 0x1b));
  hknpModifierManager_setSolver(a5, 0, a3);
  hknpModifierManager_setSolver(a5, 1, a4);
}
}   // namespace ns_setupModifierManager

// @f4 0x1414c57a0
namespace ns_isCollisionEnabled_2_hknpShapeCastQuery_hknpWorld {
// isCollisionEnabled_2_hknpShapeCastQuery_hknpWorld: sends a pair of messages to the sender's target through its virtual at +0x28 (kind 2): one built from
// the sender's own key and extra value with the given data, the other from the given key, data and extra value; the
// flag goes over inverted. True when there is no target or the target accepts. The sender, the target and the message
// parts are private stand-ins; fields that are only copied are named by their offsets.

struct MessageKey
{
    uint16_t unknown00;
    uint32_t unknown04;
    uint64_t unknown08;
};

struct MessageData
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint32_t unknown18;
};

struct Message
{
    Message(const MessageKey& key, const MessageData& data, void* extra)
        : key00(key.unknown00), key04(key.unknown04), key08(key.unknown08),
          data00(data.unknown00), data08(data.unknown08), data10(data.unknown10), data18(data.unknown18), extra(extra)
    {
    }

    uint16_t key00;
    uint32_t key04;
    uint64_t key08;
    uint64_t data00;
    uint64_t data08;
    uint64_t data10;
    uint32_t data18;
    void* extra;
};

class Target
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual bool unknown028(int kind, bool flag, Message* first, Message* second);
};

struct Sender
{
    bool isCollisionEnabled_2_hknpShapeCastQuery_hknpWorld(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag);

    Target* target;
    MessageKey key;
    uint8_t unknown018[0x8];
    void* extra;
};

bool Sender::isCollisionEnabled_2_hknpShapeCastQuery_hknpWorld(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag)
{
    if (target)
    {
        Message first(key, data, extra);
        Message second(otherKey, otherData, otherExtra);
        if (!target->unknown028(2, !flag, &first, &second))
            return false;
    }
    return true;
}
}   // namespace ns_isCollisionEnabled_2_hknpShapeCastQuery_hknpWorld

// @f4 0x1414c5880
namespace ns_isCollisionEnabled_4_hknpClosestPointsQuery_hknpWorld {
struct Object;
struct Localm78;
struct Arg1;
struct Arg3;
struct Arg4;
class Type5_0;

struct Object
{
	Type5_0* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
	unsigned __int64 u10;
	char pad18[0x8];
	unsigned __int64 u20;
};

struct Localm78
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x2];
	unsigned int u3c;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg3
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};

struct Arg4
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

class Type5_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned char V5(unsigned int, unsigned char, void*, void*);
};

unsigned char isCollisionEnabled_4_hknpClosestPointsQuery_hknpWorld(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4, unsigned char auiArg5)
{
	Localm78 kLocalm78;
	Type5_0* v0 = apThis->p0;
	if (v0)
	{
	kLocalm78.u38 = (unsigned short)apThis->u8;
	kLocalm78.u3c = apThis->uc;
	kLocalm78.u40 = apThis->u10;
	kLocalm78.u48 = apArg1->u0;
	kLocalm78.u50 = apArg1->u8;
	kLocalm78.u58 = apArg1->u10;
	kLocalm78.u60 = apArg1->u18;
	kLocalm78.u68 = apThis->u20;
	kLocalm78.u0 = (unsigned short)apArg3->u0;
	kLocalm78.u4 = apArg3->u4;
	kLocalm78.u8 = apArg3->u8;
	kLocalm78.u10 = apArg4->u0;
	kLocalm78.u18 = apArg4->u8;
	kLocalm78.u20 = apArg4->u10;
	kLocalm78.u28 = apArg4->u18;
	kLocalm78.u30 = auiArg2;
	unsigned char r0 = v0->V5(4, !(unsigned char)auiArg5, &kLocalm78.u38, &kLocalm78);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace ns_isCollisionEnabled_4_hknpClosestPointsQuery_hknpWorld

// @f4 0x1414c5960
namespace ns_hknpGrid_addRange_hknpWorld {
namespace hkBlockStreamBase
{
    struct Range
    {
        void* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockNumElements;
        int32_t m_numElements;
    };

    __declspec(align(16)) struct LinkedRange : Range
    {
        LinkedRange* m_next;
    };

    struct Writer
    {
        void* m_blockStream;
        void* m_currentBlock;
        int32_t m_currentByteLocation;
        int32_t m_currentBlockNumElems;
        void* m_tlAllocator;
        uint8_t m_finalized;
        uint8_t pad21[0x3];
        int32_t m_accessSize;
    };
}

struct Object;
typedef hkBlockStreamBase::Writer Object3;

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object3*, Object*);

struct Grid
{
    struct Array
    {
        hkBlockStreamBase::LinkedRange* m_data;
        uint8_t pad0[0x8];
        int32_t m_size;
        int32_t m_capacityAndFlags;
    };

    Array m_entries;

    void hknpGrid_addRange_hknpWorld(hkBlockStreamBase::Writer& writer, int entryIndex,
        const hkBlockStreamBase::LinkedRange& range) const;
};

void Grid::hknpGrid_addRange_hknpWorld(hkBlockStreamBase::Writer& writer, int entryIndex,
    const hkBlockStreamBase::LinkedRange& range) const
{
    if (range.m_numElements != 0)
    {
        hkBlockStreamBase::LinkedRange* entry = m_entries.m_data + entryIndex;
        if (entry->m_numElements == 0)
        {
            __m128 first = _mm_load_ps(reinterpret_cast<const float*>(&range));
            __m128 second = _mm_load_ps(reinterpret_cast<const float*>(
                reinterpret_cast<const uint8_t*>(&range) + 0x10));
            _mm_store_ps(reinterpret_cast<float*>(entry), first);
            _mm_store_ps(reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(entry) + 0x10), second);
        }
        else
        {
            int32_t currentByteLocation = writer.m_currentByteLocation;
            hkBlockStreamBase::LinkedRange* newRange;
            if (currentByteLocation + 0x20 <= 0xfe0)
            {
                newRange = reinterpret_cast<hkBlockStreamBase::LinkedRange*>(
                    reinterpret_cast<uint8_t*>(writer.m_currentBlock) + 0x20 + currentByteLocation);
            }
            else
            {
                newRange = static_cast<hkBlockStreamBase::LinkedRange*>(
                    hkBlockStreamBase_Writer_allocateAndAccessNewBlock(&writer, reinterpret_cast<Object*>(&writer)));
            }

            __m128 first = _mm_load_ps(reinterpret_cast<const float*>(&range));
            __m128 second = _mm_load_ps(reinterpret_cast<const float*>(
                reinterpret_cast<const uint8_t*>(&range) + 0x10));
            hkBlockStreamBase::LinkedRange* next = entry->m_next;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            writer.m_currentByteLocation += 0x20;
            ++writer.m_currentBlockNumElems;
            entry->m_next = newRange;
            _mm_store_ps(reinterpret_cast<float*>(newRange), first);
            _mm_store_ps(reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(newRange) + 0x10), second);
            newRange->m_next = next;
        }
    }
}
}   // namespace ns_hknpGrid_addRange_hknpWorld

// @f4 0x1414c5a30
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld {
void hknpCompressedMeshShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpCompressedMeshShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_hknpWorld

// @f4 0x1414c5a80
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld {
void hknpDynamicCompoundShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpDynamicCompoundShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_hknpWorld

// @f4 0x1414c5ad0
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld {
void hknpExternMeshShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpExternMeshShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_hknpWorld

// @f4 0x1414c5b20
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_hknpWorld {
void hknpHeightFieldShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_hknpWorld(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpHeightFieldShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_hknpWorld

// @f4 0x1414c5b70
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_hknpWorld {
void hknpStaticCompoundShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_hknpWorld(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpStaticCompoundShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_hknpWorld

// @f4 0x1414c5d00
namespace ns_hkArrayUtil_destruct_hkTaskGraph_TaskInfo {
// hkArrayUtil_destruct_hkTaskGraph_TaskInfo: destroys a run of 16-byte entries that each hold a reference-counted object pointer, from the last
// to the first, releasing each reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for such entries).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkTaskGraph_TaskInfo(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayUtil::hkArrayUtil_destruct_hkTaskGraph_TaskInfo<Entry>(Entry* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkTaskGraph_TaskInfo

// @f4 0x1414c5de0
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape_hknpWorld(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld

// @f4 0x1414c5f60
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_2 {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_convexVsCompressedMesh_hknpWorld(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_2(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_convexVsCompressedMesh_hknpWorld(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpWorld_2
