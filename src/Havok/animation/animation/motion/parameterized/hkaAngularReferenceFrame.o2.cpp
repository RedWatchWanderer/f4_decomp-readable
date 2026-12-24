// Functions of Havok/animation/animation/motion/parameterized/hkaAngularReferenceFrame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9e030
namespace ns_hkaAngularReferenceFrame_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkaParameterizedReferenceFrame_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkaAngularReferenceFrame_dtor(Object* apArg1)
{
    apArg1->m0 = hkaParameterizedReferenceFrame_vftable;
    int value = (&apArg1->m54)[0];
    apArg1->m50 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m48, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m48 = 0;
    apArg1->m54 = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkaAngularReferenceFrame_dtor

// @f4 0x141f9e110
namespace ns_hkaDefaultAnimatedReferenceFrame_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkaDefaultAnimatedReferenceFrame_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkaDefaultAnimatedReferenceFrame_operator_new

// @f4 0x141f9e140
namespace ns_hkaAngularReferenceFrame_operator_delete {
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

void hkaAngularReferenceFrame_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkaAngularReferenceFrame_operator_delete

// @f4 0x141f9e190
namespace ns_hkaParameterizedReferenceFrame_operator_delete {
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

void hkaParameterizedReferenceFrame_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkaParameterizedReferenceFrame_operator_delete

// @f4 0x141f9e200
namespace ns_hkaDefaultAnimatedReferenceFrame_operator_assign {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ReferenceFrameSampleAllocator {
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkaAnimatedReferenceFrame : public hkReferencedObject {
public:
    enum hkaReferenceFrameTypeEnum {
        REFERENCE_FRAME_DEFAULT = 1,
        REFERENCE_FRAME_PARAMETRIC = 2,
    };

    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const = 0;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const = 0;
    virtual float getDuration() const = 0;

protected:
    hkEnum<hkaReferenceFrameTypeEnum, hkUint8> m_frameType;
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
public:
    hkaDefaultAnimatedReferenceFrame& operator=(const hkaDefaultAnimatedReferenceFrame& other);
    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const;
    virtual float getDuration() const;

protected:
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f, ReferenceFrameSampleAllocator> m_referenceFrameSamples;
};

// src: PC_PDB_2019 0x141f9e200
hkaDefaultAnimatedReferenceFrame& hkaDefaultAnimatedReferenceFrame::operator=(
    const hkaDefaultAnimatedReferenceFrame& other)
{
    m_frameType = other.m_frameType;
    m_up = other.m_up;
    m_forward = other.m_forward;
    m_duration = other.m_duration;

    m_referenceFrameSamples = other.m_referenceFrameSamples;
    return *this;
}
}   // namespace ns_hkaDefaultAnimatedReferenceFrame_operator_assign

// @f4 0x141f9e380
namespace ns_hkaParameterizedReferenceFrame_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);       // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

struct hkVec16 { char data[16]; };

struct hkArrayVec16
{
    hkArrayVec16() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~hkArrayVec16() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(hkVec16));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    hkVec16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() throw() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    virtual ~hkaAnimatedReferenceFrame() throw() {}
    char pad[0x48 - 0x10];
};

class __declspec(novtable) hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    virtual ~hkaDefaultAnimatedReferenceFrame() throw() {}
    hkArrayVec16 m_referenceFrameSamples;   // 0x48
    char pad2[0x60 - 0x58];
};

class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
public:
    virtual ~hkaParameterizedReferenceFrame() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hkaParameterizedReferenceFrame_scalar_deleting_dtor(uint32_t flags);
};

void* hkaParameterizedReferenceFrame::hkaParameterizedReferenceFrame_scalar_deleting_dtor(uint32_t flags)
{
    this->hkaParameterizedReferenceFrame::~hkaParameterizedReferenceFrame();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkaParameterizedReferenceFrame_scalar_deleting_dtor
