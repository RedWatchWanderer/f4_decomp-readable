// Functions of Havok/common/base/system/io/ostream/hkOStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include <windows.h>

// @f4 0x14174d000
namespace ns_hkOstream_operator_shl_hkOStream {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

int64_t hkOstream_operator_shl_hkOStream(int64_t argument1,uint8_t argument2)
{

  ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x10) + 0x28)))((uint64_t)(*(int64_t **)(argument1 + 0x10)), (uint64_t)(&argument2), (uint64_t)(1));
  return argument1;
}
}   // namespace ns_hkOstream_operator_shl_hkOStream

// @f4 0x14174d030
namespace ns_hkOstream_operator_shl_hkOStream_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void writeString_hkOStream(void*);

void* hkOstream_operator_shl_hkOStream_2(Object* apArg1)
{
    writeString_hkOStream(apArg1->m10);
    return apArg1;
}
}   // namespace ns_hkOstream_operator_shl_hkOStream_2

// @f4 0x14174d060
namespace ns_hkOstream_operator_shl_short {
extern uint8_t string_221;

struct WorkBuffer {
    uint8_t bytes[0x2730];
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void hkString_snprintf(void* buffer, uint32_t size, const uint8_t* data, int32_t value);
void writeString_hkOStream(void* target, const void* buffer);

Owner* hkOstream_operator_shl_short(Owner* owner, int16_t value)
{
    WorkBuffer buffer;
    hkString_snprintf(&buffer, 0x2728, &string_221, value);
    writeString_hkOStream(owner->unk10, &buffer);
    return owner;
}
}   // namespace ns_hkOstream_operator_shl_short

// @f4 0x14174d0b0
namespace ns_hkOstream_operator_shl_u_short {
struct Self {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern uint8_t string_6;

void hkString_snprintf(void* buffer, uint32_t size, const void* data, uint16_t value);
void writeString_hkOStream(void* target, const void* buffer);

Self* hkOstream_operator_shl_u_short(Self* self, uint16_t value)
{
    uint8_t buffer[0x2728];
    hkString_snprintf(buffer, sizeof(buffer), &string_6, value);
    writeString_hkOStream(self->unk10, buffer);
    return self;
}
}   // namespace ns_hkOstream_operator_shl_u_short

// @f4 0x14174d100
namespace ns_hkOstream_operator_shl_int {
struct ParserContext
{
    uint64_t unk00;
    uint64_t unk08;
    void* destination;
};

extern char string_221[];
void hkString_snprintf(void*,unsigned int,const char*,void*);
void writeString_hkOStream(void*,void*);

ParserContext* hkOstream_operator_shl_int(ParserContext* context, uint32_t value)
{
    char buffer[0x2728];
    hkString_snprintf((void*)buffer, sizeof(buffer), string_221, (void*)value);
    writeString_hkOStream(context->destination, (void*)buffer);
    return context;
}
}   // namespace ns_hkOstream_operator_shl_int

// @f4 0x14174d150
namespace ns_hkOstream_operator_shl_u_int {
struct ParserContext
{
    uint64_t unk00;
    uint64_t unk08;
    void* destination;
};

extern char string_6[];
void hkString_snprintf(void*,unsigned int,const char*,void*);
void writeString_hkOStream(void*,void*);

ParserContext* hkOstream_operator_shl_u_int(ParserContext* context, uint32_t value)
{
    char buffer[0x2728];
    hkString_snprintf((void*)buffer, sizeof(buffer), string_6, (void*)value);
    writeString_hkOStream(context->destination, (void*)buffer);
    return context;
}
}   // namespace ns_hkOstream_operator_shl_u_int

// @f4 0x14174d1a0
namespace ns_hkOstream_operator_shl_float {
extern const char string_16[];
int hkString_snprintf(char*,int,const char*,...); void writeString_hkOStream(void*,void*);
void* FUN(void* self, float val);
void* FUN(void* self, float val)
{
    char buf[0x2730]; double d=val; hkString_snprintf(buf,0x2728,string_16,d); writeString_hkOStream(*(void**)((char*)self+0x10),buf); return self;
}
}   // namespace ns_hkOstream_operator_shl_float

// @f4 0x14174d200
namespace ns_hkOstream_operator_shl_hkSimdFloat32 {
extern char string_16[];
extern int hkString_snprintf(char* buffer, int count, const char* format, ...);
extern void writeString_hkOStream(void* writer, char* text);

class hkSimdFloat32 {
public:
    float value;
};

class hkReferencedObject {
public:
    uint64_t pad00[2];
};

class hkOstream : public hkReferencedObject {
public:
    void* m_writer;
    hkOstream& operator<<(hkSimdFloat32 const& f);
};

// src: PC_PDB_2019 0x14174d200
hkOstream& hkOstream::operator<<(hkSimdFloat32 const& f)
{
    char buf[0x2728];
    hkString_snprintf(buf, 0x2728, string_16, (double)f.value);
    writeString_hkOStream(m_writer, buf);
    return *this;
}
}   // namespace ns_hkOstream_operator_shl_hkSimdFloat32

// @f4 0x14174d260
namespace ns_hkOstream_operator_shl_hkVector4f {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern char string_1445[];

class hkOstream
{
public:
    void printf(char const *, ...);
};

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

hkOstream& hkOstream_operator_shl_hkVector4f(hkOstream* object, const hkVector4f& vector)
{
    object->printf(string_1445, (double)vector.x, (double)vector.y, (double)vector.z, (double)vector.w);
    return *object;
}
}   // namespace ns_hkOstream_operator_shl_hkVector4f

// @f4 0x14174d2c0
namespace ns_hkOstream_operator_shl_hkQuaternionf {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern char string_1446[];

class hkOstream
{
public:
    void printf(char const *, ...);
};

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

hkOstream& hkOstream_operator_shl_hkQuaternionf(hkOstream* object, const hkVector4f& vector)
{
    object->printf(string_1446, (double)vector.x, (double)vector.y, (double)vector.z, (double)vector.w);
    return *object;
}
}   // namespace ns_hkOstream_operator_shl_hkQuaternionf

// @f4 0x14174d320
namespace ns_hkOstream_operator_shl_hkMatrix3f {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern char string_1447[];

class hkMatrix3f
{
public:
    float m[3][3];
};

class hkOstream
{
public:
    void printf(char const *,...);
};

hkOstream& hkOstream_operator_shl_hkMatrix3f(hkOstream* object, const hkMatrix3f& matrix)
{
    const float* element = &matrix.m[0][0] + 4;
    for (uint32_t row = 0; row < 3; ++row)
    {
        double a = element[0];
        double b = element[-4];
        double c = element[4];
        object->printf(string_1447, b, a, c);
        element = &element[1];
    }
    return *object;
}
}   // namespace ns_hkOstream_operator_shl_hkMatrix3f

// @f4 0x14174d3a0
namespace ns_hkOstream_operator_shl_hkTransformf {
// src: PC_PDB_2019 0x14174d3a0
// hkOstream::operator<<(hkTransformf const&)
// Writes the rotation and then the translation of the transform.

class hkVector4f
{
public:
	float m_x;
	float m_y;
	float m_z;
	float m_w;
};

class hkMatrix3f
{
public:
	hkVector4f m_rows[3];   // 0x0
};

struct hkTransformf
{
	hkMatrix3f m_rotation;     // 0x0
	hkVector4f m_translation;  // 0x30
};

class hkOstream
{
public:
	hkOstream& operator<<(hkTransformf const& t);
	hkOstream& operator<<(hkMatrix3f const& m);
	hkOstream& operator<<(hkVector4f const& v);
};

hkOstream& hkOstream::operator<<(hkTransformf const& t)
{
	return *this << t.m_rotation << t.m_translation;
}
}   // namespace ns_hkOstream_operator_shl_hkTransformf

// @f4 0x14174d3d0
namespace ns_hkOstream_operator_shl_hkSimdDouble64 {
struct hkSimdDouble64
{
    __m128d value;
};

struct hkRefPtr_hkStreamWriter
{
    uint64_t pad00[2];
};

class hkOstream
{
public:
    uint64_t pad00[2];
    hkRefPtr_hkStreamWriter m_writer;

