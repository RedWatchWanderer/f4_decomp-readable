// Functions of Scaleform/gfx/GFx_ImageSupport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142301c10
namespace ns_Scaleform_Render_ImageScanlineBuffer_4096_ctor {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void Scaleform_Render_ImageScanlineBufferImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* Scaleform_Render_ImageScanlineBuffer_4096_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Scaleform_Render_ImageScanlineBufferImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k40, 0x1000);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageScanlineBuffer_4096_ctor

// @f4 0x142301c40
namespace ns_Scaleform_Render_ImageScanlineBuffer_768_ctor {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void Scaleform_Render_ImageScanlineBufferImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* Scaleform_Render_ImageScanlineBuffer_768_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Scaleform_Render_ImageScanlineBufferImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k40, 0x300);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageScanlineBuffer_768_ctor

// @f4 0x142301c70
namespace ns_Scaleform_Render_ImageScanlineBuffer_1024_ctor {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void Scaleform_Render_ImageScanlineBufferImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* Scaleform_Render_ImageScanlineBuffer_1024_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Scaleform_Render_ImageScanlineBufferImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k40, 0x400);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageScanlineBuffer_1024_ctor

// @f4 0x142301ca0
namespace ns_Scaleform_Render_ImageScanlineBuffer_2048_ctor {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void Scaleform_Render_ImageScanlineBufferImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* Scaleform_Render_ImageScanlineBuffer_2048_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Scaleform_Render_ImageScanlineBufferImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k40, 0x800);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageScanlineBuffer_2048_ctor

// @f4 0x142301cd0
namespace ns_Scaleform_Ptr_Scaleform_GFx_ZlibSupportBase_ctor_Scaleform_GFx_ZlibSupportBase {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ZlibSupportBase_ctor_Scaleform_GFx_ZlibSupportBase(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ZlibSupportBase_ctor_Scaleform_GFx_ZlibSupportBase

// @f4 0x142301d10
namespace ns_Scaleform_GFx_MemoryBufferZlibImage_ctor {
struct ImageDecoder;
struct ImageUpdateSync;
struct ImageFile;
struct ImageHeap;

struct ImageSize
{
    uint32_t width;
    uint32_t height;
};

struct FileImageSource
{
    const void* vtable;
    uint32_t refCount;
    void* texture;
    ImageUpdateSync* updateSync;
    ImageHeap* heap;
    uint32_t format;
    ImageSize dimensions;
    uint32_t useFlags;
    void* fileData;
    size_t fileDataSize;
    size_t fileDataCapacity;
    const char* filePath;
};

struct EncodedImageSource : FileImageSource
{
    ImageDecoder* decoder;
    uint16_t encoding;
    uint32_t decodeFlags;
};

extern const void* Scaleform_GFx_MemoryBufferZlibImage_vftable[];

FileImageSource* Scaleform_Render_MemoryBufferImage_ctor(FileImageSource* image, uint32_t format,
    const ImageSize& dimensions, uint32_t useFlags, ImageUpdateSync* updateSync,
    ImageFile* file, size_t offset, size_t length);
void Scaleform_RefCountImpl_AddRef(ImageDecoder* decoder);

EncodedImageSource* Scaleform_GFx_MemoryBufferZlibImage_ctor(EncodedImageSource* image, ImageDecoder* decoder,
    uint32_t format, const ImageSize& dimensions, uint32_t decodeFlags,
    uint16_t encoding, uint32_t useFlags, ImageUpdateSync* updateSync,
    ImageFile* file, size_t offset, size_t length)
{
    Scaleform_Render_MemoryBufferImage_ctor(image, format, dimensions, useFlags, updateSync, file, offset, length);
    image->vtable = Scaleform_GFx_MemoryBufferZlibImage_vftable;
    if (decoder)
    {
        Scaleform_RefCountImpl_AddRef(decoder);
    }
    image->decoder = decoder;
    image->encoding = encoding;
    image->decodeFlags = decodeFlags;
    return image;
}
}   // namespace ns_Scaleform_GFx_MemoryBufferZlibImage_ctor

// @f4 0x142301db0
namespace ns_Scaleform_GFx_Params_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7ff];
    unsigned char m840; // +0x840
    uint8_t pad841[0x43f];
    unsigned char mc80; // +0xc80
    uint8_t padc81[0xf];
    void* mc90; // +0xc90
    uint8_t padc98[0x8];
    void* mca0; // +0xca0
    uint8_t padca8[0x818];
    unsigned char m14c0; // +0x14c0
    uint8_t pad14c1[0x83f];
    unsigned char m1d00; // +0x1d00
    uint8_t pad1d01[0x83f];
    void* m2540; // +0x2540
    void* m2548; // +0x2548
    void* m2550; // +0x2550
    unsigned char m2558; // +0x2558
    uint8_t pad2559[0x103f];
    void* m3598; // +0x3598
    void* m35a0; // +0x35a0
    int m35a8; // +0x35a8
    unsigned char m35ac; // +0x35ac
};

