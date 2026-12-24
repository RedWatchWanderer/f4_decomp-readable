// Functions of Havok/animation/animation/animation/hkaAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x141a61300
namespace ns_hkaAnimation_getNumDataChunks {
struct Obj
{
    int hkaAnimation_getNumDataChunks();
};

int Obj::hkaAnimation_getNumDataChunks()
{
    return 0;
}
}   // namespace ns_hkaAnimation_getNumDataChunks

// @f4 0x141a61310
namespace ns_hkaAnimation_getDataChunks {
extern char string_1867;
extern const char string_1868[];

void hkErrStream_ctor(void* out, void* buffer, int size);
void hkOstream_operator_shl_hkOStream_2(void* str, const char* format);
int hkError_messageError(uint32_t id, void* buffer, const char* file, int line);
void hkErrStream_dtor(void* str);

void hkaAnimation_getDataChunks()
{
    char buffer[0x200];
    char message[0x20];

    hkErrStream_ctor(message, buffer, 0x200);
    hkOstream_operator_shl_hkOStream_2(message, &string_1867);

    if (hkError_messageError(0x54e32124, buffer, string_1868, 0x90))
        __debugbreak();

    hkErrStream_dtor(message);
}
}   // namespace ns_hkaAnimation_getDataChunks

// @f4 0x141a61380
namespace ns_hkaAnimation_getMaxSizeOfCombinedDataChunks {
// hkaAnimation_getMaxSizeOfCombinedDataChunks: reports the maximum temporary buffer needed for decompression.
int hkaAnimation_getMaxSizeOfCombinedDataChunks()
{
    return 0;
}
}   // namespace ns_hkaAnimation_getMaxSizeOfCombinedDataChunks

// @f4 0x141a61390
namespace ns_hkaAnimation_getMaxDecompressionTempBytes {
struct Obj
{
    int hkaAnimation_getMaxDecompressionTempBytes();
};

int Obj::hkaAnimation_getMaxDecompressionTempBytes()
{
    return 0;
}
}   // namespace ns_hkaAnimation_getMaxDecompressionTempBytes

// @f4 0x141a61460
namespace ns_hkaAnimation_getAnnotations {
class hkaAnimatedReferenceFrame;

class hkaAnnotationTrack
{
public:
    struct Annotation
    {
        hkReal m_time;
        hkStringPtr m_text;
    };

    hkStringPtr m_trackName;
    hkArray<Annotation, hkContainerHeapAllocator> m_annotations;
};

class hkaAnimation : public hkReferencedObject
{
public:
    struct TrackAnnotation
    {
        hkUint16 m_trackID;
        hkaAnnotationTrack::Annotation m_annotation;
    };

    enum AnimationType : int;

    virtual hkUint32 getAnnotations(hkReal startTimeR, hkReal deltaTime, TrackAnnotation* annotations, hkUint32 maxNumAnnotations) const;