    hkOstream& operator<<(hkSimdDouble64 const& f);
};

extern char string_16[];

extern "C" int __cdecl hkString_snprintf(char* buffer, int size, const char* format, ...);
extern void writeString_hkOStream(void* writer, const char* text);

// src: PC_PDB_2019 0x14174d3d0
hkOstream& hkOstream::operator<<(hkSimdDouble64 const& f)
{
    char buf[0x2728];
    __m128d v = f.value;
    hkString_snprintf(buf, 0x2728, string_16, _mm_cvtsd_f64(v));
    writeString_hkOStream(reinterpret_cast<void*>(m_writer.pad00[0]), buf);
    return *this;
}
}   // namespace ns_hkOstream_operator_shl_hkSimdDouble64

// @f4 0x14174d420
namespace ns_hkOstream_operator_shl_hkVector4d {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4d
{
public:
    double x;
    double y;
    double z;
    double w;
};

class hkOstream
{
public:
    void printf(char const *, ...);
};

hkOstream& hkOstream_operator_shl_hkVector4d(hkOstream* object, hkVector4d const& vector)
{
    object->printf("[%g,%g,%g,%g]", vector.x, vector.y, vector.z, vector.w);
    return *object;
}
}   // namespace ns_hkOstream_operator_shl_hkVector4d

// @f4 0x14174d470
namespace ns_hkOstream_operator_shl_hkQuaterniond {
class hkQuaterniond {
public:
    double m_x, m_y, m_z, m_w;
};

class hkOstream {
public:
    hkOstream& operator<<(const hkQuaterniond& q);
    void printf(const char* format, ...);

