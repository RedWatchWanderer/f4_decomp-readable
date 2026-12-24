// Functions of Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419ae590
namespace ns_hkaReferencePoseAnimation_sampleTracks {
class hkaReferencePoseAnimation
{
public:
    virtual void hkaReferencePoseAnimation_sampleTracks(float time, void* transformTracksOut, float* floatTracksOut) const;
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void sampleTracks(float time, int numTransformTracks, void* transformTracksOut, int numFloatTracks, float* floatTracksOut) const = 0;

    uint64_t unk8;
    uint64_t unk10;
    int m_numTransformTracks;
    int m_numFloatTracks;
};

void hkaReferencePoseAnimation::hkaReferencePoseAnimation_sampleTracks(float time, void* transformTracksOut, float* floatTracksOut) const
{
    sampleTracks(time, m_numTransformTracks, transformTracksOut, m_numFloatTracks, floatTracksOut);
}
}   // namespace ns_hkaReferencePoseAnimation_sampleTracks

// @f4 0x1419ae5c0
namespace ns_hkaReferencePoseAnimation_samplePartialTracks {
struct SubObject_1419ae5c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

struct MainObject_1419ae5c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    SubObject_1419ae5c0* unk38;
};

struct Context_1419ae5c0 {
    MainObject_1419ae5c0* object;
    uint32_t size;
};

void hkaReferencePoseAnimation_samplePartialWithDataChunks(uint32_t arg1, uint32_t arg2, void* arg3, void* arg4,
                   Context_1419ae5c0* context, uint32_t arg6, void* arg7, void* arg8);

void hkaReferencePoseAnimation_samplePartialTracks(MainObject_1419ae5c0* object, void* arg2, uint32_t arg3,
                   void* arg4, uint32_t arg5, void* arg6)
{
    SubObject_1419ae5c0* __restrict sub = object->unk38;
    Context_1419ae5c0 context;
    context.object = object;
    context.size = 0x40;
    hkaReferencePoseAnimation_samplePartialWithDataChunks(arg3, arg5, sub->unk38, sub->unk48, &context, 1, arg4, arg6);
}
}   // namespace ns_hkaReferencePoseAnimation_samplePartialTracks

// @f4 0x1419ae620
namespace ns_hkaReferencePoseAnimation_sampleIndividualTransformTracks {
// src: PC_PDB_2019 0x1419ae620
class hkVector4f { public: __m128 m_quad; };
class hkQuaternionf { public: __m128 m_vec; };
class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeleton
{
public:
    char pad[0x38];
    hkQsTransformf* m_referencePose; // hkArray data, 0x38
};

class hkaReferencePoseAnimation
{
public:
    virtual void sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const;
    char pad[0x10];
    int m_numberOfTransformTracks; // 0x18
    char pad1c[0x1c];
    const hkaSkeleton* m_skeleton; // hkRefPtr, 0x38
};

void hkaReferencePoseAnimation::sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const
{
    for (unsigned int i = 0; i < numTracks; i++)
    {
        const short track = tracks[i];
        if (track >= 0 && track < m_numberOfTransformTracks)
        {
            const hkQsTransformf& src = m_skeleton->m_referencePose[track];
            transformOut[i].m_translation.m_quad = src.m_translation.m_quad;
            transformOut[i].m_rotation.m_vec = src.m_rotation.m_vec;
            transformOut[i].m_scale.m_quad = src.m_scale.m_quad;
        }
    }
}
}   // namespace ns_hkaReferencePoseAnimation_sampleIndividualTransformTracks

// @f4 0x1419ae690
namespace ns_hkaReferencePoseAnimation_sampleIndividualFloatTracks {
// Havok: samples the float tracks of a reference-pose animation, which are the skeleton's reference floats.

// src: Havok (class name)
template <class T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    long m_memSizeAndRefCount;  // src: Havok
};

struct hkaBone;              // src: Havok
struct hkQsTransform;        // src: Havok
struct hkaAnnotationTrack;   // src: Havok

