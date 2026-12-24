// Functions of Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141faa030
namespace ns_hkaQuantizedAnimationBuilder_appendData_u_short {
void hkaQuantizedAnimationBuilder_appendData_void_int(void*, void*, int);

void hkaQuantizedAnimationBuilder_appendData_u_short(void* apArg1, void* apArg2)
{
    hkaQuantizedAnimationBuilder_appendData_void_int(apArg1, apArg2, 2);
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendData_u_short

// @f4 0x141faa050
namespace ns_hkaQuantizedAnimationBuilder_appendData_u_int {
void hkaQuantizedAnimationBuilder_align_int(void*, int);
void hkaQuantizedAnimationBuilder_appendData_void_int(void*, void*, int);

void hkaQuantizedAnimationBuilder_appendData_u_int(void* apArg1, void* apArg2)
{
    hkaQuantizedAnimationBuilder_align_int(apArg1, 4);
    hkaQuantizedAnimationBuilder_appendData_void_int(apArg1, apArg2, 4);
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendData_u_int

// @f4 0x141faa090
namespace ns_hkaQuantizedAnimationBuilder_appendData_float {
void hkaQuantizedAnimationBuilder_appendData_void_int(void* target, float* value, int count);

void hkaQuantizedAnimationBuilder_appendData_float(void* target, const float* source)
{
    float value = *source;
    hkaQuantizedAnimationBuilder_appendData_void_int(target, &value, 4);
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendData_float

// @f4 0x141faa0c0
namespace ns_hkaQuantizedAnimationBuilder_appendData_hkArray_u_char_hkContainerHeapAllocator {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    const T& operator[](int i) const { return m_data[i]; }

    static void construct(T* p, int n, const T& e)
    {
        for (int i = 0; i < n; ++i)
            p[i] = e;
    }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        construct(m_data + m_size, 1, t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaSkeleton;
namespace hkaAnimation { enum AnimationType {}; }
template <typename E, typename S>
class hkEnum { S m_storage; };

// Writes quantized animation data into caller-owned storage.  src: PC_PDB_2019
class hkaQuantizedAnimationBuilder {
public:
    void appendData(const hkArray<unsigned char, hkContainerHeapAllocator>& data);

    hkArray<unsigned char, hkContainerHeapAllocator>& m_data;
    unsigned int& m_endian;
    const hkaSkeleton*& m_skeleton;
    hkEnum<hkaAnimation::AnimationType, int>& m_type;
};

// src: PC_PDB_2019 0x141faa0c0
void hkaQuantizedAnimationBuilder::appendData(const hkArray<unsigned char, hkContainerHeapAllocator>& data)
{
    for (int i = 0; i < data.getSize(); i++)
        m_data.pushBack(data[i]);
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendData_hkArray_u_char_hkContainerHeapAllocator

// @f4 0x141faa160
namespace ns_hkaQuantizedAnimationBuilder_appendElements_hkaQuantizedAnimationCtor {
extern void hkaQuantizedAnimationBuilder_align_int(uint64_t, uint64_t);
extern void hkaQuantizedAnimationBuilder_appendData_u_short(uint64_t, uint64_t);

void hkaQuantizedAnimationBuilder_appendElements_hkaQuantizedAnimationCtor(uint64_t argument1,int64_t *argument2)
{
  int value1;

  hkaQuantizedAnimationBuilder_align_int((uint64_t)(argument1), (uint64_t)(2));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      hkaQuantizedAnimationBuilder_appendData_u_short((uint64_t)(argument1), (uint64_t)(*argument2 + 0x10 + (int64_t)value1 * 0x20));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendElements_hkaQuantizedAnimationCtor

// @f4 0x141faa1d0
namespace ns_hkaQuantizedAnimationBuilder_appendElements_hkaQuantizedAnimationCtor_2 {
extern void hkaQuantizedAnimationBuilder_align_int(uint64_t, uint64_t);
extern void hkaQuantizedAnimationBuilder_appendData_u_short(uint64_t, uint64_t);

void hkaQuantizedAnimationBuilder_appendElements_hkaQuantizedAnimationCtor_2(uint64_t argument1,int64_t *argument2)
{
  int value1;

  hkaQuantizedAnimationBuilder_align_int((uint64_t)(argument1), (uint64_t)(2));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      hkaQuantizedAnimationBuilder_appendData_u_short((uint64_t)(argument1), (uint64_t)(*argument2 + 0x10 + (int64_t)value1 * 0x20));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendElements_hkaQuantizedAnimationCtor_2

// @f4 0x141faa240
namespace ns_hkaQuantizedAnimationBuilder_appendElements_hkaQuantizedAnimationCtor_3 {
extern void hkaQuantizedAnimationBuilder_align_int(uint64_t, uint64_t);
extern void hkaQuantizedAnimationBuilder_appendData_u_short(uint64_t, uint64_t);

void hkaQuantizedAnimationBuilder_appendElements_hkaQuantizedAnimationCtor_3(uint64_t argument1,int64_t *argument2)
{
  int value1;

  hkaQuantizedAnimationBuilder_align_int((uint64_t)(argument1), (uint64_t)(2));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      hkaQuantizedAnimationBuilder_appendData_u_short((uint64_t)(argument1), (uint64_t)(*argument2 + 0x22 + (int64_t)value1 * 0x30));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendElements_hkaQuantizedAnimationCtor_3

// @f4 0x141faa2b0
namespace ns_hkaQuantizedAnimationBuilder_appendElements_hkaQuantizedAnimationCtor_4 {
extern void hkaQuantizedAnimationBuilder_align_int(uint64_t, uint64_t);
extern void hkaQuantizedAnimationBuilder_appendData_u_short(uint64_t, uint64_t);

void hkaQuantizedAnimationBuilder_appendElements_hkaQuantizedAnimationCtor_4(uint64_t argument1,int64_t *argument2)
{
  int value1;

  hkaQuantizedAnimationBuilder_align_int((uint64_t)(argument1), (uint64_t)(2));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      hkaQuantizedAnimationBuilder_appendData_u_short((uint64_t)(argument1), (uint64_t)(*argument2 + 2 + (int64_t)value1 * 4));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendElements_hkaQuantizedAnimationCtor_4

// @f4 0x141faa320
namespace ns_hkaQuantizedAnimationBuilder_appendValues_hkaQuantizedAnimationCtor {
struct hkContainerHeapAllocator;

class hkaQuantizedAnimationBuilder
{
public:
    struct StaticScalar
    {
        __m128 value;
        unsigned char pad10[0x10];
    };

    void appendValues(const hkArray<StaticScalar, hkContainerHeapAllocator>& data);
    void align(int alignment);
    void appendData(const float& value);
};

// src: PC_PDB_2019 0x141faa320
void hkaQuantizedAnimationBuilder::appendValues(const hkArray<StaticScalar, hkContainerHeapAllocator>& data)
{
    align(4);
    int index = 0;
    if (*(const int*)((const uint8_t*)&data + 8) > 0)
    {
        size_t offset = 0;
        do
        {
            float value;
            const StaticScalar* scalars = *(StaticScalar* const*)((const uint8_t*)&data + 0);
            __m128 scalar = scalars[index].value;
            _mm_store_ss(&value, scalar);
            appendData(value);
            ++index;
            offset += 0x20;
        } while (index < *(const int*)((const uint8_t*)&data + 8));
    }
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendValues_hkaQuantizedAnimationCtor

// @f4 0x141faa390
namespace ns_hkaQuantizedAnimationBuilder_appendValues_hkaQuantizedAnimationCtor_2 {
struct SourceEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct SourceList {
    SourceEntry* entries;
    int count;
};

void hkaQuantizedAnimationBuilder_quantizeQuaternion(void* out, SourceEntry* entry);
void hkaQuantizedAnimationBuilder_appendData_u_short(void* writer, void* field);

void hkaQuantizedAnimationBuilder_appendValues_hkaQuantizedAnimationCtor(void* writer, SourceList* list)
{
    for (int i = 0; i < list->count; ++i) {
        uint8_t buffer[8];
        hkaQuantizedAnimationBuilder_quantizeQuaternion(buffer, &list->entries[i]);
        hkaQuantizedAnimationBuilder_appendData_u_short(writer, buffer);
        hkaQuantizedAnimationBuilder_appendData_u_short(writer, buffer + 2);
        hkaQuantizedAnimationBuilder_appendData_u_short(writer, buffer + 4);
    }
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendValues_hkaQuantizedAnimationCtor_2

// @f4 0x141faa410
namespace ns_hkaQuantizedAnimationBuilder_appendRangeMinimums {
// src: PC_PDB_2019 0x141faa410
class hkSimdFloat32
{
public:
    float getReal() const { return _mm_cvtss_f32(m_real); }
    __m128 m_real;
};

struct hkContainerHeapAllocator;

template <class T, class A> class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaQuantizedAnimationBuilder
{
public:
    struct DynamicScalar
    {
        hkSimdFloat32 m_minimum;
        hkSimdFloat32 m_span;
        hkSimdFloat32 m_extra;
    };
    void appendRangeMinimums(const hkArray<DynamicScalar, hkContainerHeapAllocator>& data);
    void align(int alignment);
    void appendData(const float& value);
};

void hkaQuantizedAnimationBuilder::appendRangeMinimums(const hkArray<DynamicScalar, hkContainerHeapAllocator>& data)
{
    align(4);
    for (int i = 0; i < data.getSize(); i++)
    {
        float minimum = data[i].m_minimum.getReal();
        appendData(minimum);
    }
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendRangeMinimums

// @f4 0x141faa480
namespace ns_hkaQuantizedAnimationBuilder_appendRangeSpans {
struct DynamicScalar
{
    char head[0x10];
    __m128 value;
    char tail[0x10];
};

struct hkArrayDynamicScalar
{
    DynamicScalar* data;
    int count;
};

struct hkaQuantizedAnimationBuilder
{
    void appendRangeSpans(const hkArrayDynamicScalar& data);
};

extern "C" float real_37800080;
extern "C" void hkaQuantizedAnimationBuilder_align_int(void* self, int align);
extern "C" void hkaQuantizedAnimationBuilder_appendData_float(void* self, const float* value);

// src: PC_PDB_2019 0x141faa480
void hkaQuantizedAnimationBuilder::appendRangeSpans(const hkArrayDynamicScalar& data)
{
    hkaQuantizedAnimationBuilder_align_int(this, 4);
    float value = real_37800080;
    __m128 first = _mm_load_ss(&value);
    __m128 scale = _mm_shuffle_ps(first, first, 0);
    for (int i = 0; i < data.count; ++i)
    {
        const DynamicScalar& item = data.data[i];
        value = _mm_cvtss_f32(_mm_mul_ps(item.value, scale));
        hkaQuantizedAnimationBuilder_appendData_float(this, &value);
    }
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendRangeSpans

// @f4 0x141faa520
namespace ns_hkaQuantizedAnimationBuilder_appendValues_hkaQuantizedAnimationCtor_3 {
// Havok 2014.1: hkaQuantizedAnimation.h
class hkaQuantizedAnimationBuilder
{
	public:
		struct Range
		{
			hkSimdReal m_minimum;
			hkSimdReal m_span;
		};

		struct DynamicScalar
		{
			Range m_range;
			hkUint16 m_trackElement;
			hkUint16 m_boneElement;
		};

		void appendData( const hkUint16& val );
		void appendValues( const hkArray< DynamicScalar >& data, const hkReal* base );

		static hkUint16 __cdecl quantize16( hkReal value, const Range& range );

		hkArray< hkUint8 >& m_data;
};

// src: PC_PDB_2019 0x141faa520
void hkaQuantizedAnimationBuilder::appendValues( const hkArray< DynamicScalar >& data, const hkReal* base )
{
	for ( int i = 0; i < data.getSize(); i++ )
	{
		const DynamicScalar& element = data[i];
		const hkUint16 value = quantize16( base[ element.m_trackElement ], element.m_range );
		appendData( value );
	}
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendValues_hkaQuantizedAnimationCtor_3

// @f4 0x141faa5a0
namespace ns_hkaQuantizedAnimationBuilder_appendValues_hkaQuantizedAnimationCtor_4 {
struct SourceEntry;

struct IndexEntry {
    uint16_t index;
    uint16_t unk02;
};

struct IndexList {
    IndexEntry* indices;
    int count;
};

struct Vertex {
    uint64_t unk00;
    uint64_t unk08;
};

struct Writer;
void hkaQuantizedAnimationBuilder_quantizeQuaternion(void*,SourceEntry*);
void hkaQuantizedAnimationBuilder_appendData_u_short(void*,void*);

void hkaQuantizedAnimationBuilder_appendValues_hkaQuantizedAnimationCtor_2(Writer* writer, IndexList* list, Vertex* vertices)
{
    for (int i = 0; i < list->count; ++i) {
        uint16_t index = list->indices[i].index;
        uint8_t buffer[8];
        hkaQuantizedAnimationBuilder_quantizeQuaternion(buffer, (SourceEntry*)(&vertices[index]));
        hkaQuantizedAnimationBuilder_appendData_u_short((void*)writer, buffer);
        hkaQuantizedAnimationBuilder_appendData_u_short((void*)writer, buffer + 2);
        hkaQuantizedAnimationBuilder_appendData_u_short((void*)writer, buffer + 4);
    }
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendValues_hkaQuantizedAnimationCtor_4

// @f4 0x141faa640
namespace ns_hkaQuantizedAnimationBuilder_quantize16 {

class hkaSkeleton;
class hkaAnimation { public: enum AnimationType : int; };
class hkaQuantizedAnimationBuilder
{
    hkArray<hkUint8>& m_data;
    hkUint32& m_endian;
    const hkaSkeleton*& m_skeleton;
    hkEnum<hkaAnimation::AnimationType, int>& m_type;
public:
    struct Range
    {
        hkSimdFloat32 m_minimum;
        hkSimdFloat32 m_span;
    };
    static hkUint16 quantize16(float value, const Range& range);
};

// src: PC_PDB_2019 0x141faa640
hkUint16 hkaQuantizedAnimationBuilder::quantize16(float value, const Range& range)
{
    hkSimdFloat32 scaled = (hkSimdFloat32::fromFloat(value) - range.m_minimum) / range.m_span;
    scaled.mul(hkSimdFloat32::fromInt32(65535));
    hkUint16 result;
    scaled.storeSaturateUint16(&result);
    return result;
}
}   // namespace ns_hkaQuantizedAnimationBuilder_quantize16

// @f4 0x141faa6a0
namespace ns_hkaQuantizedAnimationBuilder_quantizeQuaternion {
void hkaSignedQuaternion_packSignedQuaternion48(void*, void*);

void hkaQuantizedAnimationBuilder_quantizeQuaternion(void* apArg1, void* apArg2)
{
    hkaSignedQuaternion_packSignedQuaternion48(apArg2, apArg1);
}
}   // namespace ns_hkaQuantizedAnimationBuilder_quantizeQuaternion

// @f4 0x141faa6b0
namespace ns_hkMemoryAllocator_bufAlloc_hkaQuantizedAnimationBuilder_Range {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkaQuantizedAnimationBuilder_Range(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaQuantizedAnimationBuilder_Range

// @f4 0x141faa6f0
namespace ns_hkMemoryAllocator_bufAlloc_hkaQuantizedAnimation_TrackCompressionParams {
class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);   // src: reasoned (slot 3)

    template <class T> T* _bufAlloc(int& numElemsInOut);
};

class hkaQuantizedAnimation {
public:
    struct TrackCompressionParams {
        char d[16];   // src: reasoned
    };
};

// src: PC_PDB_2019 0x14193b610
template <class T>
T* hkMemoryAllocator::_bufAlloc(int& numElemsInOut)
{
    int numBytes = numElemsInOut * (int)sizeof(T);
    T* p = (T*)bufAlloc(numBytes);
    numElemsInOut = numBytes / (int)sizeof(T);
    return p;
}

template hkaQuantizedAnimation::TrackCompressionParams* hkMemoryAllocator::_bufAlloc<hkaQuantizedAnimation::TrackCompressionParams>(int&);
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaQuantizedAnimation_TrackCompressionParams

// @f4 0x141faa740
namespace ns_hkArrayUtil_construct_hkaQuantizedAnimation_TrackCompressionParams {
struct Item16
{
    uint8_t unk00[0x10];
};

void hkaQuantizedAnimation_TrackCompressionParams_ctor(Item16* item);

void hkArrayUtil_construct_hkaQuantizedAnimation_TrackCompressionParams(Item16* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item16* current = items;
    do
    {
        if (current != 0)
            hkaQuantizedAnimation_TrackCompressionParams_ctor(current);
        current = (Item16*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_hkArrayUtil_construct_hkaQuantizedAnimation_TrackCompressionParams

// @f4 0x141faac50
namespace ns_hkArray_dtor_hkaQuantizedAnimationCtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141faac50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkaQuantizedAnimationCtor

// @f4 0x141faacb0
namespace ns_hkArray_dtor_hkaQuantizedAnimationCtor_2 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141faacb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkaQuantizedAnimationCtor_2

// @f4 0x141faad10
namespace ns_hkArray_hkaQuantizedAnimationBuilder_Range_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141faad10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkaQuantizedAnimationBuilder_Range_hkContainerHeapAllocator_dtor

// @f4 0x141faad70
namespace ns_hkArray_dtor_hkaQuantizedAnimationCtor_3 {
// src: PC_PDB_2019 0x140060630 (twin 0x141faad70)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkaQuantizedAnimationCtor_3

// @f4 0x141faadd0
namespace ns_hkArray_dtor_hkaQuantizedAnimationCtor_4 {
// src: PC_PDB_2019 0x140060630 (twin 0x141faadd0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkaQuantizedAnimationCtor_4

// @f4 0x141faae30
namespace ns_hkArray_dtor_hkaQuantizedAnimationCtor_5 {
// src: PC_PDB_2019 0x140060630 (twin 0x141faae30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkaQuantizedAnimationCtor_5

// @f4 0x141faaf80
namespace ns_hkArrayBase_clearAndDeallocate_hkaQuantizedAnimationCtor {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141faaf80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkaQuantizedAnimationCtor

// @f4 0x141faafe0
namespace ns_hkArrayBase_clearAndDeallocate_hkaQuantizedAnimationCtor_2 {
// src: PC_PDB_2019 0x141faafe0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkaQuantizedAnimationCtor_2
