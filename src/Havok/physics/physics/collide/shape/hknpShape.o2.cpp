// Functions of Havok/physics/physics/collide/shape/hknpShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x1414d8550
namespace ns_hknpShape_ctor {
struct DispatchObject { const void* dispatch; };
extern const char hknpShape_vftable[];

DispatchObject* hknpShape_ctor(DispatchObject* self)
{
    self->dispatch = hknpShape_vftable;
    return self;
}
}   // namespace ns_hknpShape_ctor

// @f4 0x1414d8570
namespace ns_hknpShape_dtor {
// The TLS slot that holds the thread-local memory manager, and the Win32 accessor.
extern "C" {
    extern unsigned long hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

// src: Havok allocator vtable - deallocate is the third virtual method.
struct hkAllocator {
    virtual void reserve0() = 0;
    virtual void reserve1() = 0;
    virtual void deallocate(void* block, unsigned long size) = 0;
};

// src: Havok thread memory - the allocator lives at offset 0x58.
struct hkThreadMemory {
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
    void* unk50;
    hkAllocator* allocator;
};

// The owned object released by this destructor.
void hkRefCountedProperties_dtor(void* obj);

// src: RTTI vftable names ??_7hkBaseObject@@6B@ and ??_7hknpShape@@6B@.
class hkBaseObject {
public:
    __declspec(nothrow) ~hkBaseObject() {}
    virtual void baseVirtual() = 0;
};

class hknpShape : public hkBaseObject {
public:
    __declspec(nothrow) ~hknpShape();
    virtual void shapeVirtual() = 0;

    uint16_t unk08;
    uint16_t flag;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    void* ptr;
};

hknpShape::~hknpShape() {
    void* p = ptr;
    if (p && flag) {
        hkRefCountedProperties_dtor(p);
        hkThreadMemory* tm = static_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tm->allocator->deallocate(p, 0x10);
    }
    ptr = nullptr;
}
}   // namespace ns_hknpShape_dtor

// @f4 0x1414d85f0
namespace ns_hknpShape_getType {
// src: PC_PDB_2019 0x1414d85f0

extern "C" void __debugbreak(void);

struct hknpShapeType {
    enum Enum {
        HKNP_SHAPE_TYPE_NONE = 0,
        HKNP_SHAPE_TYPE_INVALID = 0x15
    };
};

class hkOstream {
public:
    virtual ~hkOstream() throw();
    hkOstream& operator<<(char const* str) throw();
    char pad[0x18];
};

class hkErrStream : public hkOstream {
public:
    hkErrStream(void* buf, int bufSize) throw();
    virtual ~hkErrStream() throw();
};

class hkError {
public:
    static int messageError(int id, char const* desc, char const* file, int line) throw();
};

class hknpShape {
public:
    virtual hknpShapeType::Enum getType() const throw();
};

hknpShapeType::Enum hknpShape::getType() const throw() {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Not implemented";
    if (hkError::messageError(0x4cc169fa, assertBuf, "Collide\\Shape\\hknpShape.cpp", 32)) {
        __debugbreak();
    }
    return (hknpShapeType::Enum)0x15;
}
}   // namespace ns_hknpShape_getType

// @f4 0x1414d8660
namespace ns_hknpShape_calcSize {
struct hkErrStream
{
    uint8_t data[0x20];
};

struct hkOstream
{
    uint8_t data[8];
};

struct hkError
{
};

struct hkReferencedObject_4d8660
{
    uint8_t data[16];
};

class hknpShape
{
public:
    virtual int calcSize() const;

private:
    hkReferencedObject_4d8660 base;
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
};

extern const char string_1384[];
extern const char string_1385[];

void hkErrStream_ctor(hkErrStream* stream, void* buffer, int size);
hkOstream& hkOstream_operator_shl_hkOStream_2(hkErrStream* stream, const char* text);
int hkError_messageError(int id, const char* message, const char* file, int line);
void hkErrStream_dtor(hkErrStream* stream);

// src: PC_PDB_2019 0x1414d8660
int hknpShape::calcSize() const
{
    hkErrStream assertBuf;
    char ostr[0x200];

    hkErrStream_ctor(&assertBuf, ostr, 0x200);
    hkOstream_operator_shl_hkOStream_2(&assertBuf, string_1384);

    if (hkError_messageError(0x2667021d, ostr, string_1385, 0x2b))
        __debugbreak();

    hkErrStream_dtor(&assertBuf);
    return 0;
}
}   // namespace ns_hknpShape_calcSize

// @f4 0x1414d86d0
namespace ns_hknpShape_calcAabb {
struct StringBuffer;

struct MessageBuilder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_hkOStream_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t,void*,const char*,int);
void hkErrStream_dtor(StringBuffer*);

void hknpShape_calcAabb()
{
    MessageBuilder builder;
    char buffer[0x200];

    hkErrStream_ctor((StringBuffer*)&builder, (void*)buffer, 0x200);
    hkOstream_operator_shl_hkOStream_2((StringBuffer*)&builder, "Not implemented");
    if (hkError_messageError(0x7fe8e736, (void*)buffer, "Collide\\Shape\\hknpShape.cpp", 0x26))
        __debugbreak();
    hkErrStream_dtor((StringBuffer*)&builder);
}
}   // namespace ns_hknpShape_calcAabb