// src: Havok (class name)
class hkaSkeleton : public hkReferencedObject {
public:
    const char* m_name;               // src: Havok (hkStringPtr)
    hkArray<int16_t> m_parentIndices; // src: Havok
    hkArray<hkaBone> m_bones;         // src: Havok
    hkArray<hkQsTransform> m_referencePose;  // src: Havok
    hkArray<float> m_referenceFloats; // src: Havok
};

// src: Havok (class name)
class hkaAnimation : public hkReferencedObject {
public:
    int m_type;                     // src: Havok
    float m_duration;               // src: Havok
    int m_numberOfTransformTracks;  // src: Havok
    int m_numberOfFloatTracks;      // src: Havok
    void* m_extractedMotion;        // src: Havok
    hkArray<hkaAnnotationTrack> m_annotationTracks;  // src: Havok
};

// src: Havok (class name)
class hkaReferencePoseAnimation : public hkaAnimation {
public:
    virtual void sampleIndividualFloatTracks(float time, const int16_t* tracks, uint32_t numTracks, float* out) const;

    const hkaSkeleton* m_skeleton;  // src: Havok
};

// src: PC_PDB_2019 0x1419ae690
void hkaReferencePoseAnimation::sampleIndividualFloatTracks(float time, const int16_t* tracks, uint32_t numTracks, float* out) const
{
    for (uint32_t i = 0; i < numTracks; i++) {
        int16_t track = tracks[i];
        if (track >= 0 && track < m_numberOfFloatTracks) {
            out[i] = m_skeleton->m_referenceFloats.m_data[track];
        }
    }
}
}   // namespace ns_hkaReferencePoseAnimation_sampleIndividualFloatTracks

// @f4 0x1419ae7e0
namespace ns_hkaReferencePoseAnimation_getNumDataChunks {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkaReferencePoseAnimation_getNumDataChunks()
{
    return 1;
}
}   // namespace ns_hkaReferencePoseAnimation_getNumDataChunks

// @f4 0x1419ae7f0
namespace ns_hkaReferencePoseAnimation_getDataChunks {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};


void hkaReferencePoseAnimation_getDataChunks(void* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    apArg4->m0 = apArg1;
    apArg4->m8 = 0x40;
}
}   // namespace ns_hkaReferencePoseAnimation_getDataChunks

// @f4 0x1419ae810
namespace ns_hkaReferencePoseAnimation_getMaxSizeOfCombinedDataChunks {
struct Obj_1419ae810
{
    int hkaReferencePoseAnimation_getMaxSizeOfCombinedDataChunks();
};

int Obj_1419ae810::hkaReferencePoseAnimation_getMaxSizeOfCombinedDataChunks()
{
    return 0x40;
}
}   // namespace ns_hkaReferencePoseAnimation_getMaxSizeOfCombinedDataChunks

// @f4 0x1419ae820
namespace ns_hkaReferencePoseAnimation_samplePartialWithDataChunks {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];

struct hkaAnimation
{
    struct DataChunk
    {
        const uint8_t* m_data;
        uint32_t m_size;
    };

    void* m_vtable;
    uint32_t m_memSizeAndFlags;
    int32_t m_referenceCount;
    int32_t m_type;
    float m_duration;
    int32_t m_numberOfTransformTracks;
    int32_t m_numberOfFloatTracks;
};

struct hkMonitorStreamTimerCommand
{
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_time1;
};

struct hkMonitorStream
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hkaReferencePoseAnimation : hkaAnimation
{
    static void samplePartialWithDataChunks(
        int maxNumTransformTracks,
        int maxNumFloatTracks,
        hkQsTransformf const* referenceBones,
        float const* referenceFloats,
        hkaAnimation::DataChunk const* dataChunks,
        int numDataChunks,
        hkQsTransformf* transformTracksOut,
        float* floatTracksOut);
};

static inline void hkMemCpy16(void* dst, const void* src, uint32_t numQuadWords)
{
    const __m128* s = static_cast<const __m128*>(src);
    __m128* d = static_cast<__m128*>(dst);
    if (numQuadWords)
    {
        do
        {
            *d++ = *s++;
        } while (--numQuadWords);
    }
}