struct Object2
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void Scaleform_Render_ImageScanlineBufferImpl_ctor(void*, int, int, int, void*, __int64);
void memset_2(void*, int, void*);

Object* Scaleform_GFx_Params_ctor(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    Scaleform_Render_ImageScanlineBufferImpl_ctor(apArg1, 3, apArg3, 3, &apArg1->m40, 0x800);
    Object2* sub = (Object2*)&apArg1->m840;
    Scaleform_Render_ImageScanlineBufferImpl_ctor(sub, 9, apArg3, 9, &sub->m40, 0x400);
    Object3* sub2 = (Object3*)&apArg1->mc80;
    Scaleform_Render_ImageScanlineBufferImpl_ctor(sub2, 1, apArg3 + 2, 1, &sub2->m40, 0x800);
    Object4* sub3 = (Object4*)&apArg1->m14c0;
    Scaleform_Render_ImageScanlineBufferImpl_ctor(sub3, 1, apArg3 + 2, 1, &sub3->m40, 0x800);
    Object5* sub4 = (Object5*)&apArg1->m1d00;
    Scaleform_Render_ImageScanlineBufferImpl_ctor(sub4, 1, apArg3 + 2, 1, &sub4->m40, 0x800);
    Object6* sub5 = (Object6*)&apArg1->m2558;
    Scaleform_Render_ImageScanlineBufferImpl_ctor(sub5, 1, apArg3, apArg4, &sub5->m40, 0x1000);
    apArg1->m3598 = 0;
    apArg1->m35a0 = apArg2;
    apArg1->m35a8 = apArg3;
    apArg1->m35ac = 1;
    apArg1->m2540 = sub2;
    apArg1->m2548 = sub3;
    (&apArg1->m2550)[0] = sub4;
    memset_2(apArg1->mc90, 0, apArg1->mca0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Params_ctor

// @f4 0x142301f60
namespace ns_Scaleform_GFx_ZlibImageSource_ctor {
struct Object;
struct Arg3;

struct Object
{
	char* p0;
	char pad08[0xc];
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x1c];
	unsigned __int64 u38;
	unsigned short u40;
	char pad42[0x2];
	unsigned int u44;
};

struct Arg3
{
	unsigned int u0;
	unsigned int u4;
};

extern char Scaleform_GFx_ZlibImageSource_vftable[];
void Scaleform_Render_FileImageSource_ctor(Object*, unsigned __int64, unsigned int, unsigned __int64);
void Scaleform_RefCountImpl_AddRef(unsigned __int64);

Object* Scaleform_GFx_ZlibImageSource_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3, unsigned int auiArg4, unsigned int auiArg5, unsigned short auiArg6, unsigned __int64 auiArg7)
{
	Scaleform_Render_FileImageSource_ctor(apThis, auiArg2, (unsigned int)auiArg5, auiArg7);
	apThis->p0 = Scaleform_GFx_ZlibImageSource_vftable;
	if (auiArg1)
	{
	Scaleform_RefCountImpl_AddRef(auiArg1);
	}
	apThis->u38 = auiArg1;
	apThis->u40 = (unsigned short)((unsigned short)auiArg6);
	apThis->u44 = (unsigned int)auiArg4;
	unsigned int v0 = apArg3->u4;
	apThis->u14 = apArg3->u0;
	apThis->u18 = v0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_ZlibImageSource_ctor