    void* m_pad[2];
    void* m_writer;
};

// src: PC_PDB_2019 0x14174d470
hkOstream& hkOstream::operator<<(const hkQuaterniond& q)
{
    printf("[%f,%f,%f,(%f)]", q.m_x, q.m_y, q.m_z, q.m_w);
    return *this;
}
}   // namespace ns_hkOstream_operator_shl_hkQuaterniond

// @f4 0x14174d550
namespace ns_hkOstream_operator_shl_hkTransformd {
// src: PC_PDB_2019 0x14174d550
// hkOstream::operator<<(hkTransformd const&)
// Writes the rotation and then the translation of the transform.

class hkVector4d
{
public:
	double m_x;
	double m_y;
	double m_z;
	double m_w;
};

class hkMatrix3d
{
public:
	hkVector4d m_rows[3];   // 0x0
};

struct hkTransformd
{
	hkMatrix3d m_rotation;     // 0x0
	hkVector4d m_translation;  // 0x30
};

class hkOstream
{
public:
	hkOstream& operator<<(hkTransformd const& t);
	hkOstream& operator<<(hkMatrix3d const& m);
	hkOstream& operator<<(hkVector4d const& v);
};

hkOstream& hkOstream::operator<<(hkTransformd const& t)
{
	return *this << t.m_rotation << t.m_translation;
}
}   // namespace ns_hkOstream_operator_shl_hkTransformd

// @f4 0x14174d580
namespace ns_hkOstream_operator_shl_int64 {
extern const char string_1443[];

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void hkString_snprintf(void* buffer, unsigned int size, const char* format, void* arg);
void writeString_hkOStream(void* owner, void* buffer);

Context* hkOstream_operator_shl_int64(Context* context, void* arg)
{
    char buffer[0x2750 - 0x28];

    hkString_snprintf(buffer, sizeof(buffer), string_1443, arg);
    writeString_hkOStream(context->unk10, buffer);

    return context;
}
}   // namespace ns_hkOstream_operator_shl_int64

// @f4 0x14174d5d0
namespace ns_hkOstream_operator_shl_u_int64 {
extern const char string_1444[];

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void hkString_snprintf(void* buffer, unsigned int size, const char* format, void* arg);
void writeString_hkOStream(void* owner, void* buffer);

Context* hkOstream_operator_shl_u_int64(Context* context, void* arg)
{
    char buffer[0x2750 - 0x28];

    hkString_snprintf(buffer, sizeof(buffer), string_1444, arg);
    writeString_hkOStream(context->unk10, buffer);

    return context;
}
}   // namespace ns_hkOstream_operator_shl_u_int64

// @f4 0x14174d6a0
namespace ns_hkOstream_operator_shl_hkStringBuf {
struct PrintTarget
{
    uint64_t unk00;
    uint64_t unk08;
    void* printer;
};

struct Printer
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(const char* text, uint32_t length);
};

struct PrintArgs
{
    const char* text;
    uint32_t length;
};

struct Wrapper
{
    uint64_t unk00;
    uint64_t unk08;
    PrintTarget* target;
};

static inline void printNull(Printer* printer)
{
    printer->unk28("(null)", 6);
}

Wrapper* hkOstream_operator_shl_hkStringBuf(Wrapper* wrapper, PrintArgs* args)
{
    Printer* printer = (Printer*)*(void**)((char*)wrapper + 0x10);
    const char* text = args->text;

    if (text != 0)
    {
        printer->unk28(text, args->length - 1);
    }
    else
    {
        printNull(printer);
    }

    return wrapper;
}
}   // namespace ns_hkOstream_operator_shl_hkStringBuf

// @f4 0x14174d6f0
namespace ns_hkOstream_write {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hkOstream_write(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace ns_hkOstream_write

// @f4 0x14174d710
namespace ns_hkOstream_printf {
namespace hkString
{
    int vsnprintf(char* buf, int len, const char* fmt, void* args);
}

class hkStreamWriter;
void writeString_hkOStream(hkStreamWriter* writer, const char* str);

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;      // 0x08
};

class hkOstream : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x14174d710
    void printf(const char* fmt, ...);

    hkStreamWriter* m_writer;           // 0x10
};

void hkOstream::printf(const char* fmt, ...)
{
    char buf[10024];
    va_list args;
    va_start(args, fmt);
    hkString::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    writeString_hkOStream(m_writer, buf);
}
}   // namespace ns_hkOstream_printf

// @f4 0x14174d790
namespace ns_hkOstream_setStreamWriter {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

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
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkStreamWriter : public hkReferencedObject
{
};

class hkOstream : public hkReferencedObject
{
public:
    void setStreamWriter(hkStreamWriter* newWriter);