static inline void hkMemCpy4(void* dst, const void* src, int numWords)
{
    const uint32_t* s = static_cast<const uint32_t*>(src);
    uint32_t* d = static_cast<uint32_t*>(dst);
    for (int i = 0; i < numWords; ++i)
    {
        *d++ = *s++;
    }
}

// src: PC_PDB_2019 0x1419ae820
void hkaReferencePoseAnimation::samplePartialWithDataChunks(
    int maxNumTransformTracks,
    int maxNumFloatTracks,
    hkQsTransformf const* referenceBones,
    float const* referenceFloats,
    hkaAnimation::DataChunk const* dataChunks,
    int numDataChunks,
    hkQsTransformf* transformTracksOut,
    float* floatTracksOut)
{
    (void)numDataChunks;
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStreamTimerCommand* timer = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        timer->m_commandAndMonitor = "TtSampleRefPoseChunk";
        timer->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(timer + 1);
    }

    const hkaAnimation* anim = reinterpret_cast<const hkaAnimation*>(dataChunks->m_data);
    if (anim->m_numberOfTransformTracks > 0)
    {
        hkMemCpy16(transformTracksOut, referenceBones, static_cast<uint32_t>(static_cast<int64_t>(maxNumTransformTracks) * 3));
    }

    if (anim->m_numberOfFloatTracks > 0)
    {
        if (maxNumFloatTracks > 0)
            hkMemCpy4(floatTracksOut, referenceFloats, maxNumFloatTracks);
    }

    char* end2 = stream->m_end;
    if (end2 < stream->m_capacityMinus16)
    {
        hkMonitorStreamTimerCommand* timer = reinterpret_cast<hkMonitorStreamTimerCommand*>(end2);
        timer->m_commandAndMonitor = string_92;
        timer->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(timer + 1);
    }
}
}   // namespace ns_hkaReferencePoseAnimation_samplePartialWithDataChunks

// @f4 0x1419ae940
namespace ns_hkArrayUtil_destruct_hkaAnnotationTrack_Annotation {
void hkStringPtr_dtor(void* entry);

struct Entry_1419ae940 {
    char unk00[0x10];
};

struct Table_1419ae940 {
    uint64_t unk00;
    Entry_1419ae940 entries[1];
};

void hkArrayUtil_destruct_hkaAnnotationTrack_Annotation(Table_1419ae940* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&table->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkaAnnotationTrack_Annotation

// @f4 0x1419ae980
namespace ns_hkArrayUtil_destruct_hkaAnnotationTrack {
void hkaAnnotationTrack_dtor(void* entry);

struct Entry_1419ae980 {
    char unk00[0x18];
};

struct Table_1419ae980 {
    Entry_1419ae980 entries[1];
};

void hkArrayUtil_destruct_hkaAnnotationTrack(Table_1419ae980* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkaAnnotationTrack_dtor(&table->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkaAnnotationTrack

// @f4 0x1419aea40
namespace ns_hkaAnimation_ctor_void {
// src: PC_PDB_2019 0x1419aea40
class __declspec(novtable) hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() { m_countAndSize = (long)0xFFFF0001; }
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void addReference() const;
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T> class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    void operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* m_pntr;
};

template <class T> class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaAnimatedReferenceFrame : public hkReferencedObject {};
struct hkaAnnotationTrack;

class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType { HK_UNKNOWN_ANIMATION = 0 };
    hkaAnimation();
    virtual ~hkaAnimation();

    AnimationType m_type;                                // +0x10
    float m_duration;                                    // +0x14
    int m_numberOfTransformTracks;                       // +0x18
    int m_numberOfFloatTracks;                           // +0x1c
    hkRefPtr<hkaAnimatedReferenceFrame> m_extractedMotion; // +0x20
    hkArray<hkaAnnotationTrack> m_annotationTracks;      // +0x28
};

hkaAnimation::hkaAnimation() : m_type(HK_UNKNOWN_ANIMATION), m_duration(0.0f)
{
    m_numberOfTransformTracks = 0;
    m_numberOfFloatTracks = 0;
    m_extractedMotion = 0;
}
}   // namespace ns_hkaAnimation_ctor_void

// @f4 0x1419aeae0
namespace ns_hkArray_hkaAnnotationTrack_Annotation_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkaAnnotationTrack {
    struct Annotation {
        float m_time;
        hkStringPtr m_text;
    };
};

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x1419aeae0
template <>
hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator>::~hkArray() {
    hkaAnnotationTrack::Annotation* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].m_text.~hkStringPtr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & static_cast<int>(DONT_DEALLOCATE_FLAG)) == 0) {
        int capacity = m_capacityAndFlags & CAPACITY_MASK;
        hkContainerHeapAllocator::get(this).bufFree(
            m_data, capacity * static_cast<int>(sizeof(hkaAnnotationTrack::Annotation)));
    }
    m_data = nullptr;
    m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
}
}   // namespace ns_hkArray_hkaAnnotationTrack_Annotation_hkContainerHeapAllocator_dtor