    hkEnum<AnimationType, int> m_type;
    hkReal m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

// src: PC_PDB_2019 0x141a61460
hkUint32 hkaAnimation::getAnnotations(hkReal startTimeR, hkReal deltaTime, TrackAnnotation* annotations, hkUint32 maxNumAnnotations) const
{
    if (maxNumAnnotations == 0)
    {
        return 0;
    }

    hkSimdFloat32 startTime;
    startTime.setFromFloat(startTimeR);
    hkSimdFloat32 delta;
    delta.setFromFloat(deltaTime);
    hkSimdFloat32 endTime;
    endTime.setAdd(startTime, delta);
    hkSimdFloat32 duration;
    duration.setFromFloat(m_duration);

    hkSimdFloat32 wrappedEnd;
    wrappedEnd.setSelect(duration.less(endTime), endTime - duration, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());

    hkUint32 numAnnotations = 0;
    // Q14: local reference to m_annotationTracks preserves the original r14/r15 register assignment
    const hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>& tracks = m_annotationTracks;
    const int numTracks = tracks.getSize();
    for (hkUint16 t = 0; t < numTracks; ++t)
    {
        const hkaAnnotationTrack& track = tracks[t];
        const int numTrackAnnotations = track.m_annotations.getSize();
        for (int a = 0; a < numTrackAnnotations; ++a)
        {
            hkSimdFloat32 annotationTime;
            annotationTime.setFromFloat(track.m_annotations[a].m_time);
            hkVector4fComparison inRange;
            inRange.setAnd(annotationTime.less(endTime), annotationTime.greaterEqual(startTime));
            inRange.setOr(inRange, annotationTime.less(wrappedEnd));
            if (inRange.anyIsSet())
            {
                TrackAnnotation& out = annotations[numAnnotations];
                out.m_trackID = t;
                out.m_annotation = track.m_annotations[a];
                // Q14: post-increment in comparison matches original ebp/esi allocation for numAnnotations and a
                if (numAnnotations++ + 1 == maxNumAnnotations)
                {
                    return numAnnotations;
                }
            }
        }
    }
    return numAnnotations;
}
}   // namespace ns_hkaAnimation_getAnnotations

// @f4 0x141a61650
namespace ns_hkaAnimation_requiresSkeleton {
bool hkaAnimation_requiresSkeleton()
{
    return false;
}
}   // namespace ns_hkaAnimation_requiresSkeleton

// @f4 0x141a61660
namespace ns_hkaAnimation_getSkeleton {
struct Obj
{
    void* hkaAnimation_getSkeleton();
};

void* Obj::hkaAnimation_getSkeleton()
{
    return 0;
}
}   // namespace ns_hkaAnimation_getSkeleton

// @f4 0x141a61670
namespace ns_hkaAnimation_setSkeleton {
struct Obj
{
    void hkaAnimation_setSkeleton();
};

void Obj::hkaAnimation_setSkeleton()
{
}
}   // namespace ns_hkaAnimation_setSkeleton

// @f4 0x141a618c0
namespace ns_hkArrayUtil_constructWithArray_hkaAnnotationTrack {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void hkaAnnotationTrack_ctor_hkaAnnotationTrack(unsigned __int64, unsigned __int64);

// hkArrayUtil::constructWithArray<hkaAnnotationTrack> in the 2019 PC symbols; placeholder name kept (template: hkArrayUtil::constructWithArray<hkaAnnotationTrack>)
void hkArrayUtil_constructWithArray_hkaAnnotationTrack(unsigned __int64 apArg1, int apArg2, unsigned __int64 apArg3)
{
    if (apArg2 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg2;
        do
        {
            if (cur != 0)
            {
                hkaAnnotationTrack_ctor_hkaAnnotationTrack(cur, (apArg3 - apArg1) + cur);
            }
            cur = cur + 0x18;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkaAnnotationTrack

// @f4 0x141a61920
namespace ns_hkaAnnotationTrack_Annotation_ctor_hkaAnnotationTrack_Annotation {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_hkStringPtr(void*, void*);

void* hkaAnnotationTrack_Annotation_ctor_hkaAnnotationTrack_Annotation(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    hkStringPtr_ctor_hkStringPtr(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace ns_hkaAnnotationTrack_Annotation_ctor_hkaAnnotationTrack_Annotation

// @f4 0x141a61bc0
namespace ns_hkRefPtr_hkaAnimatedReferenceFrame_operator_assign_hkRefPtr_hkaAnimatedReferenceFrame {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141a61bc0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkaAnimatedReferenceFrame_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkaAnimatedReferenceFrame_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkaAnimatedReferenceFrame_operator_assign_hkRefPtr_hkaAnimatedReferenceFrame

// @f4 0x141a61c60
namespace ns_hkaAnnotationTrack_Annotation_operator_assign {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void hkStringPtr_operator_assign_hkStringPtr(void*, void*);

void* hkaAnnotationTrack_Annotation_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    hkStringPtr_operator_assign_hkStringPtr(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace ns_hkaAnnotationTrack_Annotation_operator_assign

// @f4 0x141a61dc0
namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a61dc0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_reserve

// @f4 0x141a61e10
namespace ns_hkArrayBase_hkaAnnotationTrack_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkaAnnotationTrack_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_reserve

// @f4 0x141a61e60
namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_copy {
class hkStringPtr {
public:
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;  // 00
};

struct Annotation_141a61e60 {
    float m_time;          // 00
    hkStringPtr m_text;    // 08
};

// src: PC_PDB_2019 0x141a61e60 (hkArrayBase<hkaAnnotationTrack::Annotation>::copy)
// Assigns n annotations from src to dst.
void hkArrayBase_hkaAnnotationTrack_Annotation_copy(Annotation_141a61e60* dst, const Annotation_141a61e60* src, int n)
{
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_copy