// @f4 0x1414d8740
namespace ns_hknpShape_getMutationSignals {
class hknpShapeSignals;

class hknpShape
{
public:
    virtual hknpShapeSignals* getMutationSignals();
};

// src: PC_PDB_2019 0x1414d8740
hknpShapeSignals* hknpShape::getMutationSignals()
{
    return NULL;
}
}   // namespace ns_hknpShape_getMutationSignals

// @f4 0x1414d8750
namespace ns_hknpShape_getNumberOfSupportVertices {
struct StringBuffer;

extern const char string_1384[];
extern const char string_1385[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_hkOStream_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t id, void* out, const char* file, int line);
void hkErrStream_dtor(StringBuffer*);

int hknpShape_getNumberOfSupportVertices()
{
    uint8_t buffer[0x20];
    uint8_t message[0x200];

    hkErrStream_ctor((StringBuffer*)buffer, message, 0x200);
    hkOstream_operator_shl_hkOStream_2((StringBuffer*)buffer, string_1384);
    if (hkError_messageError(0x2c82390a, message, string_1385, 0x31) != 0)
        __debugbreak();
    hkErrStream_dtor((StringBuffer*)buffer);
    return 0;
}
}   // namespace ns_hknpShape_getNumberOfSupportVertices

// @f4 0x1414d87c0
namespace ns_hknpShape_getSupportVertices {
struct StringBuffer;

struct MessageBuffer
{
    uint8_t data[0x20];
};

extern const char string_1384[];
extern const char string_1385[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_hkOStream_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t id, void* storage, const char* file, int line);
void hkErrStream_dtor(StringBuffer*);

int hknpShape_getSupportVertices()
{
    MessageBuffer buffer;
    uint8_t storage[0x200];

    hkErrStream_ctor((StringBuffer*)&buffer, storage, 0x200);
    hkOstream_operator_shl_hkOStream_2((StringBuffer*)&buffer, string_1384);

    if (hkError_messageError(0x6c22654c, storage, string_1385, 0x37))
        __debugbreak();

    hkErrStream_dtor((StringBuffer*)&buffer);
    return 0;
}
}   // namespace ns_hknpShape_getSupportVertices

// @f4 0x1414d8830
namespace ns_hknpShape_getSupportingVertex {
struct StringBuffer;

extern const char string_1384[];
extern const char string_1385[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_hkOStream_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t id, void* message, const char* file, int line);
void hkErrStream_dtor(StringBuffer*);

void hknpShape_getSupportingVertex()
{
    uint8_t message[0x20];
    uint8_t buffer[0x200];

    hkErrStream_ctor((StringBuffer*)message, buffer, 0x200);
    hkOstream_operator_shl_hkOStream_2((StringBuffer*)message, string_1384);

    if (hkError_messageError(0x28d78a7d, buffer, string_1385, 0x3d))
        __debugbreak();

    hkErrStream_dtor((StringBuffer*)message);
}
}   // namespace ns_hknpShape_getSupportingVertex