    hkRefPtr<hkStreamWriter> m_writer;
};

// src: PC_PDB_2019 0x14174d790
void hkOstream::setStreamWriter(hkStreamWriter* newWriter)
{
    m_writer = newWriter;
}
}   // namespace ns_hkOstream_setStreamWriter

// @f4 0x14174d820
namespace ns_hkOstream_getClassType {
extern unsigned char hkOstreamClass[];

void* hkOstream_getClassType()
{
    return hkOstreamClass;
}
}   // namespace ns_hkOstream_getClassType

// @f4 0x14174d830
namespace ns_writeString {
int hkString_strLen(const char* text);

struct hkOStream
{
    uint8_t pad00[0x28];
    void (*write)(void* stream, const char* text, int length);
};

struct hkOStreamVtable
{
    hkOStream* vtable;
};

// src: PC_PDB_2019 0x14174d830
void writeString(hkOStreamVtable* sb, const char* s)
{
    if (s != 0)
    {
        hkOStream* stream = sb->vtable;
        int length = hkString_strLen(s);
        stream->write(sb, s, length);
    }
    else
    {
        sb->vtable->write(sb, "(null)", 6);
    }
}
}   // namespace ns_writeString

// @f4 0x14174d900
namespace ns_hkArrayStreamWriter_ctor_hkOStream {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

enum hkResult
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkArrayBaseChar
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
};

template <class T, class A>
class hkArray : public hkArrayBaseChar
{
};

class hkStreamWriter
{
public:
    void** m_vtable;
    int m_flags;
    int m_pad0c;
};

class hkArrayStreamWriter : public hkStreamWriter
{
public:
    enum ArrayOwnership
    {
        ARRAY_OWNERSHIP_NONE,
        ARRAY_OWNERSHIP_OWNS
    };

