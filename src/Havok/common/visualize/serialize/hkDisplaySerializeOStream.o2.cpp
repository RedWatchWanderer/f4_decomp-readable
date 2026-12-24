// Functions of Havok/common/visualize/serialize/hkDisplaySerializeOStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141a90cf0
namespace ns_hkDisplaySerializeOStream_ctor_hkStreamWriter {
// src: PC_PDB_2019 0x141a90cf0

extern "C" { extern unsigned char hkDisplaySerializeOStream_vftable; }

class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(hkStreamWriter* writer, hkBool byteswap = false);
    hkStreamWriter* m_writer;
    hkBool m_byteSwap;
};

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    hkBufferedStreamWriter(hkStreamWriter* stream, int bufSize);
    virtual hkBool isOk() const;
    virtual int write(const void* buf, int nbytes);
};

// Writer interface view: isOk is the tenth virtual function in the game's stream-writer layout.
class LocalWriter : public hkReferencedObject
{
public:
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual hkBool isOk() const;
};

class hkDisplaySerializeOStream : public hkOArchive
{
public:
    hkDisplaySerializeOStream(hkStreamWriter* writer) throw();
};

hkDisplaySerializeOStream::hkDisplaySerializeOStream(hkStreamWriter* writer) throw()
  : hkOArchive(0)
{
    *(void**)this = &hkDisplaySerializeOStream_vftable;
    if (((LocalWriter*)writer)->isOk())
    {
        writer->addReference();
        hkStreamWriter* prev = m_writer;
        if (prev) prev->removeReference();
    }
    else
    {
        void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(0x30);
        hkStreamWriter* wrapped = mem ? (hkStreamWriter*)new (mem) hkBufferedStreamWriter(writer, 0x2000) : 0;
        writer = wrapped;
        hkStreamWriter* prev = m_writer;
        if (prev && prev != writer) prev->removeReference();
    }
    m_writer = writer;
}
}   // namespace ns_hkDisplaySerializeOStream_ctor_hkStreamWriter

// @f4 0x141a90e20
namespace ns_hkDisplaySerializeOStream_ctor_hkArray_char_hkContainerHeapAllocator {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkDisplaySerializeOStream_vftable[];
void hkOArchive_ctor_hkArray_char_hkContainerHeapAllocator_hkBool(void*, void*, int);

void* hkDisplaySerializeOStream_ctor_hkArray_char_hkContainerHeapAllocator(Object* apArg1, void* apArg2)
{
    hkOArchive_ctor_hkArray_char_hkContainerHeapAllocator_hkBool(apArg1, apArg2, 0);
    apArg1->m0 = hkDisplaySerializeOStream_vftable;
    return apArg1;
}
}   // namespace ns_hkDisplaySerializeOStream_ctor_hkArray_char_hkContainerHeapAllocator

// @f4 0x141a90e50
namespace ns_hkDisplaySerializeOStream_writeQuadVector4 {
void hkOArchive_writeArrayFloat32(void*, void*, int);

void hkDisplaySerializeOStream_writeQuadVector4(void* apArg1, void* apArg2)
{
    hkOArchive_writeArrayFloat32(apArg1, apArg2, 3);
}
}   // namespace ns_hkDisplaySerializeOStream_writeQuadVector4

// @f4 0x141a90e70
namespace ns_hkDisplaySerializeOStream_writeTransform {
class hkMatrix3f;
class hkRotationf;
class hkQuaternionf;
class hkVector4f;
class hkTransformf;

class hkVector4f {
public:
    __m128 m_quad;
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f {
public:
    void renormalize();
};

class hkQuaternionf {
public:
    hkVector4f m_vec;
    void set(hkRotationf const& r);
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

extern "C" void hkOArchive_writeArrayFloat32(void* archive, const void* data, int numElements);

class hkOArchive {};

class hkDisplaySerializeOStream : public hkOArchive {
public:
    // src: PC_PDB_2019 0x141a90e70
    void writeTransform(hkTransformf const& t);
};

void hkDisplaySerializeOStream::writeTransform(hkTransformf const& t)
{
    hkVector4f position = t.m_translation;
    hkRotationf rotation = t.m_rotation;
    rotation.renormalize();
    hkQuaternionf orientation;
    orientation.set(rotation);
    hkOArchive_writeArrayFloat32(this, &position, 3);
    hkOArchive_writeArrayFloat32(this, &orientation, 4);
}
}   // namespace ns_hkDisplaySerializeOStream_writeTransform

// @f4 0x141a90ef0
namespace ns_hkDisplaySerializeOStream_writeTriangle {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};

void hkOArchive_write32(void*, int);

void hkDisplaySerializeOStream_writeTriangle(void* apArg1, Object* apArg2)
{
    hkOArchive_write32(apArg1, apArg2->m0);
    hkOArchive_write32(apArg1, apArg2->m4);
    hkOArchive_write32(apArg1, apArg2->m8);
}
}   // namespace ns_hkDisplaySerializeOStream_writeTriangle

// @f4 0x141a90f30
namespace ns_hkDisplaySerializeOStream_writeGeometry {
struct Element {
    uint64_t unk00;
    uint64_t unk08;
};

struct Source {
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    Element* elements;
    int count;
};

void hkDisplaySerializeOStream_writeVectorArray(void* dest, void* source);
void hkOArchive_write32(void* dest, uint32_t count);
void hkDisplaySerializeOStream_writeTriangle(void* dest, Element* element);

void hkDisplaySerializeOStream_writeGeometry(void* dest, Source* source)
{
    hkDisplaySerializeOStream_writeVectorArray(dest, &source->unk10);
    int count = source->count;
    hkOArchive_write32(dest, count);
    for (int i = 0; i < count; i++)
        hkDisplaySerializeOStream_writeTriangle(dest, &source->elements[i]);
}
}   // namespace ns_hkDisplaySerializeOStream_writeGeometry

// @f4 0x141a90fb0
namespace ns_hkDisplaySerializeOStream_writeVectorArray {
class hkVector4f { public: float v[4]; };

template <class T> class hkArrayBase
{
public:
	int getSize() const { return m_size; }
	const T& operator[](int i) const { return m_data[i]; }
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkDisplaySerializeOStream
{
public:
	void hkOArchive_write32(int i);
	void writeQuadVector4(const hkVector4f& v);
	void writeVectorArray(const hkArrayBase<hkVector4f>& v);
};

// src: PC_PDB_2019 0x141a90fb0
void hkDisplaySerializeOStream::writeVectorArray(const hkArrayBase<hkVector4f>& v)
{
	const int size = v.getSize();
	hkOArchive_write32(size);
	for (int i = 0; i < size; ++i)
		writeQuadVector4(v[i]);
}
}   // namespace ns_hkDisplaySerializeOStream_writeVectorArray