// @f4 0x1419aeb70
namespace ns_hkArray_hkaAnnotationTrack_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1419aeb70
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

class hkaAnnotationTrack
{
public:
	~hkaAnnotationTrack();

	char m_pad[24];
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

// src: PC_PDB_2019 0x1419aeb70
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

template hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkaAnnotationTrack_hkContainerHeapAllocator_dtor

// @f4 0x1419aec10
namespace ns_hkRefPtr_hkaAnimatedReferenceFrame_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1419aec10 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1419aec10();
};

hkRefPtr_1419aec10::~hkRefPtr_1419aec10() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkaAnimatedReferenceFrame_dtor

// @f4 0x1419aed50
namespace ns_hkaAnnotationTrack_dtor {
struct Item_1419aed50 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Object_1419aed50 {
    uint64_t unk00;
    Item_1419aed50* data;
    uint32_t size;
    uint32_t capacity;
};

class Allocator_1419aed50 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

static inline Allocator_1419aed50* GlobalAllocator_1419aed50()
{
    return reinterpret_cast<Allocator_1419aed50*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkStringPtr_dtor(void* arg);

void hkaAnnotationTrack_dtor(Object_1419aed50* array)
{
    Item_1419aed50* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        hkStringPtr_dtor(&items[index].unk08);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        GlobalAllocator_1419aed50()->unk20(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;

    hkStringPtr_dtor(array);
}
}   // namespace ns_hkaAnnotationTrack_dtor

// @f4 0x1419aede0
namespace ns_hkaReferencePoseAnimation_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void hkaAnimation_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkaReferencePoseAnimation_dtor(Object* apArg1)
{
    if (apArg1->m38 != 0)
    {
        HkRemoveReference(apArg1->m38);
    }
    apArg1->m38 = 0;
    hkaAnimation_dtor(apArg1);
}
}   // namespace ns_hkaReferencePoseAnimation_dtor

// @f4 0x1419aee40
namespace ns_hkaAnnotationTrack_Annotation_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkaAnnotationTrack_Annotation_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkaAnnotationTrack_Annotation_operator_delete

// @f4 0x1419aee80
namespace ns_hkaAnimation_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaAnimation_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkaAnimation_operator_delete

// @f4 0x1419aeed0
namespace ns_hkaAnnotationTrack_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkaAnnotationTrack_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkaAnnotationTrack_operator_delete

// @f4 0x1419aef10
namespace ns_hkaReferencePoseAnimation_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaReferencePoseAnimation_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkaReferencePoseAnimation_operator_delete

// @f4 0x1419aef70
namespace ns_hkRefPtr_hkaAnimatedReferenceFrame_operator_assign_hkaAnimatedReferenceFrame {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1419aef70 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1419aef70
template <>
void hkRefPtr<Obj_1419aef70>::operator=(Obj_1419aef70* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkaAnimatedReferenceFrame_operator_assign_hkaAnimatedReferenceFrame