    hkArrayStreamWriter(hkArray<char, hkContainerHeapAllocator>* arr, ArrayOwnership o);

    hkArrayBaseChar* m_arr;
    hkMemoryAllocator* m_allocator;
    int m_offset;
    ArrayOwnership m_ownerShip;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern void* hkArrayStreamWriter_vftable[];
extern "C" void hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// src: PC_PDB_2019 0x14174d900
hkArrayStreamWriter::hkArrayStreamWriter(hkArray<char, hkContainerHeapAllocator>* arr, ArrayOwnership o)
{
    m_flags = 0xffff0001;
    m_arr = arr;
    m_vtable = (void**)hkArrayStreamWriter_vftable;
    m_allocator = &hkContainerHeapAllocator_s_alloc;
    int size = arr->m_size;
    m_ownerShip = o;
    m_offset = size;
    int wanted = arr->m_size;
    int capacity = arr->m_capacityAndFlags;
    wanted++;
    capacity &= 0x3fffffff;
    if (capacity < wanted) {
        int doubled = capacity + capacity;
        if (wanted < doubled)
            wanted = doubled;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, arr, wanted, 1);
    }
    hkArrayBaseChar* array = m_arr;
    array->m_data[array->m_size] = 0;
}
}   // namespace ns_hkArrayStreamWriter_ctor_hkOStream

// @f4 0x14174d9a0
namespace ns_hkRefPtr_hkStreamWriter_dtor {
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

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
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
}   // namespace ns_hkRefPtr_hkStreamWriter_dtor

