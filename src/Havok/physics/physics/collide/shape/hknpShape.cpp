// Functions of Havok/physics/physics/collide/shape/hknpShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <windows.h>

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

extern const char str_Not_implemented[];
extern const char str_Collide_Shape_hknpShape_cpp[];

void hkErrStream_ctor(hkErrStream* stream, void* buffer, int size);
hkOstream& hkOstream_operator_shl_char_2(hkErrStream* stream, const char* text);
int hkError_messageError(int id, const char* message, const char* file, int line);
void hkErrStream_dtor(hkErrStream* stream);

// src: PC_PDB_2019 0x1414d8660
int hknpShape::calcSize() const
{
    hkErrStream assertBuf;
    char ostr[0x200];

    hkErrStream_ctor(&assertBuf, ostr, 0x200);
    hkOstream_operator_shl_char_2(&assertBuf, str_Not_implemented);

    if (hkError_messageError(0x2667021d, ostr, str_Collide_Shape_hknpShape_cpp, 0x2b))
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
void hkOstream_operator_shl_char_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t,void*,const char*,int);
void hkErrStream_dtor(StringBuffer*);

void hknpShape_calcAabb()
{
    MessageBuilder builder;
    char buffer[0x200];

    hkErrStream_ctor((StringBuffer*)&builder, (void*)buffer, 0x200);
    hkOstream_operator_shl_char_2((StringBuffer*)&builder, "Not implemented");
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

extern const char str_Not_implemented[];
extern const char str_Collide_Shape_hknpShape_cpp[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_char_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t id, void* out, const char* file, int line);
void hkErrStream_dtor(StringBuffer*);

int hknpShape_getNumberOfSupportVertices()
{
    uint8_t buffer[0x20];
    uint8_t message[0x200];

    hkErrStream_ctor((StringBuffer*)buffer, message, 0x200);
    hkOstream_operator_shl_char_2((StringBuffer*)buffer, str_Not_implemented);
    if (hkError_messageError(0x2c82390a, message, str_Collide_Shape_hknpShape_cpp, 0x31) != 0)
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

extern const char str_Not_implemented[];
extern const char str_Collide_Shape_hknpShape_cpp[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_char_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t id, void* storage, const char* file, int line);
void hkErrStream_dtor(StringBuffer*);

int hknpShape_getSupportVertices()
{
    MessageBuffer buffer;
    uint8_t storage[0x200];

    hkErrStream_ctor((StringBuffer*)&buffer, storage, 0x200);
    hkOstream_operator_shl_char_2((StringBuffer*)&buffer, str_Not_implemented);

    if (hkError_messageError(0x6c22654c, storage, str_Collide_Shape_hknpShape_cpp, 0x37))
        __debugbreak();

    hkErrStream_dtor((StringBuffer*)&buffer);
    return 0;
}
}   // namespace ns_hknpShape_getSupportVertices

// @f4 0x1414d8830
namespace ns_hknpShape_getSupportingVertex {
struct StringBuffer;

extern const char str_Not_implemented[];
extern const char str_Collide_Shape_hknpShape_cpp[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_char_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t id, void* message, const char* file, int line);
void hkErrStream_dtor(StringBuffer*);

void hknpShape_getSupportingVertex()
{
    uint8_t message[0x20];
    uint8_t buffer[0x200];

    hkErrStream_ctor((StringBuffer*)message, buffer, 0x200);
    hkOstream_operator_shl_char_2((StringBuffer*)message, str_Not_implemented);

    if (hkError_messageError(0x28d78a7d, buffer, str_Collide_Shape_hknpShape_cpp, 0x3d))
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

extern const char str_Not_implemented[];
extern const char str_Collide_Shape_hknpShape_cpp[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_char_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t,void*,const char*,int);
void hkErrStream_dtor(StringBuffer*);

int hknpShape_getNumberOfFaces()
{
    Object str;
    Object2 buffer;

    hkErrStream_ctor((StringBuffer*)&str, (void*)&buffer, 0x200);
    hkOstream_operator_shl_char_2((StringBuffer*)&str, str_Not_implemented);

    if (hkError_messageError(0x7205d788, (void*)&buffer, str_Collide_Shape_hknpShape_cpp, 0x47))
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

extern const char str_Not_implemented[];
extern const char str_Collide_Shape_hknpShape_cpp[];

void hkErrStream_ctor(StringBuffer* buffer, void* dest, uint32_t size);
void hkOstream_operator_shl_char_2(StringBuffer* buffer, const char* text);
int hkError_messageError(uint32_t id, void* dest, const char* file, int line);
void hkErrStream_dtor(StringBuffer* buffer);

void hknpShape_getFaceInfo()
{
    StringBuffer buffer;
    uint8_t dest[0x200];

    hkErrStream_ctor(&buffer, dest, 0x200);
    hkOstream_operator_shl_char_2(&buffer, str_Not_implemented);

    if (hkError_messageError(0x7d77da16, dest, str_Collide_Shape_hknpShape_cpp, 0x53))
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

extern const char str_Not_implemented[];
extern const char str_Collide_Shape_hknpShape_cpp[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_char_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t id, void* scratch, const char* file, int line);
void hkErrStream_dtor(StringBuffer*);

int hknpShape_getFaceVertices()
{
    MessageBuffer buffer;
    uint8_t scratch[0x200];

    hkErrStream_ctor((StringBuffer*)&buffer, scratch, 0x200);
    hkOstream_operator_shl_char_2((StringBuffer*)&buffer, str_Not_implemented);

    if (hkError_messageError(0x480c7f47, scratch, str_Collide_Shape_hknpShape_cpp, 0x4d))
        __debugbreak();

    hkErrStream_dtor((StringBuffer*)&buffer);
    return 0;
}
}   // namespace ns_hknpShape_getFaceVertices

// @f4 0x1414d8ad0
namespace ns_hknpShape_calcMinAngleBetweenFaces {
struct StringBuffer;

extern const char str_Not_implemented[];
extern const char str_Collide_Shape_hknpShape_cpp[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_char_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t id, void* buffer, const char* file, int line);
void hkErrStream_dtor(StringBuffer*);

float hknpShape_calcMinAngleBetweenFaces()
{
    char message[0x20];
    char buffer[0x200];

    hkErrStream_ctor((StringBuffer*)message, buffer, 0x200);
    hkOstream_operator_shl_char_2((StringBuffer*)message, str_Not_implemented);

    if (hkError_messageError(0x5d043200, buffer, str_Collide_Shape_hknpShape_cpp, 0x60) != 0)
        __debugbreak();

    hkErrStream_dtor((StringBuffer*)message);

    return 0.0f;
}
}   // namespace ns_hknpShape_calcMinAngleBetweenFaces

// @f4 0x1414d8b40
namespace ns_hknpShape_getSignedDistances {
struct StringBuffer;
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_char_2(StringBuffer*,const char*);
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
    hkOstream_operator_shl_char_2((StringBuffer*)&frame, "Not implemented");
    if (hkError_messageError(0x168b0b4f, (void*)frame.buffer, "Collide\\Shape\\hknpShape.cpp", 0x66))
        __debugbreak();
    hkErrStream_dtor((StringBuffer*)&frame);
}
}   // namespace ns_hknpShape_getSignedDistances

// @f4 0x1414d9380
namespace ns_hknpShape_createShapeKeyMask {
extern const char str_Not_implemented[];
extern const char str_Collide_Shape_hknpShape_cpp[];

struct hkErrStream
{
    char data[0x20];
};

struct hknpShapeKeyMask
{
    char data[8];
};

struct hknpShape
{
    char data[48];
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
};

void hkErrStream_ctor(hkErrStream* stream, void* buffer, int size);
hkErrStream* hkOstream_operator_shl_char_2(hkErrStream* stream, const char* text);
int hkError_messageError(int id, const char* message, const char* file, int line);
void hkErrStream_dtor(hkErrStream* stream);

// src: PC_PDB_2019 0x1414d9380
hknpShapeKeyMask* hknpShape::createShapeKeyMask() const
{
    hkErrStream assertBuf;
    char ostr[0x200];

    hkErrStream_ctor(&assertBuf, ostr, 0x200);
    hkOstream_operator_shl_char_2(&assertBuf, str_Not_implemented);

    if (hkError_messageError(0xc26a7711, ostr, str_Collide_Shape_hknpShape_cpp, 0xcb))
        __debugbreak();

    hkErrStream_dtor(&assertBuf);
    return nullptr;
}
}   // namespace ns_hknpShape_createShapeKeyMask

// @f4 0x1414d94d0
namespace ns_hknpShape_castRayImpl {
struct StringBuffer;

struct LocalStringBuffer {
    uint8_t data[0x20];
};

extern const char str_Not_implemented[];
extern const char str_Collide_Shape_hknpShape_cpp[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_char_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t id, void* message, const char* file, int line);
void hkErrStream_dtor(StringBuffer*);

void hknpShape_castRayImpl()
{
    LocalStringBuffer message;
    uint8_t buffer[0x200];

    hkErrStream_ctor((StringBuffer*)&message, buffer, 0x200);
    hkOstream_operator_shl_char_2((StringBuffer*)&message, str_Not_implemented);

    if (hkError_messageError(0x7ba2ada7, buffer, str_Collide_Shape_hknpShape_cpp, 0x9e))
        __debugbreak();

    hkErrStream_dtor((StringBuffer*)&message);
}
}   // namespace ns_hknpShape_castRayImpl

// @f4 0x1414d9540
namespace ns_hknpShape_queryPointImpl {
class HknpShape;
class HknpCollisionQueryContext;
class HknpPointQuery;
class HknpQueryFilterData;
class HknpShapeQueryInfo;
class HknpCollisionQueryCollector;

void hknpShapeUtil_queryPointUsingSphereShape(HknpCollisionQueryContext* apQueryContext, const HknpPointQuery& arQuery, const HknpShape* apShape,
                   const HknpQueryFilterData& arTargetShapeFilterData, const HknpShapeQueryInfo& arTargetShapeInfo,
                   HknpCollisionQueryCollector* apCollector);

// src: PC_PDB_2019 0x1414d9540
void hknpShape_queryPointImpl(const HknpShape* apShape, HknpCollisionQueryContext* apQueryContext, const HknpPointQuery& arQuery,
                   const HknpQueryFilterData& arTargetShapeFilterData, const HknpShapeQueryInfo& arTargetShapeInfo,
                   HknpCollisionQueryCollector* apCollector)
{
    hknpShapeUtil_queryPointUsingSphereShape(apQueryContext, arQuery, apShape, arTargetShapeFilterData, arTargetShapeInfo, apCollector);
}
}   // namespace ns_hknpShape_queryPointImpl

// @f4 0x1414d9560
namespace ns_hknpShape_queryAabbImpl_hkArray {
struct StringBuffer;

extern const char str_Not_implemented[];
extern const char str_Collide_Shape_hknpShape_cpp[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_char_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t,void*,const char*,int);
void hkErrStream_dtor(StringBuffer*);

void hknpShape_queryAabbImpl_hkArray()
{
    char messageBuffer[0x200];
    char context[0x20];

    hkErrStream_ctor((StringBuffer*)context, messageBuffer, 0x200);
    hkOstream_operator_shl_char_2((StringBuffer*)context, str_Not_implemented);

    if (hkError_messageError(0x698a584c, messageBuffer, str_Collide_Shape_hknpShape_cpp, 0x8e))
        __debugbreak();

    hkErrStream_dtor((StringBuffer*)context);
}
}   // namespace ns_hknpShape_queryAabbImpl_hkArray

// @f4 0x1414d95d0
namespace ns_hknpShape_queryAabbImpl_hknpCollisionQueryCollector {
struct StringBuffer;

struct LocalStringBuffer {
    uint8_t data[0x20];
};

extern const char str_Not_implemented[];
extern const char str_Collide_Shape_hknpShape_cpp[];
void hkErrStream_ctor(StringBuffer*,void*,uint32_t);
void hkOstream_operator_shl_char_2(StringBuffer*,const char*);
int hkError_messageError(uint32_t,void*,const char*,int);
void hkErrStream_dtor(StringBuffer*);

void hknpShape_queryAabbImpl_hknpCollisionQueryCollector()
{
    uint8_t scratch[0x200];
    LocalStringBuffer buffer;

    hkErrStream_ctor((StringBuffer*)&buffer, (void*)scratch, 0x200);
    hkOstream_operator_shl_char_2((StringBuffer*)&buffer, str_Not_implemented);

    if (hkError_messageError(0x249de87e, (void*)scratch, str_Collide_Shape_hknpShape_cpp, 0x96))
        __debugbreak();

    hkErrStream_dtor((StringBuffer*)&buffer);
}
}   // namespace ns_hknpShape_queryAabbImpl_hknpCollisionQueryCollector

// @f4 0x1414d9640
namespace ns_hknpShape_selectLevelOfDetail {
struct hknpSolverInfo;
struct hknpCdBody;

class hknpShape
{
public:
    virtual int selectLevelOfDetail(hknpSolverInfo const& si, hknpCdBody const& partner, int previousLevelOfDetail) const;
};

// src: PC_PDB_2019 0x1414d9640
int hknpShape::selectLevelOfDetail(hknpSolverInfo const& si, hknpCdBody const& partner, int previousLevelOfDetail) const
{
    return 0;
}
}   // namespace ns_hknpShape_selectLevelOfDetail

// @f4 0x1414d9650
namespace ns_hknpShape_buildMassProperties {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t g_vectorfConstants_29_m128_f32_0[];
extern void hknpShapeUtil_buildAabbMassProperties(uint64_t, uint64_t, uint64_t, uint64_t);

void hknpShape_buildMassProperties(int64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  uint8_t buffer8 [8];
  uint8_t buffer28 [32];

  ((Callback3V)(*(uint64_t *)(*argument1 + 0x30)))((uint64_t)(argument1), (uint64_t)(g_vectorfConstants_29_m128_f32_0), (uint64_t)(buffer28));
  hknpShapeUtil_buildAabbMassProperties((uint64_t)(buffer8), (uint64_t)(argument2), (uint64_t)(buffer28), (uint64_t)(argument3));
  return;
}
}   // namespace ns_hknpShape_buildMassProperties

// @f4 0x1414d96a0
namespace ns_hknpShape_buildSurfaceGeometry {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hknpShape_buildSurfaceGeometry(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hknpShape_buildSurfaceGeometry

// @f4 0x1414d96b0
namespace ns_hknpShape_checkConsistency {
class hknpShape
{
public:
    virtual void checkConsistency() const;
};

// src: PC_PDB_2019 0x1414d96b0
void hknpShape::checkConsistency() const
{
}
}   // namespace ns_hknpShape_checkConsistency

// @f4 0x1414d96c0
namespace ns_hknpShapeMassProperties_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpShapeMassProperties_vftable[];

Object* hknpShapeMassProperties_ctor(Object* apArg1)
{
    apArg1->m0 = hknpShapeMassProperties_vftable;
    return apArg1;
}
}   // namespace ns_hknpShapeMassProperties_ctor

// @f4 0x1414d96d0
namespace ns_hkAllocateStack_hknpShape_SdfContactPoint {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int nbytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
T* hkAllocateStack(int n, const char* what = 0) {
    (void)what;
    hkLifoAllocator& a = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(a.fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
class hknpShape { public: struct SdfContactPoint { float m_position[4]; float m_normal[4]; float m_distance; int m_vertexId; int m_shapeKey; int m_pad[1]; float m_extra[4]; }; };
typedef hknpShape::SdfContactPoint SdfCP;

// src: PC_PDB_2019 0x1414d96d0
template SdfCP* hkAllocateStack<SdfCP>(int n, const char* what);
}   // namespace ns_hkAllocateStack_hknpShape_SdfContactPoint

// @f4 0x1414d9720
namespace ns_hkDeallocateStack_hknpShape_SdfContactPoint {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element {
    char bytes[0x40];
};

// src: PC_PDB_2019 0x1414d9720 (hkDeallocateStack<hknpShape::SdfContactPoint>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hknpShape_SdfContactPoint(Element* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hknpShape_SdfContactPoint

// @f4 0x1414d97c0
namespace ns_hknpShapeKeyIterator_256_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object5* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    unsigned char m20; // +0x20
    uint8_t pad21[1023];
    int m420; // +0x420
    int m424; // +0x424
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* __restrict m10; // +0x10
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual void vf8() throw();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18() throw();
    virtual void vf19();
    virtual unsigned int vf20(Object4*, uint32_t, int, Object3*);
};


Object* hknpShapeKeyIterator_256_ctor(Object* apArg1, void* apArg2, Object2* apArg3)
{
    apArg1->m0 = (Object5*)apArg2;
    Object3* sub;
    sub = (Object3*)&apArg1->m8;
    sub->m0 = apArg3->m0;
    sub->m8 = apArg3->m8;
    Object4* sub2 = (Object4*)&apArg1->m20;
    sub->m10 = (&apArg3->m10)[0];
    (&sub2->m0)[0] = 0xffffffff;
    int result = apArg1->m0->vf20(sub2, 0x100, -1, sub);
    apArg1->m424 = 0;
    apArg1->m420 = result;
    return apArg1;
}
}   // namespace ns_hknpShapeKeyIterator_256_ctor

// @f4 0x1414d9840
namespace ns_hkRefCountedProperties_operator_delete {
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

void hkRefCountedProperties_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkRefCountedProperties_operator_delete

// @f4 0x1414d9880
namespace ns_hknpShapeMassProperties_operator_delete {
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

void hknpShapeMassProperties_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpShapeMassProperties_operator_delete

// @f4 0x1414d98e0
namespace ns_hkRefCountedProperties_scalar_deleting_dtor {
extern DWORD hkMemoryRouter_s_memoryRouter;

void hkRefCountedProperties_dtor(void* object);

struct TlsHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

struct TlsTarget
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, int size);
};

void* hkRefCountedProperties_scalar_deleting_dtor(void* object, int flags)
{
    hkRefCountedProperties_dtor(object);

    if ((flags & 1) && object != 0)
    {
        TlsHolder* holder = (TlsHolder*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TlsTarget* target = (TlsTarget*)holder->unk58;
        target->unk10(object, 0x10);
    }

    return object;
}
}   // namespace ns_hkRefCountedProperties_scalar_deleting_dtor

// @f4 0x1414d9930
namespace ns_hknpShapeMassProperties_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1414d9930
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern unsigned long hkMemoryRouter_s_memoryRouter;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hknpShapeMassProperties : public hkReferencedObject
{
public:
    virtual ~hknpShapeMassProperties() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hknpShapeMassProperties) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hknpShapeMassProperties_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x30 - 0x10];
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hknpShapeMassProperties::hknpShapeMassProperties_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hknpShapeMassProperties::~hknpShapeMassProperties();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hknpShapeMassProperties_scalar_deleting_dtor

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