// @f4 0x1414d8910
namespace ns_hknpShape_getNumberOfFaces {
struct StringBuffer;

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Object2
{
    uint8_t data[0x200];
};

extern const char string_1384[];
extern const char string_1385[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_hkOStream_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t,void*,const char*,int);
void hkErrStream_dtor(StringBuffer*);

int hknpShape_getNumberOfFaces()
{
    Object str;
    Object2 buffer;

    hkErrStream_ctor((StringBuffer*)&str, (void*)&buffer, 0x200);
    hkOstream_operator_shl_hkOStream_2((StringBuffer*)&str, string_1384);

    if (hkError_messageError(0x7205d788, (void*)&buffer, string_1385, 0x47))
        __debugbreak();

    hkErrStream_dtor((StringBuffer*)&str);
    return 0;
}
}   // namespace ns_hknpShape_getNumberOfFaces

// @f4 0x1414d8980
namespace ns_hknpShape_getFaceInfo {
struct StringBuffer {
    uint8_t data[0x20];
};

extern const char string_1384[];
extern const char string_1385[];

void hkErrStream_ctor(StringBuffer* buffer, void* dest, uint32_t size);
void hkOstream_operator_shl_hkOStream_2(StringBuffer* buffer, const char* text);
int hkError_messageError(uint32_t id, void* dest, const char* file, int line);
void hkErrStream_dtor(StringBuffer* buffer);

void hknpShape_getFaceInfo()
{
    StringBuffer buffer;
    uint8_t dest[0x200];

    hkErrStream_ctor(&buffer, dest, 0x200);
    hkOstream_operator_shl_hkOStream_2(&buffer, string_1384);

    if (hkError_messageError(0x7d77da16, dest, string_1385, 0x53))
        __debugbreak();

    hkErrStream_dtor(&buffer);
}
}   // namespace ns_hknpShape_getFaceInfo

// @f4 0x1414d89f0
namespace ns_hknpShape_getFaceVertices {
struct StringBuffer;

struct MessageBuffer
{
    uint8_t data[0x20];
};

extern const char string_1384[];
extern const char string_1385[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_hkOStream_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t id, void* scratch, const char* file, int line);
void hkErrStream_dtor(StringBuffer*);

int hknpShape_getFaceVertices()
{
    MessageBuffer buffer;
    uint8_t scratch[0x200];

    hkErrStream_ctor((StringBuffer*)&buffer, scratch, 0x200);
    hkOstream_operator_shl_hkOStream_2((StringBuffer*)&buffer, string_1384);

    if (hkError_messageError(0x480c7f47, scratch, string_1385, 0x4d))
        __debugbreak();

    hkErrStream_dtor((StringBuffer*)&buffer);
    return 0;
}
}   // namespace ns_hknpShape_getFaceVertices

// @f4 0x1414d8ad0
namespace ns_hknpShape_calcMinAngleBetweenFaces {
struct StringBuffer;

extern const char string_1384[];
extern const char string_1385[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_hkOStream_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t id, void* buffer, const char* file, int line);
void hkErrStream_dtor(StringBuffer*);

float hknpShape_calcMinAngleBetweenFaces()
{
    char message[0x20];
    char buffer[0x200];

    hkErrStream_ctor((StringBuffer*)message, buffer, 0x200);
    hkOstream_operator_shl_hkOStream_2((StringBuffer*)message, string_1384);

    if (hkError_messageError(0x5d043200, buffer, string_1385, 0x60) != 0)
        __debugbreak();

    hkErrStream_dtor((StringBuffer*)message);

    return 0.0f;
}
}   // namespace ns_hknpShape_calcMinAngleBetweenFaces

// @f4 0x1414d8b40
namespace ns_hknpShape_getSignedDistances {
struct StringBuffer;
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_hkOStream_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t,void*,const char*,int);
void hkErrStream_dtor(StringBuffer*);

struct Frame
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    char buffer[0x200];
};