// @f4 0x14174da00
namespace ns_hkArrayStreamWriter_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc];
    int m24; // +0x24
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkArrayStreamWriter_vftable[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkArrayStreamWriter_dtor(Object* apArg1)
{
    apArg1->m0 = hkArrayStreamWriter_vftable;
    if (apArg1->m24 == 0)
    {
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m10;
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(value, 0x10);
            apArg1->m0 = hkBaseObject_vftable;
            return hkBaseObject_vftable;
        }
        apArg1->m0 = hkBaseObject_vftable;
        return hkBaseObject_vftable;
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkArrayStreamWriter_dtor

// @f4 0x14174da80
namespace ns_hkMemoryTrackStreamWriter_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkMemoryTrackStreamWriter_vftable[];
void hkMemoryTrack_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkMemoryTrackStreamWriter_dtor(Object* apArg1)
{
    apArg1->m0 = hkMemoryTrackStreamWriter_vftable;
    if (apArg1->m18 == 0)
    {
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m10;
            hkMemoryTrack_dtor(apArg1->m10);
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(value, 0x20);
            apArg1->m0 = hkBaseObject_vftable;
            return hkBaseObject_vftable;
        }
        apArg1->m0 = hkBaseObject_vftable;
        return hkBaseObject_vftable;
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkMemoryTrackStreamWriter_dtor

// @f4 0x14174db10
namespace ns_hkArrayStreamWriter_operator_new {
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

void hkArrayStreamWriter_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkArrayStreamWriter_operator_new

// @f4 0x14174db40
namespace ns_hkMemoryTrackStreamWriter_operator_new {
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

void hkMemoryTrackStreamWriter_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkMemoryTrackStreamWriter_operator_new

// @f4 0x14174db70
namespace ns_hkArrayBase_char_operator_delete {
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

void hkArrayBase_char_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_char_operator_delete

// @f4 0x14174dbb0
namespace ns_hkArrayStreamWriter_operator_delete {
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

void hkArrayStreamWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkArrayStreamWriter_operator_delete

// @f4 0x14174dc00
namespace ns_hkMemoryTrack_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMemoryTrack_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkMemoryTrack_operator_delete

// @f4 0x14174dc40
namespace ns_hkMemoryTrackStreamWriter_operator_delete {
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

void hkMemoryTrackStreamWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkMemoryTrackStreamWriter_operator_delete

// @f4 0x14174dc90
namespace ns_hkOstream_operator_delete {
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

void hkOstream_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkOstream_operator_delete

// @f4 0x14174dce0
namespace ns_hkRefPtr_hkStreamWriter_operator_assign_hkStreamWriter {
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

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14174dce0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkStreamWriter_operator_assign_hkStreamWriter

// @f4 0x14174dd70
namespace ns_hkRefPtr_hkStreamWriter_operator_assign_hkRefNew_hkStreamWriter {
// src: reasoned 0x14174dd70
class hkRefObj {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void deleteThisInternal();
    long m_refDword;
    void removeReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThisInternal();
        }
    }
};
struct hkRefNew_x { hkRefObj* m_pntr; };
struct hkRefPtr_x { hkRefObj* m_pntr; };
void hkRefPtr_hkStreamWriter_operator_assign(hkRefPtr_x* self, hkRefNew_x e)
{
    hkRefObj* old = self->m_pntr;
    if (old) {
        old->removeReference();
    }
    self->m_pntr = e.m_pntr;
}
}   // namespace ns_hkRefPtr_hkStreamWriter_operator_assign_hkRefNew_hkStreamWriter

// @f4 0x14174de40
namespace ns_hkArrayBase_char_scalar_deleting_dtor {
struct ThreadData {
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
    void* allocator;
};

struct Object {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t flags);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hkArrayBase_char_scalar_deleting_dtor(void* ptr, uint8_t flags)
{
    if ((flags & 1) != 0 && ptr != 0) {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Object* allocator = (Object*)threadData->allocator;
        allocator->unk10(ptr, 0x10);
    }
    return ptr;
}
}   // namespace ns_hkArrayBase_char_scalar_deleting_dtor

// @f4 0x14174de80
namespace ns_hkArrayStreamWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkArrayStreamWriter_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkArrayStreamWriter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkArrayStreamWriter_scalar_deleting_dtor

// @f4 0x14174dee0
namespace ns_hkMemoryTrack_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkMemoryTrack_dtor(void* object);

struct TlsContext
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock
{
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
    TlsContext* context;
};

void* hkMemoryTrack_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkMemoryTrack_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->context->unk10(object, 0x20);
    }

    return object;
}
}   // namespace ns_hkMemoryTrack_scalar_deleting_dtor

// @f4 0x14174df30
namespace ns_hkMemoryTrackStreamWriter_scalar_deleting_dtor {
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

extern void hkMemoryTrackStreamWriter_dtor(hkReferencedObject* self);

void* hkMemoryTrackStreamWriter_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkMemoryTrackStreamWriter_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkMemoryTrackStreamWriter_scalar_deleting_dtor

// @f4 0x14174df90
namespace ns_hkOstream_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkOstream_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkOstream_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkOstream_scalar_deleting_dtor

// @f4 0x14174dff0
namespace ns_hkArrayStreamWriter_getClassType {
extern unsigned char hkArrayStreamWriterClass[];

void* hkArrayStreamWriter_getClassType()
{
    return hkArrayStreamWriterClass;
}
}   // namespace ns_hkArrayStreamWriter_getClassType