void hknpShape_getSignedDistances()
{
    Frame frame;

    hkErrStream_ctor((StringBuffer*)&frame, (void*)frame.buffer, 0x200);
    hkOstream_operator_shl_hkOStream_2((StringBuffer*)&frame, "Not implemented");
    if (hkError_messageError(0x168b0b4f, (void*)frame.buffer, "Collide\\Shape\\hknpShape.cpp", 0x66))
        __debugbreak();
    hkErrStream_dtor((StringBuffer*)&frame);
}
}   // namespace ns_hknpShape_getSignedDistances

// @f4 0x1414da9b0
namespace ns_hknpShapeKeyIterator_256_next {
struct hknpShape;
struct hknpShapeKeyIterator_256;

struct hknpShapeVtbl {
    void* pad00[20];
    int (__stdcall *GetShapeKeys)(const hknpShape* shape, unsigned int* keys, unsigned int capacity, unsigned int firstKey, const void* config);
};

struct hknpShape {
    const hknpShapeVtbl* vtbl;
};

struct hknpShapeKeyIterator_256 {
    const hknpShape* m_shape;
    unsigned char m_config[24];
    unsigned int m_keys[256];
    int m_numKeys;
    int m_index;
    void next();
};

// src: PC_PDB_2019 0x1414da9b0
void hknpShapeKeyIterator_256::next()
{
    ++m_index;
    if (m_numKeys == 256 && m_index >= 256) {
        unsigned int firstKey = m_keys[255];
        m_keys[0] = 0xffffffffu;
        int numKeys = m_shape->vtbl->GetShapeKeys(m_shape, m_keys, 256, firstKey, &m_config);
        m_index = 0;
        m_numKeys = numKeys;
    }
}
}   // namespace ns_hknpShapeKeyIterator_256_next

// @f4 0x1414daa40
namespace ns_hkVector4UtilImpl_float_transformPoints {
// src: PC_PDB_2019 0x1414daa40

typedef __m128 hkQuadFloat32;

class hkVector4f;
typedef const hkVector4f& hkVector4fParameter;

class hkMatrix3f;
class hkRotationf;
class hkTransformf;

class hkVector4f {
public:
    hkQuadFloat32 m_quad;

    inline void setAdd(hkVector4fParameter v0, hkVector4fParameter v1) {
        m_quad = _mm_add_ps(v0.m_quad, v1.m_quad);
    }

    inline void _setRotatedDir(const hkMatrix3f& r, hkVector4fParameter b);
    inline void _setTransformedPos(const hkTransformf& t, hkVector4fParameter b);
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    template <int N>
    inline const hkVector4f& getColumn() const {
        return (&m_col0)[N];
    }
};

class hkRotationf : public hkMatrix3f {
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;

    inline const hkRotationf& getRotation() const { return m_rotation; }
    inline const hkVector4f& getTranslation() const { return m_translation; }
};

inline void hkVector4f::_setRotatedDir(const hkMatrix3f& r, hkVector4fParameter b)
{
    const hkQuadFloat32 c0 = r.getColumn<0>().m_quad;
    const hkQuadFloat32 c1 = r.getColumn<1>().m_quad;
    const hkQuadFloat32 c2 = r.getColumn<2>().m_quad;

    const hkQuadFloat32 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    const hkQuadFloat32 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    const hkQuadFloat32 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));

    const hkQuadFloat32 r0 = _mm_mul_ps(c0, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2, b2);

    m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

inline void hkVector4f::_setTransformedPos(const hkTransformf& t, hkVector4fParameter b)
{
    hkVector4f tb;
    tb._setRotatedDir(t.getRotation(), b);
    setAdd(tb, t.getTranslation());
}

template <typename FT>
class hkVector4UtilImpl {
public:
    static void transformPoints(const hkTransformf& t, const hkVector4f* vectorsIn, int numVectors, hkVector4f* vectorsOut);
};

void hkVector4UtilImpl<float>::transformPoints(const hkTransformf& t, const hkVector4f* vectorsIn, int numVectors, hkVector4f* vectorsOut)
{
    hkTransformf unaliased = t;
    int i = numVectors - 1;
    do {
        vectorsOut[i]._setTransformedPos(unaliased, vectorsIn[i]);
    } while (--i >= 0);
}
}   // namespace ns_hkVector4UtilImpl_float_transformPoints
